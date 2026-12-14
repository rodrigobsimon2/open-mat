-- Migração única para projeto novo. Aplicar com a conta de migrações.
begin;
create table public.profiles (
  id uuid primary key references auth.users(id) on delete cascade,
  username text not null check (char_length(trim(username)) between 3 and 32),
  birth_date date not null,
  terms_version text not null,
  terms_at timestamptz not null,
  consent_at timestamptz,
  consent_version text,
  deleting_at timestamptz
);
create unique index profiles_username on public.profiles(lower(trim(username)));

create table public.devices (
  id uuid primary key default gen_random_uuid(),
  installation_id uuid not null,
  owner_id uuid not null references public.profiles(id) on delete cascade,
  verifier_hash text unique not null,
  linked_at timestamptz not null default now(),
  expires_at timestamptz not null default now() + interval '30 days',
  revoked_at timestamptz,
  unique(owner_id,id)
);

create table public.fighters (
  id uuid primary key default gen_random_uuid(),
  owner_id uuid not null references public.profiles(id) on delete cascade,
  name text not null,
  unique(owner_id,id)
);

create table public.pairing_sessions (
  id uuid primary key default gen_random_uuid(),
  purpose text not null check (purpose in ('login','register','scan')),
  installation_id uuid not null,
  pairing_hash text unique not null,
  code_hash text unique,
  poll_hash text unique not null,
  owner_id uuid references public.profiles(id) on delete cascade,
  device_id uuid,
  fighter_id uuid,
  expires_at timestamptz not null default now() + interval '5 minutes',
  consumed_at timestamptz,
  cancelled_at timestamptz,
  foreign key(owner_id,device_id) references public.devices(owner_id,id),
  foreign key(owner_id,fighter_id) references public.fighters(owner_id,id),
  check ((purpose='scan' and owner_id is not null and device_id is not null
          and fighter_id is not null and code_hash is null)
      or (purpose in ('login','register') and fighter_id is null and code_hash is not null))
);

create table public.face_captures (
  id uuid primary key default gen_random_uuid(),
  owner_id uuid not null references public.profiles(id) on delete restrict,
  device_id uuid not null,
  fighter_id uuid not null,
  session_id uuid unique references public.pairing_sessions(id) on delete set null,
  foreign key(owner_id,device_id) references public.devices(owner_id,id),
  foreign key(owner_id,fighter_id) references public.fighters(owner_id,id),
  unique(owner_id,fighter_id,id),
  request_id uuid not null,
  status text not null default 'uploading' check (status in
    ('uploading','queued','processing','ready','failed','deleting')),
  mesh_version text not null,
  consent_version text not null,
  consent_at timestamptz not null,
  input_manifest jsonb,
  result_path text,
  error_code text,
  attempts int not null default 0,
  run_id uuid,
  lease_until timestamptz,
  created_at timestamptz not null default now(),
  finished_at timestamptz,
  purge_at timestamptz not null default now() + interval '24 hours',
  purged_at timestamptz,
  unique(owner_id,request_id),
  check (status <> 'ready' or result_path is not null),
  check (status <> 'processing' or (run_id is not null and lease_until is not null))
);
create index face_queue on public.face_captures(status,created_at);
create index face_owner on public.face_captures(owner_id,created_at desc);
create index face_purge on public.face_captures(purge_at) where purged_at is null;

create table public.fighter_appearances (
  fighter_id uuid primary key,
  owner_id uuid not null,
  scan_id uuid,
  edits jsonb not null default '{}'::jsonb,
  revision bigint not null default 1,
  foreign key(owner_id,fighter_id) references public.fighters(owner_id,id) on delete cascade,
  foreign key(owner_id,fighter_id,scan_id)
    references public.face_captures(owner_id,fighter_id,id)
);

alter table public.profiles enable row level security;
alter table public.devices enable row level security;
alter table public.pairing_sessions enable row level security;
alter table public.fighters enable row level security;
alter table public.fighter_appearances enable row level security;
alter table public.face_captures enable row level security;
revoke all on public.profiles,public.devices,public.pairing_sessions,
  public.fighters,public.fighter_appearances,public.face_captures
  from public,anon,authenticated;
grant all on public.profiles,public.devices,public.pairing_sessions,
  public.fighters,public.fighter_appearances,public.face_captures to service_role;
-- Dispositivos, sessões, lutadores e aparências passam exclusivamente pela API Go.
grant select on public.profiles to authenticated;
grant select(id,owner_id,status,mesh_version,error_code,created_at,finished_at)
  on public.face_captures to authenticated;
create policy profile_read on public.profiles for select to authenticated
  using (id = (select auth.uid()) and deleting_at is null);
create policy face_read on public.face_captures for select to authenticated
  using (owner_id = (select auth.uid()) and status <> 'deleting'
    and exists(select 1 from public.profiles p where p.id = owner_id));

insert into storage.buckets(id,name,public,file_size_limit,allowed_mime_types)
values ('face-input','face-input',false,8388608,array['image/jpeg']),
       ('face-output','face-output',false,33554432,
          array['image/webp','application/json','application/octet-stream']);

-- Somente inclusão. 00 a 20 obrigatórios e 21 a 25 opcionais. Conferir o conjunto no finalize.
create policy face_upload on storage.objects for insert to authenticated
with check (
  bucket_id='face-input'
  and storage.filename(name) ~ '^([01][0-9]|2[0-5])[.]jpg$'
  and exists (
    select 1 from public.face_captures c
    where c.owner_id = (select auth.uid()) and c.status='uploading'
      and c.created_at > now() - interval '30 minutes'
      and name = c.owner_id::text || '/' || c.id::text || '/' || storage.filename(name)
  )
);

create function public.claim_face() returns setof public.face_captures
language sql security invoker set search_path = '' as $$
  with candidate as (
    select c.id from public.face_captures c
    join public.profiles p on p.id=c.owner_id
    where (c.status='queued' or (c.status='processing' and c.lease_until < now()))
      and c.attempts < 3 and c.purge_at > now()
      and p.deleting_at is null and p.consent_at is not null
      and p.consent_version=c.consent_version
    order by c.created_at
    limit 1 for update of c skip locked
  )
  update public.face_captures c set status='processing',
    attempts=c.attempts+1, run_id=gen_random_uuid(),
    lease_until=least(c.purge_at,now()+interval '5 minutes')
  from candidate where c.id=candidate.id returning c.*;
$$;

create function public.finish_face(job uuid, attempt uuid) returns boolean
language sql security invoker set search_path = '' as $$
  with done as (
    update public.face_captures c set status='ready',finished_at=now(),
      purge_at=now(),lease_until=null,error_code=null,
      result_path=c.owner_id::text||'/'||c.id::text||'/'||attempt::text||'/face.json'
    where c.id=job and c.run_id=attempt and c.status='processing'
      and c.lease_until>now() and c.purge_at>now()
      and exists (select 1 from public.profiles p where p.id=c.owner_id
        and p.deleting_at is null and p.consent_at is not null
        and p.consent_version=c.consent_version)
    returning c.id
  ) select exists(select 1 from done);
$$;
revoke execute on function public.claim_face(),public.finish_face(uuid,uuid)
  from public,anon,authenticated;
grant execute on function public.claim_face(),public.finish_face(uuid,uuid)
  to service_role;
commit;

package postgres

import (
	"context"
	"errors"

	"github.com/jackc/pgx/v5"

	"openmat/web/internal/store"
)

const captureColumns = `id::text,owner_id::text,device_id::text,fighter_id::text,coalesce(session_id::text,''),request_id::text,
	status,mesh_version,consent_version,input_manifest,coalesce(result_path,''),coalesce(error_code,''),
	created_at,finished_at,purge_at,purged_at`

func capture(row pgx.Row) (c store.Capture, err error) {
	err = row.Scan(&c.ID, &c.OwnerID, &c.DeviceID, &c.FighterID, &c.SessionID, &c.RequestID, &c.Status,
		&c.MeshVersion, &c.ConsentVersion, &c.Manifest, &c.ResultPath, &c.ErrorCode,
		&c.CreatedAt, &c.FinishedAt, &c.PurgeAt, &c.PurgedAt)
	return c, known(err)
}

func (s *Store) captures(ctx context.Context, tail string, args ...any) ([]store.Capture, error) {
	rows, err := s.pool.Query(ctx, `select `+captureColumns+` from public.face_captures `+tail, args...)
	if err != nil {
		return nil, known(err)
	}
	return pgx.CollectRows(rows, func(row pgx.CollectableRow) (store.Capture, error) { return capture(row) })
}

func (s *Store) CreateCapture(ctx context.Context, sessionID, ownerID, requestID, meshVersion, consentVersion string) (out store.Capture, err error) {
	err = s.transaction(ctx, func(tx pgx.Tx) error {
		// The profile lock serialises repeats of the same request.
		var deleting bool
		if err := tx.QueryRow(ctx, `select deleting_at is not null from public.profiles where id=$1 for update`, ownerID).Scan(&deleting); err != nil {
			return known(err)
		}
		if deleting {
			return store.ErrDeleting
		}
		existing, err := capture(tx.QueryRow(ctx, `select `+captureColumns+` from public.face_captures
			where owner_id=$1 and request_id=$2`, ownerID, requestID))
		if err == nil {
			out = existing
			if existing.SessionID != sessionID {
				return store.ErrConflict
			}
			return nil
		}
		if !errors.Is(err, store.ErrNotFound) {
			return err
		}
		session, err := lockPairing(ctx, tx, sessionID)
		if err != nil {
			return err
		}
		if session.Purpose != "scan" || session.OwnerID != ownerID {
			return store.ErrNotFound
		}
		var active bool
		if err := tx.QueryRow(ctx, `select revoked_at is null and expires_at>now() from public.devices where id=$1`,
			session.DeviceID).Scan(&active); err != nil || !active {
			return store.ErrGone
		}
		if _, err := tx.Exec(ctx, `update public.profiles set consent_at=now(),consent_version=$2 where id=$1`, ownerID, consentVersion); err != nil {
			return err
		}
		out, err = capture(tx.QueryRow(ctx, `insert into public.face_captures
			(owner_id,device_id,fighter_id,session_id,request_id,mesh_version,consent_version,consent_at)
			values ($1,$2,$3,$4,$5,$6,$7,now()) returning `+captureColumns,
			ownerID, session.DeviceID, session.FighterID, sessionID, requestID, meshVersion, consentVersion))
		if err != nil {
			return err
		}
		_, err = tx.Exec(ctx, `update public.pairing_sessions set consumed_at=now() where id=$1`, sessionID)
		return err
	})
	return out, err
}

func (s *Store) Capture(ctx context.Context, id string) (store.Capture, error) {
	return capture(s.pool.QueryRow(ctx, `select `+captureColumns+` from public.face_captures where id::text=$1`, id))
}

func (s *Store) CaptureBySession(ctx context.Context, sessionID string) (store.Capture, error) {
	return capture(s.pool.QueryRow(ctx, `select `+captureColumns+` from public.face_captures where session_id=$1`, sessionID))
}

func (s *Store) FighterCaptures(ctx context.Context, ownerID, fighterID string) ([]store.Capture, error) {
	return s.captures(ctx, `where owner_id=$1 and fighter_id=$2 and status<>'deleting' order by created_at desc limit 20`, ownerID, fighterID)
}

func (s *Store) FinalizeCapture(ctx context.Context, ownerID, id string, manifest store.Manifest) (store.Capture, error) {
	err := s.exec(ctx, `update public.face_captures set status='queued',input_manifest=$3
		where id=$1 and owner_id=$2 and status='uploading' and created_at>now()-interval '30 minutes'`, id, ownerID, manifest)
	if err != nil {
		return store.Capture{}, err
	}
	c, err := s.Capture(ctx, id)
	switch {
	case err != nil:
		return c, err
	case c.OwnerID != ownerID || c.Status == "deleting":
		return store.Capture{}, store.ErrNotFound
	case c.Status == "uploading":
		return c, store.ErrGone
	}
	return c, nil
}

// markDeleting removes the applied reference before the files go.
func markDeleting(ctx context.Context, tx pgx.Tx, ownerID, where string, args ...any) error {
	all := append([]any{ownerID}, args...)
	if _, err := tx.Exec(ctx, `update public.fighter_appearances set scan_id=null,revision=revision+1
		where owner_id=$1 and scan_id in (select id from public.face_captures where owner_id=$1 `+where+`)`, all...); err != nil {
		return err
	}
	_, err := tx.Exec(ctx, `update public.face_captures set status='deleting',run_id=null,lease_until=null
		where owner_id=$1 `+where, all...)
	return err
}

func (s *Store) DeleteCapture(ctx context.Context, ownerID, id string) error {
	c, err := s.Capture(ctx, id)
	if err != nil || c.OwnerID != ownerID {
		return store.ErrNotFound
	}
	return s.transaction(ctx, func(tx pgx.Tx) error { return markDeleting(ctx, tx, ownerID, `and id=$2`, id) })
}

func (s *Store) BeginAccountDeletion(ctx context.Context, ownerID string) error {
	return s.transaction(ctx, func(tx pgx.Tx) error {
		tag, err := tx.Exec(ctx, `update public.profiles set deleting_at=coalesce(deleting_at,now()) where id=$1`, ownerID)
		if err != nil {
			return err
		}
		if tag.RowsAffected() == 0 {
			return store.ErrNotFound
		}
		if _, err := tx.Exec(ctx, `update public.devices set revoked_at=coalesce(revoked_at,now()) where owner_id=$1`, ownerID); err != nil {
			return err
		}
		if err := markDeleting(ctx, tx, ownerID, ``); err != nil {
			return err
		}
		if _, err := tx.Exec(ctx, `delete from public.fighter_appearances where owner_id=$1`, ownerID); err != nil {
			return err
		}
		_, err = tx.Exec(ctx, `delete from public.pairing_sessions where owner_id=$1`, ownerID)
		return err
	})
}

func (s *Store) ExpireCaptures(ctx context.Context) error {
	return s.exec(ctx, `update public.face_captures set status='failed',finished_at=now(),lease_until=null,purge_at=now(),
		error_code=case when status='uploading' then 'UPLOAD_EXPIRED' else 'EXPIRED' end
		where (status='uploading' and created_at<now()-interval '30 minutes')
		or (status='queued' and purge_at<=now())
		or (status='processing' and (purge_at<=now() or (lease_until<now() and attempts>=3)))`)
}

func (s *Store) PurgeDue(ctx context.Context, limit int) ([]store.Capture, error) {
	return s.captures(ctx, `where purged_at is null and purge_at<=now() and status in ('ready','failed') order by purge_at limit $1`, limit)
}

func (s *Store) MarkPurged(ctx context.Context, id string) error {
	return s.one(ctx, `update public.face_captures set purged_at=now(),input_manifest=null where id=$1`, id)
}

func (s *Store) Deleting(ctx context.Context, limit int) ([]store.Capture, error) {
	return s.captures(ctx, `where status='deleting' order by created_at limit $1`, limit)
}

func (s *Store) DropCapture(ctx context.Context, id string) error {
	return s.exec(ctx, `delete from public.face_captures where id=$1 and status='deleting'`, id)
}

func (s *Store) DropOldPairings(ctx context.Context) error {
	return s.exec(ctx, `delete from public.pairing_sessions where expires_at<now()-interval '1 hour'`)
}

func (s *Store) EmptyDeletingAccounts(ctx context.Context) ([]string, error) {
	rows, err := s.pool.Query(ctx, `select p.id::text from public.profiles p where p.deleting_at is not null
		and not exists(select 1 from public.face_captures c where c.owner_id=p.id)`)
	if err != nil {
		return nil, known(err)
	}
	return pgx.CollectRows(rows, pgx.RowTo[string])
}

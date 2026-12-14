// Package postgres is store.Store on the Supabase database (migration
// 202612140001). The connection uses a server role that bypasses RLS, so every
// query filters by the owner the API validated.
package postgres

import (
	"context"
	"encoding/json"
	"errors"
	"strings"

	"github.com/jackc/pgx/v5"
	"github.com/jackc/pgx/v5/pgconn"
	"github.com/jackc/pgx/v5/pgxpool"

	"openmat/web/internal/store"
)

type Store struct{ pool *pgxpool.Pool }

func Open(ctx context.Context, url string) (*Store, error) {
	pool, err := pgxpool.New(ctx, url)
	if err != nil {
		return nil, errors.New("DATABASE_URL: invalid connection string")
	}
	return &Store{pool}, nil
}

func (s *Store) Close() { s.pool.Close() }

func known(err error) error {
	var database *pgconn.PgError
	switch {
	case errors.Is(err, pgx.ErrNoRows):
		return store.ErrNotFound
	case errors.As(err, &database) && database.Code == "23505":
		return store.ErrConflict
	}
	return err
}

func (s *Store) exec(ctx context.Context, sql string, args ...any) error {
	_, err := s.pool.Exec(ctx, sql, args...)
	return known(err)
}

// one runs a statement that must touch a row.
func (s *Store) one(ctx context.Context, sql string, args ...any) error {
	tag, err := s.pool.Exec(ctx, sql, args...)
	if err == nil && tag.RowsAffected() == 0 {
		return store.ErrNotFound
	}
	return known(err)
}

func (s *Store) transaction(ctx context.Context, work func(pgx.Tx) error) error {
	return known(pgx.BeginFunc(ctx, s.pool, work))
}

const pairingColumns = `id::text,purpose,installation_id::text,pairing_hash,coalesce(code_hash,''),poll_hash,
	coalesce(owner_id::text,''),coalesce(device_id::text,''),coalesce(fighter_id::text,''),expires_at,consumed_at,cancelled_at`

func pairing(row pgx.Row) (p store.Pairing, err error) {
	err = row.Scan(&p.ID, &p.Purpose, &p.InstallationID, &p.PairingHash, &p.CodeHash, &p.PollHash,
		&p.OwnerID, &p.DeviceID, &p.FighterID, &p.ExpiresAt, &p.ConsumedAt, &p.CancelledAt)
	return p, known(err)
}

func (s *Store) CreatePairing(ctx context.Context, p store.Pairing) (store.Pairing, error) {
	return pairing(s.pool.QueryRow(ctx, `insert into public.pairing_sessions
		(purpose,installation_id,pairing_hash,code_hash,poll_hash,owner_id,device_id,fighter_id)
		values ($1,$2,$3,nullif($4,''),$5,nullif($6,'')::uuid,nullif($7,'')::uuid,nullif($8,'')::uuid)
		returning `+pairingColumns,
		p.Purpose, p.InstallationID, p.PairingHash, p.CodeHash, p.PollHash, p.OwnerID, p.DeviceID, p.FighterID))
}

func (s *Store) pairingWhere(ctx context.Context, column, value string) (store.Pairing, error) {
	return pairing(s.pool.QueryRow(ctx, `select `+pairingColumns+` from public.pairing_sessions where `+column+`=$1`, value))
}

func (s *Store) Pairing(ctx context.Context, id string) (store.Pairing, error) {
	return s.pairingWhere(ctx, "id", id)
}

func (s *Store) PairingByToken(ctx context.Context, hash string) (store.Pairing, error) {
	return s.pairingWhere(ctx, "pairing_hash", hash)
}

func (s *Store) PairingByCode(ctx context.Context, hash string) (store.Pairing, error) {
	return s.pairingWhere(ctx, "code_hash", hash)
}

func (s *Store) CancelPairing(ctx context.Context, id string) error {
	return s.exec(ctx, `update public.pairing_sessions set cancelled_at=now()
		where id=$1 and consumed_at is null and cancelled_at is null`, id)
}

// lockPairing takes the row and confirms the QR can still be used.
func lockPairing(ctx context.Context, tx pgx.Tx, id string) (store.Pairing, error) {
	p, err := pairing(tx.QueryRow(ctx, `select `+pairingColumns+` from public.pairing_sessions where id=$1 for update`, id))
	if err != nil {
		return p, err
	}
	var live bool
	err = tx.QueryRow(ctx, `select consumed_at is null and cancelled_at is null and expires_at>now()
		from public.pairing_sessions where id=$1`, id).Scan(&live)
	if err == nil && !live {
		err = store.ErrGone
	}
	return p, err
}

const deviceColumns = `id::text,installation_id::text,owner_id::text,verifier_hash,linked_at,expires_at,revoked_at`

func device(row pgx.Row) (d store.Device, err error) {
	err = row.Scan(&d.ID, &d.InstallationID, &d.OwnerID, &d.VerifierHash, &d.LinkedAt, &d.ExpiresAt, &d.RevokedAt)
	return d, known(err)
}

func (s *Store) LinkDevice(ctx context.Context, sessionID, ownerID string, fresh *store.NewProfile) (out store.Device, err error) {
	err = s.transaction(ctx, func(tx pgx.Tx) error {
		session, err := lockPairing(ctx, tx, sessionID)
		if err != nil {
			return err
		}
		if session.Purpose == "scan" {
			return store.ErrGone
		}
		var deleting bool
		err = tx.QueryRow(ctx, `select deleting_at is not null from public.profiles where id=$1 for update`, ownerID).Scan(&deleting)
		switch {
		case errors.Is(err, pgx.ErrNoRows) && fresh != nil:
			_, err = tx.Exec(ctx, `insert into public.profiles(id,username,birth_date,terms_version,terms_at)
				values ($1,$2,$3,$4,now())`, ownerID, strings.TrimSpace(fresh.Username), fresh.BirthDate, fresh.TermsVersion)
			if err != nil {
				return known(err)
			}
		case err != nil:
			return known(err)
		case deleting:
			return store.ErrDeleting
		}
		out, err = device(tx.QueryRow(ctx, `insert into public.devices(installation_id,owner_id,verifier_hash)
			values ($1,$2,$3) returning `+deviceColumns, session.InstallationID, ownerID, session.PollHash))
		if err != nil {
			return err
		}
		_, err = tx.Exec(ctx, `update public.pairing_sessions set owner_id=$2,device_id=$3,consumed_at=now() where id=$1`,
			sessionID, ownerID, out.ID)
		return err
	})
	return out, err
}

func (s *Store) Profile(ctx context.Context, id string) (p store.Profile, err error) {
	err = s.pool.QueryRow(ctx, `select id::text,username,birth_date,terms_version,consent_at,coalesce(consent_version,''),deleting_at
		from public.profiles where id=$1`, id).Scan(&p.ID, &p.Username, &p.BirthDate, &p.TermsVersion, &p.ConsentAt, &p.ConsentVersion, &p.DeletingAt)
	return p, known(err)
}

func (s *Store) Device(ctx context.Context, id string) (store.Device, error) {
	return device(s.pool.QueryRow(ctx, `select `+deviceColumns+` from public.devices where id::text=$1`, id))
}

func (s *Store) Devices(ctx context.Context, ownerID string) ([]store.Device, error) {
	rows, err := s.pool.Query(ctx, `select `+deviceColumns+` from public.devices where owner_id=$1 order by linked_at`, ownerID)
	if err != nil {
		return nil, known(err)
	}
	return pgx.CollectRows(rows, func(row pgx.CollectableRow) (store.Device, error) { return device(row) })
}

func (s *Store) RenewDevice(ctx context.Context, id string) (store.Device, error) {
	return device(s.pool.QueryRow(ctx, `update public.devices set expires_at=now()+interval '30 days'
		where id=$1 and revoked_at is null returning `+deviceColumns, id))
}

func (s *Store) RevokeDevice(ctx context.Context, ownerID, id string) error {
	return s.one(ctx, `update public.devices set revoked_at=now() where id=$1 and owner_id=$2`, id, ownerID)
}

func (s *Store) UpsertFighter(ctx context.Context, f store.Fighter) error {
	err := s.one(ctx, `insert into public.fighters(id,owner_id,name) values ($1,$2,$3)
		on conflict(id) do update set name=excluded.name where public.fighters.owner_id=excluded.owner_id`,
		f.ID, f.OwnerID, f.Name)
	if errors.Is(err, store.ErrNotFound) {
		return store.ErrConflict
	}
	return err
}

func (s *Store) Fighter(ctx context.Context, ownerID, id string) (f store.Fighter, err error) {
	err = s.pool.QueryRow(ctx, `select id::text,owner_id::text,name from public.fighters where id=$1 and owner_id=$2`,
		id, ownerID).Scan(&f.ID, &f.OwnerID, &f.Name)
	return f, known(err)
}

func (s *Store) Fighters(ctx context.Context, ownerID string) ([]store.Fighter, error) {
	rows, err := s.pool.Query(ctx, `select id::text,owner_id::text,name from public.fighters where owner_id=$1 order by name`, ownerID)
	if err != nil {
		return nil, known(err)
	}
	return pgx.CollectRows(rows, pgx.RowToStructByPos[store.Fighter])
}

func (s *Store) Appearance(ctx context.Context, ownerID, fighterID string) (store.Appearance, error) {
	if _, err := s.Fighter(ctx, ownerID, fighterID); err != nil {
		return store.Appearance{}, err
	}
	a := store.Appearance{FighterID: fighterID, Edits: json.RawMessage(`{}`)}
	err := s.pool.QueryRow(ctx, `select scan_id::text,edits,revision from public.fighter_appearances where fighter_id=$1`,
		fighterID).Scan(&a.ScanID, &a.Edits, &a.Revision)
	if errors.Is(err, pgx.ErrNoRows) {
		return a, nil
	}
	return a, known(err)
}

func (s *Store) PutAppearance(ctx context.Context, ownerID string, next store.Appearance, expected int64) (store.Appearance, error) {
	if _, err := s.Fighter(ctx, ownerID, next.FighterID); err != nil {
		return store.Appearance{}, err
	}
	var err error
	if expected == 0 {
		err = s.one(ctx, `insert into public.fighter_appearances(fighter_id,owner_id,scan_id,edits)
			values ($1,$2,$3,$4) on conflict do nothing`, next.FighterID, ownerID, next.ScanID, next.Edits)
	} else {
		err = s.one(ctx, `update public.fighter_appearances set scan_id=$3,edits=$4,revision=revision+1
			where fighter_id=$1 and owner_id=$2 and revision=$5`, next.FighterID, ownerID, next.ScanID, next.Edits, expected)
	}
	if errors.Is(err, store.ErrNotFound) {
		current, readErr := s.Appearance(ctx, ownerID, next.FighterID)
		return current, errors.Join(store.ErrConflict, readErr)
	}
	next.Revision = expected + 1
	return next, err
}

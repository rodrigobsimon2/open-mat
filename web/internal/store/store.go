// Package store holds the accounts, devices, pairing sessions and face captures.
// Every method that changes several rows does it atomically.
package store

import (
	"context"
	"encoding/json"
	"errors"
	"time"
)

var (
	ErrNotFound = errors.New("not found")
	ErrConflict = errors.New("conflict")
	ErrGone     = errors.New("expired, used or cancelled")
	ErrDeleting = errors.New("account is being deleted")
)

type Profile struct {
	ID             string
	Username       string
	BirthDate      time.Time
	TermsVersion   string
	ConsentAt      *time.Time
	ConsentVersion string
	DeletingAt     *time.Time
}

type Device struct {
	ID             string     `json:"id"`
	InstallationID string     `json:"installation_id"`
	OwnerID        string     `json:"-"`
	VerifierHash   string     `json:"-"`
	LinkedAt       time.Time  `json:"linked_at"`
	ExpiresAt      time.Time  `json:"expires_at"`
	RevokedAt      *time.Time `json:"revoked_at,omitempty"`
}

// Pairing is one QR: an account link ("login", "register") or a face capture ("scan").
type Pairing struct {
	ID             string
	Purpose        string
	InstallationID string
	PairingHash    string
	CodeHash       string
	PollHash       string
	OwnerID        string
	DeviceID       string
	FighterID      string
	ExpiresAt      time.Time
	ConsumedAt     *time.Time
	CancelledAt    *time.Time
}

// Live reports whether the QR can still be used.
func (p Pairing) Live(now time.Time) bool {
	return p.ConsumedAt == nil && p.CancelledAt == nil && now.Before(p.ExpiresAt)
}

type Fighter struct {
	ID      string `json:"id"`
	OwnerID string `json:"-"`
	Name    string `json:"name"`
}

// Item is one photo of the input manifest.
type Item struct {
	Index  int    `json:"index"`
	Source string `json:"source"`
	Width  int    `json:"width"`
	Height int    `json:"height"`
	Bytes  int64  `json:"bytes"`
	SHA256 string `json:"sha256"`
}

type Manifest struct {
	Schema int    `json:"schema"`
	Items  []Item `json:"items"`
}

type Capture struct {
	ID             string     `json:"id"`
	OwnerID        string     `json:"-"`
	DeviceID       string     `json:"-"`
	FighterID      string     `json:"fighter_id"`
	SessionID      string     `json:"-"`
	RequestID      string     `json:"-"`
	Status         string     `json:"status"`
	MeshVersion    string     `json:"mesh_version"`
	ConsentVersion string     `json:"-"`
	Manifest       *Manifest  `json:"-"`
	ResultPath     string     `json:"-"`
	ErrorCode      string     `json:"error_code,omitempty"`
	CreatedAt      time.Time  `json:"created_at"`
	FinishedAt     *time.Time `json:"finished_at,omitempty"`
	PurgeAt        time.Time  `json:"-"`
	PurgedAt       *time.Time `json:"-"`
}

type Appearance struct {
	FighterID string          `json:"fighter_id"`
	ScanID    *string         `json:"scan_id"`
	Edits     json.RawMessage `json:"edits"`
	Revision  int64           `json:"revision"`
}

// NewProfile is what an invited person fills in on the first link.
type NewProfile struct {
	Username     string
	BirthDate    time.Time
	TermsVersion string
}

// UploadWindow is how long a capture accepts photos (plan v4: 30 minutes).
const UploadWindow = 30 * time.Minute

// DeviceLife is how long a link lasts before it has to be renewed.
const DeviceLife = 30 * 24 * time.Hour

// Store is the database of the Face Scan service. Implementations: Postgres
// (Supabase) and mock.Store (memory, for tests and the local demo).
type Store interface {
	CreatePairing(ctx context.Context, pairing Pairing) (Pairing, error)
	Pairing(ctx context.Context, id string) (Pairing, error)
	PairingByToken(ctx context.Context, hash string) (Pairing, error)
	PairingByCode(ctx context.Context, hash string) (Pairing, error)
	CancelPairing(ctx context.Context, id string) error
	// LinkDevice consumes an account pairing, creating the profile when one is given.
	LinkDevice(ctx context.Context, sessionID, ownerID string, profile *NewProfile) (Device, error)

	Profile(ctx context.Context, id string) (Profile, error)
	Device(ctx context.Context, id string) (Device, error)
	Devices(ctx context.Context, ownerID string) ([]Device, error)
	RenewDevice(ctx context.Context, id string) (Device, error)
	RevokeDevice(ctx context.Context, ownerID, id string) error

	UpsertFighter(ctx context.Context, fighter Fighter) error
	Fighter(ctx context.Context, ownerID, id string) (Fighter, error)
	Fighters(ctx context.Context, ownerID string) ([]Fighter, error)

	// CreateCapture consumes a scan pairing and records the consent. The same
	// owner and request return the capture already made.
	CreateCapture(ctx context.Context, sessionID, ownerID, requestID, meshVersion, consentVersion string) (Capture, error)
	Capture(ctx context.Context, id string) (Capture, error)
	CaptureBySession(ctx context.Context, sessionID string) (Capture, error)
	FighterCaptures(ctx context.Context, ownerID, fighterID string) ([]Capture, error)
	// FinalizeCapture queues an uploading capture; repeating returns it unchanged.
	FinalizeCapture(ctx context.Context, ownerID, id string, manifest Manifest) (Capture, error)
	// DeleteCapture removes the applied reference and stops the queue.
	DeleteCapture(ctx context.Context, ownerID, id string) error

	Appearance(ctx context.Context, ownerID, fighterID string) (Appearance, error)
	// PutAppearance writes revision expected+1, or ErrConflict.
	PutAppearance(ctx context.Context, ownerID string, next Appearance, expected int64) (Appearance, error)

	BeginAccountDeletion(ctx context.Context, ownerID string) error

	// ExpireCaptures fails the stale uploads, queues and leases.
	ExpireCaptures(ctx context.Context) error
	PurgeDue(ctx context.Context, limit int) ([]Capture, error)
	MarkPurged(ctx context.Context, id string) error
	Deleting(ctx context.Context, limit int) ([]Capture, error)
	DropCapture(ctx context.Context, id string) error
	DropOldPairings(ctx context.Context) error
	// EmptyDeletingAccounts lists deleting accounts with no capture left.
	EmptyDeletingAccounts(ctx context.Context) ([]string, error)
}

// Package mock is the whole service in memory: database, login and file
// storage, for the tests and for running the pages without a Supabase project.
package mock

import (
	"context"
	"crypto/rand"
	"fmt"
	"sort"
	"strings"
	"sync"
	"time"

	"openmat/web/internal/store"
)

// NewID returns a random UUID v4.
func NewID() string {
	var b [16]byte
	rand.Read(b[:])
	b[6], b[8] = b[6]&0x0f|0x40, b[8]&0x3f|0x80
	return fmt.Sprintf("%x-%x-%x-%x-%x", b[0:4], b[4:6], b[6:8], b[8:10], b[10:])
}

// Store implements store.Store in memory. Now can be replaced by a test clock.
type Store struct {
	mu          sync.Mutex
	Now         func() time.Time
	profiles    map[string]store.Profile
	devices     map[string]store.Device
	pairings    map[string]store.Pairing
	fighters    map[string]store.Fighter
	captures    map[string]store.Capture
	appearances map[string]store.Appearance
}

func NewStore() *Store {
	return &Store{
		Now:         time.Now,
		profiles:    map[string]store.Profile{},
		devices:     map[string]store.Device{},
		pairings:    map[string]store.Pairing{},
		fighters:    map[string]store.Fighter{},
		captures:    map[string]store.Capture{},
		appearances: map[string]store.Appearance{},
	}
}

func (s *Store) CreatePairing(_ context.Context, p store.Pairing) (store.Pairing, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	p.ID, p.ExpiresAt = NewID(), s.Now().Add(5*time.Minute)
	s.pairings[p.ID] = p
	return p, nil
}

func (s *Store) Pairing(_ context.Context, id string) (store.Pairing, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	p, ok := s.pairings[id]
	if !ok {
		return p, store.ErrNotFound
	}
	return p, nil
}

func (s *Store) findPairing(match func(store.Pairing) bool) (store.Pairing, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, p := range s.pairings {
		if match(p) {
			return p, nil
		}
	}
	return store.Pairing{}, store.ErrNotFound
}

func (s *Store) PairingByToken(_ context.Context, hash string) (store.Pairing, error) {
	return s.findPairing(func(p store.Pairing) bool { return p.PairingHash == hash })
}

func (s *Store) PairingByCode(_ context.Context, hash string) (store.Pairing, error) {
	return s.findPairing(func(p store.Pairing) bool { return p.CodeHash != "" && p.CodeHash == hash })
}

func (s *Store) CancelPairing(_ context.Context, id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	p, ok := s.pairings[id]
	if !ok {
		return store.ErrNotFound
	}
	if p.ConsumedAt == nil && p.CancelledAt == nil {
		now := s.Now()
		p.CancelledAt = &now
		s.pairings[id] = p
	}
	return nil
}

func (s *Store) LinkDevice(_ context.Context, sessionID, ownerID string, fresh *store.NewProfile) (store.Device, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	now := s.Now()
	p, ok := s.pairings[sessionID]
	if !ok {
		return store.Device{}, store.ErrNotFound
	}
	if p.Purpose == "scan" || !p.Live(now) {
		return store.Device{}, store.ErrGone
	}
	profile, exists := s.profiles[ownerID]
	if exists && profile.DeletingAt != nil {
		return store.Device{}, store.ErrDeleting
	}
	if !exists {
		if fresh == nil {
			return store.Device{}, store.ErrNotFound
		}
		for _, other := range s.profiles {
			if strings.EqualFold(other.Username, fresh.Username) {
				return store.Device{}, store.ErrConflict
			}
		}
		s.profiles[ownerID] = store.Profile{ID: ownerID, Username: fresh.Username,
			BirthDate: fresh.BirthDate, TermsVersion: fresh.TermsVersion}
	}
	device := store.Device{ID: NewID(), InstallationID: p.InstallationID, OwnerID: ownerID,
		VerifierHash: p.PollHash, LinkedAt: now, ExpiresAt: now.Add(store.DeviceLife)}
	s.devices[device.ID] = device
	p.OwnerID, p.DeviceID, p.ConsumedAt = ownerID, device.ID, &now
	s.pairings[p.ID] = p
	return device, nil
}

func (s *Store) Profile(_ context.Context, id string) (store.Profile, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	p, ok := s.profiles[id]
	if !ok {
		return p, store.ErrNotFound
	}
	return p, nil
}

func (s *Store) Device(_ context.Context, id string) (store.Device, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	d, ok := s.devices[id]
	if !ok {
		return d, store.ErrNotFound
	}
	return d, nil
}

func (s *Store) Devices(_ context.Context, ownerID string) ([]store.Device, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	out := []store.Device{}
	for _, d := range s.devices {
		if d.OwnerID == ownerID {
			out = append(out, d)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].LinkedAt.Before(out[j].LinkedAt) })
	return out, nil
}

func (s *Store) RenewDevice(_ context.Context, id string) (store.Device, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	d, ok := s.devices[id]
	if !ok || d.RevokedAt != nil {
		return d, store.ErrNotFound
	}
	d.ExpiresAt = s.Now().Add(store.DeviceLife)
	s.devices[id] = d
	return d, nil
}

func (s *Store) RevokeDevice(_ context.Context, ownerID, id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	d, ok := s.devices[id]
	if !ok || d.OwnerID != ownerID {
		return store.ErrNotFound
	}
	now := s.Now()
	d.RevokedAt = &now
	s.devices[id] = d
	return nil
}

func (s *Store) UpsertFighter(_ context.Context, f store.Fighter) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	if old, ok := s.fighters[f.ID]; ok && old.OwnerID != f.OwnerID {
		return store.ErrConflict
	}
	s.fighters[f.ID] = f
	return nil
}

func (s *Store) Fighter(_ context.Context, ownerID, id string) (store.Fighter, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	f, ok := s.fighters[id]
	if !ok || f.OwnerID != ownerID {
		return store.Fighter{}, store.ErrNotFound
	}
	return f, nil
}

func (s *Store) Fighters(_ context.Context, ownerID string) ([]store.Fighter, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	out := []store.Fighter{}
	for _, f := range s.fighters {
		if f.OwnerID == ownerID {
			out = append(out, f)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Name < out[j].Name })
	return out, nil
}

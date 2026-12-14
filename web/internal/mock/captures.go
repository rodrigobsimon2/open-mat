package mock

import (
	"context"
	"encoding/json"
	"sort"
	"time"

	"openmat/web/internal/store"
)

func (s *Store) CreateCapture(_ context.Context, sessionID, ownerID, requestID, meshVersion, consentVersion string) (store.Capture, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	now := s.Now()
	for _, c := range s.captures {
		if c.OwnerID == ownerID && c.RequestID == requestID {
			if c.SessionID != sessionID {
				return store.Capture{}, store.ErrConflict
			}
			return c, nil
		}
	}
	p, ok := s.pairings[sessionID]
	if !ok || p.Purpose != "scan" || p.OwnerID != ownerID {
		return store.Capture{}, store.ErrNotFound
	}
	device := s.devices[p.DeviceID]
	if !p.Live(now) || device.RevokedAt != nil || now.After(device.ExpiresAt) {
		return store.Capture{}, store.ErrGone
	}
	profile := s.profiles[ownerID]
	if profile.DeletingAt != nil {
		return store.Capture{}, store.ErrDeleting
	}
	profile.ConsentAt, profile.ConsentVersion = &now, consentVersion
	s.profiles[ownerID] = profile
	c := store.Capture{ID: NewID(), OwnerID: ownerID, DeviceID: p.DeviceID, FighterID: p.FighterID,
		SessionID: p.ID, RequestID: requestID, Status: "uploading", MeshVersion: meshVersion,
		ConsentVersion: consentVersion, CreatedAt: now, PurgeAt: now.Add(24 * time.Hour)}
	p.ConsumedAt = &now
	s.pairings[p.ID], s.captures[c.ID] = p, c
	return c, nil
}

func (s *Store) Capture(_ context.Context, id string) (store.Capture, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	c, ok := s.captures[id]
	if !ok {
		return c, store.ErrNotFound
	}
	return c, nil
}

func (s *Store) filter(limit int, keep func(store.Capture) bool) []store.Capture {
	s.mu.Lock()
	defer s.mu.Unlock()
	out := []store.Capture{}
	for _, c := range s.captures {
		if keep(c) {
			out = append(out, c)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].CreatedAt.After(out[j].CreatedAt) })
	if limit > 0 && len(out) > limit {
		out = out[:limit]
	}
	return out
}

func (s *Store) CaptureBySession(_ context.Context, sessionID string) (store.Capture, error) {
	found := s.filter(1, func(c store.Capture) bool { return c.SessionID == sessionID })
	if len(found) == 0 {
		return store.Capture{}, store.ErrNotFound
	}
	return found[0], nil
}

func (s *Store) FighterCaptures(_ context.Context, ownerID, fighterID string) ([]store.Capture, error) {
	return s.filter(20, func(c store.Capture) bool {
		return c.OwnerID == ownerID && c.FighterID == fighterID && c.Status != "deleting"
	}), nil
}

func (s *Store) FinalizeCapture(_ context.Context, ownerID, id string, manifest store.Manifest) (store.Capture, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	c, ok := s.captures[id]
	if !ok || c.OwnerID != ownerID || c.Status == "deleting" {
		return store.Capture{}, store.ErrNotFound
	}
	if c.Status != "uploading" {
		return c, nil
	}
	if s.Now().Sub(c.CreatedAt) > store.UploadWindow {
		return c, store.ErrGone
	}
	c.Status, c.Manifest = "queued", &manifest
	s.captures[id] = c
	return c, nil
}

func (s *Store) DeleteCapture(_ context.Context, ownerID, id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	c, ok := s.captures[id]
	if !ok || c.OwnerID != ownerID {
		return store.ErrNotFound
	}
	s.delete(c)
	return nil
}

func (s *Store) delete(c store.Capture) {
	for key, a := range s.appearances {
		if a.ScanID != nil && *a.ScanID == c.ID {
			a.ScanID, a.Revision = nil, a.Revision+1
			s.appearances[key] = a
		}
	}
	c.Status = "deleting"
	s.captures[c.ID] = c
}

func (s *Store) Appearance(_ context.Context, ownerID, fighterID string) (store.Appearance, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.fighters[fighterID].OwnerID != ownerID {
		return store.Appearance{}, store.ErrNotFound
	}
	a, ok := s.appearances[fighterID]
	if !ok {
		return store.Appearance{FighterID: fighterID, Edits: json.RawMessage(`{}`)}, nil
	}
	return a, nil
}

func (s *Store) PutAppearance(_ context.Context, ownerID string, next store.Appearance, expected int64) (store.Appearance, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.fighters[next.FighterID].OwnerID != ownerID {
		return store.Appearance{}, store.ErrNotFound
	}
	current := s.appearances[next.FighterID]
	if current.Revision != expected {
		return current, store.ErrConflict
	}
	next.Revision = expected + 1
	s.appearances[next.FighterID] = next
	return next, nil
}

func (s *Store) BeginAccountDeletion(_ context.Context, ownerID string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	profile, ok := s.profiles[ownerID]
	if !ok {
		return store.ErrNotFound
	}
	now := s.Now()
	profile.DeletingAt = &now
	s.profiles[ownerID] = profile
	for id, d := range s.devices {
		if d.OwnerID == ownerID && d.RevokedAt == nil {
			d.RevokedAt = &now
			s.devices[id] = d
		}
	}
	for id, p := range s.pairings {
		if p.OwnerID == ownerID {
			delete(s.pairings, id)
		}
	}
	for _, c := range s.captures {
		if c.OwnerID == ownerID {
			s.delete(c)
		}
	}
	return nil
}

func (s *Store) ExpireCaptures(context.Context) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	now := s.Now()
	for id, c := range s.captures {
		stale := c.Status == "uploading" && now.Sub(c.CreatedAt) > store.UploadWindow
		expired := (c.Status == "queued" || c.Status == "processing") && !now.Before(c.PurgeAt)
		if !stale && !expired {
			continue
		}
		c.ErrorCode = "EXPIRED"
		if stale {
			c.ErrorCode = "UPLOAD_EXPIRED"
		}
		c.Status, c.FinishedAt, c.PurgeAt = "failed", &now, now
		s.captures[id] = c
	}
	return nil
}

func (s *Store) PurgeDue(_ context.Context, limit int) ([]store.Capture, error) {
	now := s.Now()
	return s.filter(limit, func(c store.Capture) bool {
		return c.PurgedAt == nil && !now.Before(c.PurgeAt) && (c.Status == "ready" || c.Status == "failed")
	}), nil
}

func (s *Store) MarkPurged(_ context.Context, id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	c, ok := s.captures[id]
	if !ok {
		return store.ErrNotFound
	}
	now := s.Now()
	c.PurgedAt, c.Manifest = &now, nil
	s.captures[id] = c
	return nil
}

func (s *Store) Deleting(_ context.Context, limit int) ([]store.Capture, error) {
	return s.filter(limit, func(c store.Capture) bool { return c.Status == "deleting" }), nil
}

func (s *Store) DropCapture(_ context.Context, id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	delete(s.captures, id)
	return nil
}

func (s *Store) DropOldPairings(context.Context) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	cutoff := s.Now().Add(-time.Hour)
	for id, p := range s.pairings {
		if p.ExpiresAt.Before(cutoff) {
			delete(s.pairings, id)
		}
	}
	return nil
}

func (s *Store) EmptyDeletingAccounts(context.Context) ([]string, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	busy := map[string]bool{}
	for _, c := range s.captures {
		busy[c.OwnerID] = true
	}
	out := []string{}
	for id, p := range s.profiles {
		if p.DeletingAt != nil && !busy[id] {
			out = append(out, id)
		}
	}
	return out, nil
}

// Publish marks a queued capture as processed, as the processor would.
func (s *Store) Publish(id, resultPath string) {
	s.mu.Lock()
	defer s.mu.Unlock()
	c := s.captures[id]
	now := s.Now()
	c.Status, c.ResultPath, c.FinishedAt, c.PurgeAt = "ready", resultPath, &now, now
	s.captures[id] = c
}

func filterStatus(status string) func(store.Capture) bool {
	return func(c store.Capture) bool { return c.Status == status }
}

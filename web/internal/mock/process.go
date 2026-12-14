package mock

import (
	"path"
	"strings"
)

// Build turns a capture's photos into the published files, or says why not
// with the short code the player sees.
type Build func(captureID string, photos map[string][]byte) (files map[string][]byte, code string)

var resultTypes = map[string]string{".json": "application/json", ".webp": "image/webp", ".bin": "application/octet-stream"}

// Folder is every file of a bucket under the prefix, by name.
func (m *Supabase) Folder(bucket, prefix string) map[string][]byte {
	m.mu.Lock()
	defer m.mu.Unlock()
	out := map[string][]byte{}
	for key, found := range m.objects {
		if name, inside := strings.CutPrefix(key, bucket+"/"+prefix+"/"); inside {
			out[name] = found.body
		}
	}
	return out
}

// ProcessWith runs build on every queued capture, one at a time, as the
// processor on a developer's computer would.
func (s *Store) ProcessWith(files *Supabase, build Build) {
	for _, c := range s.filter(0, filterStatus("queued")) {
		s.setStatus(c.ID, "processing", "")
		results, code := build(c.ID, files.Folder("face-input", c.OwnerID+"/"+c.ID))
		if code != "" {
			s.setStatus(c.ID, "failed", code)
			continue
		}
		folder := c.OwnerID + "/" + c.ID + "/demo"
		for name, body := range results {
			files.Put("face-output", folder+"/"+name, resultTypes[path.Ext(name)], body)
		}
		s.Publish(c.ID, folder+"/face.json")
	}
}

func (s *Store) setStatus(id, status, code string) {
	s.mu.Lock()
	defer s.mu.Unlock()
	c := s.captures[id]
	c.Status, c.ErrorCode = status, code
	if status == "failed" {
		now := s.Now()
		c.FinishedAt, c.PurgeAt = &now, now
	}
	s.captures[id] = c
}

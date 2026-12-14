package mock

import (
	"context"
	"strings"
	"time"

	"openmat/web/internal/supabase"
)

// DemoBackend answers the server's calls straight from the mock Supabase.
type DemoBackend struct{ Supabase *Supabase }

func NewDemoBackend() *DemoBackend { return &DemoBackend{Supabase: NewSupabase()} }

func (b *DemoBackend) User(_ context.Context, jwt string) (supabase.User, error) {
	b.Supabase.mu.Lock()
	defer b.Supabase.mu.Unlock()
	email, ok := b.Supabase.tokens[jwt]
	if !ok {
		return supabase.User{}, context.Canceled
	}
	return supabase.User{ID: UserID(email), Email: email}, nil
}

func (b *DemoBackend) DeleteUser(context.Context, string) error { return nil }

func (b *DemoBackend) List(_ context.Context, bucket, prefix string) ([]supabase.Object, error) {
	b.Supabase.mu.Lock()
	defer b.Supabase.mu.Unlock()
	out := []supabase.Object{}
	base := bucket + "/" + strings.TrimSuffix(prefix, "/") + "/"
	for key, found := range b.Supabase.objects {
		if strings.HasPrefix(key, base) {
			out = append(out, supabase.Object{Name: strings.TrimPrefix(key, bucket+"/"),
				Size: int64(len(found.body)), Mime: found.mime})
		}
	}
	return out, nil
}

func (b *DemoBackend) Remove(_ context.Context, bucket string, names []string) error {
	b.Supabase.mu.Lock()
	defer b.Supabase.mu.Unlock()
	for _, name := range names {
		delete(b.Supabase.objects, bucket+"/"+name)
	}
	return nil
}

func (b *DemoBackend) Download(_ context.Context, bucket, name string) ([]byte, error) {
	b.Supabase.mu.Lock()
	defer b.Supabase.mu.Unlock()
	found, ok := b.Supabase.objects[bucket+"/"+name]
	if !ok {
		return nil, context.Canceled
	}
	return found.body, nil
}

func (b *DemoBackend) Sign(_ context.Context, bucket, name string, _ time.Duration) (string, error) {
	return "/storage/v1/object/sign/" + bucket + "/" + name, nil
}

// ProcessQueued finishes every queued capture with an empty result, standing
// in for the Python processor in the demo.
func (s *Store) ProcessQueued(files *Supabase) {
	for _, c := range s.filter(0, filterStatus("queued")) {
		path := c.OwnerID + "/" + c.ID + "/demo/face.json"
		files.Put("face-output", path, "application/json",
			[]byte(`{"schema":1,"mesh_version":"demo","weights":{},"albedo":{"file":"face_albedo.webp"}}`))
		s.Publish(c.ID, path)
	}
}

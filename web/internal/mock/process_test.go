package mock

import (
	"testing"

	"openmat/web/internal/store"
)

func TestProcessWithPublishesOrFails(t *testing.T) {
	db, files := NewStore(), NewSupabase()
	db.captures["ok"] = store.Capture{ID: "ok", OwnerID: "o", Status: "queued"}
	db.captures["bad"] = store.Capture{ID: "bad", OwnerID: "o", Status: "queued"}
	files.Put("face-input", "o/ok/00.jpg", "image/jpeg", []byte("photo"))
	db.ProcessWith(files, func(id string, photos map[string][]byte) (map[string][]byte, string) {
		if id == "bad" {
			return nil, "INVALID_POSE"
		}
		if string(photos["00.jpg"]) != "photo" {
			t.Fatalf("photos: %v", photos)
		}
		return map[string][]byte{"face.json": []byte("{}")}, ""
	})
	if got := db.captures["ok"]; got.Status != "ready" || got.ResultPath != "o/ok/demo/face.json" {
		t.Fatalf("published: %+v", got)
	}
	if len(files.Folder("face-output", "o/ok/demo")) != 1 {
		t.Fatal("result not stored")
	}
	if got := db.captures["bad"]; got.Status != "failed" || got.ErrorCode != "INVALID_POSE" {
		t.Fatalf("failed: %+v", got)
	}
}

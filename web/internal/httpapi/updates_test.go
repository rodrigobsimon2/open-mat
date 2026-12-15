package httpapi_test

import (
	"context"
	"testing"

	"openmat/web/internal/updates"
)

type oneRelease struct{}

func (oneRelease) Latest(_ context.Context, platform string) (updates.Update, error) {
	if platform != "macos" {
		return updates.Update{}, updates.ErrNone
	}
	return updates.Update{Version: "0.2.0", Build: 7, URL: "https://signed.example/g"}, nil
}

func TestUpdatesNeedTheGamesKey(t *testing.T) {
	w := newWorld(t)
	key := headers{"X-OpenMat-Key": "game-key"}
	w.call("GET", "/updates/macos", nil, key, 404) // off until it is configured
	w.server.Updates, w.server.Config.UpdateKey = oneRelease{}, "game-key"
	w.call("GET", "/updates/macos", nil, nil, 404)
	w.call("GET", "/updates/macos", nil, headers{"X-OpenMat-Key": "other"}, 404)
	w.call("GET", "/updates/linux", nil, key, 404)
	if found := w.call("GET", "/updates/macos", nil, key, 200); found["build"] != float64(7) || found["url"] != "https://signed.example/g" {
		t.Fatalf("got %v", found)
	}
}

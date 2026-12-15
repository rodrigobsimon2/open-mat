package httpapi

import (
	"errors"
	"net/http"

	"openmat/web/internal/updates"
)

// GET /updates/{platform}: the newest build, for a game that shows the key it
// was exported with. The key keeps passers-by from downloading the game here.
func (s *Server) update(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	if s.Updates == nil || s.Config.UpdateKey == "" {
		return 0, nil, errNotFound
	}
	if !s.limits.allow("updates:"+origin(r), 60) {
		return 0, nil, errBusy
	}
	if !same(sha(r.Header.Get("X-OpenMat-Key")), sha(s.Config.UpdateKey)) {
		return 0, nil, errNotFound
	}
	found, err := s.Updates.Latest(r.Context(), r.PathValue("platform"))
	if errors.Is(err, updates.ErrNone) {
		return 0, nil, errNotFound
	}
	if err != nil {
		return 0, nil, err
	}
	return 200, found, nil
}

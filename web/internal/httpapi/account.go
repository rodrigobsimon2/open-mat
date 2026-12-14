package httpapi

import (
	"encoding/json"
	"errors"
	"net/http"
	"strings"
	"time"

	"openmat/web/internal/store"
)

// POST /fighters — a local fighter joins the account with its own UUID.
func (s *Server) putFighter(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	var in store.Fighter
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	in.Name, in.OwnerID = strings.TrimSpace(in.Name), device.OwnerID
	if !uuidShape.MatchString(in.ID) || in.Name == "" || len([]rune(in.Name)) > 60 {
		return 0, nil, bad("Esperado id UUID e nome de até 60 letras.")
	}
	return 200, in, s.Store.UpsertFighter(r.Context(), in)
}

// GET /fighters
func (s *Server) fighters(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	list, err := s.Store.Fighters(r.Context(), device.OwnerID)
	return 200, map[string]any{"fighters": list}, err
}

// GET /fighters/{id}/captures
func (s *Server) fighterCaptures(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	id, err := pathID(r)
	if err != nil {
		return 0, nil, err
	}
	if _, err := s.Store.Fighter(r.Context(), device.OwnerID, id); err != nil {
		return 0, nil, err
	}
	list, err := s.Store.FighterCaptures(r.Context(), device.OwnerID, id)
	return 200, map[string]any{"captures": list}, err
}

// GET /fighters/{id}/appearance
func (s *Server) appearance(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	id, err := pathID(r)
	if err != nil {
		return 0, nil, err
	}
	found, err := s.Store.Appearance(r.Context(), device.OwnerID, id)
	return 200, found, err
}

// PUT /fighters/{id}/appearance
func (s *Server) putAppearance(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	id, err := pathID(r)
	if err != nil {
		return 0, nil, err
	}
	var in struct {
		ScanID   *string         `json:"scan_id"`
		Edits    json.RawMessage `json:"edits"`
		Revision int64           `json:"revision"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	var edits map[string]any
	if json.Unmarshal(in.Edits, &edits) != nil {
		return 0, nil, bad("Esperado edits como objeto.")
	}
	if in.ScanID != nil {
		scan, err := s.Store.Capture(r.Context(), *in.ScanID)
		if err != nil || scan.OwnerID != device.OwnerID || scan.FighterID != id ||
			scan.Status != "ready" || scan.MeshVersion != s.Config.MeshVersion {
			return 0, nil, bad("Esse scan não serve para este lutador.")
		}
	}
	saved, err := s.Store.PutAppearance(r.Context(), device.OwnerID,
		store.Appearance{FighterID: id, ScanID: in.ScanID, Edits: in.Edits}, in.Revision)
	if errors.Is(err, store.ErrConflict) {
		return 409, map[string]any{"error": "conflict", "current": saved,
			"message": "A aparência mudou em outro computador."}, nil
	}
	return 200, saved, err
}

// GET /devices
func (s *Server) devices(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	owner, err := s.owner(r)
	if err != nil {
		return 0, nil, err
	}
	list, err := s.Store.Devices(r.Context(), owner)
	return 200, map[string]any{"devices": list}, err
}

// POST /devices/{id}/renew
func (s *Server) renewDevice(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	if r.PathValue("id") != device.ID {
		return 0, nil, errNotFound
	}
	renewed, err := s.Store.RenewDevice(r.Context(), device.ID)
	return 200, renewed, err
}

// POST /devices/{id}/revoke
func (s *Server) revokeDevice(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	owner, err := s.owner(r)
	if err != nil {
		return 0, nil, err
	}
	id, err := pathID(r)
	if err != nil {
		return 0, nil, err
	}
	return 204, nil, s.Store.RevokeDevice(r.Context(), owner, id)
}

// DELETE /account — only right after proving the e-mail again.
func (s *Server) deleteAccount(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	if !s.recentLogin(r, 10*time.Minute) {
		return 0, nil, fail(403, "reauth", "Confirme seu e-mail de novo para excluir a conta.")
	}
	return 202, map[string]string{"status": "deleting"}, s.Store.BeginAccountDeletion(r.Context(), user.ID)
}

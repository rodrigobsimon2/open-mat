package httpapi

import (
	"encoding/json"
	"fmt"
	"net/http"
	"path"
	"time"

	"openmat/web/internal/store"
)

const (
	InputBucket  = "face-input"
	OutputBucket = "face-output"
	maxPhoto     = 8 << 20
	required     = 21 // indices 00..20 are video frames
	lastIndex    = 25 // 21..25 are optional stills
)

func prefix(c store.Capture) string { return c.OwnerID + "/" + c.ID }

// POST /captures — the phone accepts, and the QR is consumed.
func (s *Server) createCapture(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	var in struct {
		Token          string `json:"token"`
		RequestID      string `json:"request_id"`
		Consent        bool   `json:"consent"`
		ConsentVersion string `json:"consent_version"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	if !in.Consent || in.ConsentVersion != s.Config.ConsentVersion {
		return 0, nil, bad("Marque a autorização da versão atual para continuar.")
	}
	if !uuidShape.MatchString(in.RequestID) {
		return 0, nil, bad("Esperado request_id em formato UUID.")
	}
	session, err := s.scanSession(r, in.Token, user.ID)
	if err != nil {
		return 0, nil, err
	}
	profile, err := s.Store.Profile(r.Context(), user.ID)
	if err != nil {
		return 0, nil, err
	}
	if !adultOn(profile.BirthDate, s.Now()) {
		return 0, nil, fail(403, "underage", "O piloto aceita apenas maiores de 18 anos.")
	}
	capture, err := s.Store.CreateCapture(r.Context(), session.ID, user.ID, in.RequestID,
		s.Config.MeshVersion, s.Config.ConsentVersion)
	if err != nil {
		return 0, nil, err
	}
	return 201, capture, nil
}

// ownCapture hides other accounts' captures behind a 404.
func (s *Server) ownCapture(r *http.Request, owner string) (store.Capture, error) {
	id, err := pathID(r)
	if err != nil {
		return store.Capture{}, err
	}
	capture, err := s.Store.Capture(r.Context(), id)
	if err != nil || capture.OwnerID != owner || capture.Status == "deleting" {
		return store.Capture{}, errNotFound
	}
	return capture, nil
}

func (s *Server) stored(r *http.Request, c store.Capture) (map[string]int64, error) {
	objects, err := s.Backend.List(r.Context(), InputBucket, prefix(c))
	if err != nil {
		return nil, err
	}
	out := map[string]int64{}
	for _, object := range objects {
		if object.Mime == "image/jpeg" && object.Size <= maxPhoto {
			out[path.Base(object.Name)] = object.Size
		}
	}
	return out, nil
}

// GET /captures/{id}/received — which photos are already there.
func (s *Server) received(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	capture, err := s.ownCapture(r, user.ID)
	if err != nil {
		return 0, nil, err
	}
	files, err := s.stored(r, capture)
	if err != nil {
		return 0, nil, err
	}
	present, missing := []int{}, []int{}
	for index := 0; index <= lastIndex; index++ {
		if _, ok := files[fmt.Sprintf("%02d.jpg", index)]; ok {
			present = append(present, index)
		} else if index < required {
			missing = append(missing, index)
		}
	}
	return 200, map[string]any{"status": capture.Status, "present": present, "missing": missing}, nil
}

// checkManifest validates the list the phone declares against the files.
func checkManifest(manifest store.Manifest, files map[string]int64) error {
	if manifest.Schema != 2 {
		return bad("Esperado manifesto com schema 2.")
	}
	seen := map[int]bool{}
	for _, item := range manifest.Items {
		source := "frame"
		if item.Index >= required {
			source = "still"
		}
		switch {
		case item.Index < 0 || item.Index > lastIndex || seen[item.Index]:
			return bad(fmt.Sprintf("Índice %d inválido ou repetido.", item.Index))
		case item.Source != source:
			return bad(fmt.Sprintf("Índice %d deve ser %s.", item.Index, source))
		case item.Width < 160 || item.Height < 160 || item.Width > 8192 || item.Height > 8192:
			return bad(fmt.Sprintf("Dimensões inválidas no índice %d.", item.Index))
		case !hashShape.MatchString(item.SHA256):
			return bad(fmt.Sprintf("Hash inválido no índice %d.", item.Index))
		}
		size, ok := files[fmt.Sprintf("%02d.jpg", item.Index)]
		if !ok || size != item.Bytes {
			return fail(409, "missing", fmt.Sprintf("A foto %d não chegou inteira. Envie de novo.", item.Index))
		}
		seen[item.Index] = true
	}
	for index := 0; index < required; index++ {
		if !seen[index] {
			return bad(fmt.Sprintf("Falta a foto obrigatória %d.", index))
		}
	}
	return nil
}

// POST /captures/{id}/finalize — uploading becomes queued.
func (s *Server) finalize(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	capture, err := s.ownCapture(r, user.ID)
	if err != nil {
		return 0, nil, err
	}
	var manifest store.Manifest
	if err := read(r, &manifest); err != nil {
		return 0, nil, err
	}
	// Repeating after the first confirmation returns the state: it never changes.
	if capture.Status != "uploading" {
		return 200, capture, nil
	}
	files, err := s.stored(r, capture)
	if err != nil {
		return 0, nil, err
	}
	if err := checkManifest(manifest, files); err != nil {
		return 0, nil, err
	}
	capture, err = s.Store.FinalizeCapture(r.Context(), user.ID, capture.ID, manifest)
	if err != nil {
		return 0, nil, err
	}
	return 200, capture, nil
}

// GET /captures/{id}
func (s *Server) captureStatus(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	owner, err := s.owner(r)
	if err != nil {
		return 0, nil, err
	}
	capture, err := s.ownCapture(r, owner)
	if err != nil {
		return 0, nil, err
	}
	if capture.Status != "uploading" {
		return 200, capture, nil
	}
	// The game's progress bar counts the required photos already here.
	files, err := s.stored(r, capture)
	if err != nil {
		return 0, nil, err
	}
	count := 0
	for index := 0; index < required; index++ {
		if _, ok := files[fmt.Sprintf("%02d.jpg", index)]; ok {
			count++
		}
	}
	return 200, struct {
		store.Capture
		Received int `json:"received"`
		Required int `json:"required"`
	}{capture, count, required}, nil
}

// publishedFile is one entry of face.json.
type publishedFile struct {
	File string `json:"file"`
}

// GET /captures/{id}/result — the manifest and 60 s links to what it lists.
func (s *Server) result(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	capture, err := s.ownCapture(r, device.OwnerID)
	if err != nil {
		return 0, nil, err
	}
	if capture.Status != "ready" || capture.MeshVersion != s.Config.MeshVersion {
		return 0, nil, fail(409, "not_ready", "O rosto ainda não está disponível para esta versão.")
	}
	raw, err := s.Backend.Download(r.Context(), OutputBucket, capture.ResultPath)
	if err != nil {
		return 0, nil, err
	}
	var listed struct {
		Albedo   *publishedFile `json:"albedo"`
		Preview  *publishedFile `json:"preview"`
		Residual *publishedFile `json:"residual"`
	}
	if err := json.Unmarshal(raw, &listed); err != nil || listed.Albedo == nil {
		return 0, nil, fmt.Errorf("capture %s: face.json is not a manifest", capture.ID)
	}
	links := map[string]string{}
	for _, entry := range []*publishedFile{listed.Albedo, listed.Preview, listed.Residual} {
		if entry == nil {
			continue
		}
		name := path.Join(path.Dir(capture.ResultPath), path.Base(entry.File))
		links[entry.File], err = s.Backend.Sign(r.Context(), OutputBucket, name, time.Minute)
		if err != nil {
			return 0, nil, err
		}
	}
	return 200, map[string]any{"manifest": json.RawMessage(raw), "files": links}, nil
}

// DELETE /captures/{id}
func (s *Server) deleteCapture(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	owner, err := s.owner(r)
	if err != nil {
		return 0, nil, err
	}
	id, err := pathID(r)
	if err != nil {
		return 0, nil, err
	}
	if err := s.Store.DeleteCapture(r.Context(), owner, id); err != nil {
		return 0, nil, err
	}
	return 202, map[string]string{"status": "deleting"}, nil
}

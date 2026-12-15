// Package httpapi is the API of the game and of the phone, and the two pages
// (plan v4, section 4). The owner always comes from the validated identity.
package httpapi

import (
	"context"
	"crypto/sha256"
	"crypto/subtle"
	"encoding/base64"
	"encoding/hex"
	"encoding/json"
	"errors"
	"io"
	"log"
	"net/http"
	"regexp"
	"strings"
	"time"

	"openmat/web/internal/config"
	"openmat/web/internal/store"
	"openmat/web/internal/supabase"
	"openmat/web/internal/updates"
)

// Backend is what the API needs from Supabase besides the database.
type Backend interface {
	User(ctx context.Context, jwt string) (supabase.User, error)
	List(ctx context.Context, bucket, prefix string) ([]supabase.Object, error)
	Download(ctx context.Context, bucket, name string) ([]byte, error)
	Sign(ctx context.Context, bucket, name string, life time.Duration) (string, error)
}

// Releases is where the game's builds are published.
type Releases interface {
	Latest(ctx context.Context, platform string) (updates.Update, error)
}

type Server struct {
	Config  config.Config
	Store   store.Store
	Backend Backend
	Updates Releases // nil: updates are off
	Now     func() time.Time
	limits  *limiter
	pages   *pages
}

func New(cfg config.Config, db store.Store, backend Backend) (*Server, error) {
	rendered, err := loadPages()
	if err != nil {
		return nil, err
	}
	s := &Server{Config: cfg, Store: db, Backend: backend, Now: time.Now, pages: rendered}
	if source := updates.New(cfg.UpdateRepo, cfg.UpdateToken); source != nil {
		s.Updates = source
	}
	s.limits = newLimiter(func() time.Time { return s.Now() })
	return s, nil
}

type apiError struct {
	status  int
	code    string
	message string
}

func (e apiError) Error() string { return e.code }

func fail(status int, code, message string) error { return apiError{status, code, message} }

var (
	errAuth     = fail(401, "unauthorized", "Entre novamente para continuar.")
	errNotFound = fail(404, "not_found", "Não encontrado.")
	errGone     = fail(410, "expired", "Este QR venceu ou já foi usado. Gere outro no jogo.")
	errBusy     = fail(429, "too_many", "Muitas tentativas. Espere cinco minutos.")
)

func bad(message string) error { return fail(400, "invalid", message) }

type handler func(w http.ResponseWriter, r *http.Request) (int, any, error)

func (s *Server) json(next handler) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		r.Body = http.MaxBytesReader(w, r.Body, 64<<10)
		status, body, err := next(w, r)
		if err != nil {
			status, body = s.failure(r, err)
		}
		w.Header().Set("Content-Type", "application/json")
		w.Header().Set("Cache-Control", "no-store")
		w.WriteHeader(status)
		if status != http.StatusNoContent {
			json.NewEncoder(w).Encode(body)
		}
	}
}

func (s *Server) failure(r *http.Request, err error) (int, any) {
	var known apiError
	switch {
	case errors.As(err, &known):
	case errors.Is(err, store.ErrNotFound):
		errors.As(errNotFound, &known)
	case errors.Is(err, store.ErrGone):
		errors.As(errGone, &known)
	case errors.Is(err, store.ErrConflict):
		known = apiError{409, "conflict", "Os dados mudaram. Recarregue e tente de novo."}
	case errors.Is(err, store.ErrDeleting):
		known = apiError{403, "deleting", "Esta conta está sendo excluída."}
	default:
		// The pattern, never the URL or the body: they may carry identifiers.
		log.Printf("%s: %v", r.Pattern, err)
		known = apiError{500, "internal", "Falha no servidor. Tente de novo."}
	}
	return known.status, map[string]string{"error": known.code, "message": known.message}
}

func read(r *http.Request, into any) error {
	decoder := json.NewDecoder(r.Body)
	decoder.DisallowUnknownFields()
	if err := decoder.Decode(into); err != nil && !errors.Is(err, io.EOF) {
		return bad("Pedido inválido.")
	}
	return nil
}

var uuidShape = regexp.MustCompile(`^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$`)

func pathID(r *http.Request) (string, error) {
	id := r.PathValue("id")
	if !uuidShape.MatchString(id) {
		return "", errNotFound
	}
	return id, nil
}

func sha(text string) string {
	sum := sha256.Sum256([]byte(text))
	return hex.EncodeToString(sum[:])
}

func same(a, b string) bool { return subtle.ConstantTimeCompare([]byte(a), []byte(b)) == 1 }

// phone is the person logged in on the phone.
func (s *Server) phone(r *http.Request) (supabase.User, error) {
	token, ok := strings.CutPrefix(r.Header.Get("Authorization"), "Bearer ")
	if !ok {
		return supabase.User{}, errAuth
	}
	user, err := s.Backend.User(r.Context(), token)
	if err != nil {
		return supabase.User{}, errAuth
	}
	return user, nil
}

// device is the computer running the game.
func (s *Server) device(r *http.Request) (store.Device, error) {
	secret, ok := strings.CutPrefix(r.Header.Get("Authorization"), "Device ")
	if !ok {
		return store.Device{}, errAuth
	}
	device, err := s.Store.Device(r.Context(), r.Header.Get("X-Device-ID"))
	if err != nil || !same(sha(secret), device.VerifierHash) ||
		device.RevokedAt != nil || s.Now().After(device.ExpiresAt) {
		return store.Device{}, errAuth
	}
	profile, err := s.Store.Profile(r.Context(), device.OwnerID)
	if err != nil || profile.DeletingAt != nil {
		return store.Device{}, errAuth
	}
	return device, nil
}

// owner accepts either identity and returns the account.
func (s *Server) owner(r *http.Request) (string, error) {
	if strings.HasPrefix(r.Header.Get("Authorization"), "Device ") {
		device, err := s.device(r)
		return device.OwnerID, err
	}
	user, err := s.phone(r)
	return user.ID, err
}

// recentLogin reports whether the phone proved the e-mail in the last minutes.
// The token was already validated by Auth; only its claims are read here.
func (s *Server) recentLogin(r *http.Request, within time.Duration) bool {
	parts := strings.Split(strings.TrimPrefix(r.Header.Get("Authorization"), "Bearer "), ".")
	if len(parts) != 3 {
		return false
	}
	raw, err := base64.RawURLEncoding.DecodeString(parts[1])
	var claims struct {
		AMR []struct {
			Timestamp int64 `json:"timestamp"`
		} `json:"amr"`
	}
	if err != nil || json.Unmarshal(raw, &claims) != nil {
		return false
	}
	for _, method := range claims.AMR {
		if s.Now().Sub(time.Unix(method.Timestamp, 0)) < within {
			return true
		}
	}
	return false
}

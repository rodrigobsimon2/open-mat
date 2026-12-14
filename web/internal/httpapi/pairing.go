package httpapi

import (
	"crypto/hmac"
	"crypto/rand"
	"crypto/sha256"
	"encoding/base64"
	"encoding/hex"
	"errors"
	"net/http"
	"regexp"
	"strings"
	"time"
	_ "time/tzdata"

	"github.com/skip2/go-qrcode"

	"openmat/web/internal/store"
)

// Manual codes avoid letters and digits that look alike.
const codeAlphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"

var hashShape = regexp.MustCompile(`^[0-9a-f]{64}$`)

func randomToken() string {
	raw := make([]byte, 32)
	rand.Read(raw)
	return base64.RawURLEncoding.EncodeToString(raw)
}

func randomCode() string {
	raw := make([]byte, 8)
	rand.Read(raw)
	for i, b := range raw {
		raw[i] = codeAlphabet[int(b)%len(codeAlphabet)]
	}
	return string(raw[:4]) + "-" + string(raw[4:])
}

func normalCode(code string) string {
	return strings.ToUpper(strings.NewReplacer("-", "", " ", "").Replace(code))
}

func (s *Server) seal(domain, value string) string {
	mac := hmac.New(sha256.New, s.Config.PairHMACKey)
	mac.Write([]byte(domain + ":" + value))
	return hex.EncodeToString(mac.Sum(nil))
}

// screenID is what the computer and the phone both show, to compare.
func screenID(sessionID string) string { return strings.ToUpper(sessionID[:4]) }

func (s *Server) started(session store.Pairing, path, token, code string) (int, any, error) {
	link := s.Config.PublicBaseURL + path + token
	image, err := qrcode.Encode(link, qrcode.Medium, 512)
	if err != nil {
		return 0, nil, err
	}
	out := map[string]any{"session_id": session.ID, "screen_id": screenID(session.ID), "url": link,
		"qr_png": base64.StdEncoding.EncodeToString(image), "expires_at": session.ExpiresAt}
	if code != "" {
		out["code"] = code
	}
	return 201, out, nil
}

// POST /devices/start — the game asks for an account QR.
func (s *Server) startAccount(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	var in struct {
		InstallationID string `json:"installation_id"`
		Action         string `json:"action"`
		PollHash       string `json:"poll_hash"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	if !uuidShape.MatchString(in.InstallationID) || !hashShape.MatchString(in.PollHash) ||
		(in.Action != "login" && in.Action != "register") {
		return 0, nil, bad("Esperado installation_id, action login|register e poll_hash SHA-256.")
	}
	if !s.limits.allow("start:"+origin(r), 30) {
		return 0, nil, errBusy
	}
	token, code := randomToken(), randomCode()
	session, err := s.Store.CreatePairing(r.Context(), store.Pairing{Purpose: in.Action,
		InstallationID: in.InstallationID, PollHash: in.PollHash,
		PairingHash: s.seal("token", token), CodeHash: s.seal("code", normalCode(code))})
	if err != nil {
		return 0, nil, err
	}
	return s.started(session, "/conta#pair=", token, code)
}

type pairingKey struct {
	Token string `json:"token"`
	Code  string `json:"code"`
}

// accountSession finds the live account pairing the phone is holding.
func (s *Server) accountSession(r *http.Request, key pairingKey, user string) (store.Pairing, error) {
	var session store.Pairing
	var err error
	switch {
	case key.Token != "":
		session, err = s.Store.PairingByToken(r.Context(), s.seal("token", key.Token))
	case key.Code != "":
		// Typed codes are guessable in principle: five tries per place and account.
		if !s.limits.allow("code-ip:"+origin(r), 5) || !s.limits.allow("code-user:"+user, 5) {
			return session, errBusy
		}
		session, err = s.Store.PairingByCode(r.Context(), s.seal("code", normalCode(key.Code)))
	default:
		return session, bad("Informe o código que aparece no computador.")
	}
	if errors.Is(err, store.ErrNotFound) || (err == nil && (session.Purpose == "scan" || !session.Live(s.Now()))) {
		return session, errGone
	}
	return session, err
}

// POST /devices/resolve — which computer this is and whether the account has a profile.
func (s *Server) resolveAccount(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	var in pairingKey
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	session, err := s.accountSession(r, in, user.ID)
	if err != nil {
		return 0, nil, err
	}
	profile, err := s.Store.Profile(r.Context(), user.ID)
	if err != nil && !errors.Is(err, store.ErrNotFound) {
		return 0, nil, err
	}
	return 200, map[string]any{"screen_id": screenID(session.ID), "has_profile": profile.ID != "",
		"username": profile.Username, "terms_version": s.Config.TermsVersion}, nil
}

// adultOn reports whether someone born on birth is 18 on today's São Paulo date.
func adultOn(birth, now time.Time) bool {
	zone, err := time.LoadLocation("America/Sao_Paulo")
	if err != nil {
		return false
	}
	y, m, d := now.In(zone).Date()
	today := time.Date(y, m, d, 0, 0, 0, 0, time.UTC)
	return !birth.AddDate(18, 0, 0).After(today)
}

// POST /devices/link — the phone approves the computer.
func (s *Server) linkDevice(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	var in struct {
		pairingKey
		Username    string `json:"username"`
		BirthDate   string `json:"birth_date"`
		AcceptTerms bool   `json:"accept_terms"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	session, err := s.accountSession(r, in.pairingKey, user.ID)
	if err != nil {
		return 0, nil, err
	}
	fresh, err := s.newProfile(r, user.ID, in.Username, in.BirthDate, in.AcceptTerms)
	if err != nil {
		return 0, nil, err
	}
	device, err := s.Store.LinkDevice(r.Context(), session.ID, user.ID, fresh)
	if errors.Is(err, store.ErrConflict) {
		return 0, nil, fail(409, "name_taken", "Esse nome de usuário já existe. Escolha outro.")
	}
	if err != nil {
		return 0, nil, err
	}
	return 200, map[string]any{"device_id": device.ID}, nil
}

// newProfile validates the sign-up, or nil when the account already has one.
func (s *Server) newProfile(r *http.Request, user, name, birthText string, accepted bool) (*store.NewProfile, error) {
	profile, err := s.Store.Profile(r.Context(), user)
	if err == nil {
		if !adultOn(profile.BirthDate, s.Now()) {
			return nil, fail(403, "underage", "O piloto aceita apenas maiores de 18 anos.")
		}
		return nil, nil
	}
	if !errors.Is(err, store.ErrNotFound) {
		return nil, err
	}
	name = strings.TrimSpace(name)
	birth, parseErr := time.Parse("2006-01-02", birthText)
	switch {
	case len([]rune(name)) < 3 || len([]rune(name)) > 32:
		return nil, bad("O nome de usuário precisa ter de 3 a 32 letras.")
	case parseErr != nil || birth.After(s.Now()) || birth.Year() < 1900:
		return nil, bad("Confira a data de nascimento.")
	case !accepted:
		return nil, bad("Aceite os termos para criar a conta.")
	case !adultOn(birth, s.Now()):
		return nil, fail(403, "underage", "O piloto aceita apenas maiores de 18 anos.")
	}
	return &store.NewProfile{Username: name, BirthDate: birth, TermsVersion: s.Config.TermsVersion}, nil
}

// proven loads a pairing for whoever holds its poll secret.
func (s *Server) proven(r *http.Request) (store.Pairing, error) {
	id, err := pathID(r)
	if err != nil {
		return store.Pairing{}, err
	}
	session, err := s.Store.Pairing(r.Context(), id)
	if err != nil || !same(sha(r.Header.Get("X-Poll-Secret")), session.PollHash) {
		return store.Pairing{}, errNotFound
	}
	if session.Purpose == "scan" {
		device, err := s.device(r)
		if err != nil || device.ID != session.DeviceID {
			return store.Pairing{}, errAuth
		}
	}
	return session, nil
}

// GET /pairing/{id} — the game polls every two seconds.
func (s *Server) pollPairing(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	session, err := s.proven(r)
	if err != nil {
		return 0, nil, err
	}
	switch {
	case session.CancelledAt != nil:
		return 200, map[string]any{"state": "cancelled"}, nil
	case session.ConsumedAt == nil && !s.Now().Before(session.ExpiresAt):
		return 200, map[string]any{"state": "expired"}, nil
	case session.ConsumedAt == nil:
		return 200, map[string]any{"state": "pending"}, nil
	case session.Purpose == "scan":
		capture, err := s.Store.CaptureBySession(r.Context(), session.ID)
		if err != nil {
			return 0, nil, err
		}
		return 200, map[string]any{"state": "captured", "capture_id": capture.ID,
			"fighter_id": capture.FighterID, "status": capture.Status}, nil
	}
	profile, err := s.Store.Profile(r.Context(), session.OwnerID)
	if err != nil {
		return 0, nil, err
	}
	return 200, map[string]any{"state": "linked", "device_id": session.DeviceID, "username": profile.Username}, nil
}

// DELETE /pairing/{id}
func (s *Server) cancelPairing(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	session, err := s.proven(r)
	if err != nil {
		return 0, nil, err
	}
	return 204, nil, s.Store.CancelPairing(r.Context(), session.ID)
}

// POST /scan-sessions — the game asks for a capture QR for one fighter.
func (s *Server) startScan(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	device, err := s.device(r)
	if err != nil {
		return 0, nil, err
	}
	var in struct {
		FighterID string `json:"fighter_id"`
		PollHash  string `json:"poll_hash"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	if !uuidShape.MatchString(in.FighterID) || !hashShape.MatchString(in.PollHash) {
		return 0, nil, bad("Esperado fighter_id e poll_hash SHA-256.")
	}
	if _, err := s.Store.Fighter(r.Context(), device.OwnerID, in.FighterID); err != nil {
		return 0, nil, err
	}
	if !s.limits.allow("scan:"+device.OwnerID, 20) {
		return 0, nil, errBusy
	}
	token := randomToken()
	session, err := s.Store.CreatePairing(r.Context(), store.Pairing{Purpose: "scan",
		InstallationID: device.InstallationID, PollHash: in.PollHash, PairingHash: s.seal("token", token),
		OwnerID: device.OwnerID, DeviceID: device.ID, FighterID: in.FighterID})
	if err != nil {
		return 0, nil, err
	}
	return s.started(session, "/face#scan=", token, "")
}

// scanSession checks a capture QR against the account on the phone.
func (s *Server) scanSession(r *http.Request, token, user string) (store.Pairing, error) {
	session, err := s.Store.PairingByToken(r.Context(), s.seal("token", token))
	if errors.Is(err, store.ErrNotFound) || (err == nil && session.Purpose != "scan") {
		return session, errGone
	}
	if err != nil {
		return session, err
	}
	// Another account may switch login: the QR is not consumed.
	if session.OwnerID != user {
		return session, fail(403, "other_account", "Este QR é de outra conta. Troque de conta para continuar.")
	}
	return session, nil
}

// POST /scan-sessions/resolve — the fighter's name, before asking for consent.
func (s *Server) resolveScan(_ http.ResponseWriter, r *http.Request) (int, any, error) {
	user, err := s.phone(r)
	if err != nil {
		return 0, nil, err
	}
	var in struct {
		Token string `json:"token"`
	}
	if err := read(r, &in); err != nil {
		return 0, nil, err
	}
	session, err := s.scanSession(r, in.Token, user.ID)
	if err != nil {
		return 0, nil, err
	}
	if !session.Live(s.Now()) {
		return 0, nil, errGone
	}
	fighter, err := s.Store.Fighter(r.Context(), user.ID, session.FighterID)
	if err != nil {
		return 0, nil, err
	}
	return 200, map[string]any{"fighter_name": fighter.Name, "screen_id": screenID(session.ID),
		"consent_version": s.Config.ConsentVersion}, nil
}

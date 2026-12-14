package main

import (
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"net/http"
	"sync"

	"openmat/web/internal/mock"
)

// fakeGame does what Godot does: asks for the QRs with its own secrets.
type fakeGame struct {
	mu      sync.Mutex
	api     http.Handler
	session string
	secret  string
	device  string
	fighter string
}

func hash(secret string) string {
	sum := sha256.Sum256([]byte(secret))
	return hex.EncodeToString(sum[:])
}

type qr struct {
	Title, Code, ScreenID, Manual, Link string
	QR                                  string
}

func (g *fakeGame) show(w http.ResponseWriter, title string, body []byte) {
	var out struct {
		QR       string `json:"qr_png"`
		ScreenID string `json:"screen_id"`
		Code     string `json:"code"`
		URL      string `json:"url"`
		Message  string `json:"message"`
	}
	if json.Unmarshal(body, &out) != nil || out.QR == "" {
		http.Error(w, out.Message, http.StatusBadGateway)
		return
	}
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	computer.Execute(w, qr{Title: title, Code: mock.Code, ScreenID: out.ScreenID, Manual: out.Code, Link: out.URL, QR: out.QR})
}

func (g *fakeGame) account(w http.ResponseWriter, _ *http.Request) {
	g.mu.Lock()
	defer g.mu.Unlock()
	g.secret, g.device, g.fighter = mock.NewID(), "", mock.NewID()
	response := call(g.api, "POST", "/devices/start", fmt.Sprintf(
		`{"installation_id":%q,"action":"register","poll_hash":%q}`, mock.NewID(), hash(g.secret)), nil)
	var started struct {
		Session string `json:"session_id"`
	}
	json.Unmarshal(response.Body.Bytes(), &started)
	g.session = started.Session
	g.show(w, "Vincule o celular", response.Body.Bytes())
}

func (g *fakeGame) scan(w http.ResponseWriter, _ *http.Request) {
	g.mu.Lock()
	defer g.mu.Unlock()
	poll := call(g.api, "GET", "/pairing/"+g.session, "", map[string]string{"X-Poll-Secret": g.secret})
	var state struct {
		Device string `json:"device_id"`
	}
	json.Unmarshal(poll.Body.Bytes(), &state)
	if state.Device != "" {
		g.device = state.Device
	}
	if g.device == "" {
		http.Error(w, "Primeiro vincule a conta em /demo.", http.StatusConflict)
		return
	}
	headers := map[string]string{"Authorization": "Device " + g.secret, "X-Device-ID": g.device}
	fighter := g.fighter
	call(g.api, "POST", "/fighters", fmt.Sprintf(`{"id":%q,"name":"Lutador de teste"}`, fighter), headers)
	response := call(g.api, "POST", "/scan-sessions", fmt.Sprintf(
		`{"fighter_id":%q,"poll_hash":%q}`, fighter, hash(mock.NewID())), headers)
	g.show(w, "Face Scan", response.Body.Bytes())
}

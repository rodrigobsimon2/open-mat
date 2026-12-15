package httpapi_test

import (
	"context"
	"crypto/sha256"
	"encoding/base64"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"net/http/httptest"
	"strings"
	"testing"
	"time"

	"openmat/web/internal/cleanup"
	"openmat/web/internal/config"
	"openmat/web/internal/httpapi"
	"openmat/web/internal/mock"
)

const fighter = "22222222-2222-4222-8222-222222222222"

type world struct {
	t       *testing.T
	db      *mock.Store
	backend *mock.DemoBackend
	server  *httpapi.Server
	now     time.Time
}

func newWorld(t *testing.T) *world {
	w := &world{t: t, db: mock.NewStore(), backend: mock.NewDemoBackend(), now: time.Now()}
	cfg := config.Config{PublicBaseURL: "https://openmat.test", SupabaseURL: "https://supabase.test",
		PublishableKey: "public", PairHMACKey: []byte(strings.Repeat("k", 32)), MeshVersion: "demo",
		ConsentVersion: "v1", TermsVersion: "v1"}
	server, err := httpapi.New(cfg, w.db, w.backend)
	if err != nil {
		t.Fatal(err)
	}
	w.server = server
	server.Now = func() time.Time { return w.now }
	w.db.Now = server.Now
	return w
}

type headers map[string]string

func (w *world) call(method, path string, body any, h headers, want int) map[string]any {
	w.t.Helper()
	encoded := []byte{}
	if body != nil {
		encoded, _ = json.Marshal(body)
	}
	request := httptest.NewRequest(method, path, strings.NewReader(string(encoded)))
	for name, value := range h {
		request.Header.Set(name, value)
	}
	response := httptest.NewRecorder()
	w.server.Handler().ServeHTTP(response, request)
	if response.Code != want {
		w.t.Fatalf("%s %s: status %d, want %d: %s", method, path, response.Code, want, response.Body)
	}
	out := map[string]any{}
	json.Unmarshal(response.Body.Bytes(), &out)
	return out
}

func sha(text string) string {
	sum := sha256.Sum256([]byte(text))
	return hex.EncodeToString(sum[:])
}

func (w *world) phone(email string) headers {
	return headers{"Authorization": "Bearer " + w.backend.Supabase.Session(email)}
}

func token(url any) string { return url.(string)[strings.Index(url.(string), "=")+1:] }

type game struct {
	headers headers
	session string
	secret  string
}

// link pairs a computer with the account of the e-mail.
func (w *world) link(email, username string) game {
	w.t.Helper()
	secret := "secret-" + mock.NewID()
	started := w.call("POST", "/devices/start", map[string]any{"installation_id": mock.NewID(),
		"action": "register", "poll_hash": sha(secret)}, nil, 201)
	w.call("POST", "/devices/link", map[string]any{"token": token(started["url"]), "username": username,
		"birth_date": "1990-05-01", "accept_terms": true}, w.phone(email), 200)
	session := started["session_id"].(string)
	state := w.call("GET", "/pairing/"+session, nil, headers{"X-Poll-Secret": secret}, 200)
	if state["state"] != "linked" {
		w.t.Fatalf("state %v, want linked", state)
	}
	return game{headers{"Authorization": "Device " + secret, "X-Device-ID": state["device_id"].(string)}, session, secret}
}

func (w *world) scanQR(g game) (string, map[string]any) {
	w.t.Helper()
	w.call("POST", "/fighters", map[string]any{"id": fighter, "name": "Teste"}, g.headers, 200)
	started := w.call("POST", "/scan-sessions", map[string]any{"fighter_id": fighter, "poll_hash": sha("poll")}, g.headers, 201)
	return token(started["url"]), started
}

func (w *world) capture(phone headers, qr string) map[string]any {
	w.t.Helper()
	return w.call("POST", "/captures", map[string]any{"token": qr, "request_id": mock.NewID(),
		"consent": true, "consent_version": "v1"}, phone, 201)
}

// upload puts photos in the mock bucket and returns their manifest items.
func (w *world) upload(email, capture string, indices ...int) []map[string]any {
	items := []map[string]any{}
	for _, index := range indices {
		body := []byte(fmt.Sprintf("jpeg-%d", index))
		w.backend.Supabase.Put("face-input", fmt.Sprintf("%s/%s/%02d.jpg", mock.UserID(email), capture, index), "image/jpeg", body)
		source := "frame"
		if index > 20 {
			source = "still"
		}
		items = append(items, map[string]any{"index": index, "source": source, "width": 1080, "height": 1920,
			"bytes": len(body), "sha256": sha(string(body))})
	}
	return items
}

func frames() []int {
	out := []int{}
	for i := 0; i <= 20; i++ {
		out = append(out, i)
	}
	return out
}

func TestScanFromQRToResult(t *testing.T) {
	w := newWorld(t)
	g := w.link("ana@example.com", "ana")
	qr, started := w.scanQR(g)
	phone := w.phone("ana@example.com")
	resolved := w.call("POST", "/scan-sessions/resolve", map[string]any{"token": qr}, phone, 200)
	if resolved["fighter_name"] != "Teste" {
		t.Fatalf("resolved %v", resolved)
	}
	id := w.capture(phone, qr)["id"].(string)
	// The game's bar counts the photos that arrived, without the optional ones.
	w.upload("ana@example.com", id, 0, 1, 2, 22)
	waiting := w.call("GET", "/captures/"+id, nil, g.headers, 200)
	if waiting["status"] != "uploading" || waiting["received"] != 3.0 || waiting["required"] != 21.0 {
		t.Fatalf("while uploading: %v", waiting)
	}
	items := w.upload("ana@example.com", id, append(frames(), 22, 25)...)
	queued := w.call("POST", "/captures/"+id+"/finalize", map[string]any{"schema": 2, "items": items}, phone, 200)
	again := w.call("POST", "/captures/"+id+"/finalize", map[string]any{"schema": 2, "items": items}, phone, 200)
	if queued["status"] != "queued" || again["status"] != "queued" {
		t.Fatalf("finalize: %v then %v", queued["status"], again["status"])
	}
	poll := headers{"X-Poll-Secret": "poll", "Authorization": g.headers["Authorization"], "X-Device-ID": g.headers["X-Device-ID"]}
	state := w.call("GET", "/pairing/"+started["session_id"].(string), nil, poll, 200)
	if state["capture_id"] != id {
		t.Fatalf("poll %v", state)
	}
	w.db.ProcessQueued(w.backend.Supabase)
	result := w.call("GET", "/captures/"+id+"/result", nil, g.headers, 200)
	if result["files"].(map[string]any)["face_albedo.webp"] == nil {
		t.Fatalf("result %v", result)
	}
	saved := w.call("PUT", "/fighters/"+fighter+"/appearance", map[string]any{"scan_id": id, "edits": map[string]any{}, "revision": 0}, g.headers, 200)
	if saved["revision"].(float64) != 1 {
		t.Fatalf("appearance %v", saved)
	}
	w.call("PUT", "/fighters/"+fighter+"/appearance", map[string]any{"edits": map[string]any{}, "revision": 0}, g.headers, 409)
	report, err := cleanup.Run(context.Background(), w.db, w.backend)
	if err != nil || report.Purged != 1 {
		t.Fatalf("purge: %+v %v", report, err)
	}
	left := w.call("GET", "/captures/"+id+"/received", nil, phone, 200)
	if len(left["present"].([]any)) != 0 {
		t.Fatalf("originals still there: %v", left)
	}
	w.call("GET", "/captures/"+id+"/result", nil, g.headers, 200)
	w.call("DELETE", "/captures/"+id, nil, g.headers, 202)
	after := w.call("GET", "/fighters/"+fighter+"/appearance", nil, g.headers, 200)
	if after["scan_id"] != nil || after["revision"].(float64) != 2 {
		t.Fatalf("reference kept: %v", after)
	}
	if report, err = cleanup.Run(context.Background(), w.db, w.backend); err != nil || report.Deleted != 1 {
		t.Fatalf("delete: %+v %v", report, err)
	}
}

func TestManifestIsChecked(t *testing.T) {
	w := newWorld(t)
	g := w.link("ana@example.com", "ana")
	qr, _ := w.scanQR(g)
	phone := w.phone("ana@example.com")
	id := w.capture(phone, qr)["id"].(string)
	items := w.upload("ana@example.com", id, frames()...)
	finalize := func(list []map[string]any, want int) {
		w.call("POST", "/captures/"+id+"/finalize", map[string]any{"schema": 2, "items": list}, phone, want)
	}
	finalize(items[1:], 400)
	finalize(append(items[:21:21], items[0]), 400)
	finalize(append(items[:21:21], w.upload("ana@example.com", id, 26)...), 400)
	items[3]["bytes"] = 999
	finalize(items, 409)
}

func TestAnotherAccountCannotTouchTheCapture(t *testing.T) {
	w := newWorld(t)
	g := w.link("ana@example.com", "ana")
	other := w.link("bia@example.com", "bia")
	qr, _ := w.scanQR(g)
	intruder := w.phone("bia@example.com")
	w.call("POST", "/scan-sessions/resolve", map[string]any{"token": qr}, intruder, 403)
	id := w.capture(w.phone("ana@example.com"), qr)["id"].(string)
	w.call("GET", "/captures/"+id, nil, intruder, 404)
	w.call("GET", "/captures/"+id+"/received", nil, intruder, 404)
	w.call("DELETE", "/captures/"+id, nil, other.headers, 404)
	w.call("POST", "/fighters", map[string]any{"id": fighter, "name": "Meu"}, other.headers, 409)
}

func TestQRsAreSingleUseAndExpire(t *testing.T) {
	w := newWorld(t)
	g := w.link("ana@example.com", "ana")
	qr, _ := w.scanQR(g)
	phone := w.phone("ana@example.com")
	// A capture QR never links a computer, and the reverse.
	w.call("POST", "/devices/link", map[string]any{"token": qr}, phone, 410)
	w.capture(phone, qr)
	w.call("POST", "/captures", map[string]any{"token": qr, "request_id": mock.NewID(), "consent": true, "consent_version": "v1"}, phone, 410)
	late, _ := w.scanQR(g)
	w.now = w.now.Add(6 * time.Minute)
	w.call("POST", "/captures", map[string]any{"token": late, "request_id": mock.NewID(), "consent": true, "consent_version": "v1"}, phone, 410)
}

func TestSignUpNeedsAnAdultWhoAccepts(t *testing.T) {
	w := newWorld(t)
	started := w.call("POST", "/devices/start", map[string]any{"installation_id": mock.NewID(), "action": "register", "poll_hash": sha("s")}, nil, 201)
	link := func(birth string, accept bool, want int) {
		w.call("POST", "/devices/link", map[string]any{"token": token(started["url"]), "username": "caio",
			"birth_date": birth, "accept_terms": accept}, w.phone("caio@example.com"), want)
	}
	w.now = time.Date(2026, 12, 14, 12, 0, 0, 0, time.UTC)
	link("2008-12-15", true, 403)
	link("2030-01-01", true, 400)
	link("1990-01-01", false, 400)
	link("2008-12-14", true, 200)
}

func TestTypedCodeAllowsFiveTries(t *testing.T) {
	w := newWorld(t)
	phone := w.phone("ana@example.com")
	for range 5 {
		w.call("POST", "/devices/resolve", map[string]any{"code": "AAAA-BBBB"}, phone, 410)
	}
	w.call("POST", "/devices/resolve", map[string]any{"code": "AAAA-BBBB"}, phone, 429)
}

func TestDeletingTheAccount(t *testing.T) {
	w := newWorld(t)
	g := w.link("ana@example.com", "ana")
	qr, _ := w.scanQR(g)
	phone := w.phone("ana@example.com")
	w.capture(phone, qr)
	enc := base64.RawURLEncoding.EncodeToString
	stale := "x." + enc([]byte(`{"amr":[{"timestamp":1}]}`)) + ".y"
	w.backend.Supabase.Trust(stale, "ana@example.com")
	w.call("DELETE", "/account", nil, headers{"Authorization": "Bearer " + stale}, 403)
	w.call("DELETE", "/account", nil, phone, 202)
	w.call("GET", "/fighters", nil, g.headers, 401)
	report, err := cleanup.Run(context.Background(), w.db, w.backend)
	if err != nil || report.Deleted != 1 || report.Accounts != 1 {
		t.Fatalf("%+v %v", report, err)
	}
}

func TestPagesAreLockedDown(t *testing.T) {
	w := newWorld(t)
	for _, path := range []string{"/conta", "/face", "/healthz", "/sw.js"} {
		request := httptest.NewRequest("GET", path, nil)
		response := httptest.NewRecorder()
		w.server.Handler().ServeHTTP(response, request)
		if response.Code != 200 || !strings.Contains(response.Header().Get("Content-Security-Policy"), "default-src 'self'") {
			t.Fatalf("%s: %d", path, response.Code)
		}
	}
}

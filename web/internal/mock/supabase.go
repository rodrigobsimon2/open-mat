package mock

import (
	"crypto/sha256"
	"encoding/base64"
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"strings"
	"sync"
	"time"
)

// Code is the e-mail code the mock accepts; nothing is ever sent.
const Code = "123456"

type object struct {
	mime string
	body []byte
}

// Supabase answers, over HTTP, the Auth and Storage calls of the browser and of
// the server, so both run the same code they run against a real project.
type Supabase struct {
	mu      sync.Mutex
	objects map[string]object
	tokens  map[string]string
}

func NewSupabase() *Supabase {
	return &Supabase{objects: map[string]object{}, tokens: map[string]string{}}
}

// UserID is the account of an e-mail: always the same UUID for the same address.
func UserID(email string) string {
	h := sha256.Sum256([]byte(strings.ToLower(strings.TrimSpace(email))))
	return fmt.Sprintf("%x-%x-4%x-8%x-%x", h[0:4], h[4:6], h[6:8], h[8:10], h[10:16])[:36]
}

// Session signs a JWT-shaped token for the e-mail.
func (m *Supabase) Session(email string) string {
	now := time.Now().Unix()
	claims, _ := json.Marshal(map[string]any{"sub": UserID(email), "email": email,
		"exp": now + 3600, "iat": now, "amr": []map[string]any{{"method": "otp", "timestamp": now}}})
	enc := base64.RawURLEncoding.EncodeToString
	token := enc([]byte(`{"alg":"none"}`)) + "." + enc(claims) + "." + enc([]byte(NewID()))
	m.mu.Lock()
	m.tokens[token] = email
	m.mu.Unlock()
	return token
}

// Put stores a file as the processor would.
func (m *Supabase) Put(bucket, name, mime string, body []byte) {
	m.mu.Lock()
	defer m.mu.Unlock()
	m.objects[bucket+"/"+name] = object{mime, body}
}

func reply(w http.ResponseWriter, status int, value any) {
	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)
	json.NewEncoder(w).Encode(value)
}

func (m *Supabase) ServeHTTP(w http.ResponseWriter, r *http.Request) {
	bearer := strings.TrimPrefix(r.Header.Get("Authorization"), "Bearer ")
	m.mu.Lock()
	email, known := m.tokens[bearer]
	m.mu.Unlock()
	path := r.URL.Path
	switch {
	case path == "/auth/v1/otp":
		reply(w, 200, map[string]any{})
	case path == "/auth/v1/verify":
		m.verify(w, r)
	case path == "/auth/v1/user" && known:
		reply(w, 200, map[string]any{"id": UserID(email), "email": email, "aud": "authenticated"})
	case path == "/auth/v1/logout":
		w.WriteHeader(204)
	case strings.HasPrefix(path, "/auth/v1/admin/users/"):
		reply(w, 200, map[string]any{})
	case strings.HasPrefix(path, "/storage/v1/"):
		m.storage(w, r, strings.TrimPrefix(path, "/storage/v1/object/"))
	default:
		reply(w, 401, map[string]any{"msg": "unauthorized"})
	}
}

func (m *Supabase) verify(w http.ResponseWriter, r *http.Request) {
	var in struct{ Email, Token string }
	json.NewDecoder(io.LimitReader(r.Body, 4096)).Decode(&in)
	if in.Token != Code || in.Email == "" {
		reply(w, 403, map[string]any{"error_code": "otp_expired", "msg": "Token has expired or is invalid"})
		return
	}
	token := m.Session(in.Email)
	reply(w, 200, map[string]any{"access_token": token, "token_type": "bearer", "expires_in": 3600,
		"expires_at": time.Now().Unix() + 3600, "refresh_token": NewID(),
		"user": map[string]any{"id": UserID(in.Email), "email": in.Email, "aud": "authenticated"}})
}

func (m *Supabase) storage(w http.ResponseWriter, r *http.Request, path string) {
	m.mu.Lock()
	defer m.mu.Unlock()
	switch {
	case strings.HasPrefix(path, "list/"):
		m.list(w, r, strings.TrimPrefix(path, "list/"))
	case strings.HasPrefix(path, "sign/") && r.Method == http.MethodPost:
		reply(w, 200, map[string]any{"signedURL": "/object/sign/" + strings.TrimPrefix(path, "sign/")})
	case r.Method == http.MethodDelete:
		var in struct{ Prefixes []string }
		json.NewDecoder(r.Body).Decode(&in)
		for _, name := range in.Prefixes {
			delete(m.objects, path+"/"+name)
		}
		reply(w, 200, []any{})
	case r.Method == http.MethodGet:
		found, ok := m.objects[strings.TrimPrefix(path, "sign/")]
		if !ok {
			reply(w, 404, map[string]any{"message": "not found"})
			return
		}
		w.Header().Set("Content-Type", found.mime)
		w.Write(found.body)
	case r.Method == http.MethodPost:
		m.upload(w, r, path)
	default:
		reply(w, 405, map[string]any{})
	}
}

// upload accepts supabase-js's multipart body or a raw one, never overwriting.
func (m *Supabase) upload(w http.ResponseWriter, r *http.Request, path string) {
	if _, taken := m.objects[path]; taken {
		reply(w, 409, map[string]any{"statusCode": "409", "error": "Duplicate", "message": "already exists"})
		return
	}
	r.Body = http.MaxBytesReader(w, r.Body, 9<<20)
	stored := object{mime: r.Header.Get("Content-Type")}
	if strings.HasPrefix(stored.mime, "multipart/") {
		file, mime, err := filePart(r)
		if err != nil {
			reply(w, 400, map[string]any{"message": "no file"})
			return
		}
		stored.body, stored.mime = file, mime
	} else {
		stored.body, _ = io.ReadAll(r.Body)
	}
	m.objects[path] = stored
	reply(w, 200, map[string]any{"Key": path, "Id": NewID()})
}

// filePart reads the file of a form. supabase-js sends it under an empty field
// name, which ParseMultipartForm drops, so the parts are read one by one.
func filePart(r *http.Request) ([]byte, string, error) {
	parts, err := r.MultipartReader()
	if err != nil {
		return nil, "", err
	}
	for {
		part, err := parts.NextPart()
		if err != nil {
			return nil, "", err
		}
		if mime := part.Header.Get("Content-Type"); mime != "" {
			body, err := io.ReadAll(part)
			return body, mime, err
		}
	}
}

func (m *Supabase) list(w http.ResponseWriter, r *http.Request, bucket string) {
	var in struct{ Prefix string }
	json.NewDecoder(r.Body).Decode(&in)
	base := bucket + "/" + in.Prefix + "/"
	rows, folders := []map[string]any{}, map[string]bool{}
	for key, found := range m.objects {
		rest, inside := strings.CutPrefix(key, base)
		if !inside {
			continue
		}
		if folder, _, nested := strings.Cut(rest, "/"); nested {
			if !folders[folder] {
				folders[folder] = true
				rows = append(rows, map[string]any{"name": folder, "id": nil})
			}
			continue
		}
		rows = append(rows, map[string]any{"name": rest, "id": key,
			"metadata": map[string]any{"size": len(found.body), "mimetype": found.mime}})
	}
	reply(w, 200, rows)
}

// Trust makes a hand-made token valid for the e-mail, for tests of its claims.
func (m *Supabase) Trust(token, email string) {
	m.mu.Lock()
	defer m.mu.Unlock()
	m.tokens[token] = email
}

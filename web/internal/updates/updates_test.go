package updates

import (
	"context"
	"errors"
	"fmt"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"time"
)

// fakeGitHub answers like the releases API, with the pack `size` bytes long.
func fakeGitHub(t *testing.T, size int, calls *int) *httptest.Server {
	t.Helper()
	var server *httptest.Server
	server = httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		*calls++
		if r.Header.Get("Authorization") != "Bearer secret" {
			w.WriteHeader(401)
			return
		}
		switch r.URL.Path {
		case "/repos/me/game/releases/tags/latest":
			fmt.Fprintf(w, `{"assets":[{"name":"update.json","size":9,"url":"%s/a/1"},{"name":"g.pck","size":%d,"url":"%s/a/2"}]}`, server.URL, size, server.URL)
		case "/a/1":
			fmt.Fprint(w, `{"version":"0.2.0","build":7,"engine":"4.7.2","platforms":{"windows":{"file":"g.pck","size":10,"sha256":"ab"}}}`)
		case "/a/2":
			http.Redirect(w, r, "https://signed.example/g", http.StatusFound)
		default:
			w.WriteHeader(404)
		}
	}))
	t.Cleanup(server.Close)
	return server
}

func source(server *httptest.Server, token string) *Source {
	s := New("me/game", token)
	s.API = server.URL
	return s
}

func TestLatestGivesTheSignedLinkAndKeepsIt(t *testing.T) {
	calls := 0
	s := source(fakeGitHub(t, 10, &calls), "secret")
	clock := time.Unix(1000, 0)
	s.Now = func() time.Time { return clock }
	for range 2 {
		got, err := s.Latest(context.Background(), "windows")
		if err != nil || got.URL != "https://signed.example/g" || got.Build != 7 || got.Size != 10 || got.SHA256 != "ab" || got.Engine != "4.7.2" {
			t.Fatalf("got %+v, %v", got, err)
		}
	}
	if calls != 3 {
		t.Fatalf("GitHub was asked %d times, expected 3", calls)
	}
	clock = clock.Add(2 * keep)
	if _, err := s.Latest(context.Background(), "windows"); err != nil || calls != 6 {
		t.Fatalf("an old link was not renewed: %d calls, %v", calls, err)
	}
}

func TestLatestWaitsForAWholeRelease(t *testing.T) {
	calls := 0
	for platform, size := range map[string]int{"macos": 10, "windows": 4} {
		if _, err := source(fakeGitHub(t, size, &calls), "secret").Latest(context.Background(), platform); !errors.Is(err, ErrNone) {
			t.Fatalf("%s with %d bytes: %v", platform, size, err)
		}
	}
}

func TestErrorsNeverCarryTheToken(t *testing.T) {
	calls := 0
	_, err := source(fakeGitHub(t, 10, &calls), "wrong").Latest(context.Background(), "windows")
	if err == nil || strings.Contains(err.Error(), "wrong") {
		t.Fatalf("got %v", err)
	}
	if New("", "x") != nil || New("me/game", "") != nil {
		t.Fatal("updates are on without a repository or a token")
	}
}

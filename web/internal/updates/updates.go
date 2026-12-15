// Package updates tells an installed game where its next pack is. The release
// lives in a private GitHub repository: this server holds the read-only token
// and hands out the short-lived links GitHub signs.
package updates

import (
	"context"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"sync"
	"time"
)

// ErrNone is an answer, not a failure: there is nothing to download now.
var ErrNone = errors.New("no update published")

const (
	manifestFile = "update.json"
	manifestMax  = 64 << 10
	// GitHub's links live for minutes; a game that outlives one asks again.
	keep = time.Minute
)

// Pack is one platform's game pack of the published build.
type Pack struct {
	File   string `json:"file"`
	Size   int64  `json:"size"`
	SHA256 string `json:"sha256"`
}

// Manifest is update.json, written by tools/export_game.sh.
type Manifest struct {
	Version   string          `json:"version"`
	Build     int             `json:"build"`
	Engine    string          `json:"engine"`
	Platforms map[string]Pack `json:"platforms"`
}

// Update is what the game receives.
type Update struct {
	Version string `json:"version"`
	Build   int    `json:"build"`
	Engine  string `json:"engine"`
	Size    int64  `json:"size"`
	SHA256  string `json:"sha256"`
	URL     string `json:"url"`
}

type cached struct {
	update Update
	until  time.Time
}

// Source reads the release Tag of Repo ("owner/name").
type Source struct {
	Repo  string
	Tag   string
	Token string
	API   string // https://api.github.com, replaced in tests
	Now   func() time.Time
	mu    sync.Mutex
	kept  map[string]cached
}

// New answers nil without a repository or a token: updates are then off.
func New(repo, token string) *Source {
	if repo == "" || token == "" {
		return nil
	}
	return &Source{Repo: repo, Tag: "latest", Token: token, API: "https://api.github.com", Now: time.Now}
}

type asset struct {
	Name string `json:"name"`
	Size int64  `json:"size"`
	URL  string `json:"url"`
}

// Latest is the published pack of "macos" or "windows".
func (s *Source) Latest(ctx context.Context, platform string) (Update, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if known, ok := s.kept[platform]; ok && s.Now().Before(known.until) {
		return known.update, nil
	}
	assets, err := s.assets(ctx)
	if err != nil {
		return Update{}, err
	}
	manifest, err := s.manifest(ctx, assets)
	if err != nil {
		return Update{}, err
	}
	pack, ok := manifest.Platforms[platform]
	file, there := assets[pack.File]
	// While a release is being replaced its files do not match yet.
	if !ok || !there || file.Size != pack.Size {
		return Update{}, ErrNone
	}
	link, err := s.link(ctx, file)
	if err != nil {
		return Update{}, err
	}
	update := Update{manifest.Version, manifest.Build, manifest.Engine, pack.Size, pack.SHA256, link}
	if s.kept == nil {
		s.kept = map[string]cached{}
	}
	s.kept[platform] = cached{update, s.Now().Add(keep)}
	return update, nil
}

func (s *Source) assets(ctx context.Context) (map[string]asset, error) {
	body, err := s.read(ctx, fmt.Sprintf("%s/repos/%s/releases/tags/%s", s.API, s.Repo, s.Tag), "application/vnd.github+json", 4<<20)
	if err != nil {
		return nil, err
	}
	var release struct {
		Assets []asset `json:"assets"`
	}
	if err := json.Unmarshal(body, &release); err != nil {
		return nil, fmt.Errorf("release of %s: %w", s.Tag, err)
	}
	out := map[string]asset{}
	for _, file := range release.Assets {
		out[file.Name] = file
	}
	return out, nil
}

func (s *Source) manifest(ctx context.Context, assets map[string]asset) (Manifest, error) {
	var out Manifest
	file, ok := assets[manifestFile]
	if !ok {
		return out, ErrNone
	}
	body, err := s.read(ctx, file.URL, "application/octet-stream", manifestMax)
	if err != nil {
		return out, err
	}
	if err := json.Unmarshal(body, &out); err != nil {
		return out, fmt.Errorf("%s: %w", manifestFile, err)
	}
	return out, nil
}

func (s *Source) request(ctx context.Context, url, accept string) (*http.Request, error) {
	r, err := http.NewRequestWithContext(ctx, http.MethodGet, url, nil)
	if err != nil {
		return nil, err
	}
	r.Header.Set("Accept", accept)
	r.Header.Set("Authorization", "Bearer "+s.Token)
	return r, nil
}

func (s *Source) read(ctx context.Context, url, accept string, most int64) ([]byte, error) {
	r, err := s.request(ctx, url, accept)
	if err != nil {
		return nil, err
	}
	// Go drops the Authorization header when a redirect leaves the host.
	answer, err := (&http.Client{Timeout: 15 * time.Second}).Do(r)
	if err != nil {
		return nil, errors.New("GitHub did not answer")
	}
	defer answer.Body.Close()
	if answer.StatusCode == http.StatusNotFound {
		return nil, ErrNone
	}
	if answer.StatusCode != http.StatusOK {
		return nil, fmt.Errorf("GitHub answered %d, expected 200", answer.StatusCode)
	}
	return io.ReadAll(io.LimitReader(answer.Body, most))
}

// link is where GitHub redirects the download to: an address anyone can read for minutes.
func (s *Source) link(ctx context.Context, file asset) (string, error) {
	r, err := s.request(ctx, file.URL, "application/octet-stream")
	if err != nil {
		return "", err
	}
	client := &http.Client{Timeout: 15 * time.Second, CheckRedirect: func(*http.Request, []*http.Request) error { return http.ErrUseLastResponse }}
	answer, err := client.Do(r)
	if err != nil {
		return "", errors.New("GitHub did not answer")
	}
	defer answer.Body.Close()
	if link := answer.Header.Get("Location"); answer.StatusCode == http.StatusFound && link != "" {
		return link, nil
	}
	return "", fmt.Errorf("GitHub answered %d to a download, expected a redirect", answer.StatusCode)
}

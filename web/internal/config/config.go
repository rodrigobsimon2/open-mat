// Package config reads the server settings from the environment (plan v4, section 2).
package config

import (
	"fmt"
	"os"
	"strings"
)

type Config struct {
	PublicBaseURL  string
	SupabaseURL    string
	PublishableKey string
	SecretKey      string
	DatabaseURL    string
	PairHMACKey    []byte
	MeshVersion    string
	ConsentVersion string
	TermsVersion   string
	Port           string
	UpdateRepo     string // owner/name of the private repository with the releases
	UpdateToken    string // read-only; updates are off without it
	UpdateKey      string // what an exported game shows to ask for updates
	DemoCode       string // the demo sends no e-mail: the pages show this code
}

// Load returns the settings, naming every missing variable.
// Example: cfg, err := config.Load(os.Getenv)
func Load(get func(string) string) (Config, error) {
	if get == nil {
		get = os.Getenv
	}
	var missing []string
	need := func(name string) string {
		value := strings.TrimSpace(get(name))
		if value == "" {
			missing = append(missing, name)
		}
		return value
	}
	or := func(name, fallback string) string {
		if value := strings.TrimSpace(get(name)); value != "" {
			return value
		}
		return fallback
	}
	cfg := Config{
		PublicBaseURL:  strings.TrimRight(need("PUBLIC_BASE_URL"), "/"),
		SupabaseURL:    strings.TrimRight(need("SUPABASE_URL"), "/"),
		PublishableKey: need("SUPABASE_PUBLISHABLE_KEY"),
		SecretKey:      need("SUPABASE_SECRET_KEY"),
		DatabaseURL:    need("DATABASE_URL"),
		PairHMACKey:    []byte(need("PAIR_HMAC_KEY")),
		MeshVersion:    need("MESH_VERSION"),
		ConsentVersion: or("CONSENT_VERSION", "2026-12-14"),
		TermsVersion:   or("TERMS_VERSION", "2026-12-14"),
		Port:           or("PORT", "8080"),
		UpdateRepo:     or("UPDATE_REPO", ""),
		UpdateToken:    or("UPDATE_TOKEN", ""),
		UpdateKey:      or("UPDATE_KEY", ""),
	}
	if len(missing) > 0 {
		return Config{}, fmt.Errorf("missing environment variables: %s", strings.Join(missing, ", "))
	}
	if len(cfg.PairHMACKey) < 32 {
		return Config{}, fmt.Errorf("PAIR_HMAC_KEY has %d bytes, expected at least 32 random bytes", len(cfg.PairHMACKey))
	}
	return cfg, nil
}

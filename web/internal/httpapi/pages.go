package httpapi

import (
	"html/template"
	"io/fs"
	"log"
	"net/http"
	"net/url"
	"strings"

	"openmat/web/internal/config"
	"openmat/web/ui"
)

type pages struct {
	views  *template.Template
	static fs.FS
}

func loadPages() (*pages, error) {
	views, err := template.ParseFS(ui.Files, "templates/*.html")
	if err != nil {
		return nil, err
	}
	static, err := fs.Sub(ui.Files, "dist")
	if err != nil {
		return nil, err
	}
	return &pages{views: views, static: static}, nil
}

func (p *pages) register(mux *http.ServeMux, cfg config.Config) {
	view := func(flow, title string) http.HandlerFunc {
		return func(w http.ResponseWriter, _ *http.Request) {
			w.Header().Set("Cache-Control", "no-store")
			w.Header().Set("Content-Type", "text/html; charset=utf-8")
			err := p.views.ExecuteTemplate(w, "page.html", map[string]string{
				"Flow": flow, "Title": title, "SupabaseURL": cfg.SupabaseURL, "Key": cfg.PublishableKey, "DemoCode": cfg.DemoCode})
			if err != nil {
				log.Printf("page %s: %v", flow, err)
			}
		}
	}
	mux.HandleFunc("GET /conta", view("conta", "Vincular ao jogo"))
	mux.HandleFunc("GET /face", view("face", "Face Scan"))
	mux.HandleFunc("GET /{$}", view("conta", "Vincular ao jogo"))
	files := http.FileServerFS(p.static)
	mux.HandleFunc("GET /static/", func(w http.ResponseWriter, r *http.Request) {
		name := strings.TrimPrefix(r.URL.Path, "/static/")
		if name == "" || strings.HasSuffix(name, "/") {
			http.NotFound(w, r)
			return
		}
		if strings.HasSuffix(name, ".wasm") {
			w.Header().Set("Content-Type", "application/wasm")
		}
		// Names under vendor/ carry the package version: they never change.
		if strings.HasPrefix(name, "vendor/") {
			w.Header().Set("Cache-Control", "public, max-age=31536000, immutable")
		} else {
			w.Header().Set("Cache-Control", "no-cache")
		}
		http.StripPrefix("/static/", files).ServeHTTP(w, r)
	})
	// The service worker has to live at the root to control both pages.
	mux.HandleFunc("GET /sw.js", func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Cache-Control", "no-cache")
		http.ServeFileFS(w, r, p.static, "sw.js")
	})
}

// headers locks the pages to their own files, the camera and Supabase.
func headers(next http.Handler, cfg config.Config) http.Handler {
	connect := "'self'"
	if remote, err := url.Parse(cfg.SupabaseURL); err == nil && remote.Host != "" {
		connect += " " + remote.Scheme + "://" + remote.Host
	}
	policy := "default-src 'self'; script-src 'self' 'wasm-unsafe-eval'; worker-src 'self' blob:; " +
		"img-src 'self' blob: data:; media-src 'self' blob:; style-src 'self'; font-src 'self'; " +
		"connect-src " + connect + "; frame-ancestors 'none'; base-uri 'none'; form-action 'self'"
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		h := w.Header()
		h.Set("Content-Security-Policy", policy)
		h.Set("Referrer-Policy", "no-referrer")
		h.Set("Permissions-Policy", "camera=(self), microphone=()")
		h.Set("X-Content-Type-Options", "nosniff")
		next.ServeHTTP(w, r)
	})
}

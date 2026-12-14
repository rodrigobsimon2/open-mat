package main

import (
	"context"
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/x509"
	"crypto/x509/pkix"
	"encoding/pem"
	"html/template"
	"log"
	"math/big"
	"net"
	"net/http"
	"net/http/httptest"
	"os"
	"path/filepath"
	"strings"
	"time"

	"openmat/web/internal/cleanup"
	"openmat/web/internal/config"
	"openmat/web/internal/httpapi"
	"openmat/web/internal/mock"
)

// localAddress is this machine's address on the network.
func localAddress() string {
	connection, err := net.Dial("udp", "192.0.2.1:9")
	if err != nil {
		return "localhost"
	}
	defer connection.Close()
	return connection.LocalAddr().(*net.UDPAddr).IP.String()
}

// selfSigned writes a one-day certificate so the phone can open the camera.
func selfSigned(hosts ...string) (string, string, error) {
	key, err := ecdsa.GenerateKey(elliptic.P256(), rand.Reader)
	if err != nil {
		return "", "", err
	}
	template := x509.Certificate{SerialNumber: big.NewInt(time.Now().UnixNano()),
		Subject: pkix.Name{CommonName: "Open Mat demo"}, NotBefore: time.Now().Add(-time.Hour),
		NotAfter: time.Now().Add(24 * time.Hour), KeyUsage: x509.KeyUsageDigitalSignature,
		ExtKeyUsage: []x509.ExtKeyUsage{x509.ExtKeyUsageServerAuth}}
	for _, host := range hosts {
		if ip := net.ParseIP(host); ip != nil {
			template.IPAddresses = append(template.IPAddresses, ip)
		} else {
			template.DNSNames = append(template.DNSNames, host)
		}
	}
	der, err := x509.CreateCertificate(rand.Reader, &template, &template, &key.PublicKey, key)
	if err != nil {
		return "", "", err
	}
	private, err := x509.MarshalECPrivateKey(key)
	if err != nil {
		return "", "", err
	}
	folder, err := os.MkdirTemp("", "openmat-demo-")
	if err != nil {
		return "", "", err
	}
	certificate, keyFile := filepath.Join(folder, "cert.pem"), filepath.Join(folder, "key.pem")
	err = os.WriteFile(certificate, pem.EncodeToMemory(&pem.Block{Type: "CERTIFICATE", Bytes: der}), 0o600)
	if err == nil {
		err = os.WriteFile(keyFile, pem.EncodeToMemory(&pem.Block{Type: "EC PRIVATE KEY", Bytes: private}), 0o600)
	}
	return certificate, keyFile, err
}

var computer = template.Must(template.New("computer").Parse(`<!DOCTYPE html><html lang="pt-BR"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1"><title>Computador de teste | Open Mat</title>
<link rel="stylesheet" href="/static/app.css"></head><body><header class="bar"><span class="brand">Open Mat</span>
<span class="stage">Computador de teste</span></header><main><h1>{{.Title}}</h1>
<p>Demonstração em memória. Qualquer e-mail entra com o código {{.Code}}.</p>
<img src="data:image/png;base64,{{.QR}}" width="320" height="320" alt="QR para o celular">
<p class="screen-id">{{.ScreenID}}</p>{{if .Manual}}<p>Código manual: <strong>{{.Manual}}</strong></p>{{end}}
<p><a class="button primary" href="{{.Link}}">Abrir neste aparelho</a></p>
<p><a class="button" href="/demo">Novo QR de conta</a></p><p><a class="button" href="/demo/scan">QR de Face Scan</a></p>
</main></body></html>`))

// demo runs the service on the mock: memory database, mock Supabase, a fake computer
// at /demo. With `real` the queued captures go through the Python processor;
// without it they finish empty. `game` is a plain HTTP address for the game on
// this computer, which refuses the self-signed certificate the phone accepts.
func demo(ctx context.Context, address, public, game string, plain bool, real *processor) error {
	_, port, err := net.SplitHostPort(address)
	if err != nil {
		return err
	}
	scheme := "https"
	if plain {
		scheme = "http"
	}
	if public == "" {
		public = scheme + "://" + net.JoinHostPort(localAddress(), port)
	}
	public = strings.TrimRight(public, "/")
	cfg := config.Config{PublicBaseURL: public, SupabaseURL: public, PublishableKey: "demo-publishable",
		PairHMACKey: []byte("demo-key-demo-key-demo-key-demo-key"), MeshVersion: "demo",
		ConsentVersion: "2026-12-14", TermsVersion: "2026-12-14"}
	if real != nil {
		if cfg.MeshVersion, err = real.version(); err != nil {
			return err
		}
	}
	db, backend := mock.NewStore(), mock.NewDemoBackend()
	server, err := httpapi.New(cfg, db, backend)
	if err != nil {
		return err
	}
	api := server.Handler()
	fake := &fakeGame{api: api}
	root := http.NewServeMux()
	root.Handle("/auth/", backend.Supabase)
	root.Handle("/storage/", backend.Supabase)
	root.HandleFunc("GET /demo", fake.account)
	root.HandleFunc("GET /demo/scan", fake.scan)
	root.Handle("/", api)
	go work(ctx, db, backend, real)
	if game != "" {
		go func() {
			if err := run(ctx, httpServer(game, root), "", ""); err != nil {
				log.Printf("demo: endereço do jogo: %v", err)
			}
		}()
		log.Printf("demo: no jogo use OPENMAT_SERVER=http://%s", game)
	}
	var certificate, key string
	if !plain {
		if certificate, key, err = selfSigned("localhost", "127.0.0.1", localAddress()); err != nil {
			return err
		}
		defer os.RemoveAll(filepath.Dir(certificate))
	}
	log.Printf("demo: abra %s/demo (certificado próprio: aceite o aviso no navegador)", public)
	return run(ctx, httpServer(address, root), certificate, key)
}

// work stands in for the processor and the cleanup cron.
func work(ctx context.Context, db *mock.Store, backend *mock.DemoBackend, real *processor) {
	for {
		select {
		case <-ctx.Done():
			return
		case <-time.After(8 * time.Second):
		}
		if real == nil {
			db.ProcessQueued(backend.Supabase)
		} else {
			db.ProcessWith(backend.Supabase, real.build)
		}
		if _, err := cleanup.Run(ctx, db, backend); err != nil {
			log.Printf("demo cleanup: %v", err)
		}
	}
}

// call runs one API request in process, as the game would over the network.
func call(api http.Handler, method, path, body string, headers map[string]string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, path, strings.NewReader(body))
	for name, value := range headers {
		request.Header.Set(name, value)
	}
	response := httptest.NewRecorder()
	api.ServeHTTP(response, request)
	return response
}

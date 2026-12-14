// openmat serves the Face Scan pages and API. Commands:
//
//	openmat serve     production: Postgres and Supabase from the environment
//	openmat cleanup   one pass of expiry and file removal (Railway cron)
//	openmat demo      everything in memory, to try the flow without accounts
package main

import (
	"context"
	"errors"
	"flag"
	"log"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"

	"openmat/web/internal/cleanup"
	"openmat/web/internal/config"
	"openmat/web/internal/httpapi"
	"openmat/web/internal/postgres"
	"openmat/web/internal/supabase"
)

func main() {
	command := "serve"
	if len(os.Args) > 1 {
		command = os.Args[1]
	}
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt, syscall.SIGTERM)
	defer stop()
	var err error
	switch command {
	case "serve":
		err = serve(ctx)
	case "cleanup":
		err = clean(ctx)
	case "demo":
		flags := flag.NewFlagSet("demo", flag.ExitOnError)
		address := flags.String("addr", ":8443", "listen address")
		public := flags.String("url", "", "address the phone opens (default: this machine on the network)")
		plain := flags.Bool("http", false, "serve without TLS (the camera only opens on localhost)")
		game := flags.String("game", "", "also serve plain HTTP here for the game, such as 127.0.0.1:8765")
		keep := flags.String("certs", "", "folder that keeps the certificate, so a phone accepts it only once")
		mesh := flags.String("mesh", "", "folder of the exported head with anchors.npz: runs the real processor")
		python := flags.String("python", "python3", "Python of the processor's environment")
		script := flags.String("processor", "../processor/pipeline.py", "the processor")
		skin := flags.String("skin", "../godot/assets/humans/textures/skin_young_caucasian_male.png", "base skin")
		flags.Parse(os.Args[2:])
		var real *processor
		if *mesh != "" {
			real = &processor{python: *python, script: *script, mesh: *mesh, skin: *skin}
		}
		err = demo(ctx, *address, *public, *game, *keep, *plain, real)
	default:
		err = errors.New("usage: openmat serve|cleanup|demo, got " + command)
	}
	if err != nil {
		log.Fatal(err)
	}
}

func connect(ctx context.Context) (config.Config, *postgres.Store, *supabase.Client, error) {
	cfg, err := config.Load(os.Getenv)
	if err != nil {
		return cfg, nil, nil, err
	}
	db, err := postgres.Open(ctx, cfg.DatabaseURL)
	return cfg, db, supabase.New(cfg.SupabaseURL, cfg.PublishableKey, cfg.SecretKey), err
}

func serve(ctx context.Context) error {
	cfg, db, backend, err := connect(ctx)
	if err != nil {
		return err
	}
	defer db.Close()
	server, err := httpapi.New(cfg, db, backend)
	if err != nil {
		return err
	}
	return run(ctx, httpServer("0.0.0.0:"+cfg.Port, server.Handler()), "", "")
}

func clean(ctx context.Context) error {
	_, db, backend, err := connect(ctx)
	if err != nil {
		return err
	}
	defer db.Close()
	ctx, cancel := context.WithTimeout(ctx, 4*time.Minute)
	defer cancel()
	report, err := cleanup.Run(ctx, db, backend)
	log.Printf("cleanup: %d purged, %d deleted, %d accounts, %d pending", report.Purged, report.Deleted, report.Accounts, report.Pending)
	return err
}

func httpServer(address string, handler http.Handler) *http.Server {
	return &http.Server{Addr: address, Handler: handler, ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout: 30 * time.Second, WriteTimeout: 60 * time.Second, IdleTimeout: 2 * time.Minute,
		MaxHeaderBytes: 16 << 10}
}

// run serves until the context ends, then waits for requests in flight.
func run(ctx context.Context, server *http.Server, certificate, key string) error {
	failed := make(chan error, 1)
	go func() {
		if certificate != "" {
			failed <- server.ListenAndServeTLS(certificate, key)
			return
		}
		failed <- server.ListenAndServe()
	}()
	select {
	case err := <-failed:
		return err
	case <-ctx.Done():
		closing, cancel := context.WithTimeout(context.Background(), 10*time.Second)
		defer cancel()
		return server.Shutdown(closing)
	}
}

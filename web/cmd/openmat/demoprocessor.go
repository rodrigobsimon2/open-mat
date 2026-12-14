package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"log"
	"os"
	"os/exec"
	"path/filepath"
	"strings"

	"openmat/web/internal/mock"
)

// processor is processor/pipeline.py run on this computer for the demo.
type processor struct {
	python, script, mesh, skin string
}

// version is the mesh the anchors were made for: the only one the demo accepts.
func (p processor) version() (string, error) {
	raw, err := os.ReadFile(filepath.Join(p.mesh, "mesh.json"))
	if err != nil {
		return "", err
	}
	var meta struct {
		Version string `json:"mesh_version"`
	}
	if err := json.Unmarshal(raw, &meta); err != nil || meta.Version == "" {
		return "", fmt.Errorf("%s/mesh.json has no mesh_version", p.mesh)
	}
	return meta.Version, nil
}

// build writes the photos to a folder of their own, runs the pipeline and reads
// what it published. It takes minutes.
func (p processor) build(id string, photos map[string][]byte) (map[string][]byte, string) {
	folder, err := os.MkdirTemp("", "openmat-face-")
	if err != nil {
		return nil, "PROCESSING_FAILED"
	}
	defer os.RemoveAll(folder)
	in, out := filepath.Join(folder, "in"), filepath.Join(folder, "out")
	if err := os.Mkdir(in, 0o700); err != nil {
		return nil, "PROCESSING_FAILED"
	}
	for name, body := range photos {
		if err := os.WriteFile(filepath.Join(in, filepath.Base(name)), body, 0o600); err != nil {
			return nil, "PROCESSING_FAILED"
		}
	}
	log.Printf("demo: processando %d fotos (leva alguns minutos)", len(photos))
	command := exec.Command(p.python, p.script, p.mesh, in, p.skin, out, id)
	command.Stderr = os.Stderr
	said, err := command.Output()
	if err != nil {
		return nil, failure(err, string(said))
	}
	log.Printf("demo: pronto: %s", strings.TrimSpace(string(said)))
	return readFolder(out)
}

// failure is the pipeline's scan code (exit 3), or a generic one.
func failure(err error, said string) string {
	var exit *exec.ExitError
	if errors.As(err, &exit) && exit.ExitCode() == 3 {
		lines := strings.Split(strings.TrimSpace(said), "\n")
		return lines[len(lines)-1]
	}
	log.Printf("demo: processor: %v", err)
	return "PROCESSING_FAILED"
}

func readFolder(folder string) (map[string][]byte, string) {
	entries, err := os.ReadDir(folder)
	if err != nil {
		return nil, "PROCESSING_FAILED"
	}
	files := map[string][]byte{}
	for _, entry := range entries {
		body, err := os.ReadFile(filepath.Join(folder, entry.Name()))
		if err != nil {
			return nil, "PROCESSING_FAILED"
		}
		files[entry.Name()] = body
	}
	return files, ""
}

var _ mock.Build = processor{}.build

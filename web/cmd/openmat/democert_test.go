package main

import (
	"os"
	"testing"
)

func TestKeptCertificateIsReusedUntilTheAddressChanges(t *testing.T) {
	folder := t.TempDir()
	read := func(hosts ...string) string {
		certificate, _, err := certificateFor(folder, hosts...)
		if err != nil {
			t.Fatal(err)
		}
		raw, err := os.ReadFile(certificate)
		if err != nil {
			t.Fatal(err)
		}
		return string(raw)
	}
	first := read("localhost", "192.168.1.70")
	if read("localhost", "192.168.1.70") != first {
		t.Fatal("certificate changed between runs")
	}
	if read("localhost", "192.168.1.71") == first {
		t.Fatal("old certificate kept for a new address")
	}
}

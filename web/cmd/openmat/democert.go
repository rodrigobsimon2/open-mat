package main

import (
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/tls"
	"crypto/x509"
	"crypto/x509/pkix"
	"encoding/pem"
	"math/big"
	"net"
	"os"
	"path/filepath"
	"time"
)

// certificateFor returns a self-signed certificate for the hosts. In a kept
// folder it is reused while it is still good for them, so a phone that accepted
// it once is not asked again; a new network address makes a new one.
func certificateFor(folder string, hosts ...string) (string, string, error) {
	var err error
	if folder == "" {
		folder, err = os.MkdirTemp("", "openmat-demo-")
	} else {
		err = os.MkdirAll(folder, 0o700)
	}
	if err != nil {
		return "", "", err
	}
	certificate, key := filepath.Join(folder, "cert.pem"), filepath.Join(folder, "key.pem")
	if covers(certificate, key, hosts) {
		return certificate, key, nil
	}
	return certificate, key, selfSigned(certificate, key, hosts)
}

func covers(certificate, key string, hosts []string) bool {
	pair, err := tls.LoadX509KeyPair(certificate, key)
	if err != nil {
		return false
	}
	parsed, err := x509.ParseCertificate(pair.Certificate[0])
	if err != nil || time.Now().Add(24*time.Hour).After(parsed.NotAfter) {
		return false
	}
	for _, host := range hosts {
		if parsed.VerifyHostname(host) != nil {
			return false
		}
	}
	return true
}

// selfSigned writes a one-year certificate so the phone can open the camera.
func selfSigned(certificate, keyFile string, hosts []string) error {
	key, err := ecdsa.GenerateKey(elliptic.P256(), rand.Reader)
	if err != nil {
		return err
	}
	template := x509.Certificate{SerialNumber: big.NewInt(time.Now().UnixNano()),
		Subject: pkix.Name{CommonName: "Open Mat demo"}, NotBefore: time.Now().Add(-time.Hour),
		NotAfter: time.Now().AddDate(1, 0, 0), KeyUsage: x509.KeyUsageDigitalSignature,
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
		return err
	}
	private, err := x509.MarshalECPrivateKey(key)
	if err != nil {
		return err
	}
	if err := os.WriteFile(certificate, pem.EncodeToMemory(&pem.Block{Type: "CERTIFICATE", Bytes: der}), 0o600); err != nil {
		return err
	}
	return os.WriteFile(keyFile, pem.EncodeToMemory(&pem.Block{Type: "EC PRIVATE KEY", Bytes: private}), 0o600)
}

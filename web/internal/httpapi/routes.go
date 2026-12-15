package httpapi

import "net/http"

// Handler is the whole service: pages, static files and API.
func (s *Server) Handler() http.Handler {
	mux := http.NewServeMux()
	for pattern, next := range map[string]handler{
		"POST /devices/start":           s.startAccount,
		"POST /devices/resolve":         s.resolveAccount,
		"POST /devices/link":            s.linkDevice,
		"GET /devices":                  s.devices,
		"POST /devices/{id}/renew":      s.renewDevice,
		"POST /devices/{id}/revoke":     s.revokeDevice,
		"GET /pairing/{id}":             s.pollPairing,
		"DELETE /pairing/{id}":          s.cancelPairing,
		"POST /scan-sessions":           s.startScan,
		"POST /scan-sessions/resolve":   s.resolveScan,
		"POST /captures":                s.createCapture,
		"GET /captures/{id}":            s.captureStatus,
		"DELETE /captures/{id}":         s.deleteCapture,
		"GET /captures/{id}/received":   s.received,
		"POST /captures/{id}/finalize":  s.finalize,
		"GET /captures/{id}/result":     s.result,
		"POST /fighters":                s.putFighter,
		"GET /fighters":                 s.fighters,
		"GET /fighters/{id}/captures":   s.fighterCaptures,
		"GET /fighters/{id}/appearance": s.appearance,
		"PUT /fighters/{id}/appearance": s.putAppearance,
		"DELETE /account":               s.deleteAccount,
		"GET /updates/{platform}":       s.update,
	} {
		mux.HandleFunc(pattern, s.json(next))
	}
	mux.HandleFunc("GET /healthz", func(w http.ResponseWriter, _ *http.Request) { w.Write([]byte("ok\n")) })
	s.pages.register(mux, s.Config)
	return headers(mux, s.Config)
}

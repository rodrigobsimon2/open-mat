package httpapi

import (
	"net"
	"net/http"
	"sync"
	"time"
)

// limiter counts attempts per key in a five minute window. One server
// instance runs in the pilot, so memory is enough.
type limiter struct {
	mu   sync.Mutex
	now  func() time.Time
	seen map[string][]time.Time
}

const window = 5 * time.Minute

func newLimiter(now func() time.Time) *limiter {
	return &limiter{now: now, seen: map[string][]time.Time{}}
}

func (l *limiter) allow(key string, max int) bool {
	l.mu.Lock()
	defer l.mu.Unlock()
	cutoff := l.now().Add(-window)
	kept := l.seen[key][:0]
	for _, at := range l.seen[key] {
		if at.After(cutoff) {
			kept = append(kept, at)
		}
	}
	if len(kept) >= max {
		l.seen[key] = kept
		return false
	}
	l.seen[key] = append(kept, l.now())
	if len(l.seen) > 10000 {
		l.seen = map[string][]time.Time{}
	}
	return true
}

// origin is the address Railway's proxy saw.
func origin(r *http.Request) string {
	if real := r.Header.Get("X-Real-IP"); real != "" {
		return real
	}
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil {
		return r.RemoteAddr
	}
	return host
}

// Package supabase is the small part of Supabase the server calls: who a JWT
// belongs to, and the Storage and account administration behind the secret key.
package supabase

import (
	"bytes"
	"context"
	"encoding/json"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"strings"
	"time"
)

type User struct {
	ID    string `json:"id"`
	Email string `json:"email"`
}

type Object struct {
	Name string
	Size int64
	Mime string
}

type Client struct {
	URL, PublishableKey, SecretKey string
	HTTP                           *http.Client
}

func New(baseURL, publishable, secret string) *Client {
	return &Client{URL: baseURL, PublishableKey: publishable, SecretKey: secret,
		HTTP: &http.Client{Timeout: 15 * time.Second}}
}

func (c *Client) call(ctx context.Context, method, path, key, bearer string, body any, out any) error {
	var reader io.Reader
	if body != nil {
		encoded, err := json.Marshal(body)
		if err != nil {
			return err
		}
		reader = bytes.NewReader(encoded)
	}
	req, err := http.NewRequestWithContext(ctx, method, c.URL+path, reader)
	if err != nil {
		return err
	}
	req.Header.Set("apikey", key)
	req.Header.Set("Authorization", "Bearer "+bearer)
	req.Header.Set("Content-Type", "application/json")
	res, err := c.HTTP.Do(req)
	if err != nil {
		return err
	}
	defer res.Body.Close()
	if res.StatusCode >= 300 {
		return fmt.Errorf("supabase %s %s: status %d", method, path, res.StatusCode)
	}
	switch target := out.(type) {
	case nil:
		return nil
	case *[]byte:
		*target, err = io.ReadAll(io.LimitReader(res.Body, 1<<20))
		return err
	default:
		return json.NewDecoder(io.LimitReader(res.Body, 4<<20)).Decode(out)
	}
}

// User asks Auth who the token belongs to.
func (c *Client) User(ctx context.Context, jwt string) (User, error) {
	var user User
	err := c.call(ctx, http.MethodGet, "/auth/v1/user", c.PublishableKey, jwt, nil, &user)
	if err == nil && user.ID == "" {
		err = fmt.Errorf("supabase: token without a user")
	}
	return user, err
}

func (c *Client) DeleteUser(ctx context.Context, id string) error {
	return c.call(ctx, http.MethodDelete, "/auth/v1/admin/users/"+url.PathEscape(id), c.SecretKey, c.SecretKey, nil, nil)
}

// List returns every object under prefix, folders included recursively.
func (c *Client) List(ctx context.Context, bucket, prefix string) ([]Object, error) {
	var rows []struct {
		Name     string  `json:"name"`
		ID       *string `json:"id"`
		Metadata struct {
			Size     int64  `json:"size"`
			Mimetype string `json:"mimetype"`
		} `json:"metadata"`
	}
	prefix = strings.TrimSuffix(prefix, "/")
	body := map[string]any{"prefix": prefix, "limit": 200}
	err := c.call(ctx, http.MethodPost, "/storage/v1/object/list/"+bucket, c.SecretKey, c.SecretKey, body, &rows)
	if err != nil {
		return nil, err
	}
	out := []Object{}
	for _, row := range rows {
		name := prefix + "/" + row.Name
		if row.ID == nil {
			inner, err := c.List(ctx, bucket, name)
			if err != nil {
				return nil, err
			}
			out = append(out, inner...)
			continue
		}
		out = append(out, Object{Name: name, Size: row.Metadata.Size, Mime: row.Metadata.Mimetype})
	}
	return out, nil
}

func (c *Client) Remove(ctx context.Context, bucket string, names []string) error {
	if len(names) == 0 {
		return nil
	}
	return c.call(ctx, http.MethodDelete, "/storage/v1/object/"+bucket, c.SecretKey, c.SecretKey,
		map[string]any{"prefixes": names}, nil)
}

func (c *Client) Download(ctx context.Context, bucket, name string) ([]byte, error) {
	var raw []byte
	err := c.call(ctx, http.MethodGet, "/storage/v1/object/"+bucket+"/"+name, c.SecretKey, c.SecretKey, nil, &raw)
	return raw, err
}

// Sign returns a URL that reads one object for the given time.
func (c *Client) Sign(ctx context.Context, bucket, name string, life time.Duration) (string, error) {
	var out struct {
		SignedURL string `json:"signedURL"`
	}
	err := c.call(ctx, http.MethodPost, "/storage/v1/object/sign/"+bucket+"/"+name, c.SecretKey, c.SecretKey,
		map[string]any{"expiresIn": int(life.Seconds())}, &out)
	if err != nil {
		return "", err
	}
	return c.URL + "/storage/v1" + out.SignedURL, nil
}

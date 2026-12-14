package mock

import (
	"bytes"
	"net/http/httptest"
	"net/textproto"
	"testing"

	"mime/multipart"
)

func TestUploadWithAnUnnamedFilePart(t *testing.T) {
	var form bytes.Buffer
	writer := multipart.NewWriter(&form)
	writer.WriteField("cacheControl", "3600")
	part, _ := writer.CreatePart(textproto.MIMEHeader{
		"Content-Disposition": {`form-data; name=""; filename="blob"`}, "Content-Type": {"image/jpeg"}})
	part.Write([]byte("jpeg-bytes"))
	writer.Close()
	supabase := NewSupabase()
	request := httptest.NewRequest("POST", "/storage/v1/object/face-input/u/c/00.jpg", &form)
	request.Header.Set("Content-Type", writer.FormDataContentType())
	response := httptest.NewRecorder()
	supabase.ServeHTTP(response, request)
	stored := supabase.objects["face-input/u/c/00.jpg"]
	if response.Code != 200 || string(stored.body) != "jpeg-bytes" || stored.mime != "image/jpeg" {
		t.Fatalf("status %d, stored %q %q", response.Code, stored.body, stored.mime)
	}
}

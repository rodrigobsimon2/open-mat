"""The queue and the files of one Supabase project, with the secret key (plan v4,
section 4). Only the standard library: PostgREST and Storage."""

import json
import urllib.parse
import urllib.request

CAPTURES = "/rest/v1/face_captures"


class SupabaseJobs:
    def __init__(self, url, secret, opener=urllib.request.urlopen):
        self.url, self.secret, self.opener = url.rstrip("/"), secret, opener

    def call(self, method, path, body=None, headers=None):
        data = body if isinstance(body, bytes) or body is None else json.dumps(body).encode()
        request = urllib.request.Request(self.url + path, data=data, method=method, headers={
            "apikey": self.secret, "Authorization": f"Bearer {self.secret}",
            "Content-Type": "application/json", **(headers or {})})
        with self.opener(request, timeout=60) as response:
            return response.read()

    def rows(self, method, path, body=None):
        return json.loads(self.call(method, path, body, {"Prefer": "return=representation"}) or b"[]")

    def claim(self):
        found = self.rows("POST", "/rest/v1/rpc/claim_face", {})
        return found[0] if found else None

    def change(self, job, fields):
        """Updates the job only while this attempt still holds it."""
        where = urllib.parse.urlencode({
            "id": f"eq.{job['id']}", "run_id": f"eq.{job['run_id']}",
            "status": "eq.processing", "lease_until": "gt.now()"})
        return bool(self.rows("PATCH", f"{CAPTURES}?{where}", fields))

    def finish(self, job):
        answer = self.call("POST", "/rest/v1/rpc/finish_face", {"job": job["id"], "attempt": job["run_id"]})
        return json.loads(answer) is True

    def result_path(self, job):
        found = self.rows("GET", f"{CAPTURES}?id=eq.{job['id']}&select=result_path")
        return found[0]["result_path"] if found else None

    def download(self, bucket, path):
        return self.call("GET", f"/storage/v1/object/{bucket}/{path}")

    def upload(self, path, data, mime):
        self.call("POST", f"/storage/v1/object/face-output/{path}", data,
                  {"Content-Type": mime, "x-upsert": "true"})

    def remove(self, paths):
        self.call("DELETE", "/storage/v1/object/face-output", {"prefixes": paths})

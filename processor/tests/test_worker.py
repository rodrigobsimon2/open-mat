import hashlib
import unittest

import context  # noqa: F401
import pipeline
import worker


class FakeJobs:
    def __init__(self, count=21, finishes=True):
        photo = b"photo"
        self.job = {"id": "cap", "owner_id": "own", "run_id": "run", "attempts": 1,
                    "purge_at": "2099-01-01T00:00:00+00:00",
                    "input_manifest": {"schema": 2, "items": [{"index": i, "bytes": len(photo)} for i in range(count)]}}
        self.files = {f"face-input/own/cap/{i:02d}.jpg": photo for i in range(count)}
        self.changes, self.uploaded, self.removed, self.finishes = [], [], [], finishes

    def claim(self):
        job, self.job = self.job, None
        return job

    def change(self, job, fields):
        self.changes.append(fields)
        return True

    def download(self, bucket, path):
        return self.files[f"{bucket}/{path}"]

    def upload(self, path, data, mime):
        self.uploaded.append(path)
        self.files[f"face-output/{path}"] = data

    def finish(self, job):
        return self.finishes

    def remove(self, paths):
        self.removed = paths


def build(photos, scan_id):
    return {"face.json": b"{}", "face_albedo.webp": b"a"}, {}


class Worker(unittest.TestCase):
    def test_publishes_the_manifest_last_and_pins_hashes(self):
        jobs = FakeJobs()
        self.assertTrue(worker.process_one(jobs, build))
        self.assertEqual(jobs.uploaded[-1], "own/cap/run/face.json")
        pinned = jobs.changes[0]["input_manifest"]["items"][0]["sha256"]
        self.assertEqual(pinned, hashlib.sha256(b"photo").hexdigest())
        self.assertFalse(worker.process_one(jobs, build))

    def test_a_lost_attempt_removes_its_files(self):
        jobs = FakeJobs(finishes=False)
        worker.process_one(jobs, build)
        self.assertEqual(len(jobs.removed), 2)

    def test_a_scan_problem_is_final(self):
        jobs = FakeJobs(count=20)
        worker.process_one(jobs, build)
        self.assertEqual((jobs.changes[-1]["status"], jobs.changes[-1]["error_code"]), ("failed", "INVALID_MANIFEST"))

    def test_a_passing_fault_goes_back_to_the_queue(self):
        jobs = FakeJobs()

        def broken(photos, scan_id):
            raise OSError("storage away")

        worker.process_one(jobs, broken)
        self.assertEqual(jobs.changes[-1]["status"], "queued")
        with self.assertRaises(pipeline.ScanError):
            pipeline.open_photo(png())


def png():
    import io

    from PIL import Image

    buffer = io.BytesIO()
    Image.new("RGB", (2, 2)).save(buffer, "PNG")
    return buffer.getvalue()


if __name__ == "__main__":
    unittest.main()

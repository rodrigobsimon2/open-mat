"""Claims captures, builds their appearance and publishes it (plan v4, section 4).

    SUPABASE_URL=... SUPABASE_SECRET_KEY=... python worker.py <mesh dir> <base skin.png>
"""

import os

# The fit does many small matrix operations: several BLAS threads only fight.
os.environ.setdefault("OMP_NUM_THREADS", "1")
os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")

import datetime
import hashlib
import sys
import threading
import time

import pipeline
from supabase_jobs import SupabaseJobs

MAX_BYTES = 8 * 1024 * 1024
LEASE = datetime.timedelta(minutes=5)
MAX_ATTEMPTS = 3
MIME = {".bin": "application/octet-stream", ".webp": "image/webp", ".json": "application/json"}


def now():
    return datetime.datetime.now(datetime.timezone.utc)


def fetch_inputs(jobs, job):
    """The photos the manifest lists, checked, and their hashes pinned."""
    manifest = job["input_manifest"]
    photos = {}
    for item in manifest["items"]:
        index = item["index"]
        if not 0 <= index <= 25 or index in photos:
            raise pipeline.ScanError("INVALID_MANIFEST")
        data = jobs.download("face-input", f"{job['owner_id']}/{job['id']}/{index:02d}.jpg")
        digest = hashlib.sha256(data).hexdigest()
        if len(data) > MAX_BYTES or len(data) != item["bytes"] or item.get("sha256") not in (None, "", digest):
            raise pipeline.ScanError("INVALID_PHOTO")
        item["sha256"] = digest
        photos[index] = data
    if not set(range(21)) <= set(photos):
        raise pipeline.ScanError("INVALID_MANIFEST")
    jobs.change(job, {"input_manifest": manifest})
    return photos


def publish(jobs, job, files):
    """Uploads everything, face.json last, and finishes the attempt."""
    prefix = f"{job['owner_id']}/{job['id']}/{job['run_id']}"
    order = sorted(files, key=lambda name: name == "face.json")
    for name in order:
        jobs.upload(f"{prefix}/{name}", files[name], MIME[os.path.splitext(name)[1]])
        if jobs.download("face-output", f"{prefix}/{name}") != files[name]:
            raise OSError(f"{name} did not arrive whole")
    try:
        done = jobs.finish(job)
    except OSError:
        done = jobs.result_path(job) == f"{prefix}/face.json"
    if not done:
        # Cancelled or taken over: this attempt's files belong to nobody.
        jobs.remove([f"{prefix}/{name}" for name in order])
    return done


def fail(jobs, job, error):
    """A scan problem is final; anything else goes back to the queue."""
    final = isinstance(error, pipeline.ScanError) or job["attempts"] >= MAX_ATTEMPTS
    if not final:
        jobs.change(job, {"status": "queued", "lease_until": None})
        return
    code = str(error) if isinstance(error, pipeline.ScanError) else "PROCESSING_FAILED"
    stamp = now().isoformat()
    jobs.change(job, {"status": "failed", "error_code": code, "lease_until": None,
                      "finished_at": stamp, "purge_at": stamp})


def keep_lease(jobs, job, done):
    purge = datetime.datetime.fromisoformat(job["purge_at"])
    while not done.wait(60):
        try:
            if not jobs.change(job, {"lease_until": min(purge, now() + LEASE).isoformat()}):
                return
        except OSError as error:
            print(f"lease of {job['id']} not renewed: {type(error).__name__}", file=sys.stderr)


def process_one(jobs, build):
    """Handles one capture. build(photos, scan_id) -> (files, metrics). False when idle."""
    job = jobs.claim()
    if job is None:
        return False
    done = threading.Event()
    threading.Thread(target=keep_lease, args=(jobs, job, done), daemon=True).start()
    try:
        files, metrics = build(fetch_inputs(jobs, job), job["id"])
        published = publish(jobs, job, files)
        print(f"capture {job['id']}: published={published} {metrics}")
    except Exception as error:  # every failure must release the job
        print(f"capture {job['id']}: {type(error).__name__}", file=sys.stderr)
        fail(jobs, job, error)
    finally:
        done.set()
    return True


def main(mesh_dir, base_skin):
    from detect import Detector
    from eos_fit import Eos

    jobs = SupabaseJobs(os.environ["SUPABASE_URL"], os.environ["SUPABASE_SECRET_KEY"])
    detector, eos = Detector(), Eos()

    def build(photos, scan_id):
        return pipeline.run(mesh_dir, photos, base_skin, scan_id, detector, eos)

    while True:
        try:
            busy = process_one(jobs, build)
        except OSError as error:
            print(f"queue unavailable: {type(error).__name__}", file=sys.stderr)
            busy = False
        if not busy:
            time.sleep(5)


if __name__ == "__main__":
    main(*sys.argv[1:3])

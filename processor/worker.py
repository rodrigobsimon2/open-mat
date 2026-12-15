"""Claims captures, builds their appearance and publishes it (plan v4, section 4).

    SUPABASE_URL=... SUPABASE_SECRET_KEY=... python worker.py <mesh dir> <base skin.png> [sample photos dir]

It always runs, so it stays small: each capture is built by pipeline.py in a
process of its own, which gives its 900 MB back when it ends.
"""

import datetime
import hashlib
import json
import os
import pathlib
import resource
import subprocess
import sys
import tempfile
import threading
import time

from scan_error import ScanError
from supabase_jobs import SupabaseJobs

MAX_BYTES = 8 * 1024 * 1024
LEASE = datetime.timedelta(minutes=5)
MAX_ATTEMPTS = 3
IDLE_SEC = 5
BUILD_SEC = 600
PIPELINE = pathlib.Path(__file__).resolve().with_name("pipeline.py")
# Exit code of pipeline.py for photos that cannot be used.
UNUSABLE = 3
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
            raise ScanError("INVALID_MANIFEST")
        data = jobs.download("face-input", f"{job['owner_id']}/{job['id']}/{index:02d}.jpg")
        digest = hashlib.sha256(data).hexdigest()
        if len(data) > MAX_BYTES or len(data) != item["bytes"] or item.get("sha256") not in (None, "", digest):
            raise ScanError("INVALID_PHOTO")
        item["sha256"] = digest
        photos[index] = data
    if not set(range(21)) <= set(photos):
        raise ScanError("INVALID_MANIFEST")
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
    final = isinstance(error, ScanError) or job["attempts"] >= MAX_ATTEMPTS
    if not final:
        jobs.change(job, {"status": "queued", "lease_until": None})
        return
    code = str(error) if isinstance(error, ScanError) else "PROCESSING_FAILED"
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
        print(f"capture {job['id']}: {type(error).__name__} {error}", file=sys.stderr)
        fail(jobs, job, error)
    finally:
        done.set()
    return True


def serve(jobs, build, rest=time.sleep):
    """Works the queue for ever. Nothing a capture or the network does may stop it:
    the players of the published game have no other processor (operator, 15/12/2026)."""
    reached = False
    while True:
        try:
            busy = process_one(jobs, build)
            if not reached:
                print("queue reached: waiting for captures")
            reached = True
        except Exception as error:
            print(f"queue unavailable: {type(error).__name__}", file=sys.stderr)
            busy = reached = False
        if not busy:
            rest(IDLE_SEC)


def build_apart(mesh_dir, base_skin, command=(sys.executable, str(PIPELINE))):
    """build() for process_one: the photos go through pipeline.py in a new process."""
    def build(photos, scan_id):
        with tempfile.TemporaryDirectory() as folder:
            taken, out = pathlib.Path(folder, "photos"), pathlib.Path(folder, "out")
            taken.mkdir()
            for index, data in photos.items():
                (taken / f"{index:02d}.jpg").write_bytes(data)
            ran = subprocess.run([*command, str(mesh_dir), str(taken), str(base_skin), str(out), scan_id],
                                 stdout=subprocess.PIPE, text=True, timeout=BUILD_SEC)
            said = (ran.stdout.strip().splitlines() or [""])[-1]
            if ran.returncode == UNUSABLE:
                raise ScanError(said)
            if ran.returncode != 0:
                raise RuntimeError(f"pipeline.py ended with {ran.returncode}, expected 0")
            return {path.name: path.read_bytes() for path in out.iterdir()}, json.loads(said)
    return build


def rehearse(build, folder):
    """One scan of sample photos when the service starts: the log then shows that a
    scan fits where it runs (the image is built with more memory than it gets)."""
    photos = {int(path.stem): path.read_bytes() for path in pathlib.Path(folder).glob("*.jpg")}
    start = time.monotonic()
    try:
        build(photos, "rehearsal")
    except Exception as error:
        print(f"rehearsal failed: {type(error).__name__} {error}", file=sys.stderr)
        return False
    peak = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss // 1024
    print(f"rehearsal: {len(photos)} photos in {time.monotonic() - start:.0f} s, peak {peak} MB")
    return True


def main(mesh_dir, base_skin, sample=""):
    jobs = SupabaseJobs(os.environ["SUPABASE_URL"], os.environ["SUPABASE_SECRET_KEY"])
    build = build_apart(mesh_dir, base_skin)
    if sample:
        rehearse(build, sample)
    serve(jobs, build)


if __name__ == "__main__":
    main(*sys.argv[1:4])

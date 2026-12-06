"""Log the live Havok ragdoll bodies of the original game running in Xenia.

Finds the hkpRigidBody objects named "Ragdoll_Bip ..." in the emulator's
memory (name pointer at +120, rotation at +0xf0, position at +0x120), then
reads only those addresses about once a second into a JSON-lines file.
Example: python3 -m tools.xenia.sample_ragdolls /tmp/poses.jsonl 600
"""

import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

# The emulator folder and process; the native port (ufc3.exe) maps the guest the same way.
XENIA = Path(os.environ.get("XENIA_DIR", "/mnt/c/Users/rodrigosimon/xenia-canary"))
PROCESS = os.environ.get("XENIA_PROC", "xenia_canary")
HERE = Path(__file__).parent
BIND_PELVIS_HEIGHT = 0.916
Body = tuple[int, str]  # guest address, name


def _powershell(script: str, *args: str) -> None:
    shutil.copy(HERE / script, XENIA / script)
    subprocess.run(["powershell.exe", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", script, *args, "-Proc", PROCESS], cwd=XENIA, capture_output=True, check=False)


def _pose(raw: bytes) -> tuple[list[float], list[float]] | None:
    """Rotation columns and position of a body's 0x40 bytes from +0xf0, or None if not a transform."""
    rotation = struct.unpack(">12f", raw[:0x30])
    position = struct.unpack(">3f", raw[0x30:0x3C])
    columns = [rotation[0:3], rotation[4:7], rotation[8:11]]
    unit = all(abs(sum(v * v for v in column) - 1.0) < 1e-3 for column in columns)
    if not unit or max(map(abs, position)) > 50.0:
        return None
    return [round(v, 5) for column in columns for v in column], [round(v, 5) for v in position]


def find_bodies(start: str = "a8000000", end: str = "b4000000") -> tuple[list[Body], Path]:
    """Scan the guest heap once; returns the bodies and the dump they were found in."""
    _powershell("scan.ps1", "-Start", start, "-End", end, "-Out", "live.bin")
    pages = [int(line, 16) for line in (XENIA / "live.bin.idx").read_text().split()]
    blob = (XENIA / "live.bin").read_bytes()
    guest = lambda offset: pages[offset >> 16] + (offset & 0xFFFF)
    names = {guest(m.start()): blob[m.start() : m.start() + 32].split(b"\0")[0].decode("latin1") for m in re.finditer(rb"Ragdoll_Bip", blob)}
    if not names:
        return [], XENIA / "live.bin"
    pointers = re.compile(b"|".join(re.escape(struct.pack(">I", at)) for at in names))
    bodies: list[Body] = []
    for match in pointers.finditer(blob):
        at = match.start() - 120
        if match.start() % 4 == 0 and at >= 0 and _pose(blob[at + 0xF0 : at + 0x130]):
            bodies.append((guest(at), names[struct.unpack(">I", match.group())[0]]))
    return bodies, XENIA / "live.bin"


def read_bodies(bodies: list[Body]) -> list[dict]:
    _powershell("dump.ps1", "-Ranges", ",".join(f"{at + 0xF0:x}:40" for at, _ in bodies), "-Out", "poll.bin")
    blob = (XENIA / "poll.bin").read_bytes()
    rows: list[dict] = []
    for index, (at, name) in enumerate(bodies):
        pose = _pose(blob[index * 0x40 : index * 0x40 + 0x40])
        if pose:
            rows.append({"at": at, "name": name, "rotation": pose[0], "position": pose[1]})
    return rows


def _in_fight(rows: list[dict]) -> bool:
    moved = [r for r in rows if r["name"] == "Ragdoll_Bip Pelvis" and (abs(r["position"][0]) > 0.02 or abs(r["position"][1]) > 0.02 or abs(r["position"][2] - BIND_PELVIS_HEIGHT) > 0.02)]
    return len(moved) >= 2


def main(out: Path, seconds: float) -> None:
    deadline = time.time() + seconds
    bodies: list[Body] = []
    kept_dump = False
    with out.open("a") as log:
        while time.time() < deadline:
            rows = read_bodies(bodies) if bodies else []
            if not _in_fight(rows):
                bodies, dump = find_bodies()
                rows = read_bodies(bodies) if bodies else []
                if _in_fight(rows) and not kept_dump:
                    shutil.copy(dump, out.with_suffix(".heap.bin"))
                    shutil.copy(str(dump) + ".idx", out.with_suffix(".heap.bin.idx"))
                    kept_dump = True
                print(time.strftime("%H:%M:%S"), f"scan: {len(bodies)} bodies, in fight: {_in_fight(rows)}", flush=True)
                if not _in_fight(rows):
                    time.sleep(10)
                    continue
            log.write(json.dumps({"time": time.time(), "bodies": rows}) + "\n")
            log.flush()
            time.sleep(0.5)


if __name__ == "__main__":
    main(Path(sys.argv[1]), float(sys.argv[2]))

"""Capture the original game's ragdoll objects from Xenia, a few seconds apart.

Each sample dumps guest 0xA8000000-0xB0000000, finds the game's ragdoll
objects by vtable (0x82136e54) and logs, per object: the three pose buffers
(+0xf4, +0xf8, +0xfc: 28 x 32 bytes, quat xyzw + position), the 27 Havok bodies
(instance at +0x0c, body pointers at its +8; transform at body +0xf0, filter
word at +0x2c) and the per-body stress floats (+0xbb6c). While the two
fighters are close it also keeps whole dumps for offline work.
Example: python3 -m tools.xenia.sample_fighters analysis/motion_assets/xenia_runtime/session2 540
"""

import json
import shutil
import struct
import sys
import time
from pathlib import Path

from tools.xenia.sample_ragdolls import XENIA, _powershell

RAGDOLL_VTABLE = struct.pack(">I", 0x82136E54)
BODY_COUNT = 27
KEEP_DUMPS = 14
KEEP_EVERY_S = 20.0
CLOSE_M = 0.8


class GuestDump:
    """Guest memory read back from scan.ps1 output; e.g. GuestDump(path).word(0xacd2a760)."""

    def __init__(self, path: Path) -> None:
        self.blob = path.read_bytes()
        self.pages = [int(line, 16) for line in Path(str(path) + ".idx").read_text().split()]
        self.offsets = {page: index * 0x10000 for index, page in enumerate(self.pages)}

    def read(self, address: int, size: int) -> bytes:
        base = self.offsets.get(address & ~0xFFFF)
        if base is None:
            return b""
        return self.blob[base + (address & 0xFFFF) : base + (address & 0xFFFF) + size]

    def word(self, address: int) -> int:
        raw = self.read(address, 4)
        return struct.unpack(">I", raw)[0] if len(raw) == 4 else 0

    def find_words(self, needle: bytes) -> list[int]:
        found: list[int] = []
        at = self.blob.find(needle)
        while at >= 0:
            if at % 4 == 0:
                found.append(self.pages[at >> 16] + (at & 0xFFFF))
            at = self.blob.find(needle, at + 1)
        return found


def ragdoll_record(dump: GuestDump, at: int) -> dict | None:
    """One ragdoll object as hex blobs, or None when its pointers do not resolve."""
    bodies_at = dump.word(dump.word(at + 0x0C) + 8)
    bodies = [dump.word(bodies_at + 4 * index) for index in range(BODY_COUNT)]
    transforms = [dump.read(body + 0xF0, 0x40) for body in bodies]
    if not bodies_at or any(len(raw) != 0x40 for raw in transforms):
        return None
    return {
        "at": at,
        "poses": {f"{offset:x}": dump.read(dump.word(at + offset), 28 * 32).hex() for offset in (0xF4, 0xF8, 0xFC)},
        "bodies": [raw.hex() for raw in transforms],
        "filters": [dump.word(body + 0x2C) for body in bodies],
        "stress": dump.read(at + 0xBB6C, 4 * BODY_COUNT).hex(),
    }


def pelvis_of(record: dict) -> tuple[float, float, float]:
    """World position of body 1 (pelvis)."""
    return struct.unpack(">3f", bytes.fromhex(record["bodies"][1])[0x30:0x3C])


def fighters_close(records: list[dict]) -> bool:
    """True when two driven ragdolls have their pelvises within CLOSE_M of each other."""
    spots = [pelvis_of(r) for r in records]
    moved = [p for p in spots if abs(p[0]) > 0.02 or abs(p[2] - 0.916) > 0.02]
    pairs = [(a, b) for i, a in enumerate(moved) for b in moved[i + 1 :]]
    return any(sum((x - y) ** 2 for x, y in zip(a, b)) < CLOSE_M**2 for a, b in pairs)


def main(out: Path, seconds: float) -> None:
    out.mkdir(parents=True, exist_ok=True)
    deadline = time.time() + seconds
    kept = 0
    last_kept = 0.0
    with (out / "ragdolls.jsonl").open("a") as log:
        while time.time() < deadline:
            _powershell("scan.ps1", "-Start", "a8000000", "-End", "b0000000", "-Out", "live.bin")
            dump = GuestDump(XENIA / "live.bin")
            records = [r for r in (ragdoll_record(dump, at) for at in dump.find_words(RAGDOLL_VTABLE)) if r]
            close = fighters_close(records)
            log.write(json.dumps({"time": time.time(), "ragdolls": records}) + "\n")
            log.flush()
            if close and kept < KEEP_DUMPS and time.time() - last_kept > KEEP_EVERY_S:
                shutil.copy(XENIA / "live.bin", out / f"heap_{kept:02d}.bin")
                shutil.copy(XENIA / "live.bin.idx", out / f"heap_{kept:02d}.bin.idx")
                kept, last_kept = kept + 1, time.time()
            print(time.strftime("%H:%M:%S"), f"{len(records)} ragdolls, close: {close}, dumps kept: {kept}", flush=True)


if __name__ == "__main__":
    main(Path(sys.argv[1]), float(sys.argv[2]))

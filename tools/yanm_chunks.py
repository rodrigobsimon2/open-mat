"""Split motion leaves into tagged chunks and read the YATR event timeline.

Chunk stream: {char[4] tag, u32 size, size bytes}. Tags and ids come from the
table at 0x83322428 (DATA 0, POF0 1, YOBJ 2, YANM 3, YATR 4, "BPE " 5,
YMPC 6, POFF 7, DUMY -1) used by the reader 0x827a4b28 (REA/Ghidra, Xenon).
YATR layout is data-derived (parses in 9,712/9,712 leaves; frames are
non-decreasing in 9,705): header {u32 version,
u32 count, u32 header_bytes=0x10, u32 0}, then count x 16-byte events
{u8 kind, u24 frame, s32 a, s32 b, s32 c}.
Event kinds have no established meaning yet.

Example:
    python3 -m tools.yanm_chunks extracted/DAT/motion analysis/motion_assets/motion_leaves.json out.json
"""

import json
import struct
import sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

CHUNK_HEADER = struct.Struct(">4sI")
YATR_HEADER = struct.Struct(">4I")
YATR_EVENT = struct.Struct(">I3i")


class ChunkFormatError(ValueError):
    """Raised when a chunk or YATR table does not fit its declared size."""


@dataclass(frozen=True)
class MotionEvent:
    kind: int
    frame: int
    a: int
    b: int
    c: int


def split_chunks(blob: bytes) -> dict[str, bytes]:
    """Return the first payload for each tag; stop at padding (zero tag)."""
    chunks: dict[str, bytes] = {}
    offset = 0
    while offset + CHUNK_HEADER.size <= len(blob):
        tag, size = CHUNK_HEADER.unpack_from(blob, offset)
        if size == 0 or tag[0] == 0:
            break
        end = offset + CHUNK_HEADER.size + size
        if end > len(blob):
            raise ChunkFormatError(f"{tag!r} at {offset}: size {size} exceeds blob")
        chunks.setdefault(tag.decode("latin1"), blob[offset + 8 : end])
        offset = end
    return chunks


def parse_yatr(payload: bytes) -> list[MotionEvent]:
    """Parse the event timeline; e.g. 0x34000007 -> kind 0x34 at frame 7."""
    _, count, header_bytes, _ = YATR_HEADER.unpack_from(payload)
    needed = header_bytes + count * YATR_EVENT.size
    if header_bytes != 0x10 or needed > len(payload):
        raise ChunkFormatError(
            f"YATR header {header_bytes:#x}, count {count}: needs {needed} of {len(payload)}"
        )
    body = payload[header_bytes:needed]
    return [
        MotionEvent(word >> 24, word & 0xFFFFFF, a, b, c)
        for word, a, b, c in YATR_EVENT.iter_unpack(body)
    ]


def main(motion_dir: Path, leaves_json: Path, output: Path) -> None:
    kinds: Counter[str] = Counter()
    failures: list[str] = []
    for container, leaves in json.loads(leaves_json.read_text()).items():
        if not isinstance(leaves, list):
            continue
        blob = (motion_dir / container).read_bytes()
        for leaf in leaves:
            data = blob[leaf["offset"] : leaf["offset"] + leaf["size"]]
            try:
                events = parse_yatr(split_chunks(data)["YATR"])
            except (ChunkFormatError, KeyError) as error:
                failures.append(f"{container}:{leaf['path']}: {error}")
                continue
            kinds.update(f"{e.kind:#04x}" for e in events)
    output.write_text(
        json.dumps({"event_kinds": kinds.most_common(), "failures": failures}, indent=1)
        + "\n"
    )
    print(f"{sum(kinds.values())} events; {len(failures)} leaves failed")


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(
            "usage: python3 -m tools.yanm_chunks <motion_dir> <leaves.json> <out.json>"
        )
    main(Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]))

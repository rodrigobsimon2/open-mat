"""Read the directory of DAT/motion/*.mpc containers (12-byte entry variant).

Layout observed in the 47 motion containers (the two *_comp.mpc files use
the 40-byte layout handled by tools/mpc_catalog.py):
- header: u32 directory_bytes, u32 total, u32 directory_offset, u32 payload_offset
- entry (12 B): u16 kind, u16 count, char[4] name, u32 value
  kind high byte == 0: directory with `count` children starting at index `value`
  kind high byte != 0: leaf of `count` 32-byte units at payload_offset + value
Paths look like "A/A141/00A": motion ID "AA141", variant "00", track "A".

Example:
    python3 -m tools.motion_mpc extracted/DAT/motion out.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

HEADER = struct.Struct(">4I")
ENTRY = struct.Struct(">HH4sI")
UNIT_BYTES = 32


class MotionMpcError(ValueError):
    """Raised when the directory does not match the 12-byte entry layout."""


@dataclass(frozen=True)
class MotionLeaf:
    path: str
    offset: int
    size: int


def read_entries(blob: bytes) -> tuple[list[tuple[int, int, str, int]], int]:
    """Return raw entries and the payload offset."""
    if len(blob) < HEADER.size:
        raise MotionMpcError(f"header needs {HEADER.size} bytes, got {len(blob)}")
    dir_bytes, _, dir_offset, payload = HEADER.unpack_from(blob)
    if dir_bytes % ENTRY.size or dir_offset + dir_bytes > len(blob):
        raise MotionMpcError(
            f"directory {dir_bytes} B at {dir_offset}: expected 12 B rows"
        )
    rows = ENTRY.iter_unpack(blob[dir_offset : dir_offset + dir_bytes])
    entries = [(k, c, n.split(b"\0", 1)[0].decode("latin1"), v) for k, c, n, v in rows]
    return entries, payload


def list_leaves(blob: bytes) -> list[MotionLeaf]:
    """Walk from the root entry; every leaf must lie inside the blob."""
    entries, payload = read_entries(blob)
    leaves: list[MotionLeaf] = []
    pending = [(0, "")]
    while pending:
        index, prefix = pending.pop()
        kind, count, name, value = entries[index]
        if kind >> 8:
            leaves.append(make_leaf(prefix + name, payload + value, count, len(blob)))
            continue
        child_prefix = f"{prefix}{name}/" if index else ""
        if value + count > len(entries) or (index and value <= index):
            raise MotionMpcError(f"entry {index} children {value}+{count} out of order")
        pending.extend((value + j, child_prefix) for j in range(count))
    return sorted(leaves, key=lambda leaf: leaf.offset)


def make_leaf(path: str, offset: int, units: int, limit: int) -> MotionLeaf:
    size = units * UNIT_BYTES
    if offset + size > limit:
        raise MotionMpcError(f"{path}: {offset}+{size} exceeds {limit} bytes")
    return MotionLeaf(path, offset, size)


def motion_variants(leaves: list[MotionLeaf]) -> dict[str, set[str]]:
    """Map "AA141" -> {"00A", "01A"} from paths such as "A/A141/00A"."""
    variants: dict[str, set[str]] = {}
    for leaf in leaves:
        parts = leaf.path.split("/")
        variants.setdefault("".join(parts[:-1]), set()).add(parts[-1])
    return variants


def main(motion_dir: Path, output: Path) -> None:
    report = {}
    for container in sorted(motion_dir.glob("*.mpc")):
        try:
            report[container.name] = [
                asdict(x) for x in list_leaves(container.read_bytes())
            ]
        except MotionMpcError as error:
            report[container.name] = {"error": str(error)}
    output.write_text(json.dumps(report, indent=1) + "\n")
    print(sum(isinstance(v, list) for v in report.values()), "containers read")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit(
            "usage: python3 -m tools.motion_mpc <motion_dir> <output.json>"
        )
    main(Path(sys.argv[1]), Path(sys.argv[2]))

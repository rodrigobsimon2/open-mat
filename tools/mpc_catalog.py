"""Inventory MPC tables without interpreting gameplay fields.

Format reference: https://aluigi.altervista.org/bms/ufc3.bms (Luigi Auriemma).
Leaves remain raw, including optional YZLI/MCT2 wrappers; this is not decompilation.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.xex_image import read_u32, require_slice


@dataclass(frozen=True)
class MpcEntry:
    name: str
    flags: int
    offset: int


@dataclass(frozen=True)
class MpcLeaf:
    path: str
    offset: int
    size: int
    sha256: str


def parse_mpc_entry(payload: bytes, offset: int) -> MpcEntry:
    """Ignore bytes after the first NUL; e.g. parse_mpc_entry(mpc, 32)."""
    flags, raw_name, relative = struct.unpack(
        ">I32sI", require_slice(payload, offset, 40)
    )
    name: str = raw_name.split(b"\0", 1)[0].decode("ascii")
    if name in ("", ".", "..") or "/" in name or "\\" in name:
        raise ValueError(f"name {name!r}; expected one safe path component")
    return MpcEntry(name, flags, relative)


def read_mpc_table(payload: bytes) -> tuple[MpcEntry, ...]:
    """Validate directory and payload bounds; e.g. read_mpc_table(mpc)."""
    info_size, payload_size, info_offset, base = struct.unpack(
        ">4I", require_slice(payload, 0, 16)
    )
    if info_size == 0 or info_size % 40 or info_offset + info_size > base:
        raise ValueError(
            f"table {(info_size, info_offset, base)}; expected 40-byte rows before payload"
        )
    if base + payload_size != len(payload):
        raise ValueError(
            f"payload end {base + payload_size}; expected file length {len(payload)}"
        )
    return tuple(
        parse_mpc_entry(payload, info_offset + i * 40) for i in range(info_size // 40)
    )


def make_mpc_leaf(payload: bytes, entry: MpcEntry, base: int, path: str) -> MpcLeaf:
    """Bind a raw leaf to its byte range; e.g. make_mpc_leaf(mpc, entry, base, path)."""
    offset: int = base + entry.offset
    size: int = (entry.flags & 0xFFFFFF) * 32
    blob: bytes = require_slice(payload, offset, size)
    return MpcLeaf(path, offset, size, hashlib.sha256(blob).hexdigest())


def check_tree_index(index: int, count: int, visited: set[int]) -> None:
    """Reject aliases/cycles before extraction; e.g. check_tree_index(0, count, set())."""
    if index < 0 or index >= count or index in visited:
        raise ValueError(
            f"tree index {index}; expected unvisited index within 0..{count - 1}"
        )
    visited.add(index)


def inventory_mpc(payload: bytes) -> list[MpcLeaf]:
    """Walk the validated root tree; e.g. inventory_mpc(mpc)."""
    entries: tuple[MpcEntry, ...] = read_mpc_table(payload)
    base: int = read_u32(payload, 12)
    pending: list[tuple[int, str]] = [(0, "")]
    visited: set[int] = set()
    leaves: list[MpcLeaf] = []
    while pending:
        index, parent = pending.pop()
        check_tree_index(index, len(entries), visited)
        entry: MpcEntry = entries[index]
        path: str = f"{parent}/{entry.name}" if parent else entry.name
        if entry.flags & 0xFF000000:
            leaves.append(make_mpc_leaf(payload, entry, base, path))
            continue
        pending.extend(mpc_children(entry, path, len(entries)))
    return leaves


def mpc_children(entry: MpcEntry, parent: str, count: int) -> list[tuple[int, str]]:
    """Bound directory expansion; e.g. mpc_children(root, 'root', 71)."""
    end: int = entry.offset + entry.flags
    if entry.offset >= count or end > count:
        raise ValueError(
            f"child range {(entry.offset, end)}; expected within 0..{count}"
        )
    return [(index, parent) for index in reversed(range(entry.offset, end))]


def extract_mpc(payload: bytes, destination: Path) -> None:
    """Write raw leaves to a fresh directory; e.g. extract_mpc(mpc, Path('output'))."""
    leaves: list[MpcLeaf] = inventory_mpc(payload)
    destination.mkdir(parents=True, exist_ok=False)
    for leaf in leaves:
        output: Path = destination / leaf.path
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(require_slice(payload, leaf.offset, leaf.size))
    catalog: str = json.dumps([asdict(leaf) for leaf in leaves], indent=2)
    (destination / "catalog.json").write_text(catalog + "\n")


def main() -> None:
    """Prepare resources; e.g. python3 -m tools.mpc_catalog game_x.mpc output."""
    parser: argparse.ArgumentParser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args: argparse.Namespace = parser.parse_args()
    extract_mpc(args.source.read_bytes(), args.destination)


if __name__ == "__main__":
    main()

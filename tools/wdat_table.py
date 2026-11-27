"""Read sys/wdat: technique records reached through a B-tree and key chains.

Layout from REA/Ghidra (Xenon): lookup 0x82ef2aa8, tree 0x82ef1d48, key
packer 0x82ef1268.
- header: u32 root_offset, u32 data_base
- tree node at root_offset (+8 for children): kind 1 = internal
  {1, n, child_offset[n] at +8...}; other kinds are leaves {kind, prefix, record_offset}
- prefix = key >> 8; records with the same prefix are chained by `next`
- record at data_base + offset: {u32 key, s32 next (-1 ends), u32 kind, u32 flag,
  char[8] motion, ...}; kind 1 records are 156 B, kind 2 records are 104 B
  (sizes measured between consecutive records). Other fields: unknown.
Key packing: six characters, value = digit or base-36 letter, weights
0x100000, 0x10000, 0x1000, 0x100, 0x10, 1 (e.g. "A02030" -> 0xA02030).

Example:
    python3 -m tools.wdat_table extracted/mpc_catalogs/game_x/root/sys/wdat out.json
"""

import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

KEY_WEIGHTS = (0x100000, 0x10000, 0x1000, 0x100, 0x10, 1)
END_OF_CHAIN = 0xFFFFFFFF
RECORD_BYTES = {1: 156, 2: 104}
MAX_DEPTH = 32


class WdatError(ValueError):
    """Raised when the tree or a record chain leaves the blob or loops."""


@dataclass(frozen=True)
class WdatRecord:
    offset: int
    key: int
    kind: int
    flag: int
    motion: str
    raw_hex: str


def pack_key(text: str) -> int:
    """Mirror 0x82ef1268; e.g. pack_key("A02030") == 0xA02030."""
    if len(text) < 6:
        raise WdatError(f"key {text!r}: expected 6 characters")
    return sum(char_value(c) * w for c, w in zip(text, KEY_WEIGHTS)) & 0xFFFFFFFF


def char_value(char: str) -> int:
    if "A" <= char <= "Z":
        return ord(char) - 0x37
    if "a" <= char <= "z":
        return ord(char) - 0x57
    return ord(char) - 0x30


def word(blob: bytes, offset: int) -> int:
    if offset + 4 > len(blob):
        raise WdatError(f"read at {offset} beyond {len(blob)} bytes")
    return struct.unpack_from(">I", blob, offset)[0]


def tree_leaves(blob: bytes) -> list[tuple[int, int]]:
    """Return (prefix, first_record_offset) for every leaf."""
    leaves: list[tuple[int, int]] = []
    pending = [(word(blob, 0), 0)]
    while pending:
        node, depth = pending.pop()
        if depth > MAX_DEPTH:
            raise WdatError(f"tree deeper than {MAX_DEPTH} at node {node}")
        if word(blob, node) != 1:
            leaves.append((word(blob, node + 4), word(blob, node + 8)))
            continue
        count = word(blob, node + 4)
        children = [word(blob, node + 8 + 4 * i) + 8 for i in range(count)]
        pending.extend((child, depth + 1) for child in reversed(children))
    return leaves


def read_records(blob: bytes) -> list[WdatRecord]:
    """Follow every chain once; records are returned in offset order."""
    base = word(blob, 4)
    found: dict[int, WdatRecord] = {}
    for prefix, offset in tree_leaves(blob):
        while offset != END_OF_CHAIN and offset not in found:
            record = read_record(blob, base, offset)
            if record.key >> 8 != prefix:
                raise WdatError(
                    f"record {offset}: key {record.key:#x} not in prefix {prefix:#x}"
                )
            found[offset] = record
            offset = word(blob, base + offset + 4)
    return [found[k] for k in sorted(found)]


def read_record(blob: bytes, base: int, offset: int) -> WdatRecord:
    start = base + offset
    key, _, kind, flag = struct.unpack_from(">IiII", blob, start)
    size = RECORD_BYTES.get(kind)
    if size is None or start + size > len(blob):
        raise WdatError(f"record {offset}: kind {kind}, expected 1 or 2 inside blob")
    motion = blob[start + 16 : start + 24].split(b"\0", 1)[0].decode("latin1")
    return WdatRecord(offset, key, kind, flag, motion, blob[start : start + size].hex())


def main(wdat: Path, output: Path) -> None:
    records = read_records(wdat.read_bytes())
    rows = [[f"{r.key:06x}", r.kind, r.flag, r.motion, r.raw_hex] for r in records]
    output.write_text(
        json.dumps(
            {"columns": ["key", "kind", "flag", "motion", "raw_hex"], "rows": rows}
        )
        + "\n"
    )
    print(f"{len(records)} records")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: python3 -m tools.wdat_table <wdat> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

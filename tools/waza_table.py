"""Read sys/wtbp: an index of 201 "wazatblNNN.bin" files ("waza" = technique).

Layout (data-derived, all 201 entries consistent):
- index: u32 count, 12 bytes, then count x 32 B {char[16] name, char[4] ext,
  u32 size, u32 offset, u32 0}
- each file: "YZLI", u32 little-endian uncompressed size, 8 bytes, zlib stream
- decompressed table: u32 row_count, then row_count x 24 B ASCII rows
  {char[8] key, char[8] field_b, char[6] field_c, 2 x NUL}; "?" is a wildcard.
The game loads wtbp into the global 0x83577768 (loader 0x82ed4f28); lookups
use 6-character keys (0x82ef17a8). Field meanings are not established.

Example:
    python3 -m tools.waza_table extracted/mpc_catalogs/game_x/root/sys/wtbp out.json
"""

import json
import struct
import sys
import zlib
from dataclasses import asdict, dataclass
from pathlib import Path

INDEX_ENTRY = struct.Struct(">16s4sIII")
INDEX_START = 0x10
ROW_BYTES = 24
YZLI_HEADER_BYTES = 16


class WazaTableError(ValueError):
    """Raised when wtbp, YZLI or row data contradict the expected layout."""


@dataclass(frozen=True)
class WazaRow:
    key: str
    field_b: str
    field_c: str


def read_index(blob: bytes) -> list[tuple[str, int, int]]:
    """Return (name, offset, size) for every packed file."""
    count = struct.unpack_from(">I", blob)[0]
    entries = []
    for i in range(count):
        name, _, size, offset, _ = INDEX_ENTRY.unpack_from(blob, INDEX_START + i * 32)
        if offset + size > len(blob):
            raise WazaTableError(f"entry {i}: {offset}+{size} exceeds {len(blob)}")
        entries.append((name.split(b"\0", 1)[0].decode("ascii"), offset, size))
    return entries


def unwrap_yzli(packed: bytes) -> bytes:
    """Inflate a YZLI file and check its little-endian size field."""
    if packed[:4] != b"YZLI":
        raise WazaTableError(f"expected YZLI, got {packed[:4]!r}")
    expected = struct.unpack_from("<I", packed, 4)[0]
    data = zlib.decompress(packed[YZLI_HEADER_BYTES:])
    if len(data) != expected:
        raise WazaTableError(f"inflated {len(data)} bytes, header says {expected}")
    return data


def parse_rows(table: bytes) -> list[WazaRow]:
    """Split a decompressed table into 24-byte ASCII rows."""
    count = struct.unpack_from(">I", table)[0]
    if 4 + count * ROW_BYTES != len(table):
        raise WazaTableError(
            f"{count} rows need {4 + count * 24} bytes, got {len(table)}"
        )
    rows = (table[4 + i * 24 : 4 + i * 24 + 24].decode("latin1") for i in range(count))
    return [WazaRow(r[:8], r[8:16], r[16:22]) for r in rows]


def main(wtbp: Path, output: Path) -> None:
    blob = wtbp.read_bytes()
    tables = {}
    for name, offset, size in read_index(blob):
        rows = parse_rows(unwrap_yzli(blob[offset : offset + size]))
        tables[name] = [list(asdict(r).values()) for r in rows]
    output.write_text(json.dumps(tables) + "\n")
    print(f"{len(tables)} tables, {sum(map(len, tables.values()))} rows")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: python3 -m tools.waza_table <wtbp> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

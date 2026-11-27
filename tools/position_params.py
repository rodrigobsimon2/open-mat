"""Read game_x:sys/psbb: per-position parameter tables keyed by 3-char codes.

Loaded by 0x82ed4f28 (string 0x8215ea74) into 0x83576fd8; read through
0x82edaa48(table_holder, table_index, ?, code, side, ?). 0x82dd1760 calls it
with table 0 for the position before and after a transition and compares
both results with 0x32 (50) to pick one of 13 transition categories.

Observed layout (big-endian):
  u32 N (17 tables), u32 offset[N], u32 count[N] (85 each);
  table record = {char[4] code, u32 value_offset, u32 value_count};
  values = value_count raw u32 words at value_offset.
Table 0 has two words per position that sum to 100 in all 85 records
(A00 50/50, D05 40/60, N00 0/100). Other tables mix ints and floats; their
meaning is unknown, so values are kept as raw u32 words.

Example:
    python3 -m tools.position_params extracted/mpc_catalogs/game_x/root/sys/psbb out.json
"""

import json
import struct
import sys
from pathlib import Path

RECORD_BYTES = 12


class PositionParamsError(ValueError):
    """Raised when an offset or count leaves the blob."""


def check_span(blob: bytes, offset: int, size: int, what: str) -> None:
    if offset + size > len(blob):
        raise PositionParamsError(
            f"{what} at {offset:#x}+{size:#x} exceeds blob of {len(blob):#x} bytes"
        )


def read_table(blob: bytes, offset: int, count: int) -> list[tuple[str, tuple[int, ...]]]:
    """Return (code, raw u32 words) for each record of one table."""
    check_span(blob, offset, count * RECORD_BYTES, "table")
    records = []
    for index in range(count):
        at = offset + index * RECORD_BYTES
        code = blob[at : at + 4].split(b"\0")[0].decode("ascii")
        value_offset, value_count = struct.unpack_from(">II", blob, at + 4)
        check_span(blob, value_offset, value_count * 4, f"values of {code}")
        records.append((code, struct.unpack_from(f">{value_count}I", blob, value_offset)))
    return records


def read_tables(blob: bytes) -> list[list[tuple[str, tuple[int, ...]]]]:
    """Return every table in file order.

    Example: read_tables(blob)[0][0] == ("A00", (50, 50)) for the shipped file.
    """
    check_span(blob, 0, 4, "header")
    count = struct.unpack_from(">I", blob)[0]
    check_span(blob, 4, count * 8, "table directory")
    offsets = struct.unpack_from(f">{count}I", blob, 4)
    sizes = struct.unpack_from(f">{count}I", blob, 4 + 4 * count)
    return [read_table(blob, o, n) for o, n in zip(offsets, sizes)]


def main(source: Path, output: Path) -> None:
    tables = read_tables(source.read_bytes())
    rows = [[[code, list(words)] for code, words in table] for table in tables]
    output.write_text(json.dumps({"tables": rows}) + "\n")
    print(f"{len(tables)} tables -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.position_params <psbb> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

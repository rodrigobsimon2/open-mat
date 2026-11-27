"""Read sys/wdms and sys/acms: fixed tables of 20-byte action records.

Layout from REA/Ghidra (Xenon, recorte analysis/motion_assets/wdms_probe):
the loader 0x82b79ec0 stores {data = blob + 4, count = u32 at blob + 0};
the index lookup 0x82ef14c8 returns data + index * 20 when index < count.
Each record is ten big-endian s16 values; -1 marks an empty slot.
wdat records point here with a u16 at +0x54 (kind 1) or +0x34 (kind 2).

Observation: in both shipped files the count only matches the file size
when read little-endian (wdms 1121, acms 831); read big-endian it is huge,
which makes the game's bounds check pass for every index. Trailing zero
padding follows the records. Field meanings are not established.

Example:
    python3 -m tools.ms_table extracted/mpc_catalogs/game_x/root/sys/wdms out.json
"""

import json
import struct
import sys
from pathlib import Path

RECORD_BYTES = 20
SLOTS = 10


class MsTableError(ValueError):
    """Raised when the declared count does not fit the blob."""


def record_count(blob: bytes) -> int:
    """Return the little-endian record count, checked against the blob size.

    Example: record_count(b"\\x01\\0\\0\\0" + bytes(20)) == 1
    """
    if len(blob) < 4:
        raise MsTableError(f"blob has {len(blob)} bytes; expected a 4-byte count")
    count = struct.unpack_from("<I", blob)[0]
    needed = 4 + count * RECORD_BYTES
    if needed > len(blob):
        raise MsTableError(
            f"count {count} needs {needed} bytes; blob has {len(blob)}"
        )
    return count


def read_records(blob: bytes) -> list[tuple[int, ...]]:
    """Return every record as ten signed 16-bit values."""
    count = record_count(blob)
    return [
        struct.unpack_from(f">{SLOTS}h", blob, 4 + index * RECORD_BYTES)
        for index in range(count)
    ]


def main(source: Path, output: Path) -> None:
    rows = read_records(source.read_bytes())
    table = {"record_bytes": RECORD_BYTES, "count": len(rows), "rows": rows}
    output.write_text(json.dumps(table) + "\n")
    print(f"{len(rows)} records -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.ms_table <wdms|acms> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

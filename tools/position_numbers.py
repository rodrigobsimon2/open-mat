"""Read static_x:sys/pptb: position numbers mapped to 3-character codes.

Loaded by 0x82ed7eb0 into 0x83576fe8 (pointer to the raw blob); converted
by 0x82edafa0(table, out, number). 0x822fae50 then writes '0' + (number & 1)
as the 4th character for numbers 100..141 and 200..253, so most codes own an
even/odd pair of numbers (99 of 107 codes in the shipped file).

Observed layout: u16 count at +0 (286; the next two bytes are not used here),
then count * {u32 number, char[4] code (NUL padded)}, then zero padding.
Records with an empty code (numbers 600..604, 1000, 1002 and zero filler)
are kept as empty strings. Codes use the same scheme as posMv targets.

Example:
    python3 -m tools.position_numbers extracted/mpc_catalogs/static_x/root/sys/pptb out.json
"""

import json
import struct
import sys
from pathlib import Path

RECORD_BYTES = 8
FIRST_RECORD = 4


class PositionNumbersError(ValueError):
    """Raised when the declared count does not fit the blob."""


def read_entries(blob: bytes) -> list[tuple[int, str]]:
    """Return (number, code) pairs in file order.

    Example: read_entries(b"\\0\\1\\0\\0" + b"\\0\\0\\0\\x64B04\\0") == [(100, "B04")]
    """
    if len(blob) < FIRST_RECORD:
        raise PositionNumbersError(f"blob has {len(blob)} bytes; expected a header")
    count = struct.unpack_from(">H", blob)[0]
    needed = FIRST_RECORD + count * RECORD_BYTES
    if needed > len(blob):
        raise PositionNumbersError(
            f"count {count} needs {needed} bytes; blob has {len(blob)}"
        )
    entries = []
    for index in range(count):
        at = FIRST_RECORD + index * RECORD_BYTES
        code = blob[at + 4 : at + 8].split(b"\0")[0].decode("ascii")
        entries.append((struct.unpack_from(">I", blob, at)[0], code))
    return entries


def code_for_number(entries: list[tuple[int, str]], number: int) -> str | None:
    """Return the first non-empty code stored for a number, as a lookup would."""
    for stored, code in entries:
        if stored == number and code:
            return code
    return None


def main(source: Path, output: Path) -> None:
    entries = read_entries(source.read_bytes())
    output.write_text(json.dumps({"count": len(entries), "rows": entries}) + "\n")
    print(f"{len(entries)} entries -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.position_numbers <pptb> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

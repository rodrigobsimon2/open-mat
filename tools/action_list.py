"""Read static_x:sys/alist ("ActionListData"): actions keyed by position code.

Loaded by 0x82ed7eb0 into 0x83577bb4 (reader 0x827a8198, then 0x82ef8b18).
0x82905408 walks the list for one position: it skips to the first record
whose first 4 characters equal the current position code, then handles each
following record with the same prefix and (packed & 0xc) != 0 through
0x82904738. Records prefixed "ZZZ0" are walked in a second pass.
0x82904738 compares record char 10 ('1'..'4') with wdat +0x18 bits 5..7
for kind-1 (strike) records. 0x82903b88 splits the packed word as
packed // 0x640 and (packed >> 4) % 100.

Observed file layout (static data; header fields besides these are unknown):
  +0x10 char[16] name "ActionListData", +0x20 char[4] "bin",
  +0x24 u32 payload size, +0x28 u32 payload offset;
  payload = {u32 count, count * {char[12] action, u32 packed}}.
packed = group_a * 1600 + group_b * 16 + flags (flags = low 4 bits).
24 shipped records hold bytes 0x82 0x61 (Shift-JIS fullwidth "B") at chars
4-5; they are decoded as latin-1 so every record keeps 12 positions.

Example:
    python3 -m tools.action_list extracted/mpc_catalogs/static_x/root/sys/alist out.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

MAGIC = b"ActionListData"
RECORD_BYTES = 16
SELECTABLE_FLAGS = 0xC


class ActionListError(ValueError):
    """Raised when the header or payload does not fit the expected layout."""


@dataclass(frozen=True)
class ActionRecord:
    action: str
    packed: int

    @property
    def position(self) -> str:
        return self.action[:4]

    @property
    def group_a(self) -> int:
        return self.packed // 0x640

    @property
    def group_b(self) -> int:
        return (self.packed >> 4) % 100

    @property
    def flags(self) -> int:
        return self.packed & 0xF

    @property
    def selectable(self) -> bool:
        """Mirror of the (packed & 0xc) filter in 0x82905408."""
        return bool(self.packed & SELECTABLE_FLAGS)


def payload_bounds(blob: bytes) -> tuple[int, int]:
    """Return (offset, size) of the payload after checking the header."""
    if len(blob) < 0x2C or blob[0x10 : 0x10 + len(MAGIC)] != MAGIC:
        raise ActionListError(f"missing {MAGIC!r} at 0x10; got {blob[0x10:0x20]!r}")
    size, offset = struct.unpack_from(">II", blob, 0x24)
    if offset + size > len(blob):
        raise ActionListError(
            f"payload {offset:#x}+{size:#x} exceeds blob of {len(blob):#x} bytes"
        )
    return offset, size


def read_actions(blob: bytes) -> list[ActionRecord]:
    """Return the records in file order (the order the game walks)."""
    offset, size = payload_bounds(blob)
    count = struct.unpack_from(">I", blob, offset)[0]
    if 4 + count * RECORD_BYTES != size:
        raise ActionListError(
            f"count {count} needs {4 + count * RECORD_BYTES:#x} bytes; size is {size:#x}"
        )
    records = []
    for index in range(count):
        at = offset + 4 + index * RECORD_BYTES
        text = blob[at : at + 12].decode("latin-1")  # keeps 12 positions
        records.append(ActionRecord(text, struct.unpack_from(">I", blob, at + 12)[0]))
    return records


def actions_for_position(records: list[ActionRecord], code: str) -> list[ActionRecord]:
    """Return the selectable records of one position, as 0x82905408 walks them.

    Example: actions_for_position(records, "B060") -> records "B060....".
    """
    return [r for r in records if r.position == code and r.selectable]


def main(source: Path, output: Path) -> None:
    records = read_actions(source.read_bytes())
    rows = [
        {**asdict(r), "group_a": r.group_a, "group_b": r.group_b, "flags": r.flags}
        for r in records
    ]
    output.write_text(json.dumps({"count": len(rows), "rows": rows}) + "\n")
    print(f"{len(rows)} actions -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.action_list <alist> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

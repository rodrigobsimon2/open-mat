"""Read game_x:sys/jatb (jump keys -> action numbers) and sys/acno (actions).

Code (REA/Ghidra, Xenon, recorte motion_to_action_probe):
- 0x8223a410 searches a motion's YATR timeline backwards for kind 0xdf;
- 0x82c63b10 takes field a (+4) or b (+8) of that event depending on the
  fighter side, converts it (0x82c1e4f8) and resolves it through
  0x82efae98(DAT_83577bd8 = sys/jatb, string 0x8215eadc);
- 0x82c5f948 then writes the action record's position (+0) as the fighter
  position (see docs/grappling.md).
Action objects (0x82b994e8/0x82b99578) share the acno record layout:
+0x10 u16 is the sys/acms index used when no wdat record is attached.

Observed layouts (big-endian):
  jatb: u32 N, N x {u32 key, u32 value}; value & 0x7fffffff is an action
        number, the high bit marks the second fighter's variant
        (0x7fffffff / 0xffffffff = none).
  acno: {u32 group_count, u32 0x10, u32 0x22, u32 data_end}, then
        group_count x {u32 base, u32 count, u32 offset}; each group holds
        count x 32-byte records for action numbers base .. base+count-1.
  acno record: char[8] name, s32 +8, s32 +0xc, u16 acms_index at +0x10,
        u32 action number at +0x18; other bytes unknown.

Example:
    python3 -m tools.action_numbers <jatb> <acno> out.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

NO_ACTION = 0x7FFFFFFF
RECORD_BYTES = 32
GROUP_DIRECTORY = 0x10


class ActionNumbersError(ValueError):
    """Raised when a table does not fit its declared sizes."""


@dataclass(frozen=True)
class ActionRecord:
    number: int
    name: str
    acms_index: int


def read_jump_table(blob: bytes) -> dict[int, int]:
    """Return key -> raw value from sys/jatb.

    Example: read_jump_table(b"\\0\\0\\0\\1" + b"\\0\\0\\0\\x14\\0\\0\\0\\x01") == {20: 1}
    """
    count = struct.unpack_from(">I", blob)[0] if len(blob) >= 4 else -1
    if count < 0 or 4 + count * 8 > len(blob):
        raise ActionNumbersError(f"jatb count {count} does not fit {len(blob)} bytes")
    return dict(struct.unpack_from(">II", blob, 4 + 8 * i) for i in range(count))


def action_number(raw: int) -> int | None:
    """Strip the side bit; return None for the 'no action' markers."""
    number = raw & 0x7FFFFFFF
    return None if number == NO_ACTION else number


def read_actions(blob: bytes) -> dict[int, ActionRecord]:
    """Return every acno record keyed by action number."""
    if len(blob) < GROUP_DIRECTORY:
        raise ActionNumbersError(f"acno has {len(blob)} bytes; expected a header")
    groups = struct.unpack_from(">I", blob)[0]
    records: dict[int, ActionRecord] = {}
    for index in range(groups):
        base, count, offset = struct.unpack_from(">3I", blob, GROUP_DIRECTORY + 12 * index)
        if offset + count * RECORD_BYTES > len(blob):
            raise ActionNumbersError(f"group {base} at {offset:#x} exceeds the blob")
        for slot in range(count):
            at = offset + slot * RECORD_BYTES
            name = blob[at : at + 8].split(b"\0")[0].decode("latin-1")
            acms_index = struct.unpack_from(">H", blob, at + 0x10)[0]
            records[base + slot] = ActionRecord(base + slot, name, acms_index)
    return records


def main(jatb: Path, acno: Path, output: Path) -> None:
    jumps = read_jump_table(jatb.read_bytes())
    actions = read_actions(acno.read_bytes())
    table = {
        "jatb": {str(k): v for k, v in jumps.items()},
        "acno": [asdict(r) for r in actions.values()],
    }
    output.write_text(json.dumps(table) + "\n")
    print(f"{len(jumps)} jumps, {len(actions)} actions -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 4:
        sys.exit("usage: python3 -m tools.action_numbers <jatb> <acno> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]))

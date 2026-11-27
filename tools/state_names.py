"""Extract the fighter-state enum names from the expanded XEX image.

The table at 0x83334570 holds {u32 id, char* name} records (8 bytes) and ends
with {0xffffffff, "INVALID_PROC_NO"}. Its ids are the same position numbers
used by sys/pptb, wdms/acms slot 0, the panel table at 0x821561c0 and the
fighter fields +0x563c/+0x563e (see docs/grappling.md): 0..15 standing,
50..54 cage, 100..141 clinch, 200..253 ground, 300..357 linear submissions,
400..453 isolation submissions, 600..604 referee, 1000..1001 debug.
Even ids end in _A and odd ids in _B. A "PROC_" prefix marks some states;
its meaning is unknown and it is kept.

Example:
    python3 -m tools.state_names extracted/default.memory.bin out.json
"""

import json
import struct
import sys
from pathlib import Path

TABLE_ADDRESS = 0x83334570
IMAGE_BASE = 0x82000000
END_ID = 0xFFFFFFFF
MAX_RECORDS = 1024


class StateNamesError(ValueError):
    """Raised when the table leaves the image or never reaches its end marker."""


def c_string(image: bytes, address: int, base: int) -> str:
    start = address - base
    if not 0 <= start < len(image):
        raise StateNamesError(f"name pointer {address:#x} is outside the image")
    return image[start : image.index(b"\0", start)].decode("ascii")


def read_states(image: bytes, base: int = IMAGE_BASE) -> dict[int, str]:
    """Return id -> name, stopping at the INVALID_PROC_NO record.

    Example: read_states(image)[220] == "GROUND_MOUNT_A"
    """
    states: dict[int, str] = {}
    for index in range(MAX_RECORDS):
        at = TABLE_ADDRESS - base + index * 8
        if at + 8 > len(image):
            break
        state_id, pointer = struct.unpack_from(">II", image, at)
        if state_id == END_ID:
            return states
        states[state_id] = c_string(image, pointer, base)
    raise StateNamesError(f"no end marker within {MAX_RECORDS} records at {TABLE_ADDRESS:#x}")


def base_state(name: str) -> str:
    """Drop the PROC_ prefix and the _A/_B role suffix: PROC_GROUND_CRUCIFIX_B -> GROUND_CRUCIFIX."""
    if name.startswith("PROC_"):
        name = name[5:]
    return name[:-2] if name.endswith(("_A", "_B")) else name


def main(image: Path, output: Path) -> None:
    states = read_states(image.read_bytes())
    output.write_text(json.dumps({str(k): v for k, v in states.items()}, indent=1) + "\n")
    print(f"{len(states)} states -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.state_names <image> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

"""Extract the panel's position-name table from the expanded XEX image.

Code (REA/Ghidra, Xenon, recorte panel_map_probe): 0x82e08928(record,
position_number, side) scans 65 records of 16 bytes at 0x821561c0 and
returns the first index whose s16 number (+0) matches and whose s32 side
(+8) is -1 (any) or equals the side argument. 0x82e08dd0 stores that index
as the panel's "Now Position" (context+0x68); 0x82e09798 prints the name at
that index. Names come from the pseudocode literals already recorded in
analysis/evidence/grappling_position_labels.derived.json.
Byte +7 and the word at +0xc are kept raw; their meaning is unknown.

Example:
    python3 -m tools.position_names extracted/default.memory.bin \
        analysis/evidence/grappling_position_labels.derived.json \
        extracted/mpc_catalogs/static_x/root/sys/pptb out.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.position_numbers import code_for_number, read_entries

TABLE_ADDRESS = 0x821561C0
RECORD_BYTES = 16
RECORD_COUNT = 65
IMAGE_BASE = 0x82000000


@dataclass(frozen=True)
class PanelPosition:
    index: int
    name: str
    number: int
    side: int
    code: str | None
    tag: int
    extra: int


def read_panel_table(image: bytes, names: list[str], base: int = IMAGE_BASE) -> list[tuple]:
    """Return (index, name, number, side, tag, extra) for each of the 65 records."""
    if len(names) != RECORD_COUNT:
        raise ValueError(f"expected {RECORD_COUNT} names, got {len(names)}")
    start = TABLE_ADDRESS - base
    if start + RECORD_COUNT * RECORD_BYTES > len(image):
        raise ValueError(f"table at {TABLE_ADDRESS:#x} is outside an image of {len(image):#x} bytes")
    rows = []
    for index, name in enumerate(names):
        at = start + index * RECORD_BYTES
        number = struct.unpack_from(">h", image, at)[0]
        tag = image[at + 7]
        side, extra = struct.unpack_from(">iI", image, at + 8)
        rows.append((index, name, number, side, tag, extra))
    return rows


def panel_positions(image: bytes, names: list[str], pptb: bytes) -> list[PanelPosition]:
    """Join the table with sys/pptb codes. Example: index 22 -> Mount_A, 220, I05."""
    entries = read_entries(pptb)
    return [
        PanelPosition(i, n, num, side, code_for_number(entries, num), tag, extra)
        for i, n, num, side, tag, extra in read_panel_table(image, names)
    ]


def main(image: Path, labels: Path, pptb: Path, output: Path) -> None:
    names = [x["label"] for x in json.loads(labels.read_text())["labels"]]
    rows = panel_positions(image.read_bytes(), names, pptb.read_bytes())
    output.write_text(json.dumps([asdict(r) for r in rows], indent=1) + "\n")
    print(f"{len(rows)} panel positions -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit("usage: python3 -m tools.position_names <image> <labels.json> <pptb> <out.json>")
    main(*(Path(a) for a in sys.argv[1:]))

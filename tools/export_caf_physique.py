"""Export the Create-A-Fighter physique table (DAT/caf/etcData.pac:c_p_b.cpb) to JSON.

REA evidence (docs/criar_lutador.md, probes analysis/motion_assets/caf_figure*_probe):
- 0x82a3eb50 (UpdateFigure): L-stick grid cell 0..40 -> X = cell*2.5, Y = (40-cell)*2.5.
- 0x827dd8d0 stores X/Y in the CAF record (+0x177/+0x178) and 0x827eb5b8 derives four
  corner weights clamp((+-(X-50)) + (+-(Y-50)), 0, 100) into +0x172..+0x175.
- 0x82b60480 -> 0x827eb6a8 blends the 3024-byte table: 4 corners x 27 slots x 7 floats
  (translation xyz in cm, scale w xyz): out = mean + sum(weight*0.01 * (corner - mean)).
- 0x82d4f948 resolves slot i to the bone named by the 27-entry Ragdoll_Bip list at
  0x83333f18 (same order as below).
- 0x827e85b8: height_cm = (record[4] >> 26) + 165; model scale = height * 0.0054054055
  (height / 185); weight_lbs = ((record[4] >> 18) & 0xff) + 135.

Example:
    python3 -m tools.export_caf_physique godot/assets/caf/caf_physique.json
"""

from __future__ import annotations

import hashlib
import json
import struct
import sys
from pathlib import Path

from tools.ycx_reader import extract_pac_entry

ETC_PAC = "DAT/caf/etcData.pac"
TABLE_ENTRY = "c_p_b.cpb"
CORNERS = 4
FLOATS_PER_SLOT = 7
TABLE_BYTES = CORNERS * 27 * FLOATS_PER_SLOT * 4
# 0x83333f18 without the "Ragdoll_" prefix; index = physique slot.
SLOT_BONES: tuple[str, ...] = (
    "Bip",
    "Bip Pelvis",
    "Bip L Thigh",
    "Bip R Thigh",
    "Bip L Calf",
    "Bip R Calf",
    "Bip L Foot",
    "Bip R Foot",
    "Bip L Toe0",
    "Bip R Toe0",
    "Bip Spine",
    "Bip Spine1",
    "Bip Spine2",
    "Bip Neck",
    "Bip Head",
    "Bip L Clavicle",
    "Bip R Clavicle",
    "Bip L UpperArm",
    "Bip R UpperArm",
    "Bip L Forearm",
    "Bip R Forearm",
    "Bip L Hand",
    "Bip R Hand",
    "Bip L Ankle",
    "Bip R Ankle",
    "Bip L Wrist",
    "Bip R Wrist",
)
# Slot 14 (head) is identical in all four corners: a CAF-head alignment the roster
# reader 0x82d4fcd0 never resets, not part of the physique grid.
HEAD_ALIGNMENT_SLOT = 14


def parse_table(blob: bytes) -> list[list[dict[str, list[float]]]]:
    """Split c_p_b.cpb into corners[4][27] of {"t": xyz cm, "s": wxyz}."""
    if len(blob) != TABLE_BYTES:
        raise ValueError(f"{TABLE_ENTRY}: expected {TABLE_BYTES} bytes, got {len(blob)}")
    values = struct.unpack(f">{len(blob) // 4}f", blob)
    corners: list[list[dict[str, list[float]]]] = []
    for corner in range(CORNERS):
        slots = []
        for slot in range(len(SLOT_BONES)):
            at = (corner * len(SLOT_BONES) + slot) * FLOATS_PER_SLOT
            row = [round(v, 6) for v in values[at : at + FLOATS_PER_SLOT]]
            slots.append({"t": row[:3], "s": row[3:]})
        corners.append(slots)
    return corners


def build_document(blob: bytes) -> dict[str, object]:
    return {
        "source": {
            "file": f"{ETC_PAC}:{TABLE_ENTRY}",
            "sha256": hashlib.sha256(blob).hexdigest(),
        },
        "slots": list(SLOT_BONES),
        "head_alignment_slot": HEAD_ALIGNMENT_SLOT,
        "corners": parse_table(blob),
        "grid": {"cells": 40, "step": 2.5},
        "height_cm": {"min": 165, "max": 228, "reference": 185},
        "weight_lbs": {"min": 135, "max": 390},
    }


def read_from_iso(inventory_path: Path) -> bytes:
    inventory = json.loads(inventory_path.read_text())
    entry = next(e for e in inventory["entries"] if e["path"] == ETC_PAC)
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        pac = stream.read(entry["size"])
    return extract_pac_entry(pac, TABLE_ENTRY)


def main(argv: list[str]) -> None:
    output = Path(argv[1] if len(argv) > 1 else "godot/assets/caf/caf_physique.json")
    document = build_document(read_from_iso(Path("analysis/xdvdfs_inventory.json")))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(document, indent=1) + "\n")
    print(output, document["source"])


if __name__ == "__main__":
    main(sys.argv)

"""Export the original body points (static_x sys/cost) for grip IK in Godot.

sys/cost: u32 count, 12 pad, count x 64-byte records {u32 ragdoll bone hash
(rol32(h,7)^byte), u32 point id, 8 pad, f32 offset[3] in cm in that bone's
frame, 4 pad, f32 quat[4], f32 scale, 12 pad}. Clip events 225/250 {a = limb,
b = own point, c = partner point} attach a limb (0x82c2d700 -> 0x82d81370);
226/251 release it. Point ids ending in 0/1 swap in mirrored clips
(0x82e16eb0). Ragdoll bones map to the Bip bone of the same name; Wrist -> Hand
and Ankle -> Foot (the Bip skeleton has no separate wrist/ankle bones).
Example: python3 -m tools.export_grip_points godot/assets/fighters/grip_points.json
"""

import json
import struct
import sys
from pathlib import Path

SOURCE = Path("extracted/mpc_catalogs/static_x/root/sys/cost")
PARTS = ("Hand", "Forearm", "UpperArm", "Clavicle", "Thigh", "Calf", "Foot", "Toe0", "Wrist", "Ankle")
TRUNK = ("Pelvis", "Spine", "Spine1", "Spine2", "Neck", "Head")
RENAME = {"Wrist": "Hand", "Ankle": "Foot"}


def bone_hash(name: str) -> int:
    """rol32(h, 7) ^ byte; e.g. bone_hash("Ragdoll_Bip R Hand") == 0x3754AD84."""
    value = 0
    for byte in name.encode():
        value = (((value << 7) | (value >> 25)) & 0xFFFFFFFF) ^ byte
    return value


def bip_names() -> dict[int, str]:
    names: dict[int, str] = {}
    for side in ("L", "R"):
        for part in PARTS:
            names[bone_hash(f"Ragdoll_Bip {side} {part}")] = f"Bip {side} {RENAME.get(part, part)}"
    for part in TRUNK:
        names[bone_hash(f"Ragdoll_Bip {part}")] = f"Bip {part}"
    return names


def read_points(blob: bytes) -> dict[str, dict]:
    count = struct.unpack_from(">I", blob)[0]
    if 0x10 + 0x40 * count > len(blob):
        raise ValueError(f"cost holds {len(blob)} bytes; {count} records need {0x10 + 0x40 * count}")
    names = bip_names()
    points: dict[str, dict] = {}
    for index in range(count):
        at = 0x10 + 0x40 * index
        bone, point = struct.unpack_from(">II", blob, at)
        offset = struct.unpack_from(">3f", blob, at + 0x10)
        if bone not in names:
            raise ValueError(f"point {point}: unknown bone hash {bone:#010x}")
        points[str(point)] = {"bone": names[bone], "offset_m": [round(v / 100.0, 5) for v in offset]}
    return points


def main(output: Path) -> None:
    points = read_points(SOURCE.read_bytes())
    table = {"source": "static_x.mpc:sys/cost", "evidence": "analysis/motion_assets/limb_ik_probe",
             "points": points}
    output.write_text(json.dumps(table, indent=1) + "\n")
    print(f"{len(points)} points -> {output}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: python3 -m tools.export_grip_points <output.json>")
    main(Path(sys.argv[1]))

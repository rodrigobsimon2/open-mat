"""Decode static_x sys/ikpt and sys/sikpt (IK point tables).

Observed layout (big-endian): u32 count, 12 bytes pad, then count x 64-byte
records {u32 bone_hash, u32 point_id, u32 0, u32 0, f32 offset[3] (cm), u32 0,
f32 quat[4], f32 scale, 12 bytes pad}. Bone hash = rol32(h,7) ^ byte over the
name (tools/yanm_decoder.py). Field meaning beyond the bytes is an inference.
Usage (repo root): python3 analysis/grappling_tables/ikpt/decode_ikpt.py out.json
"""

import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, ".")
from tools.ycx_reader import CORE_BONE_HASHES  # noqa: E402


def bone_hash(name: str) -> int:
    h = 0
    for byte in name.encode():
        h = (((h << 7) | (h >> 25)) & 0xFFFFFFFF) ^ byte
    return h


def names_by_hash() -> dict[int, str]:
    names = dict(CORE_BONE_HASHES)
    for side in ("L", "R"):
        for part in ("Hand", "Finger0", "Finger1", "Finger2", "Forearm", "UpperArm", "Thigh",
                     "Calf", "Foot", "Toe0", "Clavicle", "ForeTwist", "CalfTwist"):
            for prefix in ("Bip", "Ragdoll_Bip"):
                n = f"{prefix} {side} {part}"
                names[bone_hash(n)] = n
    for n in ("Bip", "Bip Pelvis", "Bip Spine", "Bip Spine1", "Bip Spine2", "Bip Neck", "Bip Head",
              "Bip HeadNub"):
        names[bone_hash(n)] = n
        names[bone_hash("Ragdoll_" + n)] = "Ragdoll_" + n
    return names


def decode(path: Path) -> list[dict]:
    blob = path.read_bytes()
    count = struct.unpack_from(">I", blob)[0]
    names = names_by_hash()
    out = []
    for i in range(count):
        at = 0x10 + 0x40 * i
        bh, pid = struct.unpack_from(">II", blob, at)
        off = struct.unpack_from(">3f", blob, at + 0x10)
        quat = struct.unpack_from(">4f", blob, at + 0x20)
        scale = struct.unpack_from(">f", blob, at + 0x30)[0]
        out.append({"index": i, "point_id": pid, "bone_hash": f"{bh:#010x}",
                    "bone": names.get(bh), "offset_cm": [round(v, 3) for v in off],
                    "quat": [round(v, 4) for v in quat], "scale": round(scale, 4)})
    return out


if __name__ == "__main__":
    root = Path("extracted/mpc_catalogs/static_x/root/sys")
    table = {name: decode(root / name) for name in ("cost", "ikpt", "sikpt")}
    Path(sys.argv[1]).write_text(json.dumps(table, indent=1) + "\n")
    for name, rows in table.items():
        print(name, len(rows))
        for r in rows:
            print(" ", r["point_id"], r["bone"] or r["bone_hash"], r["offset_cm"])

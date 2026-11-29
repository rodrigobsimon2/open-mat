"""Export the original hand poses (static_x.mpc sys/anim: l_handNNN / r_handNNN).

Each entry is a bare YANM clip keying the 15 finger bones of one hand; ids 1-35
are single poses, 100+ are short animations (their first key is exported). Clip
event 52 selects them at runtime: {a = 1 left / 0 right hand, b = pose id,
c = blend frames} (handler 0x82c1f6a8; side read from JA408, whose gripping left
hand takes pose 25 with a = 1). Rotations are local, in the Godot convention of
the body clips (x, -y, -z, w).

Example:
    python3 -m tools.export_hand_poses godot/assets/fighters/hand_poses.json
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
from pathlib import Path

from tools.mpc_catalog import inventory_mpc
from tools.ycx_reader import bone_hash
from tools.yanm_decoder import decode_yanm

SYSTEM_PACK = Path("extracted/DAT/static_x.mpc")
ENTRY_NAME = re.compile(r"^([lr])_hand(\d{3})$")
FINGER_BONES: tuple[str, ...] = tuple(
    f"Finger{finger}{joint}" for finger in range(5) for joint in ("", "1", "2")
)


def pac_entries(pack: bytes) -> dict[str, bytes]:
    """Entries of a PAC: {u32 count, 12 B pad, count * {16 B name, 4 B ext, u32 size, u32 offset, 4 B}}."""
    (count,) = struct.unpack_from(">I", pack, 0)
    entries: dict[str, bytes] = {}
    for index in range(count):
        row = 0x10 + index * 0x20
        if row + 0x20 > len(pack):
            raise ValueError(f"PAC row {index} at {row:#x} past {len(pack):#x}")
        name = pack[row : row + 16].split(b"\0")[0].decode("ascii")
        size, offset = struct.unpack_from(">II", pack, row + 20)
        entries[name] = pack[offset : offset + size]
    return entries


def hand_pose(side: str, payload: bytes) -> dict[str, list[float]]:
    """Finger bone name -> local rotation of the first key; side is "L" or "R"."""
    names = {
        bone_hash(f"Bip {side} {bone}"): f"Bip {side} {bone}" for bone in FINGER_BONES
    }
    pose: dict[str, list[float]] = {}
    for track in decode_yanm(payload[8:] if payload[:4] == b"YANM" else payload).tracks:
        name = names.get(track.bone_hash)
        if name and track.rotations:
            pose[name] = [round(v, 5) for v in track.rotations[0].quat_godot_xyzw()]
    return pose


def export_poses(
    entries: dict[str, bytes],
) -> dict[str, dict[str, dict[str, list[float]]]]:
    """{"L": {"1": {bone: [x, y, z, w]}}, "R": {...}} from the sys/anim entries."""
    poses: dict[str, dict[str, dict[str, list[float]]]] = {"L": {}, "R": {}}
    for name, payload in sorted(entries.items()):
        match = ENTRY_NAME.match(name)
        if match is None:
            continue
        side = match.group(1).upper()
        pose = hand_pose(side, payload)
        if pose:
            poses[side][str(int(match.group(2)))] = pose
    return poses


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    pack = SYSTEM_PACK.read_bytes()
    leaf = next(l for l in inventory_mpc(pack) if l.path == "root/sys/anim")
    table = pack[leaf.offset : leaf.offset + leaf.size]
    poses = export_poses(pac_entries(table))
    exported = {
        "source": "DAT/static_x.mpc root/sys/anim (l_handNNN, r_handNNN)",
        "sha256": hashlib.sha256(table).hexdigest(),
        "poses": poses,
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(exported, indent=1) + "\n")
    print(
        json.dumps(
            {
                "output": str(args.output),
                "left": len(poses["L"]),
                "right": len(poses["R"]),
            }
        )
    )


if __name__ == "__main__":
    main()

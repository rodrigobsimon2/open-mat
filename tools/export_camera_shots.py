"""Export the original authored camera shots (DAT/motion/CURCamera/*.mpc).

Each leaf is a YANM clip whose tracks carry free 3D vectors (flag 0x0100):
- 0x6fe9af06 / 0x6fe9af86: camera position, in the paired clip space (cm);
- 0x68a55211 / 0x68a55291: look-at target;
- 0x69845291 / 0x69845211: lens values (the first is about 50 degrees in rad).
Which track is which is read from the values (29/11/2026), not from code: the
position sits 1-3 m from the fighters, the target among them. Leaves are named
after the motion family they shoot, e.g. H/A181/00A..00D = four cameras for the
open guard, L/D020/00A = the armbar finish.

Example:
    python3 -m tools.export_camera_shots godot/assets/cameras/original_shots.json
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

from tools.motion_mpc import list_leaves
from tools.yanm_chunks import split_chunks
from tools.yanm_decoder import TranslationKey, YanmTrack, decode_yanm

CAMERA_DIR = "DAT/motion/CURCamera/"
POSITION_HASHES = (0x6FE9AF06, 0x6FE9AF86)
TARGET_HASHES = (0x68A55211, 0x68A55291)
LENS_HASHES = (0x69845291, 0x69845211)
KEY_STEP_FRAMES = 15


def shot_name(leaf_path: str) -> str:
    """Leaf path to shot name; "H/A181/00A" -> "HA181_00A"."""
    parts = leaf_path.split("/")
    if len(parts) != 3:
        raise ValueError(f"camera leaf {leaf_path!r}; expected 'X/NNNN/VVR'")
    return f"{parts[0]}{parts[1]}_{parts[2]}"


def sample_vectors(keys: tuple[TranslationKey, ...], step: int) -> list[list[float]]:
    """[frame, x, y, z] in Godot metres, thinned to one key every `step` frames."""
    rows: list[list[float]] = []
    next_frame = 0
    for key in keys:
        if key.frame < next_frame and key is not keys[-1]:
            continue
        rows.append([key.frame, *(round(v, 4) for v in key.pos_godot_m())])
        next_frame = key.frame + step
    return rows


def _track(
    tracks: tuple[YanmTrack, ...], hashes: tuple[int, ...], index: int
) -> YanmTrack | None:
    return next((t for t in tracks if t.bone_hash == hashes[index] and t.vectors), None)


def shots_of(leaf_path: str, payload: bytes) -> list[dict[str, object]]:
    """One shot per camera carried by a leaf (submission leaves carry two)."""
    clip = decode_yanm(split_chunks(payload)["YANM"])
    shots: list[dict[str, object]] = []
    for index in range(len(POSITION_HASHES)):
        position = _track(clip.tracks, POSITION_HASHES, index)
        target = _track(clip.tracks, TARGET_HASHES, index)
        lens = _track(clip.tracks, LENS_HASHES, index)
        if position is None or target is None:
            continue
        shots.append(
            {
                "name": shot_name(leaf_path) + ("" if index == 0 else f"_cam{index}"),
                "frames": clip.duration_frames,
                "position": sample_vectors(position.vectors, KEY_STEP_FRAMES),
                "target": sample_vectors(target.vectors, KEY_STEP_FRAMES),
                "lens": [round(v, 4) for v in lens.vectors[0].pos_cm] if lens else [],
            }
        )
    return shots


def export_shots(inventory: dict[str, object], read_entry) -> dict[str, object]:
    """Decode every CURCamera pack; read_entry(entry) returns its bytes."""
    packs: list[dict[str, object]] = []
    shots: list[dict[str, object]] = []
    for entry in sorted(inventory["entries"], key=lambda e: e["path"]):
        if not entry["path"].startswith(CAMERA_DIR) or not entry["path"].endswith(
            ".mpc"
        ):
            continue
        blob = read_entry(entry)
        packs.append(
            {"path": entry["path"], "sha256": hashlib.sha256(blob).hexdigest()}
        )
        for leaf in list_leaves(blob):
            shots.extend(
                shots_of(leaf.path, blob[leaf.offset : leaf.offset + leaf.size])
            )
    return {
        "source": "DAT/motion/CURCamera/*.mpc",
        "space": "paired clip space, Godot metres (x, -y, -z of the original cm)",
        "packs": packs,
        "shots": shots,
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument(
        "--inventory", type=Path, default=Path("analysis/xdvdfs_inventory.json")
    )
    args = parser.parse_args()
    inventory = json.loads(args.inventory.read_text())
    with Path(inventory["source"]).open("rb") as stream:

        def read_entry(entry: dict[str, int]) -> bytes:
            stream.seek(entry["iso_offset"])
            return stream.read(entry["size"])

        exported = export_shots(inventory, read_entry)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(exported, indent=1) + "\n")
    print(json.dumps({"output": str(args.output), "shots": len(exported["shots"])}))


if __name__ == "__main__":
    main()

"""Export original paired submission completion clips as a separate Godot library.

No fighter mesh or existing motion is replaced. Run from repository root:
python3 -m tools.export_submission_finish_assets
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import subprocess
import tempfile
from pathlib import Path

from tools.jboy_to_glb import JboyModel, parse_jboy
from tools.motion_mpc import list_leaves
from tools.yanm_chunks import split_chunks
from tools.yanm_decoder import YanmClip, decode_yanm
from tools.ycx_reader import extract_pac_entry

FAMILIES = ("B", "C", "D", "E", "L", "N", "T")


def native_tracks(model: JboyModel, clip: YanmClip) -> list[dict[str, object]]:
    """Convert original YANM keys with the same bind offset used by the fighter GLB."""
    bones = {bone.name: bone for bone in model.bones}
    tracks = []
    for track in clip.tracks:
        name = "null" if track.bone_name in ("root_A", "root_B") else track.bone_name
        if name not in bones:
            continue
        bind = bones[name].pos_cm
        if track.translations:
            values = [
                [
                    bind[0] * 0.01 + k.pos_godot_m()[0],
                    -bind[1] * 0.01 + k.pos_godot_m()[1],
                    -bind[2] * 0.01 + k.pos_godot_m()[2],
                ]
                for k in track.translations
            ]
            tracks.append(
                {
                    "bone": name,
                    "type": "position",
                    "times": [k.frame / 60 for k in track.translations],
                    "values": values,
                }
            )
        if track.rotations:
            tracks.append(
                {
                    "bone": name,
                    "type": "rotation",
                    "times": [k.frame / 60 for k in track.rotations],
                    "values": [k.quat_godot_xyzw() for k in track.rotations],
                }
            )
    return tracks


def export_motion(
    source: bytes, model: JboyModel, suffixes: tuple[str, ...]
) -> dict[str, object]:
    """Read exact paired leaves and retain source identities alongside transformed tracks."""
    leaves = {leaf.path: leaf for leaf in list_leaves(source)}
    clips = []
    for family in FAMILIES:
        for suffix in suffixes:
            for role in ("A", "B"):
                path = f"L/{family}{suffix}/00{role}"
                if path not in leaves:
                    raise ValueError(
                        f"motion leaf {path}; expected paired completion source"
                    )
                leaf = leaves[path]
                raw = source[leaf.offset : leaf.offset + leaf.size]
                clip = decode_yanm(split_chunks(raw)["YANM"])
                clips.append(
                    {
                        "name": f"L{family}{suffix}_00_{role}",
                        "leaf": path,
                        "sha256": hashlib.sha256(raw).hexdigest(),
                        "length": clip.duration_frames / 60,
                        "tracks": native_tracks(model, clip),
                    }
                )
    return {
        "source": "DAT/motion/common_h.mpc",
        "sha256": hashlib.sha256(source).hexdigest(),
        "clips": clips,
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("godot/assets/submission/submission_finish.res"),
    )
    parser.add_argument("--suffixes", nargs="+", default=["020"])
    args = parser.parse_args()
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(
        item for item in inventory["entries"] if item["path"] == "DAT/chara/001/001.pac"
    )
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        pac = stream.read(entry["size"])
    model = parse_jboy(extract_pac_entry(pac, "001.ymx"))
    motion = export_motion(
        Path("extracted/DAT/motion/common_h.mpc").read_bytes(),
        model,
        tuple(args.suffixes),
    )
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="bjj-finish-") as folder:
        source = Path(folder) / "motion.json"
        source.write_text(json.dumps(motion))
        environment = {
            **os.environ,
            "XDG_DATA_HOME": folder,
            "XDG_CONFIG_HOME": folder,
            "XDG_CACHE_HOME": folder,
        }
        subprocess.run(
            [
                "godot",
                "--headless",
                "--path",
                "godot",
                "-s",
                "tools/build_submission_finish_library.gd",
                "--",
                str(source),
                str(args.output.resolve()),
            ],
            check=True,
            env=environment,
        )
    manifest = {key: value for key, value in motion.items() if key != "clips"}
    manifest["clips"] = [
        {key: value for key, value in clip.items() if key != "tracks"}
        for clip in motion["clips"]
    ]
    args.output.with_suffix(".json").write_text(json.dumps(manifest, indent=2) + "\n")


if __name__ == "__main__":
    main()

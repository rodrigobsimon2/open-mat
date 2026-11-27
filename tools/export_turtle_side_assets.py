"""Rebuild anatomically reflected turtle/headlock clips without negative node scale.

python3 -m tools.export_turtle_side_assets
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import subprocess
import tempfile
from pathlib import Path

from tools.motion_mpc import list_leaves

BASES = (
    "HT000_00", "HT200_00", "HT201_00", "HT203_00", "HR000_00", "HR201_00",
    # Side control cluster (24/11/2026): mirrored HB227 sweep needs a left side.
    "HG000_00", "HG200_00", "HG203_00", "HG250_00", "LL000_00", "LL020_00", "LL040_00",
)
MOTION_FILES = ("common_d.mpc", "common_f.mpc", "common_h.mpc")


def source_records(motion_path: Path) -> list[dict[str, object]]:
    """Retain exact original MPC leaf identities for the reflected source clips."""
    source = motion_path.read_bytes()
    records = []
    for leaf in list_leaves(source):
        parts = leaf.path.split("/")
        if len(parts) != 3:
            continue
        base = parts[0] + parts[1] + "_" + parts[2][:2]
        if base in BASES and parts[2][-1] in ("A", "B"):
            raw = source[leaf.offset : leaf.offset + leaf.size]
            records.append(
                {
                    "mpc": motion_path.name,
                    "leaf": leaf.path,
                    "sha256": hashlib.sha256(raw).hexdigest(),
                }
            )
    return records


def manifest(output: Path, fighter: Path, *motions: Path) -> dict[str, object]:
    """Link the derived library to original geometry, motion leaves and conversion.

    Example: manifest(out, glb, Path(".../common_d.mpc"), Path(".../common_f.mpc")).
    """
    return {
        "source_fighter_glb_sha256": hashlib.sha256(fighter.read_bytes()).hexdigest(),
        "source_motion": [str(motion) for motion in motions],
        "source_motion_sha256": [hashlib.sha256(m.read_bytes()).hexdigest() for m in motions],
        "leaves": [record for motion in motions for record in source_records(motion)],
        "library_sha256": hashlib.sha256(output.read_bytes()).hexdigest(),
        "conversion": "60Hz source samples; anatomical L/R swap; reflect global skin deformation S*Pose_j*Rest_j^-1*S then restore target Rest_i; positive bone/node parity",
        "original_artwork_modified": False,
        "derived_animation": True,
        "visual_validation": "pending human operator",
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "output",
        type=Path,
        nargs="?",
        default=Path("godot/assets/turtle/turtle_mirrored.res"),
    )
    args = parser.parse_args()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="bjj-turtle-") as folder:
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
                "tools/build_turtle_side_library.gd",
                "--",
                str(args.output.resolve()),
            ],
            check=True,
            env=environment,
        )
    report = manifest(
        args.output,
        Path("godot/assets/fighters/001/fighter_001.glb"),
        *(Path("extracted/DAT/motion") / name for name in MOTION_FILES),
    )
    args.output.with_suffix(".json").write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    main()

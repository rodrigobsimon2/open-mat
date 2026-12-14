"""Beards and moustaches of the base human, from the MakeHuman community.

Operator 13/12/2026: the facial hair painted on the skin looked "horríveis"; "não tem
nada na comunidade do blender pra isso?". The CC0 pack bodyparts05 has them as meshes
with hair textures. MPFB fits each to the neutral man; here it is laid on the CAF
skeleton with the head, like the brows, and written as an OBJ in Godot's frame for
godot/tools/build_beards.gd, with its texture beside it.

Usage: BLENDER_USER_RESOURCES=~/tools/mpfb/user blender --background --python
    tools/blender/human_beards.py -- <fighter_blue.glb> <out folder>
"""

from __future__ import annotations

import shutil
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).parent))
import build_human_base as base
import human_fit
import human_mpfb
import human_shapes

## (part, asset folder, asset name, MPFB type, texture file)
BEARDS = (
    ("full", "clothes", "grinsegold_beard_sigmund_wip", "Clothes", "Material_Diffuse_Color1_d.png"),
    ("moustache", "clothes", "rehmanpolanski_moustache_viking", "Clothes", "MoustacheViking.png"),
    ("long", "clothes", "rehmanpolanski_beard_viking", "Clothes", "BeardViking.png"),
)


def write_obj(path: Path, obj, points: np.ndarray) -> None:
    """Points (Blender frame) with the mesh's own UVs and faces, as Godot sees them."""
    mesh = obj.data
    uvs = mesh.uv_layers.active.data
    lines = [f"v {p[0]:.6f} {p[2]:.6f} {-p[1]:.6f}" for p in points]
    lines += [f"vt {uv.uv[0]:.6f} {uv.uv[1]:.6f}" for uv in uvs]
    for polygon in mesh.polygons:
        corners = [f"{mesh.loops[loop].vertex_index + 1}/{loop + 1}" for loop in polygon.loop_indices]
        lines.append("f " + " ".join(corners))
    path.write_text("\n".join(lines) + "\n")


def main(reference: str, out: str) -> None:
    folder = Path(out)
    folder.mkdir(parents=True, exist_ok=True)
    _armature, caf, stature = base.import_reference(reference)
    proxies = tuple(row[:4] for row in BEARDS)
    neutral = human_mpfb.sample(human_shapes.NEUTRAL, human_shapes.THIRDS, keep=True, proxies=proxies)
    body = neutral.objects[1]
    keep = human_mpfb.body_vertices(body)
    weights = human_fit.normalized(human_mpfb.bone_weights(body, base.MPFB_BONES)[keep])
    head = base.Fitter(caf, stature, keep, weights).maps(neutral)["head"]
    for (part, asset_folder, name, _kind, texture), obj in zip(BEARDS, neutral.objects[2:]):
        write_obj(folder / f"{part}.obj", obj, head.apply(neutral.proxies[part]))
        shutil.copyfile(Path(human_mpfb.asset_path(asset_folder, name)).with_name(texture), folder / f"{part}.png")
        print(f"BEARD {part}: {len(obj.data.vertices)} vertices")


if __name__ == "__main__":
    main(*sys.argv[sys.argv.index("--") + 1:][:2])

"""Strand grooms of the MPFB hair editor, laid on the game's head.

Operator 15/12/2026: "busque nas bibliotecas melhores cabelos e pelos faciais". The pack
"Hair editor" (Tomas Klecer, MakeHuman core assets, CC0, tools/setup_mpfb.sh) holds real
strands combed on the default MakeHuman man. Each strand point follows the skin under it:
the displacement of the nearest vertices from that man to the neutral man on the CAF
skeleton, so a root on the jaw stays on the jaw. tools/strand_styles.py cuts the result
into the game's haircuts and beards.

Usage: BLENDER_USER_RESOURCES=~/tools/mpfb/user blender --background --python
    tools/blender/human_strands.py -- <fighter_blue.glb> <hair.blend> <out folder>
"""

from __future__ import annotations

import sys
from pathlib import Path

import bpy
import numpy as np
from mathutils import Vector
from mathutils.kdtree import KDTree

sys.path.insert(0, str(Path(__file__).parent))
import build_human_base as base
import human_fit
import human_mpfb
import human_shapes

GROOMS = (
    "short_cap", "short_crown", "short_hedgehog", "basic_short_hair", "hedgehog", "tail_base", "short_ponnytail",
    "back_pigtail", "hair_to_shoulder", "straight_hair_to_shoulder", "wild_beard", "wild_moustache",
    "wild_thick_beard", "wild_thick_moustache",
)  # fmt: skip
## Vertices that carry one strand point, and the distance (m) at which their pull evens out.
NEIGHBOURS = 12
SOFTNESS_M = 0.004


class SkinCarrier:
    """Moves points from one posed body to another with the same vertices."""

    def __init__(self, before: np.ndarray, after: np.ndarray) -> None:
        self.before, self.after = before, after
        self.turn = linear_part(before, after)
        self.tree = KDTree(len(before))
        for index, point in enumerate(before):
            self.tree.insert(Vector(point), index)
        self.tree.balance()

    def carry(self, points: np.ndarray) -> np.ndarray:
        out = np.empty_like(points, dtype=float)
        for row, point in enumerate(points):
            found = self.tree.find_n(Vector(point), NEIGHBOURS)
            near = [entry[1] for entry in found]
            pull = 1.0 / (np.array([entry[2] for entry in found]) + SOFTNESS_M) ** 2
            offsets = (point - self.before[near]) @ self.turn.T
            out[row] = ((self.after[near] + offsets) * pull[:, None]).sum(0) / pull.sum()
        return out


def linear_part(before: np.ndarray, after: np.ndarray) -> np.ndarray:
    """Least-squares linear part (3x3) taking the head from one body to the other."""
    solved, *_ = np.linalg.lstsq(before - before.mean(0), after - after.mean(0), rcond=None)
    return solved.T


def default_body(body: bpy.types.Object) -> np.ndarray:
    """The man the grooms were combed on: the basemesh without its shape keys."""
    points = np.empty(len(body.data.vertices) * 3)
    body.data.vertices.foreach_get("co", points)
    return points.reshape(-1, 3)


def evaluated(groom: bpy.types.Object) -> tuple[np.ndarray, np.ndarray]:
    """Points and curve offsets with the groom's modifiers (clumps, frizz, children)."""
    bpy.context.view_layer.update()
    curves = groom.evaluated_get(bpy.context.evaluated_depsgraph_get()).data
    points = np.empty(len(curves.points) * 3, np.float32)
    curves.attributes["position"].data.foreach_get("vector", points)
    offsets = np.empty(len(curves.curves) + 1, np.int32)
    curves.curve_offset_data.foreach_get("value", offsets)
    return points.reshape(-1, 3), offsets


def without_shape(body: bpy.types.Object) -> bpy.types.Object:
    """A copy of the basemesh at its default shape, the surface the grooms grow from."""
    plain = base.strip(body, None)
    plain.name = "default_man"
    return plain


def main(reference: str, library: str, out: str) -> None:
    folder = Path(out)
    folder.mkdir(parents=True, exist_ok=True)
    _armature, caf, stature = base.import_reference(reference)
    neutral = human_mpfb.sample(human_shapes.NEUTRAL, human_shapes.THIRDS, keep=True, proxies=())
    body = neutral.objects[1]
    keep = human_mpfb.body_vertices(body)
    weights = human_fit.normalized(human_mpfb.bone_weights(body, base.MPFB_BONES)[keep])
    posed, _ = base.Fitter(caf, stature, keep, weights).lay(neutral)
    default = default_body(body)[keep]
    head = default[:, 2] > 1.36
    carrier = SkinCarrier(default[head], posed[head])
    surface = without_shape(body)
    with bpy.data.libraries.load(library, link=False) as (_source, wanted):
        wanted.objects = list(GROOMS)
    for name, groom in zip(GROOMS, wanted.objects):
        bpy.context.collection.objects.link(groom)
        groom.data.surface = surface
        points, offsets = evaluated(groom)
        np.savez(folder / f"{name}.npz", points=carrier.carry(points).astype(np.float32), offsets=offsets)
        print(f"GROOM {name}: {len(offsets) - 1} strands, {len(points)} points", flush=True)
        bpy.data.objects.remove(groom, do_unlink=True)


if __name__ == "__main__":
    main(*sys.argv[sys.argv.index("--") + 1 :][:3])

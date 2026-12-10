"""Build the base human: one MPFB mesh with every morph, on the CAF skeleton.

Operator 09/12/2026: every human of the game (fighters, referees, coaches)
is this mesh plus parts, with its look in a HumanAppearance. Output:
<out>.glb (body "human_body" and the proxies "human_<part>", skinned to the
untouched CAF skeleton, blend shapes named as in human_shapes) and
<out>.json (the shapes with their kind and parameters, how to weigh them,
and the sources).

The garments cut from the body (human_garments) and the haircuts come out as
more parts with the same shapes. The .glb is an intermediate: godot/tools/
build_human_parts.gd turns it into the game's sparse parts.

Usage (MPFB profile from tools/setup_mpfb.sh):
    BLENDER_USER_RESOURCES=~/tools/mpfb/user HUMAN_SHAPES_CACHE=$PWD/analysis/cache/human_shapes.npz \
        ~/tools/blender/blender --background --python tools/blender/build_human_base.py -- \
        godot/assets/caf/characters/fighter_blue.glb analysis/cache/humans/base_body.glb
    godot --headless --path godot -s tools/build_human_parts.gd
"""

from __future__ import annotations

import json
import os
import sys
from pathlib import Path

import bmesh
import bpy
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import human_fit  # noqa: E402
import human_garments  # noqa: E402
import human_mpfb  # noqa: E402
import human_outfits  # noqa: E402
import human_shapes  # noqa: E402

MPFB_VERSION = "2.0.18"
## Parts glued to the skull: they follow the head bone alone.
HEAD_BONE = "Bip Head"
MPFB_BONES = [seg.bone for seg in human_fit.segments() if seg.bone != "torso"] + list(human_fit.TORSO)


def import_reference(path: str) -> tuple[bpy.types.Object, dict[str, np.ndarray], float]:
    """CAF armature (meshes dropped), its joint heads and the CAF stature."""
    bpy.ops.import_scene.gltf(filepath=path)
    armature = next(o for o in bpy.context.scene.objects if o.type == "ARMATURE")
    heights = [(o.matrix_world @ v.co).z for o in bpy.context.scene.objects if o.type == "MESH" and o.vertex_groups
               for v in o.data.vertices]
    stature = max(heights) - min(heights)
    for obj in [o for o in bpy.context.scene.objects if o.type == "MESH"]:
        bpy.data.objects.remove(obj, do_unlink=True)
    joints = {bone.name: np.array(armature.matrix_world @ bone.head_local) for bone in armature.data.bones}
    return armature, joints, stature


class Fitter:
    """Lays samples on the CAF skeleton with the neutral man's weights."""

    def __init__(self, caf: dict[str, np.ndarray], stature: float, keep: np.ndarray, weights: np.ndarray) -> None:
        self.caf, self.stature, self.keep, self.weights = caf, stature, keep, weights

    def maps(self, sample: human_mpfb.Sample) -> dict[str, human_fit.BoneMap]:
        body = sample.body[self.keep]
        scale = self.stature / float(body[:, 2].max() - body[:, 2].min())
        return human_fit.bone_maps(sample.joints, self.caf, scale)

    def lay(self, sample: human_mpfb.Sample) -> tuple[np.ndarray, dict[str, np.ndarray]]:
        maps = self.maps(sample)
        posed = human_fit.skin(sample.body[self.keep], self.weights, MPFB_BONES, maps)
        return posed, {name: maps["head"].apply(points) for name, points in sample.proxies.items()}


def sample_shape(shape: human_shapes.Shape) -> human_mpfb.Sample:
    return human_mpfb.sample(shape.macro_values(), shape.race_values(), shape.targets)


def measure_shapes(fitter: Fitter, bases: dict[str, tuple]) -> list[tuple[human_shapes.Shape, np.ndarray, dict]]:
    """Every shape's offsets. HUMAN_SHAPES_CACHE=<file.npz> keeps them between
    runs (only weights change: 110 MPFB humans take ~10 minutes)."""
    cache = os.environ.get("HUMAN_SHAPES_CACHE")
    if cache and Path(cache).exists():
        stored = np.load(cache)
        return [(s, stored[s.name], {f: stored[f"{s.name}/{f}"] for f in human_mpfb.PARTS})
                for s in human_shapes.all_shapes()]
    measured = []
    for number, shape in enumerate(human_shapes.all_shapes(), 1):
        body, proxies = fitter.lay(sample_shape(shape))
        base_body, base_proxies = bases[shape.base]
        delta = body - base_body
        moved = {name: points - base_proxies[name] for name, points in proxies.items()}
        print(f"shape {number:3d} {shape.name:40s} largest offset {np.linalg.norm(delta, axis=1).max() * 100:5.1f} cm")
        measured.append((shape, delta, moved))
    if cache:
        np.savez(cache, **{s.name: d for s, d, _ in measured},
                 **{f"{s.name}/{f}": points for s, _, moved in measured for f, points in moved.items()})
    return measured


def strip(obj: bpy.types.Object, keep: np.ndarray | None) -> bpy.types.Object:
    """A clean copy: no shape keys, modifiers, parent or groups; only the
    `keep` vertices (all when None), their order unchanged."""
    copy = obj.copy()
    copy.data = obj.data.copy()
    bpy.context.scene.collection.objects.link(copy)
    copy.parent = None
    copy.matrix_world.identity()
    if copy.data.shape_keys:
        copy.shape_key_clear()
    copy.modifiers.clear()
    copy.vertex_groups.clear()
    if keep is not None:
        mesh = bmesh.new()
        mesh.from_mesh(copy.data)
        mesh.verts.ensure_lookup_table()
        kept = set(keep.tolist())
        bmesh.ops.delete(mesh, geom=[v for v in mesh.verts if v.index not in kept], context="VERTS")
        mesh.to_mesh(copy.data)
        mesh.free()
    return copy


def write_points(obj: bpy.types.Object, points: np.ndarray, shapes: list[tuple[str, np.ndarray]]) -> None:
    obj.data.vertices.foreach_set("co", points.astype(np.float32).ravel())
    obj.shape_key_add(name="Basis", from_mix=False)
    for name, delta in shapes:
        key = obj.shape_key_add(name=name, from_mix=False)
        key.data.foreach_set("co", (points + delta).astype(np.float32).ravel())
    obj.data.update()


def write_weights(obj: bpy.types.Object, weights: np.ndarray, names: list[str]) -> None:
    for column, name in enumerate(names):
        group = obj.vertex_groups.new(name=name)
        for vertex in np.flatnonzero(weights[:, column] > 0.0):
            group.add([int(vertex)], float(weights[vertex, column]), "REPLACE")


def mark_scalp(body: bpy.types.Object, source: bpy.types.Object, keep: np.ndarray) -> None:
    """MPFB's own "scalp" vertex group, carried over to the stripped body."""
    index = source.vertex_groups["scalp"].index
    group = body.vertex_groups.new(name="scalp")
    for new, old in enumerate(keep.tolist()):
        if any(e.group == index and e.weight > 0.0 for e in source.data.vertices[old].groups):
            group.add([new], 1.0, "REPLACE")


def dress(obj: bpy.types.Object, name: str, armature: bpy.types.Object) -> None:
    obj.name = obj.data.name = name
    if name != "human_body":
        obj.data.materials.clear()
        obj.data.materials.append(bpy.data.materials.new(name))
    for polygon in obj.data.polygons:
        polygon.use_smooth = True
    obj.parent = armature
    modifier = obj.modifiers.new("CAF skeleton", "ARMATURE")
    modifier.object = armature


def export(out: Path, armature: bpy.types.Object, parts: list[bpy.types.Object]) -> None:
    bpy.ops.object.select_all(action="DESELECT")
    for obj in [armature, *parts]:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = armature
    bpy.ops.export_scene.gltf(
        filepath=str(out), export_format="GLB", use_selection=True, export_skins=True, export_morph=True,
        export_animations=False, export_yup=True, export_apply=False, export_image_format="NONE",
    )


KIT_MODEL = Path(__file__).resolve().parents[2] / "inputs/kit_garments.glb"


def export_kit_model(garments: list[bpy.types.Object]) -> None:
    """The long rash guard and the shorts alone (rest pose, no skin or
    morphs), in that order: the model tools/rashguard_kit paints on."""
    bpy.ops.object.select_all(action="DESELECT")
    copies = []
    for number, name in enumerate(("human_rash_long", "human_shorts")):
        source = next(g for g in garments if g.name == name)
        copy = source.copy()
        copy.data = source.data.copy()
        bpy.context.scene.collection.objects.link(copy)
        copy.shape_key_clear()
        copy.modifiers.clear()
        copy.parent = None
        copy.matrix_world.identity()
        copy.name = copy.data.name = f"kit_{number}_{name}"
        copy.select_set(True)
        copies.append(copy)
    bpy.ops.export_scene.gltf(filepath=str(KIT_MODEL), export_format="GLB", use_selection=True, export_skins=False,
                              export_morph=False, export_animations=False, export_yup=True, export_materials="NONE")
    for copy in copies:
        bpy.data.objects.remove(copy, do_unlink=True)


def dressed_outfits(wardrobe: human_outfits.Wardrobe, caf: dict, armature: bpy.types.Object) -> list[bpy.types.Object]:
    """Officials' and coaches' clothes (human_outfits) as parts."""
    rest, offsets = wardrobe.measure()
    made = []
    for name, source in human_outfits.objects(MPFB_BONES).items():
        if name.startswith("shoes"):
            rest[name] = human_outfits.tucked_socks(rest[name], caf)
        part = strip(source, None)
        write_points(part, rest[name], [(shape, moved[name]) for shape, moved in offsets.items()])
        write_weights(part, *human_outfits.caf_weights(rest[name], wardrobe.weights[name], MPFB_BONES, caf))
        dress(part, f"human_{name}", armature)
        made.append(part)
    return made


def report(shapes: list, caf_names: list[str], counts: dict[str, int], stature: float) -> dict:
    return {
        "source": {"mpfb": MPFB_VERSION, "assets": "makehuman_system_assets_cc0", "rig": human_mpfb.RIG,
                   "proxies": [f"{folder}/{name}" for _, folder, name, _ in human_mpfb.PROXIES]},
        "caf_stature_m": round(stature, 4),
        "vertices": counts,
        "bones": caf_names,
        "neutral": {"macros": human_shapes.NEUTRAL, "race": human_shapes.THIRDS},
        "shapes": [{"name": s.name, "kind": s.kind, **{k: v for k, v in s.params}} for s, _, _ in shapes],
    }


def main(reference: str, out: str) -> None:
    out_path = Path(out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    armature, caf, stature = import_reference(reference)
    neutral = human_mpfb.sample(human_shapes.NEUTRAL, human_shapes.THIRDS, keep=True)
    body_obj = neutral.objects[1]
    keep = human_mpfb.body_vertices(body_obj)
    every_weight = human_mpfb.bone_weights(body_obj, MPFB_BONES)
    weights = human_fit.normalized(every_weight[keep])
    fitter = Fitter(caf, stature, keep, weights)
    bases = {"male": fitter.lay(neutral), "female": fitter.lay(sample_shape(human_shapes.BASES["female"]))}
    measured = measure_shapes(fitter, bases)
    body_points, proxy_points = bases["male"]
    caf_weights, caf_names = human_fit.caf_weights(body_points, weights, MPFB_BONES, caf)
    caf_weights = human_fit.strongest(human_fit.soften_joints(body_points, caf_weights, caf_names, caf))
    body = strip(body_obj, keep)
    write_points(body, body_points, [(s.name, d) for s, d, _ in measured])
    write_weights(body, caf_weights, caf_names)
    dress(body, "human_body", armature)
    garments, frames = human_garments.build(body, caf)
    mark_scalp(body, body_obj, keep)
    garments.append(human_garments.scalp(body, "human_hair_buzz"))
    body.vertex_groups.remove(body.vertex_groups["scalp"])
    slots = human_garments.mark_covered(body, caf, {slot: bpy.data.materials.new(slot) for slot in human_garments.SLOTS})
    parts = [body]
    for garment in garments:
        dress(garment, garment.name, armature)
        parts.append(garment)
    for folder, proxy in zip(human_mpfb.PARTS, neutral.objects[2:]):
        part = strip(proxy, None)
        write_points(part, proxy_points[folder], [(s.name, m[folder]) for s, _, m in measured])
        write_weights(part, np.ones((len(proxy_points[folder]), 1)), [HEAD_BONE])
        dress(part, f"human_{folder}", armature)
        parts.append(part)
    parts += dressed_outfits(human_outfits.Wardrobe(fitter, human_outfits.filled(every_weight, neutral.body), MPFB_BONES), caf, armature)
    export_kit_model(garments)
    export(out_path, armature, parts)
    if os.environ.get("HUMAN_BLEND"):
        bpy.ops.wm.save_as_mainfile(filepath=os.environ["HUMAN_BLEND"])
    counts = {part.name: len(part.data.vertices) for part in parts}
    out_path.with_suffix(".json").write_text(json.dumps({**report(measured, caf_names, counts, stature), "kit_uv": frames, "body_faces": slots}, indent=2) + "\n")
    print(f"built {out_path}: {counts}, {len(measured)} shapes, {len(caf_names)} CAF bones, stature {stature:.3f} m")


if __name__ == "__main__":
    main(*sys.argv[sys.argv.index("--") + 1:])

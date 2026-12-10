"""Rig a generated base body on the original CAF skeleton (146 "Bip ..." bones).

Operator 07/12/2026: a generic body made with an image-to-3D generator becomes
the base of the fighters. The body arrives unrigged, 1 m tall, in its own
A-pose. This script, run inside Blender 4.2 (headless):

1. imports a CAF character (reference: skeleton in the original rest pose and
   its skinned part meshes) and the generated body;
2. scales the body to the reference's height and stands it on the same floor;
3. turns the reference's upper arms, thighs, hands and fingers so they lie
   along the body's (pose_match: shoulder -> fingertip, hip -> foot, each
   finger root -> fingertip);
4. copies the bone weights from the posed reference surface to the body
   where the two surfaces agree and interpolates the rest over the body
   (skin_weights), at most 4 bones per vertex;
5. bends the body back into the original rest pose (the pose turned into a
   temporary rest, then the original rest posed and applied);
6. pushes the reference's rash guard and shorts out where the generated skin
   bulges over them ("garment_fit" in the report: rest position and offset
   per moved vertex, applied by GenericBaseBody to every CAF fighter's
   garments), and tucks the drawn skin still outside the cloth under it
   (garment_cover);
7. splits the body into five material slots by what covers it in the
   fitted reference (CafCharacter hides the covered ones so skin never pokes
   through the cloth): "skin" (always shown), "torso" (under the rash guard's
   body and short sleeves), "sleeves" (under the rest of its long sleeves),
   "shorts" (under the fight shorts), "scalp" (under the haircut's skin cap);
   the report also carries "hair_fit", the scale and shift that lay the CAF
   haircut on its skull, and the height below which the CAF cap is dropped;
8. exports the body skinned to the untouched CAF skeleton as GLB, so
   CafCharacter re-binds it by bone name like any CAF part, plus a 2048 px
   colour and normal map and <out>.json with the texture's mean skin colour
   (the tone CafCharacter tints from).

Usage:
    ~/tools/blender/blender --background --python tools/blender/rig_generic_body.py -- \
        <body.fbx|glb> <reference_caf.glb> <out.glb>
"""

from __future__ import annotations

import json
import math
import sys
from pathlib import Path

import bpy
import mathutils
from mathutils.bvhtree import BVHTree

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pose_match  # noqa: E402
import skin_weights  # noqa: E402
from caf_parts import dominant_bone, part_name, to_godot, world_vertices  # noqa: E402
from garment_cover import GARMENT_PREFIXES, Uniform, cover_slot, fit_garments, tuck_under  # noqa: E402

TEXTURE_PX = 2048
SLOTS = ("skin", "torso", "sleeves", "shorts", "scalp")
## The skin cap hugs the skull: only skin lying under the fitted cap (inside
## it, within SCALP_M) hides; hiding skin beside its edge opened the forehead.
SCALP_M = 0.03
## The fitted haircut sits this much wider than the generated skull.
HAIR_CLEARANCE = 1.06


def import_reference(path: str) -> tuple[bpy.types.Object, list[bpy.types.Object]]:
    bpy.ops.import_scene.gltf(filepath=path)
    armature = next(o for o in bpy.context.scene.objects if o.type == "ARMATURE")
    parts = [o for o in bpy.context.scene.objects if o.type == "MESH" and o.vertex_groups]
    for obj in list(bpy.context.scene.objects):
        if obj.type == "MESH" and not obj.vertex_groups:
            bpy.data.objects.remove(obj)  # the importer's bone display shapes
    return armature, parts


def import_body(path: str) -> bpy.types.Object:
    before = set(bpy.context.scene.objects)
    if path.lower().endswith(".fbx"):
        bpy.ops.import_scene.fbx(filepath=path)
    else:
        bpy.ops.import_scene.gltf(filepath=path)
    meshes = [o for o in bpy.context.scene.objects if o not in before and o.type == "MESH"]
    if len(meshes) != 1:
        raise SystemExit(f"expected one body mesh in {path}, got {len(meshes)}")
    body = meshes[0]
    for obj in bpy.context.scene.objects:
        if obj not in before and obj is not body:
            obj.parent = None
    body.parent = None
    return body


def apply_transform(obj: bpy.types.Object) -> None:
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)


def fit_height(body: bpy.types.Object, reference: list[mathutils.Vector]) -> None:
    ## Same floor and the same head top as the reference.
    apply_transform(body)
    points = world_vertices(body)
    low, high = min(p.z for p in points), max(p.z for p in points)
    ref_low, ref_high = min(p.z for p in reference), max(p.z for p in reference)
    scale = (ref_high - ref_low) / (high - low)
    body.scale = (scale, scale, scale)
    body.location = (0.0, 0.0, ref_low - low * scale)
    apply_transform(body)


def bake_to_rest(body: bpy.types.Object, armature: bpy.types.Object) -> None:
    ## The body fits the posed skeleton; make that pose a temporary rest,
    ## pose the original rest and keep the deformed body.
    temporary = armature.copy()
    temporary.data = armature.data.copy()
    bpy.context.scene.collection.objects.link(temporary)
    bpy.ops.object.select_all(action="DESELECT")
    bpy.context.view_layer.objects.active = temporary
    temporary.select_set(True)
    bpy.ops.object.mode_set(mode="POSE")
    bpy.ops.pose.armature_apply(selected=False)
    for bone in armature.data.bones:  # parents come before children
        temporary.pose.bones[bone.name].matrix = bone.matrix_local.copy()
        bpy.context.view_layer.update()
    bpy.ops.object.mode_set(mode="OBJECT")
    modifier = body.modifiers.new("to_rest", "ARMATURE")
    modifier.object = temporary
    bpy.ops.object.select_all(action="DESELECT")
    body.select_set(True)
    bpy.context.view_layer.objects.active = body
    bpy.ops.object.modifier_apply(modifier=modifier.name)
    bpy.data.objects.remove(temporary)


def weight_source(part: bpy.types.Object) -> bool:
    ## Parts the weights come from: the skin-shaded pieces (the haircut's cap
    ## is the skull) and the two garments, the only surface the CAF has over
    ## the torso and the hips. Eyes, lashes, teeth and hair strands follow
    ## face and hair bones the generated head has no use for.
    name = part_name(part)
    return "yVFighterSkin" in name or name.startswith(GARMENT_PREFIXES)


def cap_tree(parts: list[bpy.types.Object], place: mathutils.Matrix) -> BVHTree | None:
    ## BVH of the haircut's skin cap (rest pose) moved by `place` (laid on the
    ## generated skull).
    points: list[mathutils.Vector] = []
    faces: list[tuple[int, ...]] = []
    for part in parts:
        if not part_name(part).startswith("ha_yVFighterSkin"):
            continue
        offset = len(points)
        points.extend(place @ part.matrix_world @ v.co for v in part.data.vertices)
        faces.extend(tuple(offset + i for i in poly.vertices) for poly in part.data.polygons)
    return BVHTree.FromPolygons(points, faces) if faces else None


def under(tree: BVHTree | None, body: bpy.types.Object, poly: bpy.types.MeshPolygon, reach: float) -> bool:
    ## True when the surface lies straight out of every corner of the face,
    ## within `reach` (a face half under the cap's edge stays drawn).
    if tree is None:
        return False
    rotation = body.matrix_world.to_3x3()
    for index in poly.vertices:
        vertex = body.data.vertices[index]
        normal = (rotation @ vertex.normal).normalized()
        start = body.matrix_world @ vertex.co - normal * 0.002
        if tree.ray_cast(start, normal, reach)[0] is None:
            return False
    return True


def scalp_floor(body: bpy.types.Object) -> float:
    ## Lowest height (Godot Y) of the skin the cap replaces: the CAF cap below
    ## it is only painted stubble, poking through the generated jaw and neck.
    heights = [(body.matrix_world @ poly.center).z for poly in body.data.polygons if SLOTS[poly.material_index] == "scalp"]
    return round(min(heights), 4) if heights else 0.0


def split_by_cover(body: bpy.types.Object, parts: list[bpy.types.Object], hair: mathutils.Matrix) -> dict[str, int]:
    ## Material slot per face: shorts, torso, sleeves, the haircut's scalp,
    ## else skin.
    uniform = Uniform(parts)
    scalp = cap_tree(parts, hair)
    body.data.materials.clear()
    for slot in SLOTS:
        body.data.materials.append(bpy.data.materials.new(slot))
    counts = dict.fromkeys(SLOTS, 0)
    for poly in body.data.polygons:
        slot = cover_slot(uniform, body, poly)
        slot = "scalp" if slot == "skin" and under(scalp, body, poly, SCALP_M) else slot
        poly.material_index = SLOTS.index(slot)
        counts[slot] += 1
    return counts


def head_box(objs: list[bpy.types.Object]) -> tuple[mathutils.Vector, mathutils.Vector] | None:
    ## World bounds of the cranium: the vertices that mostly follow the Head
    ## bone, above half the head's height (jaw and neck differ between bodies).
    points = [obj.matrix_world @ v.co for obj in objs for v in obj.data.vertices if dominant_bone(obj, v).endswith("Head")]
    if not points:
        return None
    middle = (min(p.z for p in points) + max(p.z for p in points)) / 2
    points = [p for p in points if p.z >= middle]
    low = mathutils.Vector([min(p[i] for p in points) for i in range(3)])
    high = mathutils.Vector([max(p[i] for p in points) for i in range(3)])
    return low, high


def hair_fit(body: bpy.types.Object, parts: list[bpy.types.Object]) -> tuple[mathutils.Matrix, dict[str, list[float]]]:
    ## Per-axis scale about the CAF head's centre, plus the shift between the
    ## head centres, that lays the CAF haircut (cap, strands, beard) on the
    ## generated skull, HAIR_CLEARANCE wider so the cap covers the skin.
    ## Written in glTF/Godot axes: Blender (x, y, z) -> (x, z, -y).
    # The CAF skin has no skull under the haircut: its skin cap is the skull.
    reference = [part for part in parts if part_name(part).startswith(("bo_yVFighterSkin", "ha_yVFighterSkin"))]
    caf = head_box(reference)
    generated = head_box([body])
    if caf is None or generated is None:
        return mathutils.Matrix.Identity(4), {"center": [0.0, 0.0, 0.0], "scale": [1.0, 1.0, 1.0], "offset": [0.0, 0.0, 0.0]}
    caf_center = (caf[0] + caf[1]) / 2
    shift = (generated[0] + generated[1]) / 2 - caf_center
    ratio = [HAIR_CLEARANCE * (generated[1][i] - generated[0][i]) / max(1e-4, caf[1][i] - caf[0][i]) for i in range(3)]
    scale = mathutils.Matrix.Diagonal((*ratio, 1.0))
    place = mathutils.Matrix.Translation(caf_center + shift) @ scale @ mathutils.Matrix.Translation(-caf_center)
    return place, {
        "center": to_godot(caf_center),
        "scale": [round(ratio[0], 4), round(ratio[2], 4), round(ratio[1], 4)],
        "offset": to_godot(shift),
    }


def save_textures(body: bpy.types.Object, out: str) -> dict[str, str]:
    ## The generator's colour and normal maps at TEXTURE_PX, next to the GLB.
    saved: dict[str, str] = {}
    images = {Path(image.filepath).name.lower(): image for image in bpy.data.images if image.size[0] > 0}
    for kind, word in (("albedo", "basecolor"), ("normal", "normal")):
        image = next((img for name, img in images.items() if word in name), None)
        if image is None:
            continue
        copy = image.copy()
        copy.scale(TEXTURE_PX, TEXTURE_PX)
        path = str(Path(out).with_name(Path(out).stem + f"_{kind}.png"))
        copy.filepath_raw = path
        copy.file_format = "PNG"
        copy.save()
        saved[kind] = Path(path).name
    return saved


def mean_skin(body: bpy.types.Object) -> list[float]:
    ## Mean colour of the albedo under the "skin" faces (sampled at UV centres).
    image = next((img for img in bpy.data.images if "basecolor" in Path(img.filepath).name.lower() and img.size[0] > 0), None)
    if image is None or not body.data.uv_layers:
        return [0.76, 0.57, 0.45]
    width, height = image.size
    pixels = image.pixels[:]
    uv = body.data.uv_layers.active.data
    total = [0.0, 0.0, 0.0]
    count = 0
    for poly in body.data.polygons:
        if SLOTS[poly.material_index] != "skin" or poly.index % 7:
            continue
        u = sum(uv[i].uv.x for i in poly.loop_indices) / poly.loop_total
        v = sum(uv[i].uv.y for i in poly.loop_indices) / poly.loop_total
        x = min(width - 1, max(0, int(u * width)))
        y = min(height - 1, max(0, int(v * height)))
        base = (y * width + x) * 4
        for channel in range(3):
            total[channel] += pixels[base + channel]
        count += 1
    return [round(value / max(1, count), 4) for value in total]


def export(body: bpy.types.Object, armature: bpy.types.Object, out: str) -> None:
    for pose_bone in armature.pose.bones:
        pose_bone.matrix_basis = mathutils.Matrix.Identity(4)
    body.parent = armature
    modifier = body.modifiers.new("skeleton", "ARMATURE")
    modifier.object = armature
    body.name = "generic_body"
    bpy.ops.object.select_all(action="DESELECT")
    body.select_set(True)
    armature.select_set(True)
    bpy.ops.export_scene.gltf(
        filepath=out, export_format="GLB", use_selection=True, export_skins=True,
        export_animations=False, export_yup=True, export_materials="EXPORT", export_image_format="NONE",
    )


def face_like_reference(body: bpy.types.Object, ref_points: list[mathutils.Vector]) -> None:
    """Turn the generated body to the reference's axes: arm span along X, facing
    the same way. The Tripo exports of 09/12/2026 (A-pose images) come with
    the arm span along Y, and the fit then missed the arms entirely (90% of the
    weights interpolated, fingertips 10 cm off)."""
    import rig_referee  # the toe-versus-heel facing test; imported late (it imports this module)

    points = world_vertices(body)
    span_x = max(p.x for p in points) - min(p.x for p in points)
    span_y = max(p.y for p in points) - min(p.y for p in points)
    if span_y > span_x:
        body.matrix_world = mathutils.Matrix.Rotation(math.pi / 2, 4, "Z") @ body.matrix_world
        bpy.context.view_layer.update()
    if rig_referee.facing(world_vertices(body)) * rig_referee.facing(ref_points) < 0:
        body.matrix_world = mathutils.Matrix.Rotation(math.pi, 4, "Z") @ body.matrix_world
        bpy.context.view_layer.update()


def clean_weights(body: bpy.types.Object, armature: bpy.types.Object) -> int:
    """Hand weights from the fitted finger chains (hand_weights), before the
    bake moves the rest mesh by these weights. Returns the vertices rewritten."""
    import hand_weights  # imported late: Blender-only module

    hand_weights.smooth_armpits(body)
    return hand_weights.weigh_hands(body, armature)


def main(argv: list[str]) -> None:
    body_path, reference_path, out = argv
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    armature, parts = import_reference(reference_path)
    ref_points = [p for part in parts for p in world_vertices(part)]
    body = import_body(body_path)
    face_like_reference(body, ref_points)
    fit_height(body, ref_points)
    pose_match.match_limbs(armature, ref_points, body)
    arm_scale = pose_match.fit_arm_length(armature, body)
    for pose_bone in armature.pose.bones:
        pose_bone.matrix_basis = mathutils.Matrix.Identity(4)
    bpy.context.view_layer.update()
    fingertips = pose_match.match_limbs(armature, ref_points, body)
    surface = skin_weights.posed_surface([part for part in parts if weight_source(part)])
    inpainted = skin_weights.transfer_weights(body, surface)
    bpy.data.objects.remove(surface)
    hand_vertices = clean_weights(body, armature)
    bake_to_rest(body, armature)
    for pose_bone in armature.pose.bones:
        pose_bone.matrix_basis = mathutils.Matrix.Identity(4)
    bpy.context.view_layer.update()
    hair_place, hair_report = hair_fit(body, parts)
    garment_fit = fit_garments(body, parts)
    counts = split_by_cover(body, parts, hair_place)
    tucked = tuck_under(body, Uniform(parts), SLOTS)
    hair_report["floor"] = scalp_floor(body)
    textures = save_textures(body, out)
    report = {
        "skin_average": mean_skin(body), "faces": counts, "arm_scale": arm_scale, "hand_vertices": hand_vertices, "fingertip_gap": fingertips, "inpainted_vertices": inpainted, "tucked_vertices": tucked,
        "hair_fit": hair_report, **textures, "garment_fit": garment_fit,
    }
    for part in parts:
        bpy.data.objects.remove(part)
    export(body, armature, out)
    Path(out).with_suffix(".json").write_text(json.dumps(report, indent=2) + "\n")
    summary = {key: value for key, value in report.items() if key != "garment_fit"}
    print(f"rigged {body_path} -> {out}: {len(body.data.vertices)} vertices, {len(body.vertex_groups)} bone groups, {len(garment_fit)} garment offsets, {summary}")


if __name__ == "__main__":
    main(sys.argv[sys.argv.index("--") + 1 :])

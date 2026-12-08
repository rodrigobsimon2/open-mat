"""The CAF rash guard and fight shorts over a generated body.

Which body faces the uniform covers (so covered skin is never drawn), the
garment vertices pushed out over bulkier skin ("garment_fit"), and the drawn
skin tucked under the cloth where it still pokes through.
"""

from __future__ import annotations

from pathlib import Path

import bpy
import mathutils
from mathutils.bvhtree import BVHTree
from mathutils.interpolate import poly_3d_calc

from caf_parts import dominant_bone, part_name, to_godot, world_vertices

## A body face is under a garment when the line along the skin's normal at
## every corner crosses the garment: inside the skin within COVER_M (the
## generated body is bulkier in places) or just outside it; past a hem the
## line crosses nothing. (Reading the cover on the CAF skin and
## transferring it failed: the CAF body has no skin under the rash guard.)
COVER_M = 0.09
## Skin deeper under the cloth than SNUG_M stays drawn: it never shows through,
## and through the loose CAF collar it is the neck one sees (hiding it left a
## jagged hole at the throat).
SNUG_M = 0.012
## The CAF garments fitted over the generated skin (fit_garments).
GARMENT_PREFIXES = ("rg_yVFur", "pa_s")
GARMENT_CLEARANCE_M = 0.004
## The shorts' waistband lies on the rash guard's hem in the CAF (no gap). A
## garment vertex within SEAM_ZONE_M of the other garment is left alone:
## pushed from the skin one by one, the waistband and the hem came out ragged
## and the shorts' black lining showed in teeth along the waist. The skin
## under the overlap is hidden or tucked (operator review 08/12/2026).
SEAM_ZONE_M = 0.03
GARMENT_REACH_M = 0.03
## The rash guard's short-sleeve cut (CafStandardUniform.SLEEVE_MASK): arm
## faces under its opaque part are always covered; the rest of the sleeve only
## under long sleeves.
SLEEVE_MASK = Path(__file__).resolve().parents[2] / "godot/assets/caf/uniform/short_sleeve_mask.png"
## CAF bone names are cut at 15 characters ("Bip L UpArmTwis").
ARM_WORDS = ("UpperArm", "Forearm", "Hand", "Finger", "UpArmTwis", "ForeTwist")
## Drawn skin within TUCK_REACH_M outside the opaque cloth is laid TUCK_M under
## it: the garments have few faces and are only pushed out at their own
## vertices, so the denser skin came through between them. At the waist it was
## the trunks painted on the generated body, showing in dark teeth over the
## waistband; at the short sleeves' hem, a frayed edge (operator review
## 08/12/2026: 433 vertices, up to 3 cm out).
TUCK_REACH_M = 0.03
TUCK_M = 0.0015
## The nearest cloth point counts when it lies straight under the skin, not
## on the garment's border (the neck stands clear of the collar's edge).
TUCK_SIDE_M = 0.001
DRAWN_SLOTS = ("skin", "sleeves")


class SleeveMask:
    ## Alpha of the short-sleeve cut at a point of a rash guard face.
    def __init__(self, path: Path) -> None:
        image = bpy.data.images.load(str(path)) if path.exists() else None
        self.size = tuple(image.size) if image else (0, 0)
        self.pixels = image.pixels[:] if image else []

    def opaque(self, part: bpy.types.Object, poly: bpy.types.MeshPolygon, point: mathutils.Vector) -> bool:
        ## True where the short sleeve still has cloth at `point` (world) of
        ## the face. (One answer per face left a band of skin drawn under the
        ## last, wide row of sleeve faces: it poked through the hem.)
        width, height = self.size
        if not width or not part.data.uv_layers:
            return False
        uv = part.data.uv_layers.active.data
        corners = [part.matrix_world @ part.data.vertices[i].co for i in poly.vertices]
        shares = poly_3d_calc(corners, point)
        at = sum((uv[loop].uv * share for loop, share in zip(poly.loop_indices, shares)), mathutils.Vector((0.0, 0.0)))
        x = min(width - 1, max(0, int(at.x % 1.0 * width)))
        y = min(height - 1, max(0, int(at.y % 1.0 * height)))
        return self.pixels[(y * width + x) * 4 + 3] > 0.5


class Uniform:
    ## The rash guard and the fight shorts in one BVH, with the slot each
    ## point of them covers ("shorts"; "torso": the rash guard's body and
    ## short sleeves; "sleeves": the rest of the long sleeves).
    def __init__(self, parts: list[bpy.types.Object]) -> None:
        self.mask = SleeveMask(SLEEVE_MASK)
        points: list[mathutils.Vector] = []
        faces: list[tuple[int, ...]] = []
        self.sources: list[tuple[bpy.types.Object, bpy.types.MeshPolygon]] = []
        for part in parts:
            if not part_name(part).startswith(GARMENT_PREFIXES):
                continue
            offset = len(points)
            points.extend(part.matrix_world @ v.co for v in part.data.vertices)
            for poly in part.data.polygons:
                faces.append(tuple(offset + i for i in poly.vertices))
                self.sources.append((part, poly))
        self.tree = BVHTree.FromPolygons(points, faces) if faces else None

    def slot_at(self, face: int, point: mathutils.Vector) -> str:
        part, poly = self.sources[face]
        if part_name(part).startswith("pa_s"):
            return "shorts"
        bone = dominant_bone(part, part.data.vertices[poly.vertices[0]])
        arm = any(word in bone for word in ARM_WORDS)
        return "sleeves" if arm and not self.mask.opaque(part, poly, point) else "torso"

    def covering(self, point: mathutils.Vector, normal: mathutils.Vector) -> str | None:
        ## Slot of the nearest garment point the skin's normal line crosses:
        ## inward within COVER_M (the bulkier skin over the cloth) or outward
        ## within SNUG_M (cloth hugging the skin). Past a collar or a hem the
        ## line crosses nothing: the nearest-point test hid the nape above the
        ## folded collar and opened holes there.
        if self.tree is None:
            return None
        best: tuple[float, int, mathutils.Vector] | None = None
        for direction, reach in ((normal, SNUG_M), (-normal, COVER_M)):
            hit = self.tree.ray_cast(point, direction, reach)
            if hit[0] is not None and (best is None or hit[3] < best[0]):
                best = (hit[3], hit[2], hit[0])
        return self.slot_at(best[1], best[2]) if best else None


def cover_slot(uniform: Uniform, body: bpy.types.Object, poly: bpy.types.MeshPolygon) -> str:
    ## The garment slot over the face when cloth lies across every corner
    ## (a face straddling a hem stays skin: hiding it opened holes along the
    ## collar and the sleeve hem); the most covering slot wins.
    rank = {"skin": 0, "sleeves": 1, "torso": 2, "shorts": 2}
    rotation = body.matrix_world.to_3x3()
    slots = []
    for index in poly.vertices:
        vertex = body.data.vertices[index]
        slot = uniform.covering(body.matrix_world @ vertex.co, (rotation @ vertex.normal).normalized())
        if slot is None:
            return "skin"
        slots.append(slot)
    return min(slots, key=lambda slot: rank[slot])


def garment_tree(parts: list[bpy.types.Object], prefix: str) -> BVHTree | None:
    points: list[mathutils.Vector] = []
    faces: list[tuple[int, ...]] = []
    for part in parts:
        if part_name(part).startswith(prefix):
            faces.extend(tuple(len(points) + i for i in poly.vertices) for poly in part.data.polygons)
            points.extend(world_vertices(part))
    return BVHTree.FromPolygons(points, faces) if faces else None


def fit_garments(body: bpy.types.Object, parts: list[bpy.types.Object]) -> list[list[float]]:
    ## Pushes every rash guard and shorts vertex the generated skin bulges over
    ## (up to GARMENT_REACH_M) out to GARMENT_CLEARANCE_M above the skin, along
    ## the skin's normal, except where the two garments overlap (SEAM_ZONE_M).
    ## The generated nape sits behind the CAF collar: the skin covered the
    ## collar. Returns [x, y, z, dx, dy, dz] per moved vertex, rest position
    ## and offset in Godot axes (GenericBaseBody moves the CAF garments by
    ## position).
    skin = BVHTree.FromPolygons(world_vertices(body), [tuple(poly.vertices) for poly in body.data.polygons])
    trees = {prefix: garment_tree(parts, prefix) for prefix in GARMENT_PREFIXES}  # the CAF shapes
    moved: dict[tuple[float, ...], list[float]] = {}  # split vertices share a row
    for part in parts:
        prefix = next((prefix for prefix in GARMENT_PREFIXES if part_name(part).startswith(prefix)), None)
        if prefix is None:
            continue
        others = [tree for name, tree in trees.items() if name != prefix and tree is not None]
        inverse = part.matrix_world.inverted()
        for vertex in part.data.vertices:
            point = part.matrix_world @ vertex.co
            hit = skin.find_nearest(point, GARMENT_REACH_M)
            if hit[0] is None or any(tree.find_nearest(point, SEAM_ZONE_M)[0] is not None for tree in others):
                continue
            gap = (point - hit[0]).dot(hit[1])
            if gap >= GARMENT_CLEARANCE_M:
                continue
            offset = hit[1] * (GARMENT_CLEARANCE_M - gap)
            vertex.co = inverse @ (point + offset)
            moved[tuple(to_godot(point))] = to_godot(point) + to_godot(offset)
    return list(moved.values())


def tuck_under(body: bpy.types.Object, uniform: Uniform, slots: tuple[str, ...]) -> int:
    ## Lays the drawn skin vertices lying outside the opaque cloth just under
    ## it. `slots`: the body's material slot names. Returns how many moved.
    if uniform.tree is None:
        return 0
    drawn = {i for poly in body.data.polygons if slots[poly.material_index] in DRAWN_SLOTS for i in poly.vertices}
    inverse = body.matrix_world.inverted()
    moved = 0
    for index in drawn:
        vertex = body.data.vertices[index]
        point = body.matrix_world @ vertex.co
        location, normal, face, _distance = uniform.tree.find_nearest(point, TUCK_REACH_M)
        if location is None or uniform.slot_at(face, location) == "sleeves":
            continue
        out = (point - location).dot(normal)
        if out <= -TUCK_M or ((point - location) - normal * out).length > TUCK_SIDE_M:
            continue
        vertex.co = inverse @ (location - normal * TUCK_M)
        moved += 1
    return moved

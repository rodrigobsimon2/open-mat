"""Rash guard and fight shorts cut from the base body's own topology.

Operator 09/12/2026: "roupas novas na base". A garment is a piece of the
body mesh trimmed with planes, lifted off the skin and smoothed into cloth,
so it keeps the body's weights and every morph: whatever body the morphs
make, the cloth follows. The skin it covers is put in its own material slot
("torso", "sleeves", "shorts") and is not drawn while the garment is worn.

Called by build_human_base.py; Blender axes (x to the fighter's left, -y the
way he faces, z up), in the CAF rest pose.
"""

from __future__ import annotations

from dataclasses import dataclass

import bmesh
import bpy
import numpy as np

import human_fit

SIDES = (("L", 1.0), ("R", -1.0))
## Bare in a fighter: head, hands, legs, feet (and sleeves, in short sleeves).
## Officials and coaches show fewer (HumanOutfits).
SLOTS = ("head", "hands", "legs", "feet", "collar", "torso", "upper", "sleeves", "wrists", "shorts")
## Crew neck: a plane through this point, lower at the throat than the nape.
NECK_POINT = (0.0, 0.0, 1.512)
NECK_NORMAL = (0.0, -0.42, 0.91)
## The collar's plane stops here, short of the shoulders.
NECK_HALF_WIDTH = 0.13
## Rash guard hem, tucked into the shorts (waist at SHORTS_TOP).
RASH_HEM_Z = 0.94
SHORTS_TOP_Z = 1.035
## Cuffs along the forearm / upper arm, and the shorts' hem along the thigh.
LONG_CUFF_T = 0.93
SHORT_CUFF_T = 0.56
SHORTS_HEM_T = 0.56
COLLAR_Z = 1.40
UPPER_T = 0.25
WRIST_T = 0.70
ANKLE_T = 0.80
## Skin is hidden this far inside a garment's edges.
TUCK_M = 0.02
RASH_CLEARANCE_M = 0.004
## Under the shorts the rash guard lies closer, so it never shows through.
RASH_TUCKED_M = 0.0015
WAIST_CLEARANCE_M = 0.009
SHORTS_HEM_EASE_M = 0.024
SCALP_LIFT_M = 0.0015
SCALP_FADE_M = 0.03
ARM_BONES = ("UpperArm", "UpArmTwis", "Forearm", "ForeTwist", "Hand")


@dataclass(frozen=True)
class Cut:
    """Trim plane: what lies on the `normal` side of `point` is removed,
    among the faces whose vertices all satisfy `side` (0 anywhere, +1 / -1
    the left / right limb, beyond `reach` metres from the midline; with
    `half_width`, no further than that from the midline)."""

    point: np.ndarray
    normal: np.ndarray
    side: float = 0.0
    reach: float = 0.0
    half_width: float = 9.0

    def judges(self, points: np.ndarray) -> np.ndarray:
        """True for the points this plane may remove."""
        x = points[:, 0]
        near = np.abs(x) <= self.half_width
        return near if self.side == 0.0 else near & (x * self.side >= self.reach - 1e-6)


def lerp(a: np.ndarray, b: np.ndarray, t: float) -> np.ndarray:
    return np.asarray(a) + (np.asarray(b) - np.asarray(a)) * t


def limb(caf: dict, side: str, start: str, end: str) -> tuple[np.ndarray, np.ndarray]:
    return caf[f"Bip {side} {start}"], caf[f"Bip {side} {end}"]


def limb_cut(caf: dict, side: str, sign: float, start: str, end: str, t: float, reach: float) -> Cut:
    a, b = limb(caf, side, start, end)
    return Cut(lerp(a, b, t), human_fit.unit(b - a), sign, reach)


def rash_cuts(caf: dict, long_sleeves: bool) -> list[Cut]:
    cuts = [Cut(np.array(NECK_POINT), np.array(NECK_NORMAL), half_width=NECK_HALF_WIDTH), Cut(np.array([0, 0, RASH_HEM_Z]), np.array([0, 0, -1.0]))]
    for side, sign in SIDES:
        if long_sleeves:
            cuts.append(limb_cut(caf, side, sign, "Forearm", "Hand", LONG_CUFF_T, 0.40))
        else:
            cuts.append(limb_cut(caf, side, sign, "UpperArm", "Forearm", SHORT_CUFF_T, 0.23))
    return cuts


def shorts_cuts(caf: dict) -> list[Cut]:
    cuts = [Cut(np.array([0, 0, SHORTS_TOP_Z]), np.array([0, 0, 1.0]))]
    return cuts + [limb_cut(caf, side, sign, "Thigh", "Calf", SHORTS_HEM_T, 0.0) for side, sign in SIDES]


def trim(obj: bpy.types.Object, cuts: list[Cut]) -> None:
    """Cuts the mesh with planes; shape keys and weights are interpolated
    along the cut by bmesh."""
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    for cut in cuts:
        judged = {v for v, ok in zip(mesh.verts, cut.judges(np.array([v.co for v in mesh.verts]))) if ok}
        faces = [f for f in mesh.faces if all(v in judged for v in f.verts)]
        verts = {v for f in faces for v in f.verts}
        edges = {e for f in faces for e in f.edges}
        bmesh.ops.bisect_plane(mesh, geom=[*verts, *edges, *faces], dist=0.0008, plane_co=cut.point, plane_no=cut.normal,
                               clear_outer=True, clear_inner=False)
    keep_largest(mesh)
    # Twice the body's density: the cloth's silhouette reads smooth once the
    # smoothing rounds bend the new vertices.
    bmesh.ops.subdivide_edges(mesh, edges=mesh.edges[:], cuts=1, use_grid_fill=True)
    mesh.to_mesh(obj.data)
    mesh.free()


def keep_largest(mesh: bmesh.types.BMesh) -> None:
    """Drops every island but the largest (inner mouth, stray hands)."""
    unseen, islands = set(mesh.verts), []
    while unseen:
        stack = [unseen.pop()]
        island = set(stack)
        while stack:
            for edge in stack.pop().link_edges:
                for vertex in edge.verts:
                    if vertex in unseen:
                        unseen.discard(vertex)
                        island.add(vertex)
                        stack.append(vertex)
        islands.append(island)
    largest = max(islands, key=len)
    bmesh.ops.delete(mesh, geom=[v for v in mesh.verts if v not in largest], context="VERTS")


class Cloth:
    """A trimmed copy of the body as arrays: base points, morph offsets,
    weights, normals and the edges to smooth over."""

    def __init__(self, obj: bpy.types.Object) -> None:
        self.obj = obj
        mesh = obj.data
        count = len(mesh.vertices)
        self.points = key_points(mesh.shape_keys.key_blocks[0], count)
        self.deltas = {k.name: key_points(k, count) - self.points for k in mesh.shape_keys.key_blocks[1:]}
        self.names = [group.name for group in obj.vertex_groups]
        self.weights = np.zeros((count, len(self.names)))
        for vertex in mesh.vertices:
            for entry in vertex.groups:
                self.weights[vertex.index, entry.group] = entry.weight
        self.edges = np.array([e.vertices[:] for e in mesh.edges])
        faces_per_edge = np.zeros(len(self.edges), int)
        lookup = {tuple(sorted(e)): i for i, e in enumerate(self.edges.tolist())}
        for polygon in mesh.polygons:
            for key in polygon.edge_keys:
                faces_per_edge[lookup[tuple(sorted(key))]] += 1
        self.border_edges = self.edges[faces_per_edge == 1]
        self.on_border = np.zeros(count, bool)
        self.on_border[self.border_edges.ravel()] = True
        self.skin = self.points.copy()
        self.normals = self.normals_of(self.points)

    def normals_of(self, points: np.ndarray) -> np.ndarray:
        mesh = self.obj.data
        mesh.vertices.foreach_set("co", points.astype(np.float32).ravel())
        mesh.update()
        normals = np.empty(len(mesh.vertices) * 3, np.float32)
        mesh.vertices.foreach_get("normal", normals)
        return normals.reshape(-1, 3).astype(float)

    def smoothed(self, values: np.ndarray, rounds: int, share: float = 0.5) -> np.ndarray:
        """Neighbour averaging; border vertices only along the border, so a
        hem stays a hem."""
        inner = self.edges[~(self.on_border[self.edges].any(axis=1))]
        mixed = self.edges[self.on_border[self.edges].sum(axis=1) == 1]
        out = values.astype(float).copy()
        for _ in range(rounds):
            total, count = np.zeros_like(out), np.zeros(len(out))
            for edges in (inner, self.border_edges):
                for a, b in ((0, 1), (1, 0)):
                    np.add.at(total, edges[:, a], out[edges[:, b]])
                    np.add.at(count, edges[:, a], 1.0)
            for a, b in ((0, 1), (1, 0)):
                into = mixed[~self.on_border[mixed[:, a]]]
                np.add.at(total, into[:, a], out[into[:, b]])
                np.add.at(count, into[:, a], 1.0)
            mean = total / np.maximum(count, 1.0)[:, None]
            out = np.where((count > 0)[:, None], out + (mean - out) * share, out)
        return out

    def keep_clear(self, points: np.ndarray, clearance: np.ndarray) -> np.ndarray:
        gap = ((points - self.skin) * self.normals).sum(axis=1)
        return points + self.normals * np.maximum(clearance - gap, 0.0)[:, None]

    def store(self, delta_rounds: int, weight_rounds: int) -> None:
        mesh = self.obj.data
        blocks = mesh.shape_keys.key_blocks
        blocks[0].data.foreach_set("co", self.points.astype(np.float32).ravel())
        for name, delta in self.deltas.items():
            moved = self.points + self.smoothed(delta, delta_rounds)
            blocks[name].data.foreach_set("co", moved.astype(np.float32).ravel())
        mesh.vertices.foreach_set("co", self.points.astype(np.float32).ravel())
        weights = human_fit.strongest(np.clip(self.smoothed(self.weights, weight_rounds), 0.0, None))
        for group in self.obj.vertex_groups:
            group.remove(range(len(weights)))
        for column, name in enumerate(self.names):
            group = self.obj.vertex_groups[name]
            for vertex in np.flatnonzero(weights[:, column] > 1e-4):
                group.add([int(vertex)], float(weights[vertex, column]), "REPLACE")
        mesh.update()


def key_points(block, count: int) -> np.ndarray:
    values = np.empty(count * 3, np.float32)
    block.data.foreach_get("co", values)
    return values.reshape(-1, 3).astype(float)


def shape_rash_guard(cloth: Cloth) -> None:
    tucked = 1.0 - human_fit.ramp(cloth.points[:, 2], SHORTS_TOP_Z - 0.005, SHORTS_TOP_Z + 0.03)
    clearance = RASH_CLEARANCE_M + (RASH_TUCKED_M - RASH_CLEARANCE_M) * tucked
    points = cloth.points + cloth.normals * clearance[:, None]
    for _ in range(4):
        points = cloth.keep_clear(cloth.smoothed(points, 6), clearance)
    # Smoothing bridges the navel and the spine: back onto the skin where the
    # shorts cover it.
    gap = ((points - cloth.skin) * cloth.normals).sum(axis=1)
    cloth.points = points - cloth.normals * (np.maximum(gap - clearance, 0.0) * tucked)[:, None]
    cloth.store(delta_rounds=6, weight_rounds=4)


def shape_shorts(cloth: Cloth, caf: dict) -> None:
    """Loose legs: the ease over the skin grows from the waist to the hem;
    many smoothing rounds bridge the crotch and the cleft."""
    clearance = np.full(len(cloth.points), WAIST_CLEARANCE_M)
    for side, sign in SIDES:
        hip, knee = limb(caf, side, "Thigh", "Calf")
        along = human_fit.along_segment(cloth.points, hip, knee)
        mine = cloth.points[:, 0] * sign > 0.0
        ease = human_fit.ramp(along, 0.0, SHORTS_HEM_T) * (SHORTS_HEM_EASE_M - WAIST_CLEARANCE_M)
        # Facing the other leg: little room near the crotch.
        inner = np.clip(-cloth.normals[:, 0] * sign, 0.0, 1.0) * (1.0 - human_fit.ramp(along, 0.15, SHORTS_HEM_T))
        clearance = np.where(mine, WAIST_CLEARANCE_M + ease * (1.0 - 0.7 * inner), clearance)
    clearance = cloth.smoothed(clearance[:, None], 6)[:, 0]
    points = cloth.points + cloth.normals * clearance[:, None]
    for _ in range(12):
        points = cloth.keep_clear(cloth.smoothed(points, 10), clearance)
    cloth.points = cloth.keep_clear(cloth.smoothed(points, 8), clearance * 0.9)
    cloth.store(delta_rounds=30, weight_rounds=24)


def front_faces(obj: bpy.types.Object, caf: dict) -> np.ndarray:
    """True per face in front of the body's mid surface: the arm's axis on
    a sleeve, the side line (y = 0 at the ribs) elsewhere."""
    centres = np.array([p.center for p in obj.data.polygons])
    x = np.abs(centres[:, 0])
    elbow, hand = limb(caf, "L", "Forearm", "Hand")
    middle = np.interp(x, [elbow[0], hand[0]], [elbow[1], hand[1]])
    return centres[:, 1] < middle


def unwrap_front_back(obj: bpy.types.Object, caf: dict, stacked: bool) -> dict:
    """Two upright islands, front and back, seams down the sides: stacked
    (front over back) for the wide rash guard, side by side for the shorts.
    Returns each island's {"px": texels per metre / atlas size, "origin"}:
    u = origin_u + px * across, v = origin_v + px * z, for logo placement."""
    mesh = obj.data
    while mesh.uv_layers:
        mesh.uv_layers.remove(mesh.uv_layers[0])
    mesh.uv_layers.new(name="kit")
    front = front_faces(obj, caf)
    owner: dict[tuple, list[int]] = {}
    for polygon in mesh.polygons:
        for key in polygon.edge_keys:
            owner.setdefault(tuple(sorted(key)), []).append(polygon.index)
    for edge in mesh.edges:
        faces = owner.get(tuple(sorted(edge.vertices)), [])
        edge.use_seam = len(faces) == 2 and front[faces[0]] != front[faces[1]]
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.unwrap(method="ANGLE_BASED", margin=0.0)
    bpy.ops.object.mode_set(mode="OBJECT")
    return lay_islands(mesh, front, stacked)


def lay_islands(mesh: bpy.types.Mesh, front: np.ndarray, stacked: bool) -> dict:
    uv = np.empty(len(mesh.loops) * 2, np.float32)
    mesh.uv_layers["kit"].data.foreach_get("uv", uv)
    uv = uv.reshape(-1, 2).astype(float)
    points = np.array([mesh.vertices[l.vertex_index].co for l in mesh.loops])
    of_front = np.concatenate([np.full(p.loop_total, front[p.index]) for p in mesh.polygons])
    frames = {}
    for island, (name, mask) in enumerate((("front", of_front), ("back", ~of_front))):
        across = points[mask, 0] * (1.0 if name == "front" else -1.0)
        target = np.column_stack([across, points[mask, 2]])
        uv[mask] = upright(uv[mask], target)
    spans = [uv[m].max(axis=0) - uv[m].min(axis=0) for m in (of_front, ~of_front)]
    cell = np.array([0.96, 0.46] if stacked else [0.46, 0.96])
    scale = min((cell / span).min() for span in spans)
    for island, (name, mask) in enumerate((("front", of_front), ("back", ~of_front))):
        low, high = uv[mask].min(axis=0), uv[mask].max(axis=0)
        centre = np.array([0.5, 0.75 - 0.5 * island]) if stacked else np.array([0.25 + 0.5 * island, 0.5])
        shift = centre - (low + high) * 0.5 * scale
        uv[mask] = uv[mask] * scale + shift
        frames[name] = {"px": round(float(scale), 5), "origin": [round(float(v), 5) for v in shift]}
    mesh.uv_layers["kit"].data.foreach_set("uv", uv.astype(np.float32).ravel())
    return frames


def upright(uv: np.ndarray, target: np.ndarray) -> np.ndarray:
    """Similarity (rotation, reflection if needed, scale, shift) that lays
    the island's UVs best on `target` metres."""
    a, b = uv - uv.mean(axis=0), target - target.mean(axis=0)
    u, s, vt = np.linalg.svd(a.T @ b)
    rotation = u @ vt
    scale = s.sum() / (a ** 2).sum()
    return (a @ rotation) * scale + target.mean(axis=0)


def mark_covered(body: bpy.types.Object, caf: dict, dressed: dict[str, bpy.types.Material]) -> dict[str, int]:
    """Gives every body face the slot of the garment that hides it."""
    points = key_points(body.data.shape_keys.key_blocks[0], len(body.data.vertices))
    column = {g.name: g.index for g in body.vertex_groups}
    arm = np.zeros(len(points))
    arm_ids = {index for name, index in column.items() if name[6:] in ARM_BONES or name[6:].startswith("Finger")}
    for vertex in body.data.vertices:
        arm[vertex.index] = sum(e.weight for e in vertex.groups if e.group in arm_ids)
    inside_long = within(points, rash_cuts(caf, True))
    inside_short = within(points, rash_cuts(caf, False))
    shorts = within(points, shorts_cuts(caf)) & (points[:, 2] < 1.0)
    body.data.materials.clear()
    for slot in SLOTS:
        body.data.materials.append(dressed[slot])
    counts = dict.fromkeys(SLOTS, 0)
    upper = limb_share(points, caf, "UpperArm", "Forearm")
    wrist = limb_share(points, caf, "Forearm", "Hand")
    ankle = limb_share(points, caf, "Calf", "Foot")
    for polygon in body.data.polygons:
        ids = list(polygon.vertices)
        centre = points[ids].mean(axis=0)
        if inside_short[ids].all() and (points[ids, 2] > 0.985).all():
            slot = "torso"
            if centre[2] > COLLAR_Z and abs(centre[0]) < NECK_HALF_WIDTH:
                slot = "collar"
            elif arm[ids].mean() > 0.5 and upper[ids].min() > UPPER_T:
                slot = "upper"
        elif inside_long[ids].all() and (points[ids, 2] > 0.985).all():
            slot = "wrists" if wrist[ids].min() > WRIST_T else "sleeves"
        elif shorts[ids].all():
            slot = "shorts"
        elif centre[2] > 1.4 and arm[ids].mean() < 0.5:
            slot = "head"
        elif arm[ids].mean() > 0.5:
            slot = "hands"
        else:
            slot = "feet" if ankle[ids].mean() > ANKLE_T else "legs"
        polygon.material_index = SLOTS.index(slot)
        counts[slot] += 1
    return counts


def limb_share(points: np.ndarray, caf: dict, start: str, end: str) -> np.ndarray:
    """How far along the near side's limb segment each point lies."""
    share = np.zeros(len(points))
    for side, sign in SIDES:
        mine = points[:, 0] * sign > 0.0
        share[mine] = human_fit.along_segment(points, *limb(caf, side, start, end))[mine]
    return share


def within(points: np.ndarray, cuts: list[Cut]) -> np.ndarray:
    """True for points kept by every cut, TUCK_M inside it."""
    keep = np.ones(len(points), bool)
    for cut in cuts:
        depth = -((points - cut.point) @ human_fit.unit(cut.normal))
        applies = cut.judges(points) if cut.side == 0.0 or cut.reach > 0.0 else points[:, 0] * cut.side > 0.0
        keep &= ~applies | (depth > TUCK_M)
    return keep


def tailor(body: bpy.types.Object, name: str, cuts: list[Cut]) -> Cloth:
    copy = body.copy()
    copy.data = body.data.copy()
    bpy.context.scene.collection.objects.link(copy)
    copy.name = copy.data.name = name
    copy.modifiers.clear()
    trim(copy, cuts)
    return Cloth(copy)


def build(body: bpy.types.Object, caf: dict) -> tuple[list[bpy.types.Object], dict]:
    """The garments of the base body, as objects ready to be dressed, and
    the frames of their UV islands."""
    frames, parts = {}, []
    for name, cuts in (("rash_long", rash_cuts(caf, True)), ("rash_short", rash_cuts(caf, False))):
        cloth = tailor(body, f"human_{name}", cuts)
        shape_rash_guard(cloth)
        parts.append(cloth.obj)
    shorts = tailor(body, "human_shorts", shorts_cuts(caf))
    shape_shorts(shorts, caf)
    parts.append(shorts.obj)
    frames["rash_long"] = unwrap_front_back(parts[0], caf, True)
    copy_uv(parts[0], parts[1])
    frames["shorts"] = unwrap_front_back(parts[2], caf, False)
    return parts, frames


def copy_uv(long: bpy.types.Object, short: bpy.types.Object) -> None:
    """The short-sleeve rash guard wears the long one's UVs (one kit texture
    fits both): each corner takes the UV of the same point on the same side."""
    from mathutils import Vector
    from mathutils.bvhtree import BVHTree
    from mathutils.interpolate import poly_3d_calc

    source = long.data
    uv = source.uv_layers["kit"].data
    above = [np.mean([uv[l].uv.y for l in p.loop_indices]) > 0.5 for p in source.polygons]
    trees = {}
    for half in (True, False):
        ids = [p.index for p in source.polygons if above[p.index] == half]
        trees[half] = (ids, BVHTree.FromPolygons([v.co for v in source.vertices], [source.polygons[i].vertices[:] for i in ids]))
    while short.data.uv_layers:
        short.data.uv_layers.remove(short.data.uv_layers[0])
    layer = short.data.uv_layers.new(name="kit")
    for polygon in short.data.polygons:
        half = min((True, False), key=lambda h: trees[h][1].find_nearest(polygon.center)[3])
        ids, tree = trees[half]
        for loop in polygon.loop_indices:
            point = short.data.vertices[short.data.loops[loop].vertex_index].co
            near, _, index, _ = tree.find_nearest(point)
            face = source.polygons[ids[index]]
            weights = poly_3d_calc([source.vertices[v].co for v in face.vertices], near)
            mixed = Vector((0.0, 0.0))
            for weight, corner in zip(weights, face.loop_indices):
                mixed += uv[corner].uv * weight
            layer.data[loop].uv = mixed


def scalp(body: bpy.types.Object, name: str) -> bpy.types.Object:
    """The buzz cut: the scalp's skin lifted 1.5 mm, its UV v running from 0
    at the hairline to 1 at SCALP_FADE_M inside it (the shader fades it)."""
    copy = body.copy()
    copy.data = body.data.copy()
    bpy.context.scene.collection.objects.link(copy)
    copy.name = copy.data.name = name
    copy.modifiers.clear()
    group = copy.vertex_groups["scalp"].index
    mesh = bmesh.new()
    mesh.from_mesh(copy.data)
    layer = mesh.verts.layers.deform.active
    bmesh.ops.delete(mesh, geom=[v for v in mesh.verts if v[layer].get(group, 0.0) <= 0.0], context="VERTS")
    keep_largest(mesh)
    mesh.to_mesh(copy.data)
    mesh.free()
    copy.vertex_groups.remove(copy.vertex_groups["scalp"])
    cloth = Cloth(copy)
    cloth.points = cloth.points + cloth.normals * SCALP_LIFT_M
    cloth.store(delta_rounds=0, weight_rounds=0)
    border = cloth.points[cloth.on_border]
    inside = np.array([np.linalg.norm(border - p, axis=1).min() for p in cloth.points]) / SCALP_FADE_M
    while copy.data.uv_layers:
        copy.data.uv_layers.remove(copy.data.uv_layers[0])
    uv = copy.data.uv_layers.new(name="fade").data
    for loop in copy.data.loops:
        uv[loop.index].uv = (cloth.points[loop.vertex_index][0] * 5.0 + 0.5, min(inside[loop.vertex_index], 1.0))
    return copy

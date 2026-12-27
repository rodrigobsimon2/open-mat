"""The gi (jacket, trousers and belt), from a sculpture to a part of the base
human.

Operator 27/12/2026: "Roupas, um kimono (wagi e calça) preto, um azul e um
branco acompanhado de uma faixa preta, pode usar o tripo". The sculpture is
inputs/gi_models/gi_full.fbx, made in the Tripo from a description. It is laid
on the base body (gi_pose), pushed off the skin, freed of what nobody sees,
thinned out, and given the body's weights and every morph, so it dresses
whatever body the morphs make. gi_textures.py makes the three colours.

Usage, after build_human_base.py ran with HUMAN_BLEND=analysis/cache/humans/base.blend:
    ~/tools/blender/blender --background analysis/cache/humans/base.blend \\
        --python tools/blender/human_gi.py -- analysis/cache/humans/gi.glb
    godot --headless --path godot -s tools/build_human_parts.gd -- "$PWD/analysis/cache/humans/gi.glb"
Blender axes, in the CAF rest pose.
"""

from __future__ import annotations

import sys
from pathlib import Path

import bmesh
import bpy
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree
from mathutils.interpolate import poly_3d_calc

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gi_pose  # noqa: E402
import human_fit  # noqa: E402
from human_garments import key_points  # noqa: E402

NAME = "human_gi"
SOURCE = Path(__file__).resolve().parents[2] / "inputs/gi_models/gi_full.fbx"
## The mannequin's hands and feet start here (sculpture's units).
CUFF_X, HEM_Z = 0.4085, 0.054
TRIANGLES = 32000
CLEARANCE_M = 0.009
## Cloth deeper than this in our body is the inside of the sculpture's jacket, which nothing would push out.
INSIDE_M = -0.034
## Cloth that deep still is the outside where at least this share of the ways off it is open.
OPEN_SHARE = 0.4
## The jacket's inside is only looked for this near the middle: past it, the folds of the armpit are as closed.
INSIDE_X = 0.13
PUSH_ROUNDS = 8
## A face is kept when one of these rays leaves it without meeting cloth or skin.
RAYS = 40
RAY_M = 3.0
## The belt and the cloth it holds move as one: full between the inner heights, none past the outer ones.
BELT_HOLDS = (0.950, 1.000, 1.060, 1.120)
## The skin of the opening: which slots of the body, from which height, and how far under the lapels.
## Only the middle: at the armpits, where the cloth folds open, skin would show as a hole once the arms hang.
CHEST_SLOTS, CHEST_Z, CHEST_X, CHEST_RINGS = ("torso",), 1.10, 0.10, 2
## Over the shoulders the cloth lies this near: with the arms down it stands on top of shoulders already square.
SHOULDER_M, SHOULDER_X, SHOULDER_Z = 0.010, (0.10, 0.17, 0.32, 0.40), (1.22, 1.32)
COLLAR_Z, COLLAR_X, COLLAR_IN = 1.30, 0.16, -0.25
DELTA_ROUNDS, WEIGHT_ROUNDS = 30, 14


def sculpture() -> bpy.types.Object:
    """The model turned the way our fighter faces, without the mannequin's hands and feet."""
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=str(SOURCE))
    obj = next(o for o in bpy.data.objects if o not in before and o.type == "MESH")
    points = np.array([obj.matrix_world @ v.co for v in obj.data.vertices])
    obj.parent = None
    obj.matrix_world.identity()
    set_points(obj, np.column_stack([points[:, 1], -points[:, 0], points[:, 2]]))
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    for point, normal in (((CUFF_X, 0, 0), (1, 0, 0)), ((-CUFF_X, 0, 0), (-1, 0, 0)), ((0, 0, HEM_Z), (0, 0, -1))):
        bmesh.ops.bisect_plane(mesh, geom=[*mesh.verts, *mesh.edges, *mesh.faces], plane_co=point, plane_no=normal, clear_outer=True)
    mesh.to_mesh(obj.data)
    mesh.free()
    return obj


def points_of(obj: bpy.types.Object) -> np.ndarray:
    values = np.empty(len(obj.data.vertices) * 3, np.float32)
    obj.data.vertices.foreach_get("co", values)
    return values.reshape(-1, 3).astype(float)


def set_points(obj: bpy.types.Object, points: np.ndarray) -> None:
    obj.data.vertices.foreach_set("co", points.astype(np.float32).ravel())
    obj.data.update()


def normals_of(obj: bpy.types.Object) -> np.ndarray:
    values = np.empty(len(obj.data.vertices) * 3, np.float32)
    obj.data.vertices.foreach_get("normal", values)
    return values.reshape(-1, 3).astype(float)


class Skin:
    """The base body: how far a point is from it, and what its nearest place carries."""

    def __init__(self, body: bpy.types.Object) -> None:
        mesh = body.data
        blocks, count = mesh.shape_keys.key_blocks, len(mesh.vertices)
        self.points = key_points(blocks[0], count)
        self.shapes = [key.name for key in blocks[1:]]
        self.deltas = np.stack([key_points(key, count) - self.points for key in blocks[1:]]).astype(np.float32)
        self.names = [group.name for group in body.vertex_groups]
        self.weights = np.zeros((count, len(self.names)))
        for vertex in mesh.vertices:
            for entry in vertex.groups:
                self.weights[vertex.index, entry.group] = entry.weight
        self.faces = [tuple(p.vertices) for p in mesh.polygons]
        self.tree = BVHTree.FromPolygons([Vector(p) for p in self.points], self.faces)

    def gaps(self, points: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
        """Distance outside the skin (negative inside) and the way out."""
        found = [self.tree.find_nearest(Vector(p)) for p in points]
        near, normals = np.array([f[0] for f in found]), np.array([f[1] for f in found])
        return ((points - near) * normals).sum(axis=1), normals

    def carry(self, points: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
        deltas = np.zeros((len(self.deltas), len(points), 3), np.float32)
        weights = np.zeros((len(points), len(self.names)))
        for row, point in enumerate(points):
            near, _, face, _ = self.tree.find_nearest(Vector(point))
            corners = list(self.faces[face])
            share = np.array(poly_3d_calc([Vector(self.points[c]) for c in corners], near))
            deltas[:, row] = np.tensordot(share, self.deltas[:, corners], axes=(0, 1))
            weights[row] = share @ self.weights[corners]
        return deltas, weights


class Mesh:
    """Averages values over a mesh's edges."""

    def __init__(self, obj: bpy.types.Object) -> None:
        edges = np.empty(len(obj.data.edges) * 2, np.int32)
        obj.data.edges.foreach_get("vertices", edges)
        both = edges.reshape(-1, 2)
        self.a, self.b = np.concatenate([both[:, 0], both[:, 1]]), np.concatenate([both[:, 1], both[:, 0]])
        self.count = len(obj.data.vertices)
        self.degree = np.maximum(np.bincount(self.a, minlength=self.count), 1)

    def smoothed(self, values: np.ndarray, rounds: int, share: float = 0.5) -> np.ndarray:
        out = values.reshape(self.count, -1).astype(np.float64).copy()
        for _ in range(rounds):
            for column in range(out.shape[1]):
                mean = np.bincount(self.a, out[self.b, column], self.count) / self.degree
                out[:, column] += (mean - out[:, column]) * share
        return out.reshape(values.shape)


def delete_faces(obj: bpy.types.Object, gone: np.ndarray, fewest: int = 0) -> None:
    """Deletes the faces marked in `gone`, and loose bits of fewer than `fewest` points."""
    mesh = bmesh.new()
    mesh.from_mesh(obj.data)
    mesh.faces.ensure_lookup_table()
    bmesh.ops.delete(mesh, geom=[mesh.faces[index] for index in np.flatnonzero(gone)], context="FACES")
    if fewest:
        drop_scraps(mesh, fewest)
    mesh.to_mesh(obj.data)
    mesh.free()


def push_off(obj: bpy.types.Object, skin: Skin) -> None:
    """Moves the cloth that faces outwards off the skin, taking what is around it along."""
    mesh = Mesh(obj)
    for turn in range(PUSH_ROUNDS):
        points, normals = points_of(obj), normals_of(obj)
        gap, out = skin.gaps(points)
        outer = (normals * out).sum(axis=1) > 0.0
        short = np.where(outer & (gap > INSIDE_M * 2.5), np.maximum(CLEARANCE_M - gap, 0.0), 0.0)
        move = out * short[:, None]
        eased = mesh.smoothed(move, 10 if turn < PUSH_ROUNDS - 1 else 1)
        larger = np.linalg.norm(eased, axis=1) > np.linalg.norm(move, axis=1)
        set_points(obj, points + np.where(larger[:, None], eased, move))
    print(f"gi: {int((short > 0.002).sum())} points still nearer than {CLEARANCE_M * 1000:.0f} mm")


def settle_shoulders(obj: bpy.types.Object, skin: Skin) -> None:
    """Lowers the cloth over the shoulders, folds and all, to SHOULDER_M off the skin."""
    points, mesh = points_of(obj), Mesh(obj)
    gap, out = skin.gaps(points)
    near, full, full_end, end = SHOULDER_X
    side = np.abs(points[:, 0])
    share = human_fit.ramp(side, near, full) * (1.0 - human_fit.ramp(side, full_end, end)) * human_fit.ramp(out[:, 2], -0.3, 0.3)
    share *= human_fit.ramp(points[:, 2], *SHOULDER_Z)
    over = np.maximum(mesh.smoothed(np.maximum(gap, 0.0), 12) - SHOULDER_M, 0.0) * share
    set_points(obj, points - out * mesh.smoothed(over, 4)[:, None])


class Sight:
    """Whether a face can be seen from anywhere, with the body inside the gi."""

    def __init__(self, cloth: bpy.types.Object, skin: Skin) -> None:
        turns = np.arange(RAYS) * np.pi * (3.0 - 5.0 ** 0.5)
        rise = 1.0 - (np.arange(RAYS) + 0.5) * 2.0 / RAYS
        flat = np.sqrt(1.0 - rise ** 2)
        self.ways = np.column_stack([np.cos(turns) * flat, np.sin(turns) * flat, rise])
        self.trees = (BVHTree.FromObject(cloth, bpy.context.evaluated_depsgraph_get()), skin.tree)

    def open_share(self, face: bpy.types.MeshPolygon) -> float:
        """How many of the ways off the face meet no other cloth, 0 to 1."""
        start, ways = face.center + face.normal * 0.0006, self.ways[self.ways @ np.array(face.normal) > 0.15]
        return sum(self.trees[0].ray_cast(start, Vector(way), RAY_M)[0] is None for way in ways) / len(ways)

    def sees(self, face: bpy.types.MeshPolygon) -> bool:
        start = face.center + face.normal * 0.0006
        for way in self.ways[self.ways @ np.array(face.normal) > 0.15]:
            if all(tree.ray_cast(start, Vector(way), RAY_M)[0] is None for tree in self.trees):
                return True
        return False


def drop_inside(obj: bpy.types.Object, skin: Skin) -> None:
    """Deletes the inside of the jacket, which has a mannequin's shirt in it."""
    points, sight = points_of(obj), Sight(obj, skin)
    deep = (skin.gaps(points)[0] < INSIDE_M) & (np.abs(points[:, 0]) < INSIDE_X)
    delete_faces(obj, np.array([deep[list(f.vertices)].any() and sight.open_share(f) < OPEN_SHARE for f in obj.data.polygons]), 400)


def lines_collar(obj: bpy.types.Object, skin: Skin) -> np.ndarray:
    """Faces of the collar's inner layer: of it only ragged ends would be left, and the outer one is drawn from both sides."""
    middles = np.array([face.center for face in obj.data.polygons])
    normals = np.array([face.normal for face in obj.data.polygons])
    near = (middles[:, 2] > COLLAR_Z) & (np.abs(middles[:, 0]) < COLLAR_X)
    return near & ((normals * skin.gaps(middles)[1]).sum(axis=1) < COLLAR_IN)


def drop_unseen(obj: bpy.types.Object, skin: Skin) -> None:
    sight = Sight(obj, skin)
    hidden = np.array([not sight.sees(face) for face in obj.data.polygons]) | lines_collar(obj, skin)
    delete_faces(obj, hidden, 400)
    print(f"gi: {int(hidden.sum())} faces nobody sees")


def chest(body: bpy.types.Object, gi: bpy.types.Object, skin: Skin) -> bpy.types.Object:
    """The skin seen in the opening of the jacket, alone: a whole torso under the gi would show through it in the
    deeper bends."""
    sight = Sight(gi, skin)
    slots = [material.name for material in body.data.materials]
    seen = np.array([slots[f.material_index] in CHEST_SLOTS and f.center.z > CHEST_Z and abs(f.center.x) < CHEST_X and sight.sees(f) for f in body.data.polygons])
    for _ in range(CHEST_RINGS):
        near = {vertex for index in np.flatnonzero(seen) for vertex in body.data.polygons[index].vertices}
        seen = np.array([slots[f.material_index] in CHEST_SLOTS and any(v in near for v in f.vertices) for f in body.data.polygons])
    piece = body.copy()
    piece.data = body.data.copy()
    bpy.context.collection.objects.link(piece)
    delete_faces(piece, ~seen, 1)
    return piece


def drop_scraps(mesh: bmesh.types.BMesh, fewest: int) -> None:
    """Loose bits left by the cut."""
    unseen = set(mesh.verts)
    while unseen:
        stack = [unseen.pop()]
        island = set(stack)
        while stack:
            for edge in stack.pop().link_edges:
                other = [v for v in edge.verts if v in unseen]
                unseen.difference_update(other)
                island.update(other)
                stack.extend(other)
        if len(island) < fewest:
            bmesh.ops.delete(mesh, geom=list(island), context="VERTS")


def thin_out(obj: bpy.types.Object) -> None:
    modifier = obj.modifiers.new("fewer", "DECIMATE")
    modifier.ratio = min(1.0, TRIANGLES / len(obj.data.polygons))
    bpy.context.view_layer.objects.active = obj
    bpy.ops.object.modifier_apply(modifier=modifier.name)


def held_by_belt(points: np.ndarray, weights: np.ndarray, names: list[str]) -> np.ndarray:
    """Half pelvis, half lumbar spine where the belt is."""
    low, full, full_top, top = BELT_HOLDS
    held = human_fit.ramp(points[:, 2], low, full) * (1.0 - human_fit.ramp(points[:, 2], full_top, top)) * (np.abs(points[:, 0]) < 0.3)
    waist = np.zeros(len(names))
    waist[[names.index("Bip Pelvis"), names.index("Bip Spine")]] = 0.5
    return weights * (1.0 - held)[:, None] + waist * held[:, None]


def dress_with(obj: bpy.types.Object, skin: Skin) -> None:
    """Weights and morphs of the nearest skin, evened out over the cloth."""
    points, mesh = points_of(obj), Mesh(obj)
    deltas, weights = skin.carry(points)
    even = mesh.smoothed(np.moveaxis(deltas, 0, 1).reshape(len(points), -1), DELTA_ROUNDS).reshape(len(points), -1, 3)
    weights = human_fit.strongest(held_by_belt(points, mesh.smoothed(weights, WEIGHT_ROUNDS), skin.names))
    obj.shape_key_add(name="Basis", from_mix=False)
    for index, name in enumerate(skin.shapes):
        obj.shape_key_add(name=name, from_mix=False).data.foreach_set("co", (points + even[:, index]).astype(np.float32).ravel())
    for column, name in enumerate(skin.names):
        group = obj.vertex_groups.new(name=name)
        for vertex in np.flatnonzero(weights[:, column] > 1e-4):
            group.add([int(vertex)], float(weights[vertex, column]), "REPLACE")


def build(body: bpy.types.Object, caf: dict) -> bpy.types.Object:
    """The gi as an object ready to be dressed, with every morph of `body`."""
    skin, obj = Skin(body), sculpture()
    obj.name = obj.data.name = NAME
    set_points(obj, gi_pose.to_rest(points_of(obj), skin.points, caf))
    drop_inside(obj, skin)
    settle_shoulders(obj, skin)
    push_off(obj, skin)
    drop_unseen(obj, skin)
    thin_out(obj)
    push_off(obj, skin)
    dress_with(obj, skin)
    return obj


def named(obj: bpy.types.Object, slot: str) -> bpy.types.Object:
    """One material, whose name becomes the slot of the part, and the same UV layer name in all."""
    obj.data.materials.clear()
    obj.data.materials.append(bpy.data.materials.new(slot))
    for polygon in obj.data.polygons:
        polygon.use_smooth = True
    while len(obj.data.uv_layers) > 1:
        obj.data.uv_layers.remove(obj.data.uv_layers[-1])
    obj.data.uv_layers[0].name = "UVMap"
    return obj


def joined(gi: bpy.types.Object, skin_piece: bpy.types.Object) -> bpy.types.Object:
    bpy.ops.object.select_all(action="DESELECT")
    for obj in (gi, skin_piece):
        obj.select_set(True)
    bpy.context.view_layer.objects.active = gi
    bpy.ops.object.join()
    return gi


def export(gi: bpy.types.Object, armature: bpy.types.Object, path: Path) -> None:
    """The gi alone, bound to the CAF skeleton, as a .glb with its morphs."""
    gi.parent = armature
    gi.modifiers.new("CAF skeleton", "ARMATURE").object = armature
    for obj in bpy.data.objects:
        obj.select_set(obj in (gi, armature))
    bpy.ops.export_scene.gltf(filepath=str(path), export_format="GLB", use_selection=True, export_skins=True, export_morph=True,
                              export_animations=False, export_yup=True, export_apply=False, export_image_format="NONE", export_morph_normal=False)


def main(path: Path) -> None:
    armature, body = bpy.data.objects["Armature"], bpy.data.objects["human_body"]
    caf = {bone.name: np.array(armature.matrix_world @ bone.head_local) for bone in armature.data.bones}
    gi = build(body, caf)
    piece = chest(body, gi, Skin(body))
    print(f"gi: {len(gi.data.polygons)} faces of cloth, {len(piece.data.polygons)} of skin")
    export(joined(named(gi, "gi"), named(piece, "chest")), armature, path)


if __name__ == "__main__":
    main(Path(sys.argv[sys.argv.index("--") + 1]))

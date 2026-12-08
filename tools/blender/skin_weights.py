"""Bone weights for a generated body from a posed reference surface.

Operator 08/12/2026 ("revise e conserte"): copying the nearest reference
face's weights tore the generated body wherever the two shapes disagree. The
CAF has no skin at the armpit, the crotch or under the loose shorts, so the
nearest face there belongs to another limb: edges stretched up to 13x in the
ground clips (the CAF skin stays under 1.7x).

Method (Abdrashitov et al., "Robust Skin Weights Transfer via Weight
Inpainting", 2023): a body vertex keeps the nearest face's weights only when
that face is close and faces the same way; every other vertex takes the
harmonic interpolation of its neighbours over the body's own surface.
"""

from __future__ import annotations

import math

import bpy
import mathutils
import numpy as np
from mathutils.bvhtree import BVHTree
from mathutils.interpolate import poly_3d_calc

## A match is trusted within MATCH_M and MATCH_DEG of the reference face.
MATCH_M = 0.03
MATCH_DEG = 35.0
## Jacobi passes of the inpainting (unmatched patches are a few cm wide) and
## of the final smoothing of every vertex.
INPAINT_PASSES = 600
SMOOTH_PASSES = 2
MAX_BONES_PER_VERTEX = 4


def posed_surface(parts: list[bpy.types.Object]) -> bpy.types.Object:
    ## One mesh of the reference parts as the posed skeleton deforms them.
    depsgraph = bpy.context.evaluated_depsgraph_get()
    copies = []
    for part in parts:
        mesh = bpy.data.meshes.new_from_object(part.evaluated_get(depsgraph), preserve_all_data_layers=True, depsgraph=depsgraph)
        copy = bpy.data.objects.new(part.name + "_posed", mesh)
        copy.matrix_world = part.matrix_world
        for group in part.vertex_groups:
            copy.vertex_groups.new(name=group.name)
        bpy.context.scene.collection.objects.link(copy)
        copies.append(copy)
    for copy, part in zip(copies, parts):
        for vertex, source in zip(copy.data.vertices, part.data.vertices):
            for element in source.groups:
                copy.vertex_groups[part.vertex_groups[element.group].name].add([vertex.index], element.weight, "REPLACE")
    bpy.ops.object.select_all(action="DESELECT")
    for copy in copies:
        copy.select_set(True)
    bpy.context.view_layer.objects.active = copies[0]
    bpy.ops.object.join()
    return copies[0]


def source_weights(source: bpy.types.Object, names: list[str]) -> np.ndarray:
    ## vertices x bones matrix of the reference surface's weights.
    column = {name: index for index, name in enumerate(names)}
    weights = np.zeros((len(source.data.vertices), len(names)), dtype=np.float32)
    for vertex in source.data.vertices:
        for element in vertex.groups:
            weights[vertex.index, column[source.vertex_groups[element.group].name]] = element.weight
    return weights


def matched_weights(body: bpy.types.Object, source: bpy.types.Object, weights: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    ## Per body vertex: the nearest reference face's interpolated weights, and
    ## whether the match is trusted (close and facing the same way).
    points = [source.matrix_world @ v.co for v in source.data.vertices]
    faces = [tuple(poly.vertices) for poly in source.data.polygons]
    tree = BVHTree.FromPolygons(points, faces)
    rotation = body.matrix_world.to_3x3()
    limit = math.cos(math.radians(MATCH_DEG))
    found = np.zeros((len(body.data.vertices), weights.shape[1]), dtype=np.float32)
    trusted = np.zeros(len(body.data.vertices), dtype=bool)
    for vertex in body.data.vertices:
        point = body.matrix_world @ vertex.co
        location, normal, face, distance = tree.find_nearest(point)
        corners = faces[face]
        shares = poly_3d_calc([points[i] for i in corners], location)
        for corner, share in zip(corners, shares):
            found[vertex.index] += weights[corner] * share
        facing = (rotation @ vertex.normal).normalized().dot(normal)
        trusted[vertex.index] = distance <= MATCH_M and facing >= limit
    return found, trusted


def neighbour_table(edges: np.ndarray, count: int) -> np.ndarray:
    ## Per vertex, its edge neighbours' indices, padded with `count` (the
    ## index of a row of zeros). Example: edges 0-1, 1-2 -> [[1, 3], [2, 0], [1, 3]]
    both = np.concatenate([edges, edges[:, ::-1]])
    both = both[np.argsort(both[:, 0], kind="stable")]
    degree = np.bincount(both[:, 0], minlength=count)
    table = np.full((count, max(1, int(degree.max()))), count, dtype=np.int64)
    column = np.arange(len(both)) - np.repeat(np.cumsum(degree) - degree, degree)
    table[both[:, 0], column] = both[:, 1]
    return table


def neighbour_mean(weights: np.ndarray, table: np.ndarray, rows: np.ndarray) -> np.ndarray:
    ## Mean of the edge neighbours' rows, for the vertices in `rows`.
    padded = np.vstack([weights, np.zeros((1, weights.shape[1]), dtype=weights.dtype)])
    degree = np.maximum((table[rows] < len(weights)).sum(axis=1), 1)
    return padded[table[rows]].sum(axis=1) / degree[:, None]


def inpaint(weights: np.ndarray, trusted: np.ndarray, edges: np.ndarray) -> np.ndarray:
    ## Harmonic fill of the untrusted rows from the trusted ones, then a light
    ## smoothing of everything.
    ## Example: a path 0-1-2 with rows 0 and 2 trusted gives row 1 their mean.
    table = neighbour_table(edges, len(weights))
    filled = weights.copy()
    unknown = np.nonzero(~trusted)[0]
    everyone = np.arange(len(weights))
    for _ in range(INPAINT_PASSES):
        filled[unknown] = neighbour_mean(filled, table, unknown)
    for _ in range(SMOOTH_PASSES):
        filled = (filled + neighbour_mean(filled, table, everyone)) / 2
    return filled


def strongest(weights: np.ndarray, count: int) -> np.ndarray:
    ## Keeps each row's `count` largest weights, normalised to 1.
    ## Example: strongest([[0.4, 0.3, 0.2, 0.1]], 2) -> [[0.571, 0.429, 0, 0]]
    kept = weights.copy()
    if kept.shape[1] > count:
        cut = np.partition(kept, -count, axis=1)[:, -count][:, None]
        kept[kept < cut] = 0.0
    return kept / np.maximum(kept.sum(axis=1, keepdims=True), 1e-9)


def write_groups(body: bpy.types.Object, names: list[str], weights: np.ndarray) -> None:
    body.vertex_groups.clear()
    groups = [body.vertex_groups.new(name=name) for name in names]
    for vertex, column in zip(*np.nonzero(weights > 1e-4)):
        groups[column].add([int(vertex)], float(weights[vertex, column]), "REPLACE")


def transfer_weights(body: bpy.types.Object, source: bpy.types.Object) -> int:
    ## Skins `body` from `source`; returns how many vertices were inpainted.
    names = [group.name for group in source.vertex_groups]
    found, trusted = matched_weights(body, source, source_weights(source, names))
    edges = np.array([tuple(edge.vertices) for edge in body.data.edges], dtype=np.int64)
    weights = strongest(inpaint(found, trusted, edges), MAX_BONES_PER_VERTEX)
    write_groups(body, names, weights)
    return int((~trusted).sum())


def self_check() -> None:
    edges = np.array([[0, 1], [1, 2]])
    assert neighbour_table(edges, 3).tolist() == [[1, 3], [2, 0], [1, 3]], neighbour_table(edges, 3)
    rows = np.array([[1.0, 0.0], [0.5, 0.5], [0.0, 1.0]], dtype=np.float32)
    rows[1] = [1.0, 0.0]
    filled = inpaint(rows, np.array([True, False, True]), edges)
    assert abs(filled[1, 0] - 0.5) < 0.05, filled
    kept = strongest(np.array([[0.4, 0.3, 0.2, 0.1]]), 2)
    assert abs(kept[0, 0] - 4 / 7) < 1e-6 and kept[0, 2] == 0.0, kept


if __name__ == "__main__":
    self_check()
    print("skin_weights: ok")

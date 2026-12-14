"""The fine correction over the sliders (plan v4, sections 6 and 7): anchors
triangulated from three or more views, spread smoothly over the face with a 3 mm
ceiling, and written as face_residual.bin."""

import struct

import numpy as np

import face_core

MAXIMUM_M = 0.003
MIN_VIEWS = 3
MIN_SPREAD = np.radians(20)
MAX_ERROR_PX = 3.0
# Around the eyelids the mesh does not move: they must not cut into the eyeball.
LID_M = 0.006
EYE_IBUG = range(37, 49)


def weld(vertices):
    """Index of each vertex among the unique positions: UV seams move as one."""
    _, first, inverse = np.unique(np.round(vertices, 6), axis=0, return_index=True, return_inverse=True)
    return first, inverse.ravel()


def triangulated(observations):
    """The 3D point of one anchor from [(pixel, camera, pose, weight)], or None."""
    usable = [o for o in observations if o[3] > 0]
    if len(usable) < MIN_VIEWS:
        return None
    turns = np.array([o[2][:3] for o in usable])
    if np.linalg.norm(turns - turns[:, None], axis=2).max() < MIN_SPREAD:
        return None
    try:
        point = face_core.triangular(usable)
    except (ValueError, np.linalg.LinAlgError):
        return None
    errors = []
    for pixel, camera, pose, _ in usable:
        seen, z = face_core.projetar(point[None], pose, camera)
        if z[0] <= 0:
            return None
        errors.append(np.linalg.norm(seen[0] - pixel))
    return point if np.median(errors) <= MAX_ERROR_PX * max(1.0, usable[0][1][0] / 1000) else None


def solve(mesh, table, shaped, views, mask):
    """views: [(pixels [P,2], camera, pose, seen [P])]. Returns [V,3] metres."""
    anchors = table.on(shaped)
    moves = {}
    for point, vertex in enumerate(table.vertices()):
        found = triangulated([(v[0][point], v[1], v[2], float(v[3][point])) for v in views])
        if found is not None:
            moves.setdefault(int(vertex), []).append(found - anchors[point])
    first, welded = weld(mesh.base)
    if not moves:
        return np.zeros_like(mesh.base)
    ids, order = np.unique(welded[list(moves)], return_index=True)
    shifts = np.array([np.mean(moves[v], axis=0) for v in list(moves)])[order]
    corners = welded[mesh.triangles]
    edges = np.unique(np.sort(np.vstack([corners[:, [0, 1]], corners[:, [1, 2]], corners[:, [2, 0]]]), axis=1), axis=0)
    soft = np.where(lid_free(mesh, table), mask, 0.0)[first]
    out = face_core.residual(mesh.base[first], edges, ids, shifts, soft, MAXIMUM_M)[welded]
    return out if not flips(shaped, out, mesh.triangles) else np.zeros_like(mesh.base)


def lid_free(mesh, table):
    lids = table.neutral[np.isin(table.ibug, list(EYE_IBUG))]
    return np.linalg.norm(mesh.base[:, None] - lids[None], axis=2).min(axis=1) > LID_M


def flips(shaped, move, triangles):
    """True when a triangle turns over."""
    def face_normals(v):
        return np.cross(v[triangles[:, 1]] - v[triangles[:, 0]], v[triangles[:, 2]] - v[triangles[:, 0]])

    return bool(((face_normals(shaped) * face_normals(shaped + move)).sum(axis=1) < 0).any())


def encode(move_godot, surface):
    """OMF1, count, then surface, vertex, dx, dy, dz (Godot local metres)."""
    moved = np.nonzero(np.linalg.norm(move_godot, axis=1) > 1e-6)[0]
    records = b"".join(struct.pack("<IIfff", surface, int(v), *move_godot[v]) for v in moved)
    return b"OMF1" + struct.pack("<I", len(moved)) + records, len(moved)

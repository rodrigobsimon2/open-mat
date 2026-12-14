"""One set of sliders that explains every view (plan v4, section 6, "Como ligar
as funções"): EOS gives each photo its first pose, face_core.ajustar solves
sliders and poses together, two oblique views are kept aside, and the residual
stays only when it helps them."""

from dataclasses import dataclass

import numpy as np

import face_core
import mesh as meshes
import residual_mesh
from eos_fit import similar, solve_pose

FOCALS = (0.8, 1.0, 1.25, 1.55, 1.9)
HELD_OUT = (6, 14)
# The points that place a held-out view; the others measure it.
REFERENCE_IBUG = (28, 31, 37, 40, 43, 46)
MIN_FIT_VIEWS = 8
# Strength of the pull towards the neutral head (face_core's `regularizacao`,
# 0.3 by default). MediaPipe's points sit ~4 px from the truth, so a weak pull
# follows their noise: on renders of known faces 0.3 ended worse than no fit.
REGULARISATION = 4000.0
EVALUATIONS = 1500
OUTLIER = 3.0


@dataclass
class View:
    pixels: np.ndarray  # [P,2], the anchors in that photo
    camera: tuple
    pose: np.ndarray
    expression: float
    span: float         # distance between the outer eye corners, pixels


@dataclass
class Fit:
    weights: np.ndarray
    residual: np.ndarray  # [V,3] metres, zeros when it did not help
    poses: dict
    cameras: dict
    report: dict


def lens(size, scale):
    height, width = size
    focal = scale * max(width, height)
    return (focal, focal, width / 2 - 0.5, height / 2 - 0.5)


def first_views(faces, table, eos):
    """faces: {index: (size, Face)}. EOS fit and solvePnP pose of each one."""
    fitted = {i: eos.fit(face.points, size[1], size[0]) for i, (size, face) in faces.items()}

    def posed(i, scale):
        size, face = faces[i]
        points = eos.points(fitted[i][0], table.ibug)
        return solve_pose(similar(points, table.neutral), face.points[table.points], lens(size, scale))

    sample = [i for i in faces if i <= 20][::3]
    scale = min(FOCALS, key=lambda s: sum(p[1] if (p := posed(i, s)) else 1e3 for i in sample))
    views = {}
    for index, (size, face) in faces.items():
        found = posed(index, scale)
        if found:
            pixels = face.points[table.points]
            span = float(np.linalg.norm(face.points[33] - face.points[263]))
            views[index] = View(pixels, lens(size, scale), found[0], float(np.linalg.norm(fitted[index][1])), span)
    return views


def without_grimaces(views):
    """EOS expression coefficients far above the rest of the set."""
    values = np.array([v.expression for v in views.values()])
    middle = np.median(values)
    limit = middle + 3 * max(np.median(np.abs(values - middle)), 0.1 * middle)
    return {i: v for i, v in views.items() if v.expression <= limit}


def solve(mesh, table, normals, views, indices):
    """face_core.ajustar over `indices`, then once more without the stray points."""
    count = len(mesh.morphs)
    bounds = (np.zeros(count), np.ones(count))
    weight = {i: table.facing(normals, views[i].pose).astype(float) for i in indices}
    weights, poses = None, None
    for attempt in range(2):
        photos = [(views[i].pixels, weight[i], views[i].camera, views[i].pose) for i in indices]
        weights, poses = face_core.ajustar(table.neutral, table.deltas, photos, np.zeros(count), bounds,
                                           regularizacao=REGULARISATION, avaliacoes=EVALUATIONS)
        if attempt:
            break
        shaped = table.neutral + np.einsum("i,ijk->jk", weights, table.deltas)
        for row, i in enumerate(indices):
            error = np.linalg.norm(face_core.projetar(shaped, poses[row], views[i].camera)[0] - views[i].pixels, axis=1)
            seen = weight[i] > 0
            weight[i] = np.where(error > OUTLIER * max(np.median(error[seen]), 1.0), 0.0, weight[i])
    return weights, dict(zip(indices, poses)), weight


def held_out_error(table, shaped_anchors, view):
    """Median error, in eye spans, of the points that did not place the view."""
    reference = np.isin(table.ibug, REFERENCE_IBUG)
    found = solve_pose(shaped_anchors[reference], view.pixels[reference], view.camera)
    if not found:
        return np.inf
    seen = face_core.projetar(shaped_anchors, found[0], view.camera)[0]
    return float(np.median(np.linalg.norm(seen - view.pixels, axis=1)[~reference]) / view.span)


def correction(mesh, table, weights, views, poses, weight, mask):
    observations = [(views[i].pixels, views[i].camera, poses[i], weight[i] > 0) for i in poses]
    return residual_mesh.solve(mesh, table, mesh.shaped(weights), observations, mask)


def fit(mesh, table, faces, eos, mask):
    """faces: {index: (size, Face)}; 0..20 are frames, 21..25 stills."""
    views = without_grimaces(first_views(faces, table, eos))
    frames = [i for i in views if i <= 20]
    if len(frames) < MIN_FIT_VIEWS:
        raise ValueError("too few usable views")
    normals = meshes.normals(mesh.base, mesh.triangles)
    aside = [i for i in HELD_OUT if i in frames] or frames[1:3]
    training = [i for i in frames if i not in aside]
    weights, poses, weight = solve(mesh, table, normals, views, training)
    move = correction(mesh, table, weights, views, poses, weight, mask)
    shaped = mesh.shaped(weights)
    without = float(np.mean([held_out_error(table, table.on(shaped), views[i]) for i in aside]))
    helped = float(np.mean([held_out_error(table, table.on(shaped + move), views[i]) for i in aside]))
    keep = bool(np.abs(move).max() > 0 and helped < without)
    weights, poses, weight = solve(mesh, table, normals, views, frames)
    move = correction(mesh, table, weights, views, poses, weight, mask) if keep else np.zeros_like(mesh.base)
    report = {"held_out_error": without, "held_out_error_residual": helped, "residual_used": keep,
              "views_fitted": len(frames)}
    shaped_anchors = table.on(mesh.shaped(weights) + move)
    for index in (i for i in views if i > 20):
        found = solve_pose(shaped_anchors, views[index].pixels, views[index].camera)
        # A still that does not line up is left out of the texture.
        if found and found[1] < 0.06 * views[index].span:
            poses[index] = found[0]
    return Fit(weights, move, poses, {i: views[i].camera for i in poses}, report)

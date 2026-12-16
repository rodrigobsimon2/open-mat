"""Another head's scalp laid on ours, so a hairstyle made for it sits on the base human."""

from __future__ import annotations

from dataclasses import dataclass

import numpy as np

from tools.strands.head import Head, nearest, ramp, unit

## Passes of the closest-point fit.
ROUNDS = 60
## Scalp points that pull on one hair point.
NEIGHBOURS = 12


@dataclass
class Fit:
    """`matrix` and `shift` take the other head to ours; `offsets` is what is left at each `anchors`."""

    matrix: np.ndarray
    shift: np.ndarray
    anchors: np.ndarray
    offsets: np.ndarray

    def placed(self, points: np.ndarray) -> np.ndarray:
        """Points around the other head moved with its skin. Example: fit.placed(card_vertices)"""
        moved = points @ self.matrix.T + self.shift
        index, distance = nearest(moved, self.anchors, NEIGHBOURS)
        pull = 1.0 / (distance + 0.004) ** 2
        return moved + (self.offsets[index] * (pull / pull.sum(1, keepdims=True))[..., None]).sum(1)


def vertex_normals(points: np.ndarray, triangles: np.ndarray) -> np.ndarray:
    corners = points[triangles]
    faces = np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0])
    total = np.zeros_like(points)
    for corner in range(3):
        np.add.at(total, triangles[:, corner], faces)
    return unit(total)


def fit_scalp(points: np.ndarray, triangles: np.ndarray, start: np.ndarray, shift: np.ndarray, head: Head, scalp: np.ndarray) -> Fit:
    """Closest-point fit (one stretch per axis and a tilt) of the `scalp` vertices of a head onto ours."""
    normals = vertex_normals(points, triangles)
    if (normals * (points - points.mean(0))).sum() < 0:
        normals = -normals
    source, facing = points[scalp], normals[scalp]
    matrix = start.copy()
    for step in range(ROUNDS):
        placed = source @ matrix.T + shift
        target, good = _partners(placed, facing, head)
        matrix, shift = _solved(source[good], target[good], matrix, shift, step)
    placed = source @ matrix.T + shift
    target, good = _partners(placed, facing, head)
    return Fit(matrix, shift, placed[good], _smooth(placed[good], target[good] - placed[good]))


def _partners(placed: np.ndarray, facing: np.ndarray, head: Head) -> tuple[np.ndarray, np.ndarray]:
    """The place on our skin along each normal, and which of them face the same way."""
    height, normals = head.above(placed)
    good = ((normals * facing).sum(1) > 0.7) & (np.abs(height) < 0.03)
    return placed - normals * height[:, None], good


def _solved(source: np.ndarray, target: np.ndarray, matrix: np.ndarray, shift: np.ndarray, step: int) -> tuple[np.ndarray, np.ndarray]:
    """Stretch per axis plus a nod (rotation about x), the head kept symmetrical."""
    nod = np.arctan2(matrix[2, 1], matrix[1, 1])
    best = (np.inf, matrix, shift)
    for turn in nod + np.linspace(-0.04, 0.04, 9) / (1 + step // 6):
        rolled = source @ np.array([[1, 0, 0], [0, np.cos(turn), -np.sin(turn)], [0, np.sin(turn), np.cos(turn)]]).T
        scale, move = np.ones(3), np.zeros(3)
        scale[0] = (rolled[:, 0] * target[:, 0]).sum() / (rolled[:, 0] ** 2).sum()
        for axis in (1, 2):
            scale[axis], move[axis] = np.polyfit(rolled[:, axis], target[:, axis], 1)
        error = ((rolled * scale + move - target) ** 2).sum(1).mean()
        if error < best[0]:
            spin = np.array([[1, 0, 0], [0, np.cos(turn), -np.sin(turn)], [0, np.sin(turn), np.cos(turn)]])
            best = (error, np.diag(scale) @ spin, move)
    return best[1], best[2]


def _smooth(anchors: np.ndarray, offsets: np.ndarray) -> np.ndarray:
    index, distance = nearest(anchors, anchors, 24)
    pull = ramp(distance, 0.02, 0.0) + 1e-3
    return (offsets[index] * (pull / pull.sum(1, keepdims=True))[..., None]).sum(1)

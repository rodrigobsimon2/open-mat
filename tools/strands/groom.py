"""Strands as arrays, and the ones combed by hand in the MPFB hair editor library."""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path

import numpy as np


@dataclass
class Groom:
    """points: (strands, rungs, 3), roots first; width: of a strand at its root, in metres."""

    points: np.ndarray
    width: float = 0.00032

    @property
    def roots(self) -> np.ndarray:
        return self.points[:, 0]

    def lengths(self) -> np.ndarray:
        return np.linalg.norm(np.diff(self.points, axis=1), axis=2).sum(1)

    def where(self, mask: np.ndarray) -> "Groom":
        return Groom(self.points[mask], self.width)

    def shuffled(self, count: int, rng: np.random.Generator) -> "Groom":
        """At most `count` strands in random order: from afar the game draws only the first ones."""
        return Groom(self.points[rng.permutation(len(self.points))[:count]], self.width)

    def cut(self, length: np.ndarray | float) -> "Groom":
        """Every strand cut at `length` metres from its root, its points spread again."""
        limit = np.minimum(np.broadcast_to(np.asarray(length, float), (len(self.points),)), self.lengths())
        rungs = self.points.shape[1]
        return Groom(along(self.points, np.linspace(0.0, 1.0, rungs)[None] * limit[:, None]), self.width)

    def rungs(self, count: int) -> "Groom":
        """The same strands with `count` points each."""
        return Groom(along(self.points, np.linspace(0.0, 1.0, count)[None] * self.lengths()[:, None]), self.width)


def joined(*grooms: Groom) -> Groom:
    """One groom of several with the same number of rungs."""
    return Groom(np.concatenate([groom.points for groom in grooms]), grooms[0].width)


def along(points: np.ndarray, at: np.ndarray) -> np.ndarray:
    """Places at the arc lengths `at` (strands, n) of each strand."""
    steps = np.linalg.norm(np.diff(points, axis=1), axis=2)
    arc = np.concatenate([np.zeros((len(points), 1)), np.cumsum(steps, axis=1)], axis=1)
    rows = np.arange(len(points))[:, None]
    after = np.clip((arc[:, None, :] <= at[:, :, None]).sum(2), 1, points.shape[1] - 1)
    low, high = arc[rows, after - 1], arc[rows, after]
    share = np.clip((at - low) / np.maximum(high - low, 1e-9), 0.0, 1.0)[..., None]
    return points[rows, after - 1] * (1.0 - share) + points[rows, after] * share


def load(path: Path, rungs: int, width: float = 0.00032) -> Groom:
    """A library groom (tools/blender/human_strands.py, Blender's frame) with `rungs` points a strand."""
    raw = np.load(path)
    offsets = raw["offsets"]
    points = raw["points"][:, [0, 2, 1]].astype(float) * np.array([1.0, 1.0, -1.0])
    strands = []
    for start, stop in zip(offsets[:-1], offsets[1:]):
        if stop - start < 2:
            continue
        strand = points[start:stop]
        arc = np.concatenate([[0.0], np.cumsum(np.linalg.norm(np.diff(strand, axis=0), axis=1))])
        at = np.linspace(0.0, arc[-1], rungs)
        strands.append(np.stack([np.interp(at, arc, strand[:, axis]) for axis in range(3)], axis=1))
    return Groom(np.array(strands), width)

"""Hair in ropes: dreadlocks, and cornrows that go on as hanging braids."""

from __future__ import annotations

from pathlib import Path

import numpy as np

from tools.strands.fade import Style
from tools.strands.groom import Groom, along, joined
from tools.strands.grow import Comb, above_hairline, constant, blend, _combed, roots_for, scalp
from tools.strands.head import Head, nearest, ramp, unit
from tools.strands.tied import LAST_ROW_DEG, PLY_PITCH, PLY_RADIUS, PLY_WIDTH, ROW_DEG, cornrows, off_the_face, row_path

## Dreadlocks: how many, how thick (m) and where they end.
LOCS = 230
LOC_RADIUS = 0.0047
LOC_END_M = (1.555, 1.60)
LOC_RUNGS = 20
TAIL_END_M = 1.515


def dreadlocks(head: Head, _raw: Path, count: int = 14000) -> Style:
    """Ropes to the jaw, parted in the middle and off the face."""
    rng = np.random.default_rng(21)
    roots = _spread(head, LOCS, rng)
    sides = lambda p: unit(np.stack([np.sign(p[:, 0]) * 0.8, np.full(len(p), -0.1), np.full(len(p), -0.6)], axis=1))
    fall = blend(constant(0.0, -1.0, -0.08), sides, lambda p: ramp(p[:, 1], 1.735, 1.78))
    comb = Comb(lambda p: np.full(len(p), 0.30), fall, lift=lambda p: np.full(len(p), 0.6), obey=0.5, body=lambda p: np.full(len(p), 0.012),
                gravity=0.6, stray=0.05)
    line = _combed(head, roots, np.full(len(roots.points), 0.30), comb, rng)
    line = off_the_face(head, line, rng)
    ends = rng.uniform(*LOC_END_M, len(line))
    below = line[:, :, 1] < ends[:, None]
    share = np.where(below.any(1), np.maximum(below.argmax(1), 2) / (line.shape[1] - 1), 1.0)
    line = Groom(line).cut(Groom(line).lengths() * share).rungs(LOC_RUNGS).points
    line[:, 1:-1] = (line[:, :-2] + 2.0 * line[:, 1:-1] + line[:, 2:]) / 4.0
    strands = _roped(line, count, LOC_RADIUS, rng)
    centres = roots.points

    def under(points: np.ndarray) -> np.ndarray:
        return scalp(points) * (0.85 + 0.12 * ramp(nearest(points, centres)[1][:, 0], 0.0060, 0.0030))

    return Groom(strands, 0.0003), under


def _spread(head: Head, count: int, rng: np.random.Generator):
    """Roots of the ropes, about the same distance from each other."""
    pool = roots_for(head, lambda p: ramp(above_hairline(p), 0.001, 0.004), 2600, rng)
    chosen = [0]
    gap = np.linalg.norm(pool.points - pool.points[0], axis=1)
    while len(chosen) < count:
        chosen.append(int(gap.argmax()))
        gap = np.minimum(gap, np.linalg.norm(pool.points - pool.points[chosen[-1]], axis=1))
    keep = np.zeros(len(pool.points), bool)
    keep[chosen] = True
    return pool.where(keep)


def _roped(line: np.ndarray, count: int, radius: float, rng: np.random.Generator) -> np.ndarray:
    """Strands wound round each line, thinner at the root and at the tip."""
    which = rng.permutation(np.resize(np.arange(len(line)), count))
    path = line[which]
    run = np.linspace(0.0, 1.0, path.shape[1])[None]
    heading = unit(np.gradient(path, axis=1) + 1e-9)
    side = unit(np.cross(heading, np.array([0.31, 0.2, 0.93])))
    other = np.cross(heading, side)
    arc = np.concatenate([np.zeros((count, 1)), np.cumsum(np.linalg.norm(np.diff(path, axis=1), axis=2), axis=1)], axis=1)
    turn = rng.uniform(0, 2 * np.pi, count)[:, None] + arc / 0.05 * 2 * np.pi
    # Slow enough for the points of a strand: faster lumps came out as a zigzag.
    lumps = 1.0 + 0.22 * np.sin(arc / 0.034 * 2 * np.pi + which[:, None] * 1.7)
    slim = (0.55 + 0.45 * ramp(run, 0.0, 0.12)) * (0.5 + 0.5 * ramp(run, 1.0, 0.93))
    size = radius * lumps * slim * (0.55 + 0.45 * rng.random(count)[:, None] ** 0.5)
    return path + (side * np.cos(turn)[..., None] + other * np.sin(turn)[..., None]) * size[..., None]


def box_braids(head: Head, _raw: Path) -> Style:
    """Cornrows back over the head, each going on as a braid down the neck."""
    rows, shade = cornrows(head, 11000)
    rng = np.random.default_rng(22)
    tails = []
    for number, degrees in enumerate(np.arange(-LAST_ROW_DEG, LAST_ROW_DEG + 0.1, ROW_DEG)):
        line, _ = row_path(head, degrees)
        tails.append(_tail(head, line[-1], TAIL_END_M + 0.012 * np.sin(number * 2.3), rows.points.shape[1], 360, rng))
    return joined(rows, Groom(np.concatenate(tails), rows.width)).shuffled(16000, rng), shade


def _tail(head: Head, start: np.ndarray, end_y: float, rungs: int, number: int, rng: np.random.Generator) -> np.ndarray:
    """A three-strand braid from the end of a row straight down, clear of the neck."""
    steps = 40
    y = np.linspace(start[1], end_y, steps)
    line = np.stack([np.full(steps, start[0]), y, np.full(steps, start[2])], axis=1)
    for _ in range(4):
        height, normals = head.above(line)
        line += normals * np.maximum(0.007 - height, 0.0)[:, None]
    line[1:-1] = (line[:-2] + 2 * line[1:-1] + line[2:]) / 4
    arc = np.concatenate([[0.0], np.cumsum(np.linalg.norm(np.diff(line, axis=0), axis=1))])
    begin = rng.uniform(-0.01, arc[-1] - 0.02, number)
    run = np.clip(begin[:, None] + np.linspace(0.0, 0.034, rungs)[None], 0.0, arc[-1])
    place = np.stack([np.interp(run, arc, line[:, axis]) for axis in range(3)], axis=2)
    out = unit(start[None] * np.array([1.0, 0.0, 1.0]) - np.array([[0.0, 0.0, 0.03]]))[0]
    side = np.cross(np.array([0.0, 1.0, 0.0]), out)
    phase = 2 * np.pi * run / PLY_PITCH + rng.integers(0, 3, number)[:, None] * 2 * np.pi / 3
    angle, size = rng.uniform(0, 2 * np.pi, number)[:, None], (rng.random(number) ** 0.5)[:, None] * PLY_RADIUS
    slim = 0.5 + 0.5 * ramp(run, arc[-1], arc[-1] - 0.025)
    across = (np.sin(phase) * PLY_WIDTH + np.cos(angle) * size) * slim
    over = (0.0022 * np.sin(2 * phase) + np.sin(angle) * size) * slim
    return place + side * across[..., None] + out * over[..., None]

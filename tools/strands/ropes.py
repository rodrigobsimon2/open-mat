"""Dreadlocks and braids read from tubes of mesh.

A hairstyle made for a game models each lock as a closed tube. Its axis and its thickness are
all that is kept; the hair is wound or plaited round them, so the lock is solid from any side.
"""

from __future__ import annotations

from dataclasses import dataclass

import numpy as np
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components, dijkstra

from tools.strands.head import unit

## A part whose faces look everywhere is a tube; a card looks one way. Share of its area that cancels out.
CLOSED = 0.4
ROW_FACES = 200
BURIED_M = -0.008
## Shorter axes are the beads, the knots and the ties.
SHORTEST_M = 0.012
## Metres of lock one strand follows, and metres a dreadlock takes to turn once round.
REACH_M = 0.040
TURN_M = 0.045


@dataclass
class Rope:
    """The axis of a lock from its root, and how thick it is at each place."""

    line: np.ndarray
    radius: np.ndarray

    def length(self) -> float:
        return float(np.linalg.norm(np.diff(self.line, axis=0), axis=1).sum())


def welded(points: np.ndarray, triangles: np.ndarray) -> np.ndarray:
    """Triangles over the vertices as they are in space: a texture seam no longer splits a tube."""
    _, first, same = np.unique((points * 1e5).round().astype(np.int64), axis=0, return_index=True, return_inverse=True)
    return first[same.ravel()][triangles]


def tubes(points: np.ndarray, triangles: np.ndarray, part: np.ndarray, height: np.ndarray) -> np.ndarray:
    """True for every triangle of a modelled lock: a closed part, or a row along the scalp, which
    is open below but has far more faces than a card. Parts under the skin are stuffing."""
    corners = points[triangles]
    faces = np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0])
    area = np.bincount(part, np.linalg.norm(faces, axis=1))
    total = np.stack([np.bincount(part, faces[:, axis]) for axis in range(3)], axis=1)
    modelled = (np.linalg.norm(total, axis=1) < (1.0 - CLOSED) * area) | (np.bincount(part) >= ROW_FACES)
    outside = np.bincount(part, height[triangles].mean(1)) / np.bincount(part) > BURIED_M
    return (modelled & outside)[part]


def ropes_in(points: np.ndarray, triangles: np.ndarray, part: np.ndarray, root_height: np.ndarray) -> list[Rope]:
    """The axes of every tube, branches as ropes of their own. `root_height`: how far each vertex is from the skin."""
    found: list[Rope] = []
    for number in np.unique(part):
        used, local = np.unique(triangles[part == number], return_inverse=True)
        found += _skeleton(points[used], local.reshape(-1, 3), root_height[used])
    return [rope for rope in found if rope.length() > SHORTEST_M]


def _skeleton(points: np.ndarray, triangles: np.ndarray, root_height: np.ndarray) -> list[Rope]:
    edges = np.unique(np.sort(np.concatenate([triangles[:, [0, 1]], triangles[:, [1, 2]], triangles[:, [2, 0]]]), axis=1), axis=0)
    lengths = np.linalg.norm(points[edges[:, 0]] - points[edges[:, 1]], axis=1)
    graph = coo_matrix((np.maximum(lengths, 1e-7), (edges[:, 0], edges[:, 1])), (len(points), len(points))).tocsr()
    far = dijkstra(graph, directed=False, indices=0)
    far[~np.isfinite(far)] = 0.0
    one = int(far.argmax())
    run = dijkstra(graph, directed=False, indices=one)
    other = int(np.where(np.isfinite(run), run, 0.0).argmax())
    if root_height[other] < root_height[one]:
        run = dijkstra(graph, directed=False, indices=other)
    run = np.where(np.isfinite(run), run, 0.0)
    slice_of = (run / max(1.2 * float(np.percentile(lengths, 85)), 0.004)).astype(int)
    return _branches(points, edges, slice_of)


def _branches(points: np.ndarray, edges: np.ndarray, slice_of: np.ndarray) -> list[Rope]:
    """One node for each ring of the tube, joined to the ring before it; each end gives a rope."""
    level = slice_of[edges[:, 0]] == slice_of[edges[:, 1]]
    flat = coo_matrix((np.ones(level.sum()), (edges[level, 0], edges[level, 1])), (len(points), len(points)))
    count, ring = connected_components(flat, directed=False)
    size = np.bincount(ring, minlength=count)
    centre = np.stack([np.bincount(ring, points[:, axis], count) for axis in range(3)], axis=1) / size[:, None]
    depth = np.zeros(count, int)
    depth[ring] = slice_of
    before = np.full(count, -1)
    crossing = edges[~level]
    for a, b in np.concatenate([crossing, crossing[:, ::-1]]):
        # A long edge can skip a ring: the rope would break there if only neighbours joined.
        if depth[ring[a]] < depth[ring[b]] and (before[ring[b]] < 0 or depth[ring[a]] > depth[before[ring[b]]]):
            before[ring[b]] = ring[a]
    ends = np.setdiff1d(np.arange(count), before[before >= 0])
    taken = np.zeros(count, bool)
    ropes = []
    for end in ends[np.argsort(-depth[ends])]:
        nodes = [end]
        while before[nodes[-1]] >= 0 and not taken[nodes[-1]]:
            nodes.append(before[nodes[-1]])
        taken[nodes] = True
        if len(nodes) >= 3:
            ropes.append(_measured(points, ring, centre, np.array(nodes[::-1])))
    return ropes


def _measured(points: np.ndarray, ring: np.ndarray, centre: np.ndarray, nodes: np.ndarray) -> Rope:
    line = centre[nodes]
    for _ in range(2):
        line[1:-1] = (line[:-2] + 2.0 * line[1:-1] + line[2:]) / 4.0
    heading = unit(np.gradient(line, axis=0) + 1e-9)
    radius = np.empty(len(nodes))
    for place, node in enumerate(nodes):
        gap = points[ring == node] - line[place]
        gap -= (gap @ heading[place])[:, None] * heading[place]
        radius[place] = np.sqrt((gap**2).sum(1)).mean()
    radius[1:-1] = (radius[:-2] + 2.0 * radius[1:-1] + radius[2:]) / 4.0
    return Rope(line, np.maximum(radius, 0.0008))


def wound(ropes: list[Rope], count: int, rungs: int, plaited: bool, seed: int = 8) -> np.ndarray:
    """`count` strands (count, rungs, 3) round the ropes: turned like a dreadlock or `plaited` in three."""
    rng = np.random.default_rng(seed)
    cover = np.array([rope.length() * np.sqrt(rope.radius.mean()) for rope in ropes])
    share = rng.multinomial(count, cover / cover.sum())
    made = [(_plaited if plaited else _turned)(rope, number, rungs, rng) for rope, number in zip(ropes, share) if number]
    return np.concatenate(made)


def _window(rope: Rope, number: int, rungs: int, reach: float, rng: np.random.Generator) -> tuple[np.ndarray, ...]:
    """Places along the rope for each strand: arc, position, two directions across it and its thickness."""
    arc = np.concatenate([[0.0], np.cumsum(np.linalg.norm(np.diff(rope.line, axis=0), axis=1))])
    reach = min(reach, arc[-1])
    begin = rng.uniform(-0.25 * reach, arc[-1] - 0.75 * reach, number)
    run = np.clip(begin[:, None] + np.linspace(0.0, reach, rungs)[None], 0.0, arc[-1])
    along = lambda values: np.stack([np.interp(run, arc, values[:, axis]) for axis in range(3)], axis=2)
    side, other = _frame(rope.line)
    return run, along(rope.line), along(side), along(other), np.interp(run, arc, rope.radius)


def _frame(line: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Two directions across the line that do not spin along it."""
    heading = unit(np.gradient(line, axis=0) + 1e-9)
    start = np.array([0.31, 0.2, 0.93]) if abs(heading[0, 2]) < 0.8 else np.array([0.9, 0.3, 0.1])
    side = np.empty_like(line)
    side[0] = unit(np.cross(heading[0], start)[None])[0]
    for step in range(1, len(line)):
        kept = side[step - 1] - heading[step] * (side[step - 1] @ heading[step])
        side[step] = unit(kept[None])[0]
    return side, np.cross(heading, side)


def _turned(rope: Rope, number: int, rungs: int, rng: np.random.Generator) -> np.ndarray:
    run, place, side, other, radius = _window(rope, number, rungs, REACH_M, rng)
    phase = rng.uniform(0.0, 2 * np.pi)
    lumps = 1.0 + 0.16 * np.sin(run / 0.017 * 2 * np.pi + phase) + 0.10 * np.sin(run / 0.041 * 2 * np.pi + 2.0 * phase)
    turn = rng.uniform(0.0, 2 * np.pi, number)[:, None] + run / TURN_M * 2 * np.pi
    size = radius * lumps * rng.uniform(0.78, 1.06, number)[:, None]
    return place + (side * np.cos(turn)[..., None] + other * np.sin(turn)[..., None]) * size[..., None]


def _plaited(rope: Rope, number: int, rungs: int, rng: np.random.Generator) -> np.ndarray:
    thick = float(np.median(rope.radius))
    run, place, side, other, radius = _window(rope, number, rungs, min(8.5 * thick, REACH_M), rng)
    phase = 2 * np.pi * run / (6.2 * thick) + rng.integers(0, 3, number)[:, None] * 2 * np.pi / 3
    angle, size = rng.uniform(0.0, 2 * np.pi, number)[:, None], rng.uniform(0.75, 1.0, number)[:, None] * 0.52 * radius
    across = np.sin(phase) * 0.62 * radius + np.cos(angle) * size
    over = 0.30 * radius * np.sin(2 * phase) + np.sin(angle) * size
    return place + side * across[..., None] + other * over[..., None]

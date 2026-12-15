"""Hair grown on the scalp: a hairline, a direction of growth and a comb.

The library's short grooms have a deeply receding hairline and no fade, so the short cuts
grow here. A strand leaves the skin, turns into the direction the hair is combed and
rides over the strands below it; neighbours gather into locks.
"""

from __future__ import annotations

from dataclasses import dataclass
from typing import Callable

import numpy as np

from tools.strands.groom import Groom, along
from tools.strands.head import Head, Skin, nearest, ramp, unit

Field = Callable[[np.ndarray], np.ndarray]

## The whorl at the crown, from which short hair radiates.
WHORL = np.array([0.012, 1.80, -0.045])
## Azimuth (degrees, 0 at the nose, 180 at the nape) and height (m) of the hairline.
HAIRLINE = (
    (0, 1.7500), (14, 1.7505), (24, 1.7525), (33, 1.7520), (41, 1.7440), (49, 1.7280), (56, 1.7100), (62, 1.6950),
    (66, 1.6700), (69, 1.6570), (76, 1.6540), (79, 1.6760), (83, 1.6870), (90, 1.6910), (97, 1.6880), (103, 1.6770),
    (108, 1.6560), (117, 1.6340),
    (132, 1.6180), (155, 1.6080), (180, 1.6060),
)  # fmt: skip
AXIS_Z = 0.030
## The skull's ridge: above it is the top of a cut, below it the sides.
RIDGE = (1.728, 1.752)
STEPS = 14


def azimuth(points: np.ndarray) -> np.ndarray:
    """Degrees from the nose around the head, the same for both sides."""
    return np.degrees(np.arctan2(np.abs(points[:, 0]), points[:, 2] - AXIS_Z))


def above_hairline(points: np.ndarray) -> np.ndarray:
    """Height of each place over the hairline (m), negative on the face and the neck."""
    angles, heights = zip(*HAIRLINE)
    return points[:, 1] - np.interp(azimuth(points), angles, heights)


def ruffle(points: np.ndarray, size: float, seed: int) -> np.ndarray:
    """Smooth noise of about -1..1 over patches of `size` metres."""
    rng = np.random.default_rng(seed)
    waves = rng.normal(size=(8, 3)) / size
    return np.sin(points @ waves.T + rng.uniform(0, 6.28, 8)).sum(1) / 2.6


def scalp(points: np.ndarray, soft: float = 0.007) -> np.ndarray:
    """Share of the hair's full density at each place: a soft, slightly uneven hairline."""
    return ramp(above_hairline(points) + 0.0022 * ruffle(points, 0.006, 3), -0.001, soft)


def top(points: np.ndarray) -> np.ndarray:
    """1 on the top of the head, 0 on the sides and the back."""
    front = ramp(points[:, 2], 0.075, 0.1) * (above_hairline(points) > -0.01)
    return np.maximum(ramp(points[:, 1], *RIDGE), front)


def radial(points: np.ndarray) -> np.ndarray:
    """Away from the whorl, with the slight spin hair has there."""
    out = points - WHORL
    spin = np.cross(np.array([0.0, 1.0, 0.0]), out) * 0.35
    return unit(out + spin)


def constant(x: float, y: float, z: float) -> Field:
    return lambda points: np.broadcast_to(unit(np.array([[x, y, z]])), points.shape)


def blend(below: Field, over: Field, share: Field) -> Field:
    """`over` where share is 1, `below` where it is 0."""

    def mixed(points: np.ndarray) -> np.ndarray:
        amount = share(points)[:, None]
        return unit(below(points) * (1.0 - amount) + over(points) * amount)

    return mixed


@dataclass
class Comb:
    """How a cut grows. Lengths in metres; fields take points (n, 3)."""

    length: Field
    flow: Field = radial
    ## 1 stands straight out of the skin at the root, 0 lies on it.
    lift: Field = lambda points: np.full(len(points), 0.45)
    ## How quickly a strand turns into the flow (0..1 per step).
    obey: float = 0.35
    ## Height over the skin the outer strands ride at.
    body: Field = lambda points: np.full(len(points), 0.004)
    gravity: float = 0.15
    ## 1 where strands may stand off the head instead of following the skin.
    free: Field = lambda points: np.zeros(len(points))
    stray: float = 0.16
    uneven: float = 0.18
    locks: int = 900
    ## How far a strand leans on its lock, a share or a field. Clipped sides take 0: stubble
    ## drawn together makes little stars.
    gather: float | Field = 0.45
    curl: float = 0.0
    curl_pitch: float = 0.008
    density: Field = scalp
    rungs: int = 6
    count: int = 16000
    width: float = 0.00032
    seed: int = 7


def roots_for(head: Head, density: Field, count: int, rng: np.random.Generator) -> Skin:
    """`count` roots, as dense at each place as `density` says."""
    pool = head.sample(count * 14, rng)
    kept = pool.where(rng.random(len(pool.points)) < density(pool.points))
    return kept.where(np.arange(len(kept.points)) < count)


def grow(head: Head, comb: Comb) -> Groom:
    """The strands of a cut. Example: grow(head, Comb(length=lambda p: np.full(len(p), 0.02)))"""
    rng = np.random.default_rng(comb.seed)
    # Long hair covers; short hair needs twice the roots to read as hair.
    thick = lambda p: comb.density(p) * (1.0 - 0.5 * ramp(comb.length(p), 0.006, 0.02))
    roots = roots_for(head, thick, comb.count, rng)
    points = roots.points
    length = np.maximum(comb.length(points), 0.0012) * (1.0 + comb.uneven * rng.normal(size=len(points)).clip(-2, 2))
    path = _combed(head, roots, length, comb, rng)
    path = _locked(path, comb, rng)
    if comb.curl > 0.0:
        path = _curled(path, length, comb, rng)
    return Groom(path if path.shape[1] == comb.rungs else _rungs(path, comb.rungs), comb.width)


def _combed(head: Head, roots: Skin, length: np.ndarray, comb: Comb, rng: np.random.Generator) -> np.ndarray:
    at, normals = roots.points.copy(), roots.normals
    stray = rng.normal(size=at.shape) * comb.stray
    flow = _tangent(comb.flow(at), normals)
    lift = comb.lift(at)[:, None]
    heading = unit(normals * lift + flow * (1.0 - lift) + stray)
    layer = rng.random(len(at)) * comb.body(at)
    path = [at.copy()]
    for step in range(1, STEPS + 1):
        height, normals = head.above(at)
        flow, free = comb.flow(at), comb.free(at)[:, None]
        wanted = unit(_tangent(flow, normals) * (1.0 - free) + flow * free + np.array([0.0, -comb.gravity, 0.0]) + stray * 0.6)
        heading = unit(heading + comb.obey * (wanted - heading))
        at = at + heading * (length / STEPS)[:, None]
        height, normals = head.above(at)
        floor = np.minimum(layer, length * 0.5) * min(1.0, step / 5.0) + 0.0004
        # Shoulders do not carry hair: it would fan out over them.
        near = (height > -0.03) & ((normals[:, 1] < 0.35) | (at[:, 1] > 1.62))
        at += normals * (np.maximum(floor - height, 0.0) * near)[:, None]
        path.append(at.copy())
    return np.stack(path, axis=1)


def _tangent(directions: np.ndarray, normals: np.ndarray) -> np.ndarray:
    return unit(directions - normals * (directions * normals).sum(1, keepdims=True))


def _locked(path: np.ndarray, comb: Comb, rng: np.random.Generator) -> np.ndarray:
    """Neighbouring strands lean on the strand in the middle of their lock, more at the tip."""
    strength = comb.gather(path[:, 0])[:, None, None] if callable(comb.gather) else comb.gather
    if np.max(strength) <= 0.0:
        return path
    guides = rng.choice(len(path), min(comb.locks, len(path)), replace=False)
    mine = guides[nearest(path[:, 0], path[guides, 0])[0][:, 0]]
    share = np.linspace(0.0, 1.0, path.shape[1])[None, :, None] ** 1.4
    pull = strength * share * rng.uniform(0.5, 1.0, (len(path), 1, 1))
    together = path[mine] + (path[:, :1] - path[mine][:, :1]) * 0.35
    return path * (1.0 - pull) + together * pull


def _curled(path: np.ndarray, length: np.ndarray, comb: Comb, rng: np.random.Generator) -> np.ndarray:
    """Coils of radius `curl` around each strand, in step with its lock."""
    path = _rungs(path, comb.rungs)
    guides = rng.choice(len(path), min(comb.locks, len(path)), replace=False)
    lock = nearest(path[:, 0], path[guides, 0])[0][:, 0]
    start = rng.uniform(0, 2 * np.pi, len(guides))[lock] + rng.normal(size=len(path)) * 0.35
    hand = rng.choice([-1.0, 1.0], len(guides))[lock]
    run = np.linspace(0.0, 1.0, comb.rungs)[None] * length[:, None]
    turn = start[:, None] + hand[:, None] * 2 * np.pi * run / comb.curl_pitch
    heading = unit(np.gradient(path, axis=1))
    side = unit(np.cross(heading, np.array([0.31, 0.2, 0.93])))
    other = np.cross(heading, side)
    size = comb.curl * np.minimum(1.0, run / (comb.curl_pitch * 0.5))
    return path + (side * np.cos(turn)[..., None] + other * np.sin(turn)[..., None]) * size[..., None]


def _rungs(path: np.ndarray, rungs: int) -> np.ndarray:
    total = np.linalg.norm(np.diff(path, axis=1), axis=2).sum(1)
    return along(path, np.linspace(0.0, 1.0, rungs)[None] * total[:, None])

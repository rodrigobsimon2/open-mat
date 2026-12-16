"""Long hair: loose, and hair tied behind the head."""

from __future__ import annotations

import numpy as np

from tools.strands.groom import Groom, along
from tools.strands.grow import AXIS_Z, Field, _tangent, above_hairline, azimuth, roots_for, scalp
from tools.strands.head import Head, ramp, unit

## Rungs of a tied strand on the head and past the tie.
ON_HEAD = 9
PAST_TIE = 9
CENTRE = np.array([0.0, 1.700, AXIS_Z])
## Hair tied back leaves the sideburns out, and passes over the ears.
OVER_EAR = 1.6975


def combed_back(points: np.ndarray) -> np.ndarray:
    """The density of tied hair: no sideburns, and thickest at the edge, where no strand comes from in front."""
    edge = 0.45 + 0.55 * ramp(above_hairline(points), 0.030, 0.012)
    return scalp(points, 0.004) * (1.0 - sideburns(points)) * edge


def sideburns(points: np.ndarray) -> np.ndarray:
    return ramp(azimuth(points), 88.0, 80.0) * ramp(points[:, 1], 1.712, 1.700)


## Where hair let down hangs beside the face: metres from its middle, and the furthest
## forward it comes.
BESIDE = 0.076
FORWARD = (0.036, 0.070)


def off_the_face(head: Head, line: np.ndarray, rng: np.random.Generator) -> np.ndarray:
    """Loose strands (n, rungs, 3) drawn to the sides as they fall, so the face stays clear."""
    swept = ramp(line[:, :1, 1] - line[:, :, 1], 0.002, 0.055)
    layer = rng.random((len(line), 1))
    out = line.copy()
    wide = np.abs(line[:, :, 0])
    out[:, :, 0] = np.sign(line[:, :1, 0]) * np.maximum(wide, wide * (1 - swept) + (BESIDE + 0.012 * layer) * swept)
    ahead = FORWARD[0] + (FORWARD[1] - FORWARD[0]) * layer
    out[:, :, 2] = np.minimum(line[:, :, 2], line[:, :, 2] * (1 - swept) + ahead * swept)
    for _ in range(3):
        out[:, 1:-1] = (out[:, :-2] + 2.0 * out[:, 1:-1] + out[:, 2:]) / 4.0
        height, normals = head.above(out.reshape(-1, 3))
        short = np.maximum(0.002 + 0.006 * np.repeat(layer, line.shape[1], axis=1).ravel() - height, 0.0)
        short *= np.repeat(np.linspace(0.0, 1.0, line.shape[1])[None] > 0.0, len(line), axis=0).ravel()
        out += (normals * short[:, None]).reshape(out.shape)
    return out


def behind(head: Head, height: float, off: float) -> np.ndarray:
    """A place `off` metres behind the head at that height."""
    rows = np.abs(head.positions[:, 0]) < 0.02
    back = head.positions[rows & (np.abs(head.positions[:, 1] - height) < 0.012)]
    return np.array([0.0, height, back[:, 2].min() - off])


def gathered(head: Head, tie: np.ndarray, count: int, body: float, rng: np.random.Generator, density: Field = combed_back) -> np.ndarray:
    """Strands (n, ON_HEAD, 3) combed over the skin from the hairline to the tie."""
    roots = roots_for(head, density, count, rng)
    at, steps = roots.points.copy(), 24
    layer = rng.random(len(at)) ** 1.5 * body
    stray = rng.normal(size=at.shape) * 0.02
    path, tall = [at.copy()], np.zeros(len(at))
    for step in range(1, steps + 1):
        gap = tie - at
        reach = np.linalg.norm(gap, axis=1, keepdims=True)
        _, normals = head.above(at)
        close = ramp(reach[:, 0], 0.045, 0.015)[:, None]
        heading = unit(_tangent(gap, normals) * (1.0 - close) + unit(gap) * close + stray * min(1.0, reach.min() + 0.6))
        at = at + heading * reach / (steps - step + 1)
        height, normals = head.above(at)
        share = step / steps
        floor = (0.0013 + layer * min(1.0, share * 4.0)) * (1.0 - close[:, 0])
        at += normals * np.maximum(floor - height, 0.0)[:, None]
        ear = ramp(azimuth(at), 70.0, 78.0) * ramp(azimuth(at), 112.0, 104.0)
        at[:, 1] = np.where(roots.points[:, 1] > 1.68, np.maximum(at[:, 1], at[:, 1] * (1 - ear) + OVER_EAR * ear), at[:, 1])
        tall = np.maximum(tall, height * (1.0 - close[:, 0]))
        path.append(at.copy())
    line = np.stack(path, axis=1)[tall < 0.014]
    at = line[:, 0]
    line[:, -1] = tie + unit(rng.normal(size=at.shape)) * (rng.random(len(at)) ** 0.5)[:, None] * 0.0075
    total = np.linalg.norm(np.diff(line, axis=1), axis=2).sum(1)
    # Closer together at the root: a long straight step there would cut through the skin.
    return along(line, np.linspace(0.0, 1.0, ON_HEAD)[None] ** 1.45 * total[:, None])


def hanging(start: np.ndarray, tie: np.ndarray, spine: np.ndarray, spread: np.ndarray, rng: np.random.Generator) -> np.ndarray:
    """The strands past the tie, around the curve `spine` (k, 3), `spread` metres wide at each point."""
    run = np.linspace(0.0, 1.0, PAST_TIE + 1)[1:]
    knots = np.linspace(0.0, 1.0, len(spine))
    centre = np.stack([np.interp(run, knots, spine[:, axis]) for axis in range(3)], axis=1)
    wide = np.interp(run, knots, spread)
    offset = (start[:, -1] - tie) / 0.0075
    short = rng.uniform(0.72, 1.0, len(start))[:, None, None]
    sway = np.cumsum(rng.normal(size=(len(start), PAST_TIE, 3)) * 0.0012, axis=1)
    tail = centre[None] + offset[:, None] * wide[None, :, None] + sway
    return tie + (tail - tie) * short


def ponytail(head: Head, tie: np.ndarray, spine: np.ndarray, spread: np.ndarray, count: int = 13000) -> Groom:
    rng = np.random.default_rng(11)
    on_head = gathered(head, tie, count, 0.0045, rng)
    strands = np.concatenate([on_head, hanging(on_head, tie, spine, spread, rng)], axis=1)
    return Groom(strands[rng.permutation(len(strands))], 0.0003)


def bun(head: Head, tie: np.ndarray, centre: np.ndarray, radius: float, count: int = 13000, density: Field = combed_back) -> Groom:
    """Hair tied and wound into a ball around `centre`."""
    rng = np.random.default_rng(12)
    on_head = gathered(head, tie, count, 0.0045, rng, density)
    outward = unit((centre - tie)[None])[0]
    side = unit(np.cross(outward, [0.0, 1.0, 0.0])[None])[0]
    other = np.cross(outward, side)
    number = len(on_head)
    start, turns = rng.uniform(0, 2 * np.pi, number), rng.uniform(0.35, 0.8, number)
    tilt = rng.uniform(-1.0, 1.0, number)
    # Wound in a few thick turns, not as a smooth ball.
    turn = np.round(tilt * 2.5) / 2.5
    tilt = turn + (tilt - turn) * 0.75
    size = radius * (0.80 + 0.22 * np.cos((tilt - turn) * 2.5 * np.pi)) * rng.uniform(0.94, 1.03, number)
    run = np.linspace(0.0, 1.0, PAST_TIE + 1)[None, 1:]
    angle = start[:, None] + run * turns[:, None] * 2 * np.pi
    along_axis = np.clip(tilt[:, None] + 0.25 * np.sin(angle * 2.0), -0.98, 0.98)
    ring = np.sqrt(1.0 - along_axis**2)
    coil = centre + size[:, None, None] * (
        outward * along_axis[..., None] + (side * np.cos(angle)[..., None] + other * np.sin(angle)[..., None]) * ring[..., None]
    )
    strands = np.concatenate([on_head, coil], axis=1)
    return Groom(strands[rng.permutation(number)], 0.0003)

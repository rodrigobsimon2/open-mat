"""Hair cards turned into strands.

A card is a strip of mesh with hairs drawn on it, root at the top of the texture. Each drawn
hair is followed over the texture, then carried to 3D by the card it lies on. What comes out
is a groom like any other: one colour system, one shader, one shade of the skin.
"""

from __future__ import annotations

from dataclasses import dataclass

import numpy as np

from tools.strands.head import blurred, unit

## Pixels per step along a drawn hair, and steps it may take each way.
STRIDE = 3.0
REACH = 260
## Hairs followed on one texture.
TRACED = 9000
## Points of a hair while it is carried to 3D.
FINE = 24
## Opacity under which a hair has ended.
CLEAR = 0.18


@dataclass
class Atlas:
    """The hairs drawn on a texture: (hairs, FINE, 2) in UV, roots first, and how opaque it is."""

    hairs: np.ndarray
    opacity: np.ndarray


def read_atlas(opacity: np.ndarray, detail: np.ndarray, seed: int = 3) -> Atlas:
    """`opacity` and `detail` (0..1) of one texture; detail is the map that tells one hair from the next."""
    rng = np.random.default_rng(seed)
    across = _grain(opacity, detail)
    starts = _starts(opacity, rng)
    up, down = (_followed(starts, across, opacity, way) for way in (-1.0, 1.0))
    return Atlas(_whole(up, down) / np.array(opacity.shape[::-1], float), opacity)


def drawn_along(uv: np.ndarray, triangles: np.ndarray, size: int = 1024, seed: int = 3) -> Atlas:
    """An atlas for cards whose texture is missing: each card filled with wavy hairs that run
    down it and draw together at the tip."""
    rng = np.random.default_rng(seed)
    owner = islands(triangles, len(uv))
    boxes = []
    for card in range(owner.max() + 1):
        corners = uv[triangles[owner == card]].reshape(-1, 2)
        boxes.append(np.round(np.concatenate([corners.min(0), corners.max(0)]), 2))
    boxes = np.unique(boxes, axis=0)
    boxes = boxes[((boxes[:, 2:] - boxes[:, :2]) > 0.01).all(1)]
    low, span = boxes[:, None, :2], boxes[:, None, 2:] - boxes[:, None, :2]
    each = max(TRACED // len(boxes), 40)
    down = np.linspace(0.0, 1.0, FINE)[None, None]
    lane = rng.uniform(0.04, 0.96, (len(boxes), each, 1))
    end = rng.beta(5.0, 1.2, (len(boxes), each, 1))
    wave = 0.05 * np.sin(down * rng.uniform(4.0, 9.0, (len(boxes), each, 1)) + rng.uniform(0.0, 6.28, (len(boxes), each, 1)))
    across = lane + (0.5 - lane) * 0.45 * down**2 + wave * down
    hairs = np.stack([np.clip(across, 0.01, 0.99), np.broadcast_to(down * end, across.shape)], axis=3)
    return Atlas((low[:, None] + hairs * span[:, None]).reshape(-1, FINE, 2), np.full((size, size), 0.8))


def _starts(opacity: np.ndarray, rng: np.random.Generator) -> np.ndarray:
    """Where the hairs are picked up: half evenly over what is drawn, half evenly over the
    small squares with anything in them, so a single stray hair is found too."""
    drawn = np.argwhere(opacity > 0.5)
    square = drawn // 12
    _, owner, full = np.unique(square[:, 0] * 4096 + square[:, 1], return_inverse=True, return_counts=True)
    rare = 1.0 / full[owner]
    rows = np.concatenate([rng.integers(len(drawn), size=TRACED // 2), rng.choice(len(drawn), TRACED - TRACED // 2, p=rare / rare.sum())])
    return drawn[rows][:, ::-1] + rng.random((TRACED, 2))


def _grain(opacity: np.ndarray, detail: np.ndarray) -> np.ndarray:
    """Direction of the hairs at every pixel as (cos 2a, sin 2a), from how the drawing changes there."""
    ink = blurred(detail * (0.3 + 0.7 * opacity), 0.8)
    rise, run = np.gradient(ink)
    xx, yy, xy = (blurred(part, 2.0) for part in (run * run, rise * rise, run * rise))
    # The hair runs where the drawing changes least, at right angles to the gradient.
    return np.stack([yy - xx, -2.0 * xy], axis=2) / np.maximum(np.hypot(yy - xx, 2.0 * xy), 1e-9)[..., None]


def _followed(starts: np.ndarray, grain: np.ndarray, opacity: np.ndarray, way: float) -> np.ndarray:
    """(hairs, REACH + 1, 2) pixels; a hair that has ended stays where it did."""
    at = starts.copy()
    heading = np.tile(np.array([0.0, way]), (len(at), 1))
    path, alive, faint = [at.copy()], np.ones(len(at), bool), np.zeros(len(at))
    for _ in range(REACH):
        wanted = _along(grain, at, heading)
        heading = unit(heading * 0.55 + wanted * 0.45)
        ahead = at + heading * STRIDE
        faint = np.where(_at(opacity, ahead) < CLEAR, faint + 1, 0)
        inside = ((ahead >= 0) & (ahead < np.array(opacity.shape[::-1]) - 1)).all(1)
        alive &= inside & (faint < 2)
        at = np.where(alive[:, None], ahead, at)
        path.append(at.copy())
        if not alive.any():
            break
    path += [at.copy()] * (REACH + 1 - len(path))
    return np.stack(path, axis=1)


def _at(image: np.ndarray, places: np.ndarray) -> np.ndarray:
    x, y = (np.clip(places[:, axis].astype(int), 0, image.shape[1 - axis] - 1) for axis in (0, 1))
    return image[y, x]


def _along(grain: np.ndarray, at: np.ndarray, heading: np.ndarray) -> np.ndarray:
    double = _at(grain, at)
    angle = np.arctan2(double[:, 1], double[:, 0]) / 2.0
    way = np.stack([np.cos(angle), np.sin(angle)], axis=1)
    return way * np.where((way * heading).sum(1) < 0.0, -1.0, 1.0)[:, None]


def _whole(up: np.ndarray, down: np.ndarray) -> np.ndarray:
    """Both halves of each hair as one, its root at the end that is higher on the texture."""
    path = np.concatenate([up[:, ::-1], down[:, 1:]], axis=1)
    steps = np.linalg.norm(np.diff(path, axis=1), axis=2)
    arc = np.concatenate([np.zeros((len(path), 1)), np.cumsum(steps, axis=1)], axis=1)
    hairs = np.empty((len(path), FINE, 2))
    for row, (line, run) in enumerate(zip(path, arc)):
        at = np.linspace(0.0, run[-1], FINE)
        hairs[row] = np.stack([np.interp(at, run, line[:, axis]) for axis in (0, 1)], axis=1)
    turned = hairs[:, 0, 1] > hairs[:, -1, 1]
    hairs[turned] = hairs[turned, ::-1]
    return hairs[arc[:, -1] > 14.0]


def islands(triangles: np.ndarray, vertices: int) -> np.ndarray:
    """Which card each triangle belongs to: those that share vertices are one."""
    label = np.arange(vertices)
    while True:
        low = label[triangles].min(1)
        fresh = label.copy()
        for corner in range(3):
            np.minimum.at(fresh, triangles[:, corner], low)
        fresh = fresh[fresh]
        if (fresh == label).all():
            return np.unique(label[triangles[:, 0]], return_inverse=True)[1]
        label = fresh


@dataclass
class _Card:
    corners: np.ndarray
    """(triangles, 3, 3) in metres."""
    flat: np.ndarray
    """(triangles, 3, 2) on the texture."""
    cover: float
    """Square metres of it that are drawn."""


def strands_on(points: np.ndarray, uv: np.ndarray, triangles: np.ndarray, atlas: Atlas, count: int, seed: int = 5) -> np.ndarray:
    """About `count` strands (n, FINE, 3) over all the cards, as many on each as it has drawn area.

    Example: strands_on(cards.points * 0.01, cards.uv, cards.triangles, atlas, 16000)
    """
    rng = np.random.default_rng(seed)
    cards = _cards(points, uv, triangles, atlas.opacity)
    middles = atlas.hairs[:, FINE // 2]
    found = []
    chosen = [_inside_box(middles, card) for card in cards]
    sizes = np.array([card.cover / _length(card, atlas.hairs[rows]) if len(rows) else 0.0 for card, rows in zip(cards, chosen)])
    wanted = rng.poisson(sizes / max(sizes.sum(), 1e-12) * count * 1.15)
    for card, rows, share in zip(cards, chosen, wanted):
        if share and len(rows):
            found.append(_carried(atlas.hairs[rng.choice(rows, share * 2)], card, share))
    strands = np.concatenate([part for part in found if len(part)])
    return _loosened(strands, rng)


def _cards(points: np.ndarray, uv: np.ndarray, triangles: np.ndarray, opacity: np.ndarray) -> list[_Card]:
    owner = islands(triangles, len(points))
    order = np.argsort(owner, kind="stable")
    groups = np.split(order, np.flatnonzero(np.diff(owner[order])) + 1)
    found = []
    for rows in groups:
        corners, flat = points[triangles[rows]], uv[triangles[rows]]
        area = np.linalg.norm(np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0]), axis=1) / 2.0
        shares = np.random.default_rng(0).dirichlet((1.0, 1.0, 1.0), 12)
        places = np.einsum("sc,tcd->tsd", shares, flat).reshape(-1, 2) % 1.0
        drawn = _at(opacity, places * np.array(opacity.shape[::-1])).reshape(len(rows), -1).mean(1)
        found.append(_Card(corners, flat, float((area * drawn).sum())))
    return found


def _inside_box(middles: np.ndarray, card: _Card) -> np.ndarray:
    low, high = card.flat.min((0, 1)), card.flat.max((0, 1))
    return np.flatnonzero(((middles >= low) & (middles <= high)).all(1))


def _length(card: _Card, hairs: np.ndarray) -> float:
    """Metres a typical hair of the card is long: its length on the texture by the card's scale."""
    one, two = card.flat[:, 1] - card.flat[:, 0], card.flat[:, 2] - card.flat[:, 0]
    flat = np.abs(one[:, 0] * two[:, 1] - one[:, 1] * two[:, 0]).sum() / 2.0
    solid = np.linalg.norm(np.cross(card.corners[:, 1] - card.corners[:, 0], card.corners[:, 2] - card.corners[:, 0]), axis=1).sum() / 2.0
    run = np.linalg.norm(np.diff(hairs[:200], axis=1), axis=2).sum(1).mean()
    return max(run * np.sqrt(solid / max(flat, 1e-12)), 1e-3)


def _carried(hairs: np.ndarray, card: _Card, share: int) -> np.ndarray:
    """The hairs that lie on the card, each cut to the longest run inside it, in 3D."""
    solid, inside = _lifted(hairs.reshape(-1, 2), card)
    solid, inside = solid.reshape(len(hairs), FINE, 3), inside.reshape(len(hairs), FINE)
    first, last = _longest_run(inside)
    kept = np.flatnonzero(last - first >= FINE // 3)[:share]
    rows = np.arange(len(kept))[:, None]
    at = first[kept, None] + np.linspace(0.0, 1.0, FINE)[None] * (last - first)[kept, None]
    low = np.minimum(at.astype(int), FINE - 2)
    part = (at - low)[..., None]
    solid = solid[kept]
    return solid[rows, low] * (1.0 - part) + solid[rows, low + 1] * part


def _lifted(places: np.ndarray, card: _Card) -> tuple[np.ndarray, np.ndarray]:
    """Texture places on the card's surface, by the triangle each is in (or nearest to)."""
    origin, one, two = card.flat[:, 0], card.flat[:, 1] - card.flat[:, 0], card.flat[:, 2] - card.flat[:, 0]
    area = one[:, 0] * two[:, 1] - one[:, 1] * two[:, 0]
    area = np.where(np.abs(area) < 1e-12, 1e-12, area)
    gap = places[:, None] - origin[None]
    b = (gap[..., 0] * two[:, 1] - gap[..., 1] * two[:, 0]) / area
    c = (one[:, 0] * gap[..., 1] - one[:, 1] * gap[..., 0]) / area
    least = np.minimum(np.minimum(b, c), 1.0 - b - c)
    best = least.argmax(1)
    rows = np.arange(len(places))
    weights = np.stack([1.0 - b[rows, best] - c[rows, best], b[rows, best], c[rows, best]], axis=1)
    inside = least[rows, best] > -0.02
    weights = np.clip(weights, 0.0, 1.0)
    weights /= weights.sum(1, keepdims=True)
    return (card.corners[best] * weights[..., None]).sum(1), inside


def _longest_run(inside: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """First and last index of each row's longest run of True."""
    run, best = np.zeros(len(inside), int), np.zeros(len(inside), int)
    last = np.zeros(len(inside), int)
    for step in range(inside.shape[1]):
        run = np.where(inside[:, step], run + 1, 0)
        better = run > best
        best, last = np.where(better, run, best), np.where(better, step, last)
    return np.maximum(last - best + 1, 0), last


def _loosened(strands: np.ndarray, rng: np.random.Generator, amount: float = 0.0006) -> np.ndarray:
    """A card is flat; its hairs are not."""
    away = rng.normal(size=(len(strands), 1, 3)) * amount
    bend = rng.normal(size=(len(strands), 1, 3)) * amount
    run = np.linspace(0.0, 1.0, strands.shape[1])[None, :, None]
    return strands + away * (0.3 + 0.7 * run) + bend * np.sin(run * np.pi)

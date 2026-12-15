"""Facial hair: the beards combed in the MPFB hair editor, trimmed to each style."""

from __future__ import annotations

from pathlib import Path

import numpy as np

from tools.strands.groom import Groom, joined, load
from tools.strands.grow import Comb, Field, grow
from tools.strands.head import Head, nearest, ramp

RUNGS = 6
WIDTH = 0.00030
Style = tuple[Groom, Field]


def near(roots: np.ndarray, full: float = 0.0028, none: float = 0.0065) -> Field:
    """1 among the roots, fading to 0 past `none` metres from them."""
    return lambda points: ramp(nearest(points, roots)[1][:, 0], none, full)


def _trimmed(groom: Groom, length: np.ndarray | float, uneven: float = 0.12) -> Groom:
    rng = np.random.default_rng(5)
    return groom.cut(length * (1.0 + uneven * rng.normal(size=len(groom.points)).clip(-2, 2)))


def _done(groom: Groom, shade: float) -> Style:
    shape = near(groom.roots)
    return groom.shuffled(len(groom.points), np.random.default_rng(2)), lambda points: shape(points) * shade


def _library(raw: Path, name: str) -> Groom:
    return load(raw / f"{name}.npz", RUNGS, WIDTH)


def moustache(_head: Head, raw: Path) -> Style:
    return _done(_trimmed(_library(raw, "wild_thick_moustache"), 0.0105), 0.75)


def goatee(_head: Head, raw: Path) -> Style:
    """The chin and the moustache, joined at the corners of the mouth."""
    beard = _library(raw, "wild_thick_beard")
    edge = 0.029 + 0.0015 * np.sin(beard.roots[:, 1] * 900.0)
    chin = beard.where((np.abs(beard.roots[:, 0]) < edge) & (beard.roots[:, 2] > 0.098))
    return _done(joined(_trimmed(chin, 0.015), _trimmed(_library(raw, "wild_thick_moustache"), 0.0095)), 0.75)


def full(_head: Head, raw: Path) -> Style:
    """A trimmed full beard, shorter up the cheeks."""
    beard = _library(raw, "wild_thick_beard")
    low = ramp(beard.roots[:, 1], 1.645, 1.585)
    return _done(joined(_trimmed(beard, 0.0055 + 0.0115 * low), _trimmed(_library(raw, "wild_thick_moustache"), 0.0095)), 0.8)


def long(_head: Head, raw: Path) -> Style:
    """The full beard left to grow, over a shorter one that closes it."""
    inner = _trimmed(_library(raw, "wild_thick_beard"), 0.020)
    outer = _library(raw, "wild_beard")
    return _done(joined(inner, outer, _trimmed(_library(raw, "wild_thick_moustache"), 0.013)), 0.85)


def stubble(head: Head, raw: Path) -> Style:
    """Three days without shaving, over the same jaw, lip and chin."""
    roots = joined(_library(raw, "wild_thick_beard"), _library(raw, "wild_thick_moustache")).roots
    shape = near(roots, 0.002, 0.009)
    density = lambda points: shape(points) * 0.9
    down = lambda points: np.broadcast_to(np.array([0.0, -1.0, 0.15]), points.shape)
    length = lambda points: np.full(len(points), 0.0021)
    hairs = grow(head, Comb(length, down, lift=lambda p: np.full(len(p), 0.45), body=lambda p: np.zeros(len(p)), gather=0.0,
                            stray=0.3, uneven=0.35, density=density, rungs=3, count=9000, width=0.00022))
    return hairs, lambda points: shape(points) * 0.3


BEARDS = {
    "beard_stubble": stubble,
    "beard_moustache": moustache,
    "beard_goatee": goatee,
    "beard_full": full,
    "beard_long": long,
}

"""More cuts (operator 15/12/2026: "precisamos também de mais estilos de cabelos e barbas")."""

from __future__ import annotations

from pathlib import Path

import numpy as np

from tools.strands.fade import FORWARD_DOWN, Style, cut, even, faded
from tools.strands.grow import Comb, blend, constant, grow, radial, ruffle, scalp, top
from tools.strands.head import Head, ramp, unit


def high_and_tight(head: Head, _raw: Path) -> Style:
    """Skin up to the ridge, a short cap above it."""
    cap = lambda p: ramp(p[:, 1] + 0.12 * np.maximum(p[:, 2] - 0.02, 0.0), 1.722, 1.754)
    length = lambda p: 0.0009 + 0.0078 * cap(p)
    density = lambda p: scalp(p) * (0.10 + 0.90 * cap(p))
    hair = grow(head, Comb(length, FORWARD_DOWN, lift=even(0.6), body=even(0.0), gather=cap, locks=1500, stray=0.2, count=18000,
                           rungs=4, density=density))
    # Shaved hair is the colour of the skin under it, not strands: they would show as specks.
    return hair, lambda p: scalp(p) * (0.10 + 0.50 * ramp(p[:, 1], 1.655, 1.735) + 0.35 * cap(p))


def pompadour(head: Head, _raw: Path) -> Style:
    """Long on top, rolled up off the forehead and back."""
    front = lambda p: top(p) * ramp(p[:, 2], -0.01, 0.10)
    flow = blend(radial, lambda p: unit(np.array([0.0, 0.0, -1.0]) + front(p)[:, None] * np.array([0.0, 1.15, 0.45])), top)
    length = lambda p: faded(0.002, 0.009, 0.034)(p) + 0.034 * front(p)
    return cut(head, Comb(length, flow, lift=lambda p: 0.3 + 0.5 * front(p), obey=0.26, body=lambda p: 0.002 + 0.030 * front(p) + 0.006 * top(p),
                          gravity=0.08, uneven=0.08, locks=340, gather=0.55, stray=0.05, rungs=9))


def undercut(head: Head, _raw: Path) -> Style:
    """Shaved sides under a long top that falls to his right."""
    over = lambda p: ramp(p[:, 1] + 0.16 * np.maximum(p[:, 2], 0.0), 1.744, 1.756)
    flow = blend(radial, constant(-1.0, 0.05, 0.30), over)
    length = lambda p: 0.0022 * (1.0 - over(p)) + (0.088 - 0.030 * ramp(p[:, 2], 0.02, -0.07)) * over(p)
    return cut(head, Comb(length, flow, lift=lambda p: 0.3 + 0.35 * over(p), obey=0.3, body=lambda p: 0.001 + 0.016 * over(p), gravity=0.55,
                          uneven=0.12, locks=260, gather=lambda p: 0.6 * over(p), stray=0.06, rungs=11, count=15000))


def fringe(head: Head, _raw: Path) -> Style:
    """A straight fringe cut above the brows, short sides."""
    front = lambda p: ramp(p[:, 2], 0.035, 0.085) * top(p)
    flow = blend(FORWARD_DOWN, constant(0.0, -0.55, 1.0), front)
    length = lambda p: faded(0.003, 0.013, 0.030)(p) + 0.010 * front(p)
    return cut(head, Comb(length, flow, lift=lambda p: 0.2 + 0.1 * top(p), obey=0.45, body=lambda p: 0.001 + 0.007 * top(p), gravity=0.35,
                          uneven=0.07, locks=520, gather=0.45, stray=0.05, rungs=8))


def receding(head: Head, _raw: Path) -> Style:
    """Short, gone back at the temples and thin at the crown."""
    corner = lambda p: ramp(np.abs(np.abs(p[:, 0]) - 0.047), 0.026, 0.008) * ramp(p[:, 2] + 0.002 * np.sin(p[:, 0] * 900.0), 0.066, 0.084)
    crown = lambda p: ramp(np.linalg.norm(p - np.array([0.0, 1.785, -0.035]), axis=1), 0.050, 0.020)
    density = lambda p: scalp(p, 0.012) * (1.0 - corner(p)) * (1.0 - 0.6 * crown(p)) * (1.0 - 0.2 * top(p))
    return cut(head, Comb(faded(0.003, 0.010, 0.016), FORWARD_DOWN, lift=even(0.4), obey=0.3, body=lambda p: 0.001 + 0.004 * top(p), uneven=0.2,
                          locks=700, gather=0.4, stray=0.14, density=density, count=13000), 0.75)


def bald_crown(head: Head, _raw: Path) -> Style:
    """Nothing on top, a trimmed band from ear to ear."""
    rise = lambda p: p[:, 1] + 0.30 * np.maximum(p[:, 2] - 0.01, 0.0) + 0.004 * ruffle(p, 0.012, 5)
    band = lambda p: scalp(p) * ramp(rise(p), 1.752, 1.706) ** 1.5
    length = lambda p: 0.0018 + 0.0030 * ramp(rise(p), 1.748, 1.715)
    return cut(head, Comb(length, lift=even(0.35), body=even(0.0), gather=0.0, stray=0.2, density=band, count=12000, rungs=4), 0.85)


MODERN = {
    "hair_fade01": high_and_tight,
    "hair_pompadour01": pompadour,
    "hair_undercut01": undercut,
    "hair_fringe01": fringe,
    "hair_receding01": receding,
    "hair_bald01": bald_crown,
}

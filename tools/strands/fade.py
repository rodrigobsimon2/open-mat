"""What every cut shares: the fade of its sides and the shade of the scalp under it."""

from __future__ import annotations

import numpy as np

from tools.strands.groom import Groom
from tools.strands.grow import Comb, Field, blend, constant, grow, radial, top
from tools.strands.head import Head, ramp

## A style: its strands and the shade (0..1) of the skin under them.
Style = tuple[Groom, Field]
## Hair this long hides the scalp; shorter hair lets it show.
HIDING_M = 0.0055
FORWARD_DOWN = blend(radial, constant(0.0, -0.35, 1.0), lambda p: top(p) * ramp(p[:, 2], -0.04, 0.05))


def faded(low: float, high: float, crown: float, skin_at: float = 0.0) -> Field:
    """Sides from `low` at the hairline to `high` at the ridge, then `crown` on top.
    The lowest `skin_at` metres over the hairline are shaved."""

    def length(points: np.ndarray) -> np.ndarray:
        rise = np.clip((above_side(points) - skin_at) / max(0.085 - skin_at, 0.01), 0.0, 1.0)
        sides = low + (high - low) * rise**1.3
        share = top(points)
        return sides * (1.0 - share) + crown * share

    return length


def above_side(points: np.ndarray) -> np.ndarray:
    """Metres over the lower edge of the sides and the back."""
    return np.maximum(points[:, 1] - 1.655 + 0.045 * ramp(points[:, 2], 0.02, -0.06), 0.0)


def cut(head: Head, comb: Comb, shade: float = 1.0) -> Style:
    """Grown strands; the scalp under them is as dark as they are long."""

    def under(points: np.ndarray) -> np.ndarray:
        return comb.density(points) * shade * (0.12 + 0.88 * ramp(comb.length(points), 0.0008, HIDING_M))

    return grow(head, comb), under


def even(value: float) -> Field:
    return lambda points: np.full(len(points), value)

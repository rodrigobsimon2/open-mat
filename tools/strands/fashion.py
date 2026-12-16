"""The barbershop cuts in fashion (operator 15/12/2026: "tem que ter mais penteados tipo
mid fade, low fade, penteado para a direita/esquerda ... esses da moda").

What names these cuts is where the skin of the sides ends: `gradient` is that edge.
"""

from __future__ import annotations

from pathlib import Path
from typing import Callable

import numpy as np

from tools.strands.fade import FORWARD_DOWN, Style, above_side, even
from tools.strands.grow import Comb, Field, azimuth, blend, constant, grow, radial, ruffle, scalp, top
from tools.strands.head import Head, ramp, unit

## Metres over the lower edge of the sides: where the skin ends and where the hair is full.
LOW = (0.000, 0.048)
MID = (0.018, 0.084)
HIGH = (0.032, 0.096)
SKIN_M = 0.0009
## Centre of the ear on the side of the head (height, depth), from which a burst fade opens.
EAR = np.array([1.668, 0.022])
## Where a side parting runs, metres from the middle.
PARTING_M = 0.036


def gradient(edge: tuple[float, float]) -> Field:
    """0 on shaved skin, 1 where the sides are full, climbing evenly between the two."""
    start, full = edge
    return lambda points: np.clip((above_side(points) + 0.0015 * ruffle(points, 0.02, 11) - start) / (full - start), 0.0, 1.0)


def barbered(head: Head, share: Field, sides: float, crown: Field, comb: Comb, parting: Field | None = None) -> Style:
    """`crown` long on the top, `sides` long where `share` is 1 and down to the skin where it
    is 0. Shaved hair is the colour of the skin under it, not strands: they would show as
    specks. The skin darkens before the strands begin, and that is the fade one sees."""
    clear = (lambda p: 1.0 - parting(p)) if parting else even(1.0)
    comb.length = lambda p: (SKIN_M + (sides - SKIN_M) * share(p) ** 1.6) * (1.0 - top(p)) + crown(p) * top(p)
    comb.density = lambda p: scalp(p) * clear(p) * np.maximum(ramp(share(p), 0.16, 0.80), top(p))
    if not callable(comb.gather):
        held = comb.gather
        comb.gather = lambda p: held * top(p)
    hidden = lambda p: 0.05 + 0.95 * np.maximum(share(p) ** 0.85, top(p))
    return grow(head, comb), lambda p: scalp(p) * clear(p) * hidden(p)


def mid_fade(head: Head, _raw: Path) -> Style:
    """Skin up to the temples, a choppy top pushed forward."""
    crown = lambda p: 0.024 + 0.008 * ramp(p[:, 2], -0.02, 0.08)
    comb = Comb(crown, FORWARD_DOWN, lift=lambda p: 0.4 + 0.35 * top(p), obey=0.26, body=lambda p: 0.001 + 0.014 * top(p), gravity=0.05,
                uneven=0.28, locks=560, gather=0.75, stray=0.2, count=19000)
    return barbered(head, gradient(MID), 0.0095, crown, comb)


def low_fade(head: Head, _raw: Path) -> Style:
    """Skin only round the ears and the nape, a short choppy top with the front lifted."""
    front = lambda p: top(p) * ramp(p[:, 2], 0.0, 0.09)
    tousled = lambda p: unit(np.stack([0.15 + 0.5 * ruffle(p, 0.03, 5), 0.15 + 0.75 * front(p), 0.85 - 0.35 * front(p)], axis=1))
    crown = lambda p: 0.020 + 0.008 * front(p)
    comb = Comb(crown, blend(FORWARD_DOWN, tousled, top), lift=lambda p: 0.4 + 0.3 * top(p), obey=0.24, body=lambda p: 0.001 + 0.012 * top(p), gravity=0.02,
                free=lambda p: 0.6 * front(p), uneven=0.26, locks=480, gather=0.85, stray=0.14, count=19000)
    return barbered(head, gradient(LOW), 0.0115, crown, comb)


def combed_to(side: float) -> Callable[[Head, Path], Style]:
    """Combed over to his right (-1) or to his left (1) from a razor line, over a mid fade."""

    def made(head: Head, _raw: Path) -> Style:
        # x grows towards his left; `away` grows from the parting to where the hair is combed.
        away = lambda p: PARTING_M + p[:, 0] * side
        over = lambda p: top(p) * ramp(away(p), -0.001, 0.003)
        line = lambda p: ramp(np.abs(away(p) + 0.002), 0.0024, 0.0012) * ramp(p[:, 2], -0.035, -0.015) * ramp(p[:, 1], 1.715, 1.728)
        front = lambda p: ramp(p[:, 2], 0.02, 0.09)
        flow = blend(blend(radial, constant(-0.6 * side, -0.8, 0.1), top), constant(side, 0.18, -0.30), over)
        crown = lambda p: 0.010 + over(p) * (0.044 + 0.014 * front(p) - 0.026 * ramp(away(p), 0.045, 0.085))
        comb = Comb(crown, flow, lift=lambda p: 0.25 + 0.35 * over(p), obey=0.36, body=lambda p: 0.001 + over(p) * (0.010 + 0.011 * front(p)) * ramp(away(p), 0.001, 0.022),
                    gravity=0.16, uneven=0.1, locks=420, gather=0.5, stray=0.06, rungs=8, count=19000)
        return barbered(head, gradient(MID), 0.0105, crown, comb, line)

    return made


def french_crop(head: Head, _raw: Path) -> Style:
    """A short top with a blunt little fringe, the sides almost to the ridge."""
    crown = lambda p: 0.014 + 0.004 * ramp(p[:, 2], 0.0, 0.08)
    comb = Comb(crown, blend(FORWARD_DOWN, constant(0.0, -0.35, 1.0), top), lift=lambda p: 0.3 + 0.2 * top(p), obey=0.4,
                body=lambda p: 0.001 + 0.007 * top(p), gravity=0.1, uneven=0.16, locks=900, gather=0.7, stray=0.16, count=22000)
    return barbered(head, gradient(HIGH), 0.0075, crown, comb)


def burst_mullet(head: Head, _raw: Path) -> Style:
    """A fade that opens round the ear, a messy top and the back left long."""
    round_ear = lambda p: ramp(np.linalg.norm(p[:, 1:] - EAR, axis=1), 0.032, 0.066)
    behind = lambda p: ramp(azimuth(p), 124.0, 146.0) * ramp(p[:, 1], 1.745, 1.705)
    flow = blend(FORWARD_DOWN, constant(0.0, -1.0, -0.22), behind)
    crown = lambda p: 0.030 + 0.006 * ramp(p[:, 2], 0.0, 0.08)
    comb = Comb(crown, flow, lift=lambda p: 0.35 + 0.35 * top(p), obey=0.28, body=lambda p: 0.002 + 0.013 * top(p) + 0.005 * behind(p), gravity=0.24,
                uneven=0.22, locks=440, gather=0.7, stray=0.16, rungs=9, count=18000)
    style = barbered(head, round_ear, 0.011, crown, comb)
    trimmed, gathered = comb.length, comb.gather
    comb.length = lambda p: trimmed(p) * (1.0 - behind(p)) + (0.052 + 0.45 * np.maximum(p[:, 1] - 1.62, 0.0)) * behind(p)
    comb.gather = lambda p: np.maximum(gathered(p), 0.7 * behind(p))
    return grow(head, comb), style[1]


def curtains(head: Head, _raw: Path) -> Style:
    """Parted in the middle, the front falling past the temples over a low taper."""
    front = lambda p: ramp(p[:, 2], 0.0, 0.085)
    aside = lambda p: np.where(p[:, 0] >= 0.0, 1.0, -1.0)
    falls = lambda p: ramp(np.abs(p[:, 0]), 0.022, 0.062)
    open_up = lambda p: unit(np.stack([aside(p) * (1.0 - 0.75 * falls(p)), 0.12 - 1.1 * falls(p), 0.05 + 0.30 * front(p)], axis=1))
    crown = lambda p: 0.052 + 0.030 * front(p) - 0.020 * ramp(p[:, 2], -0.02, -0.07)
    comb = Comb(crown, blend(radial, open_up, top), lift=lambda p: 0.3 + 0.3 * top(p), obey=0.34, body=lambda p: 0.002 + 0.011 * top(p), gravity=0.45,
                uneven=0.10, locks=420, gather=0.5, stray=0.05, rungs=12, count=16000)
    return barbered(head, gradient(LOW), 0.013, crown, comb)


def buzz_fade(head: Head, _raw: Path) -> Style:
    """Clipped short all over, with a mid fade."""
    crown = even(0.0050)
    comb = Comb(crown, lift=even(0.6), body=even(0.0), gather=0.0, stray=0.2, count=24000, rungs=3, width=0.00034)
    hair, shade = barbered(head, gradient(MID), 0.0042, crown, comb)
    return hair, lambda p: shade(p) * 0.92


def curly_fringe(head: Head, _raw: Path) -> Style:
    """Curls that fall over the forehead, the sides tapered low."""
    front = lambda p: ramp(p[:, 2], 0.01, 0.085)
    crown = lambda p: 0.030 + 0.012 * front(p)
    falls = blend(FORWARD_DOWN, constant(0.0, -0.75, 0.8), lambda p: top(p) * front(p))
    comb = Comb(crown, falls, lift=lambda p: 0.35 + 0.25 * top(p), obey=0.3, body=lambda p: 0.001 + 0.014 * top(p), gravity=0.35, uneven=0.14,
                locks=520, gather=0.92, stray=0.08, curl=0.0034, curl_pitch=0.015, rungs=16, count=15000)
    return barbered(head, gradient(LOW), 0.0085, crown, comb)


FASHION = {
    "hair_midfade01": mid_fade,
    "hair_lowfade01": low_fade,
    "hair_sideright01": combed_to(-1.0),
    "hair_sideleft01": combed_to(1.0),
    "hair_crop02": french_crop,
    "hair_burst01": burst_mullet,
    "hair_curtain01": curtains,
    "hair_buzz02": buzz_fade,
    "hair_curls03": curly_fringe,
}

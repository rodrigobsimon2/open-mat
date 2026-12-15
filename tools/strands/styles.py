"""The haircuts and beards of HumanLooks, as files for godot/tools/build_strands.gd.

Operator 15/12/2026: "busque nas bibliotecas melhores cabelos e pelos faciais, os que tem
disponíveis estão horríveis". The beards are the MPFB hair editor's (CC0) trimmed to each
style; the cuts are grown by tools/strands/grow.py.

Usage: python -m tools.strands.styles <folder> [style ...]
    <folder> holds head_*.f32 (build_strands.gd head) and raw/<groom>.npz
    (tools/blender/human_strands.py); it receives <style>.bin, <style>.png and styles.json.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path
from typing import Callable

import numpy as np

from tools.strands.beards import BEARDS
from tools.strands.groom import Groom, joined
from tools.strands.grow import Comb, Field, above_hairline, blend, constant, grow, radial, scalp, top
from tools.strands.head import COAT_SAMPLES, Head, Skin, coat, ramp, unit
from tools.strands.tied import behind, bun, cornrows, off_the_face, ponytail, sideburns

## A style: its strands and the shade (0..1) of the skin under them.
Style = tuple[Groom, Field]
## Hair this long hides the scalp; shorter hair lets it show.
HIDING_M = 0.0055
## Loose hair that grows below the cut's own level, at the nape.
SHORTEST_M = 0.005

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


def buzz(head: Head, _raw: Path) -> Style:
    length = faded(0.0028, 0.0045, 0.0055)
    return cut(head, Comb(length, lift=even(0.6), body=even(0.0), gather=0.0, stray=0.2, count=24000, rungs=3, width=0.00034), 0.92)


def even(value: float) -> Field:
    return lambda points: np.full(len(points), value)


def crop(head: Head, _raw: Path) -> Style:
    """Textured crop: a choppy top combed forward over a faded side."""
    return cut(head, Comb(faded(0.0016, 0.009, 0.027), FORWARD_DOWN, lift=lambda p: 0.35 + 0.35 * top(p), obey=0.3,
                          body=lambda p: 0.002 + 0.011 * top(p), uneven=0.3, locks=520, gather=0.75, stray=0.2))


def side_part(head: Head, _raw: Path) -> Style:
    """Parted on his left and combed over, tapered sides."""
    parted = lambda p: ramp(p[:, 0], 0.037, 0.033)
    over = lambda p: top(p) * parted(p)
    sides = faded(0.003, 0.013, 0.015)
    flow = blend(blend(radial, constant(0.6, -0.8, 0.1), top), constant(-1.0, 0.1, -0.25), over)

    def length(p: np.ndarray) -> np.ndarray:
        crown = 0.052 - 0.024 * ramp(p[:, 0], 0.0, -0.06) - 0.016 * ramp(p[:, 2], 0.0, -0.06)
        return sides(p) * (1.0 - over(p)) + crown * over(p)

    return cut(head, Comb(length, flow, lift=lambda p: 0.25 + 0.3 * over(p), obey=0.4,
                          body=lambda p: 0.002 + 0.014 * over(p) * ramp(p[:, 0], 0.034, 0.012), gravity=0.12,
                          uneven=0.12, locks=420, gather=0.5, stray=0.07, rungs=8))


def brushed_up(head: Head, _raw: Path) -> Style:
    """Short faded sides, the top brushed up, tallest over the forehead."""
    rise = lambda p: ramp(p[:, 1] + 0.25 * np.maximum(p[:, 2], 0.0), 1.722, 1.772)
    flow = blend(radial, constant(0.0, 1.0, -0.12), rise)
    length = lambda p: faded(0.0018, 0.010, 0.020)(p) + 0.017 * rise(p) * ramp(p[:, 2], 0.0, 0.09)
    return cut(head, Comb(length, flow, lift=lambda p: 0.35 + 0.5 * rise(p), obey=0.22, body=even(0.002), gravity=0.0, free=rise,
                          uneven=0.25, locks=600, gather=0.7, stray=0.2))


def slick_back(head: Head, _raw: Path) -> Style:
    """Combed straight back with shaved sides."""
    flow = blend(radial, constant(0.0, 0.0, -1.0), top)
    length = lambda p: faded(0.0012, 0.0035, 0.06)(p) - 0.022 * top(p) * ramp(p[:, 2], 0.0, -0.06)
    return cut(head, Comb(length, flow, lift=lambda p: 0.3 + 0.25 * top(p) * ramp(p[:, 2], 0.06, 0.11), obey=0.45,
                          body=lambda p: 0.001 + 0.012 * top(p), gravity=0.05, uneven=0.1, locks=360, gather=0.6,
                          stray=0.05, rungs=8))


def curly_top(head: Head, _raw: Path) -> Style:
    """Curls on top of a high fade."""
    return cut(head, Comb(faded(0.0014, 0.006, 0.042), FORWARD_DOWN, lift=lambda p: 0.4 + 0.4 * top(p), obey=0.16,
                          body=lambda p: 0.001 + 0.016 * top(p), gravity=0.1, uneven=0.25, locks=420, gather=0.85,
                          stray=0.3, curl=0.0042, curl_pitch=0.017, rungs=13, count=11000))


def afro(head: Head, _raw: Path) -> Style:
    """A rounded afro of tight coils."""
    length = lambda p: 0.018 + 0.026 * ramp(above_hairline(p), 0.0, 0.05)
    return cut(head, Comb(length, radial, lift=even(1.0), obey=0.02, body=even(0.0), gravity=0.0, uneven=0.12, locks=2200,
                          gather=0.6, stray=0.22, curl=0.0021, curl_pitch=0.0085, rungs=14, count=11000))


def mohawk(head: Head, _raw: Path) -> Style:
    """A strip brushed up over shaved sides."""
    strip = lambda p: ramp(np.abs(p[:, 0]), 0.034, 0.024) * ramp(p[:, 1], 1.655, 1.69)
    length = lambda p: faded(0.0010, 0.0028, 0.0035)(p) * (1.0 - strip(p)) + 0.040 * strip(p)
    flow = blend(radial, lambda p: unit(p * np.array([-0.6, 0.0, 0.0]) + np.array([0.0, 1.0, -0.15])), strip)
    return cut(head, Comb(length, flow, lift=lambda p: 0.4 + 0.5 * strip(p), obey=0.2, body=even(0.001), gravity=0.0, free=strip,
                          uneven=0.2, locks=600, gather=0.6, stray=0.14))


def loose(level: float, uneven: float) -> Callable[[Head, Path], Style]:
    """Parted in the middle, let down and cut at the height `level` (m)."""

    def made(head: Head, _raw: Path) -> Style:
        away = lambda p: unit(np.stack([np.sign(p[:, 0]), np.full(len(p), -0.2), np.full(len(p), -0.35)], axis=1))
        fall = blend(constant(0.0, -1.0, -0.12), away, lambda p: ramp(p[:, 1], 1.735, 1.775))
        comb = Comb(even(0.36), fall, lift=even(0.35), obey=0.5, body=lambda p: 0.003 + 0.011 * ramp(p[:, 1], 1.62, 1.75), gravity=0.5,
                    uneven=0.0, locks=260, gather=0.4, stray=0.035, rungs=28, count=13000)
        hair, shade = cut(head, comb)
        hair = Groom(off_the_face(head, hair.points, np.random.default_rng(9)), hair.width)
        return Groom(hair.cut(_until(hair, level, uneven)).points, 0.0003).rungs(13), shade

    return made


def _until(hair: Groom, level: float, uneven: float) -> np.ndarray:
    """Length of each strand where it falls below the level."""
    ends = level + uneven * np.random.default_rng(6).normal(size=len(hair.points)).clip(-2, 2)
    share = (hair.points[:, :, 1] > ends[:, None]).argmin(axis=1) / (hair.points.shape[1] - 1)
    # argmin is 0 both for a strand that stays above and for one whose root is already below.
    below = hair.points[:, 0, 1] <= ends
    return np.where(below, SHORTEST_M, hair.lengths() * np.where(share == 0.0, 1.0, share))


def combed_shade(points: np.ndarray) -> np.ndarray:
    """Tied hair leaves its roots at once, so the coat fades in deeper."""
    return scalp(points, 0.014) * (1.0 - sideburns(points)) * 0.95


def tied_tail(head: Head, _raw: Path) -> Style:
    tie = behind(head, 1.742, 0.005)
    spine = tie + np.array([[0, 0, 0], [0, 0.006, -0.018], [0, -0.012, -0.038], [0, -0.06, -0.047], [0, -0.12, -0.045], [0, -0.17, -0.04]])
    return ponytail(head, tie, spine, np.array([0.0075, 0.013, 0.020, 0.022, 0.018, 0.006])), combed_shade


def low_bun(head: Head, _raw: Path) -> Style:
    tie = behind(head, 1.722, 0.002)
    return bun(head, tie, tie + np.array([0.0, 0.002, -0.017]), 0.031), combed_shade


def top_knot(head: Head, _raw: Path) -> Style:
    """A knot at the crown over shaved sides."""
    crown = lambda p: scalp(p) * ramp(p[:, 1] + 0.10 * np.maximum(-p[:, 2], 0.0), 1.716, 1.726)
    tie = behind(head, 1.765, 0.001)
    knot = bun(head, tie, tie + np.array([0.0, 0.016, -0.011]), 0.026, 11000, crown)
    sides = Comb(faded(0.001, 0.003, 0.003), density=lambda p: scalp(p) * (1.0 - crown(p)), gather=0.0, count=5000, rungs=18)
    shade = lambda p: np.maximum(crown(p) * 0.95, scalp(p) * (0.1 + 0.4 * ramp(p[:, 1], 1.65, 1.72)))
    return joined(knot, grow(head, sides)).shuffled(16000, np.random.default_rng(3)), shade


STYLES: dict[str, Callable[[Head, Path], Style]] = {
    "hair_buzz": buzz,
    "hair_short01": crop,
    "hair_short02": side_part,
    "hair_short04": brushed_up,
    "hair_afro01": afro,
    "hair_bob01": loose(1.605, 0.003),
    "hair_bob02": low_bun,
    "hair_braid01": lambda head, _raw: cornrows(head),
    "hair_long01": loose(1.535, 0.010),
    "hair_ponytail01": tied_tail,
    "hair_slick01": slick_back,
    "hair_curls01": curly_top,
    "hair_knot01": top_knot,
    "hair_mohawk01": mohawk,
    **BEARDS,
}


def write(folder: Path, head: Head, name: str, style: Style, skin: Skin) -> dict:
    groom, shade = style
    count, rungs = groom.points.shape[:2]
    flat = groom.points.reshape(-1, 3)
    np.concatenate([flat, head.nearest_vertex(flat)[:, None]], axis=1).astype(np.float32).tofile(folder / f"{name}.bin")
    coat(skin, shade(skin.points)).save(folder / f"{name}.png")
    print(f"{name}: {count} strands of {rungs} points, {np.median(groom.lengths()) * 1000:.1f} mm")
    return {"strands": count, "per_strand": rungs, "width": groom.width}


def main(folder: Path, wanted: list[str]) -> None:
    head = Head.read(folder)
    skin = head.sample(COAT_SAMPLES, np.random.default_rng(1))
    listed = folder / "styles.json"
    table = json.loads(listed.read_text()) if listed.exists() and wanted else {}
    for name in wanted or STYLES:
        table[name] = write(folder, head, name, STYLES[name](head, folder / "raw"), skin)
    listed.write_text(json.dumps(table, indent=1))


if __name__ == "__main__":
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    main(Path(sys.argv[1]), sys.argv[2:])

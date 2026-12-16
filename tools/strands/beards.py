"""Facial hair: the beards combed in the MPFB hair editor, trimmed to each style."""

from __future__ import annotations

from pathlib import Path

import numpy as np

from tools.strands.groom import Groom, along, joined, load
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


def boxed(_head: Head, raw: Path) -> Style:
    """Trimmed close, with a hard edge up the cheek."""
    beard = _library(raw, "wild_thick_beard")
    edge = beard.where(beard.roots[:, 1] < 1.652)
    return _done(joined(_trimmed(edge, 0.0052, 0.08), _trimmed(_library(raw, "wild_thick_moustache"), 0.0058, 0.08)), 0.85)


def van_dyke(_head: Head, raw: Path) -> Style:
    """A moustache over a pointed chin, with the cheeks and the corners shaved."""
    beard = _library(raw, "wild_thick_beard")
    side = np.abs(beard.roots[:, 0])
    chin = beard.where((side < 0.021) & (beard.roots[:, 2] > 0.106))
    point = 0.013 + 0.017 * ramp(np.abs(chin.roots[:, 0]), 0.018, 0.004)
    return _done(joined(_drawn_in(_trimmed(chin, point), 0.55), _trimmed(_library(raw, "wild_thick_moustache"), 0.0115)), 0.75)


def _drawn_in(groom: Groom, share: np.ndarray | float) -> Groom:
    """Strands that close to the middle towards their tips. On a cheek that is into the skin."""
    run = np.linspace(0.0, 1.0, groom.points.shape[1])[None] * np.broadcast_to(share, (len(groom.points),))[:, None]
    points = groom.points.copy()
    points[:, :, 0] *= 1.0 - run
    return Groom(points, groom.width)


def chin_strap(_head: Head, raw: Path) -> Style:
    """A line along the jaw from ear to ear, the lip shaved."""
    beard = _library(raw, "wild_thick_beard")
    x, y = np.abs(beard.roots[:, 0]), beard.roots[:, 1]
    # The jaw climbs from the chin to the ear; the strap keeps 13 mm of it.
    jaw = np.interp(x, [0.0, 0.030, 0.045, 0.058, 0.068, 0.074, 0.078], [1.556, 1.560, 1.566, 1.582, 1.606, 1.632, 1.660])
    return _done(_trimmed(beard.where((y - jaw < 0.013) & (y - jaw > -0.012)), 0.0062, 0.1), 0.85)


def mutton_chops(_head: Head, raw: Path) -> Style:
    """Full cheeks joined to the moustache, the chin shaved."""
    beard = _library(raw, "wild_thick_beard")
    cheeks = beard.where(np.abs(beard.roots[:, 0]) > 0.034)
    return _done(joined(_trimmed(cheeks, 0.015), _trimmed(_library(raw, "wild_thick_moustache"), 0.012)), 0.8)


def horseshoe(_head: Head, raw: Path) -> Style:
    """The moustache carried down both sides of the mouth to the jaw."""
    beard = _library(raw, "wild_thick_beard")
    x = np.abs(beard.roots[:, 0])
    bars = beard.where((x > 0.022) & (x < 0.037) & (beard.roots[:, 2] > 0.095))
    return _done(joined(_trimmed(bars, 0.0095), _trimmed(_library(raw, "wild_thick_moustache"), 0.0115)), 0.8)


def _shadow(stubbled: Groom, share: float) -> Groom:
    """Stubble beside longer hair: a groom has one width, so there are fewer of the thicker strands."""
    kept = stubbled.points[: len(stubbled.points) // 2]
    return Groom(along(kept, np.linspace(0, 1, RUNGS)[None] * stubbled.lengths()[: len(kept), None] * share), WIDTH)


def walrus(_head: Head, raw: Path) -> Style:
    """A moustache left to cover the lip, over two days of beard."""
    below, _ = stubble(_head, raw)
    lip = joined(_library(raw, "wild_thick_moustache"), _library(raw, "wild_moustache"))
    shape = near(lip.roots)
    hairs = joined(lip, _shadow(below, 1.0))
    stubbled = near(below.roots, 0.002, 0.009)
    return hairs.shuffled(len(hairs.points), np.random.default_rng(2)), lambda p: np.maximum(shape(p) * 0.8, stubbled(p) * 0.28)


def ducktail(_head: Head, raw: Path) -> Style:
    """Trimmed cheeks and a chin grown to a point."""
    beard = _library(raw, "wild_thick_beard")
    middle = ramp(np.abs(beard.roots[:, 0]), 0.045, 0.012) * ramp(beard.roots[:, 1], 1.600, 1.570)
    inner = _drawn_in(_trimmed(beard, 0.0065 + 0.022 * middle), 0.25 * middle)
    outer = _library(raw, "wild_beard")
    chin = outer.where((np.abs(outer.roots[:, 0]) < 0.032) & (outer.roots[:, 2] > 0.090))
    return _done(joined(inner, _drawn_in(chin, 0.5), _trimmed(_library(raw, "wild_thick_moustache"), 0.0105)), 0.85)


def _graded(groom: Groom, jaw: float, chin: float, sideburn: float = 0.0012) -> Groom:
    """Cheeks that start at the skin by the ear and are `jaw` long at the jaw, `chin` at the chin."""
    x, y, z = np.abs(groom.roots[:, 0]), groom.roots[:, 1], groom.roots[:, 2]
    rise = ramp(y, 1.668, 1.602) ** 1.2
    middle = ramp(x, 0.040, 0.016) * ramp(z, 0.088, 0.104)
    return _trimmed(groom, (sideburn + (jaw - sideburn) * rise) * (1.0 - middle) + chin * middle, 0.08)


def _cheek_line(beard: Groom, drop: float) -> Groom:
    """What is under a clean line from the sideburn to the corner of the mouth, `drop` metres lower."""
    x, y, z = np.abs(beard.roots[:, 0]), beard.roots[:, 1], beard.roots[:, 2]
    edge = np.interp(y + drop, [1.608, 1.618, 1.628, 1.640, 1.652, 1.664, 1.672], [0.130, 0.108, 0.094, 0.082, 0.074, 0.069, 0.066])
    return beard.where((z < edge) | (x < 0.030))


def _blended(beard: Groom, lip: Groom, full_at: float, skin_at: float) -> Style:
    """A beard that comes out of the skin by the ear: nothing at the height `skin_at`, whole at `full_at`."""
    rng = np.random.default_rng(4)
    beard = beard.where(rng.random(len(beard.points)) < ramp(beard.roots[:, 1], skin_at, full_at))
    groom = joined(beard, lip)
    shape = near(groom.roots, 0.0026, 0.0052)
    # Only the cheeks fade: the lip is as high as the middle of them.
    fade = lambda points: np.maximum(ramp(points[:, 1], skin_at, full_at), ramp(np.abs(points[:, 0]), 0.050, 0.040))
    return groom.shuffled(len(groom.points), rng), lambda points: shape(points) * 0.85 * fade(points)


def italian(_head: Head, raw: Path) -> Style:
    """Trimmed sides under a clean cheek line, the volume kept on the chin (operator
    15/12/2026: "barba tipo italiana")."""
    beard = _cheek_line(_library(raw, "wild_thick_beard"), 0.003)
    chin = _library(raw, "wild_beard")
    chin = chin.where((np.abs(chin.roots[:, 0]) < 0.030) & (chin.roots[:, 2] > 0.092) & (chin.roots[:, 1] < 1.585))
    lip = _trimmed(_library(raw, "wild_thick_moustache"), 0.0088, 0.08)
    volume = _drawn_in(_trimmed(chin, 0.0200, 0.08), 0.22)
    return _blended(_graded(beard, 0.0058, 0.0150), joined(volume, lip), 1.622, 1.672)


def short_italian(_head: Head, raw: Path) -> Style:
    """The same shape kept to a few millimetres."""
    beard = _cheek_line(_library(raw, "wild_thick_beard"), 0.005)
    return _blended(_graded(beard, 0.0034, 0.0078), _trimmed(_library(raw, "wild_thick_moustache"), 0.0056, 0.08), 1.622, 1.672)


def faded_beard(_head: Head, raw: Path) -> Style:
    """Nothing at the sideburn, full along the jaw."""
    beard = _cheek_line(_library(raw, "wild_thick_beard"), 0.0)
    return _blended(_graded(beard, 0.0125, 0.0135, 0.0008), _trimmed(_library(raw, "wild_thick_moustache"), 0.0085, 0.08), 1.598, 1.656)


def soul_patch(_head: Head, raw: Path) -> Style:
    """A tuft under the lip over a shadow of beard."""
    below, _ = stubble(_head, raw)
    beard = _library(raw, "wild_beard")
    tuft = beard.where((np.abs(beard.roots[:, 0]) < 0.011) & (beard.roots[:, 1] > 1.574) & (beard.roots[:, 2] > 0.12))
    tuft = Groom(np.repeat(tuft.points, 5, axis=0) + np.random.default_rng(4).normal(size=(len(tuft.points) * 5, 1, 3)) * 0.0011, WIDTH)
    shadow = _shadow(below, 0.7)
    shape, stubbled = near(tuft.roots, 0.002, 0.005), near(below.roots, 0.002, 0.009)
    hairs = joined(_trimmed(tuft, 0.010), shadow)
    return hairs.shuffled(len(hairs.points), np.random.default_rng(2)), lambda p: np.maximum(shape(p) * 0.7, stubbled(p) * 0.22)


BEARDS = {
    "beard_stubble": stubble,
    "beard_moustache": moustache,
    "beard_goatee": goatee,
    "beard_full": full,
    "beard_long": long,
    "beard_boxed": boxed,
    "beard_vandyke": van_dyke,
    "beard_strap": chin_strap,
    "beard_chops": mutton_chops,
    "beard_horseshoe": horseshoe,
    "beard_walrus": walrus,
    "beard_ducktail": ducktail,
    "beard_soul": soul_patch,
    "beard_italian": italian,
    "beard_italianshort": short_italian,
    "beard_faded": faded_beard,
}

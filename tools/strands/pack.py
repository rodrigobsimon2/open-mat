"""Haircuts read from a hairstyle pack of NBA 2K25 (operator 15/12/2026: "eu quero mais hair
styles, peguei um pack com 60 do 2k"). The pack stays out of the repository: raw/pack points
at its `pcreate` folder.
"""

from __future__ import annotations

from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path

import numpy as np
from scipy.spatial import cKDTree

from tools.strands.cards import FINE, Atlas, drawn_along, islands, read_atlas, strands_on
from tools.strands.fade import Style
from tools.strands.fitted import Fit, fit_scalp
from tools.strands.groom import Groom
from tools.strands.grow import Field, scalp
from tools.strands.head import Head, ramp
from tools.strands.iff import HAIR_MATERIAL, read_cards, read_texture
from tools.strands.ropes import ropes_in, tubes, welded, wound

CM = 0.01
## The pack's own head, which its hair was modelled on.
HEAD_FILE, HEAD_MESH = "png0001.iff", "blend_headShape"
## Curve points one haircut may use, and the rungs tried until the strands keep their shape.
POINTS = 190_000
RUNGS = (5, 6, 8, 10, 12, 14, 17)
BEND_M = 0.0005
MOST_STRANDS, LEAST_STRANDS = 36_000, 11_000
## A strand's width, in metres.
WIDTHS, ROPE_WIDTHS = (0.00030, 0.00055), (0.00036, 0.00090)
## In a style of locks: strands wound round them, and how often those cover the locks.
ROPE_STRANDS = 26_000
ROPE_COVER = 1.5
## Hair rests this far over the skin, at least.
FLOOR_M = 0.0004


@lru_cache(maxsize=1)
def fitted_head(pack: Path) -> Fit:
    """The pack's scalp laid on ours: the skull, the sides round the ears and the nape."""
    theirs = read_cards(pack / HEAD_FILE)[HEAD_MESH]
    points = theirs.points * CM
    head = Head.read(pack.parent.parent)
    scalp = (points[:, 1] > 0.665) | ((points[:, 1] > 0.60) & (points[:, 2] < 0.02))
    middle, ours = points[np.abs(points[:, 0]) < 0.004], head.positions[np.abs(head.positions[:, 0]) < 0.004]
    behind = middle[middle[:, 1] > 0.65][:, 2].min()
    shift = np.array([0.0, ours[:, 1].max() - middle[:, 1].max(), ours[:, 2].min() - behind])
    return fit_scalp(points, theirs.triangles, np.eye(3), shift, head, scalp)


@lru_cache(maxsize=4)
def atlas_of(pack: Path, name: str) -> Atlas:
    path = pack / f"hair_fins_{name}.iff"
    colour, tangent = read_texture(path, "hair_color"), read_texture(path, "hair_tangent")
    if colour is None or tangent is None:
        raise ValueError(f"{path} has no hair_color or no hair_tangent texture")
    return read_atlas(colour[..., 3] / 255.0, tangent[..., 3] / 255.0)


@dataclass
class Cut:
    """One haircut of the pack. `fade` is how far (m) the skin darkens past the edge of the hair,
    `loose` how many strands a style of locks keeps outside them and `between` the shade there."""

    name: str
    atlas: str = ""
    lock: str = ""
    fade: float = 0.022
    loose: int = 6_000
    between: float = 0.62

    def __call__(self, head: Head, raw: Path) -> Style:
        groom = combed(head, raw / "pack", self.name, self.atlas, self.lock, self.loose)
        return groom, _locks_shade(head, groom, self.between) if self.lock else _shade(head, groom, self.fade)


def _over(head: Head, groom: Groom, height: float, most: int = 60_000) -> cKDTree:
    """Where on the skin there is hair less than `height` above."""
    flat = groom.points.reshape(-1, 3)
    flat = flat[np.random.default_rng(0).permutation(len(flat))[: most * 2]]
    up, normals = head.above(flat)
    near = up < height
    return cKDTree((flat - normals * up[:, None])[near][:most])


def _shade(head: Head, groom: Groom, fade: float) -> Field:
    """Full under the hair, gone `fade` metres past its edge: that is the barber's gradient."""
    hair = _over(head, groom, 0.030)
    return lambda points: scalp(points) * 0.94 * np.clip(1.0 - (hair.query(points, workers=-1)[0] - 0.005) / fade, 0.0, 1.0) ** 1.5


def _locks_shade(head: Head, groom: Groom, between: float) -> Field:
    """Dark under each lock and a shadow of hair between them, so the partings still read."""
    hair = _over(head, groom, 0.012)

    def under(points: np.ndarray) -> np.ndarray:
        gap = hair.query(points, workers=-1)[0]
        return scalp(points) * np.maximum(ramp(gap, 0.0065, 0.0025) * 0.9, ramp(gap, 0.024 if between == ROWS else 0.040, 0.010) * between)

    return under


def combed(head: Head, pack: Path, name: str, atlas: str = "", lock: str = "", loose: int = 0) -> Groom:
    """The strands of one of the pack's haircuts on our head. `atlas` is the style whose texture it
    uses when it came without one, or "plain" when none fits. `lock` is how its tubes of mesh are
    filled: "turned" for dreadlocks, "plaited" for braids, "" when it has none; `loose` strands
    follow the cards between them."""
    cards = [part for part in read_cards(pack / "full" / f"hair_{name}_geo.iff").values() if part.material == HAIR_MATERIAL]
    if len(cards) != 1:
        raise ValueError(f"{name} has {len(cards)} hair meshes; expected 1")
    points, uv, triangles = fitted_head(pack).placed(cards[0].points * CM), cards[0].uv, cards[0].triangles
    if not lock:
        drawn = drawn_along(uv, triangles) if atlas == "plain" else atlas_of(pack, atlas or name)
        return _finished(head, strands_on(points, uv, triangles, drawn, MOST_STRANDS), _area(points, triangles) * 0.8, WIDTHS)
    whole = welded(points, triangles)
    part, height = islands(whole, len(points)), head.above(points)[0]
    closed = tubes(points, whole, part, height)
    ropes = ropes_in(points, whole[closed], part[closed], height)
    solid = wound(ropes, ROPE_STRANDS, FINE, lock == "plaited")
    if loose and lock == "turned" and not atlas:
        # The fuzz between the locks is drawn on cards. Between braids it looked like stains, and
        # a style without its texture goes without.
        solid = np.concatenate([solid, strands_on(points, uv, triangles[~closed], atlas_of(pack, name), loose)])
    round_them = sum(rope.length() * rope.radius.mean() for rope in ropes) * 2.0 * np.pi
    return _finished(head, solid, round_them * ROPE_COVER, ROPE_WIDTHS)


def _finished(head: Head, hairs: np.ndarray, area: float, widths: tuple[float, float]) -> Groom:
    """As many strands as the budget allows, over the skin and wide enough to cover `area` square metres."""
    rungs = _rungs_for(hairs)
    count = int(np.clip(POINTS // rungs, LEAST_STRANDS, MOST_STRANDS))
    kept = hairs[np.random.default_rng(3).permutation(len(hairs))[:count]]
    groom = Groom(_over_skin(head, kept)).rungs(rungs)
    return Groom(groom.points, float(np.clip(area / groom.lengths().sum(), *widths)))


def _area(points: np.ndarray, triangles: np.ndarray) -> float:
    corners = points[triangles]
    return float(np.linalg.norm(np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0]), axis=1).sum() / 2.0)


def _rungs_for(hairs: np.ndarray) -> int:
    sample = Groom(hairs[:1500])
    for rungs in RUNGS:
        back = sample.rungs(rungs).rungs(FINE).points
        if np.percentile(np.linalg.norm(back - sample.rungs(FINE).points, axis=2).max(1), 80) < BEND_M:
            return rungs
    return RUNGS[-1]


def _over_skin(head: Head, hairs: np.ndarray) -> np.ndarray:
    flat = hairs.reshape(-1, 3)
    height, normals = head.above(flat)
    sunk = (height < FLOOR_M) & (height > -0.03)
    return (flat + normals * ((FLOOR_M - height) * sunk)[:, None]).reshape(hairs.shape)


## How far the skin of a barber's fade darkens, and the shade between rows of braids: less than
## elsewhere, because there the partings are the drawing.
FADED, ROWS = 0.034, 0.42

## Each style of the pack by the haircut it became. An atlas of "plain" draws the cards of a style
## that came without its texture; "none" leaves them out. Four styles stayed behind: spikes and
## spiky_02 have holes where a headband goes, dreadlocks_droop and dreadlocks_longtop need the
## texture they came without.
PACK: dict[str, Cut] = {
    "hair_crop03": Cut("cropped_long", fade=FADED),
    "hair_messy01": Cut("parted_short"),
    "hair_waves01": Cut("parted_hard"),
    "hair_quiff01": Cut("touseled", atlas="plain"),
    "hair_quiff02": Cut("pompadour"),
    "hair_taper01": Cut("taper_fade", fade=FADED),
    "hair_flattop01": Cut("short_fade_taper_02", fade=FADED),
    "hair_hightop01": Cut("drop_fade_twists", atlas="plain", fade=FADED),
    "hair_burst02": Cut("juicebox_fade", fade=FADED),
    "hair_sponge01": Cut("medium_twist_fade", fade=FADED),
    "hair_curlfade01": Cut("receding", fade=FADED),
    "hair_longtop01": Cut("spiky_longtop", fade=FADED),
    "hair_spiky01": Cut("spiky_fade", fade=FADED),
    "hair_fauxhawk01": Cut("fauxhawk_fade", fade=FADED),
    "hair_fringe02": Cut("parted_long"),
    "hair_fringe03": Cut("samurai"),
    "hair_fringe04": Cut("swoop"),
    "hair_waves02": Cut("parted_medium"),
    "hair_wavy01": Cut("wavy"),
    "hair_mullet01": Cut("mullet_slick"),
    "hair_shag01": Cut("long_straight"),
    "hair_long03": Cut("ponytail"),
    "hair_bun02": Cut("mullet"),
    "hair_halfup01": Cut("flat_top"),
    "hair_curls01": Cut("curly_short"),
    "hair_curls02": Cut("ponytail_puffy"),
    "hair_twists01": Cut("afro_blowout"),
    "hair_afro06": Cut("hightop_fade", fade=FADED),
    "hair_afro01": Cut("afro_wavy", atlas="plain"),
    "hair_afro02": Cut("afro_spikes", atlas="plain"),
    "hair_afro03": Cut("short_fade_taper_01", fade=FADED),
    "hair_afro04": Cut("mohawk_fade", fade=FADED),
    "hair_afro05": Cut("temple_fade"),
    "hair_afro07": Cut("afro_long_spikes"),
    "hair_afro08": Cut("afro_puff"),
    "hair_braid01": Cut("cornrows_updown", atlas="none", lock="plaited", between=ROWS),
    "hair_braid05": Cut("cornrows_jagged", lock="plaited", between=ROWS),
    "hair_braid06": Cut("cornrows_updown_02", atlas="none", lock="plaited", between=ROWS),
    "hair_braid03": Cut("cornrow_fade", lock="plaited", between=ROWS),
    "hair_braid04": Cut("cornrows_ivy", atlas="none", lock="plaited", between=ROWS),
    "hair_braid07": Cut("mop", lock="plaited", between=ROWS),
    "hair_braid02": Cut("braids_beaded", lock="plaited"),
    "hair_braid08": Cut("braids_dreads", atlas="none", lock="plaited", between=ROWS),
    "hair_braid09": Cut("fauxhawk_braideddreads", lock="plaited", between=ROWS),
    "hair_dreads03": Cut("dreadlocks_longcoils", lock="turned"),
    "hair_dreads02": Cut("dreadlocks_coils", lock="turned"),
    "hair_dreads01": Cut("dreadlocks_mines", lock="turned"),
    "hair_dreads04": Cut("dreadlocks_thick", lock="turned"),
    "hair_dreads05": Cut("braids_locs", lock="turned"),
    "hair_dreads07": Cut("parted_xlong", lock="turned"),
    "hair_dreads06": Cut("mohawk_thin", lock="turned", loose=12_000),
    "hair_dreads12": Cut("drop_fade", lock="turned"),
    "hair_dreads16": Cut("undercut_short", lock="turned", loose=12_000),
    "hair_dreads11": Cut("dreadlocks_fountain", atlas="none", lock="turned"),
    "hair_dreads10": Cut("dreadlocks_pineapple", lock="turned"),
    "hair_dreads08": Cut("dreadlocks_long", atlas="none", lock="turned"),
    "hair_dreads09": Cut("dreadlocks_medium", atlas="none", lock="turned"),
    "hair_dreads15": Cut("short_straight", lock="turned", loose=14_000),
    "hair_dreads14": Cut("mohawk_long", lock="turned"),
    "hair_dreads13": Cut("doctor", lock="turned"),
}

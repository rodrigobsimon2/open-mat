#!/usr/bin/env python3
"""Write the career mode's flat icons as SVG (godot/assets/career/icons).

The operator's logo checklist (section 4 and the unchecked items of sections
1 and 2) still has no files for the action icons, status marks, medals, the
neighbourhood gym crest and the three local sponsors. The game drew lettered
squares in their place ("DR", "PC", "AÇ"); the operator asked for proper
marks (29/11/2026: "ajuste também badges e logos geradas genericamente").
These are original drawings, not brand artwork: one 96 x 96 family, a white
glyph on a coloured rounded tile.

Usage: python3 tools/build_career_icons.py [output_dir]
"""

from __future__ import annotations

import math
import sys
from pathlib import Path

SIZE = 96
DEFAULT_DIR = Path(__file__).resolve().parent.parent / "godot/assets/career/icons"
# Desk palette of the Hallmark redesign (07/12/2026, UiTokens / DESIGN.md).
DESK = "#1f2f37"
RULE = "#31434b"
INK = "#eef2ef"
STROKE = 'fill="none" stroke="#fff" stroke-width="6" stroke-linecap="round" stroke-linejoin="round"'
THIN = 'fill="none" stroke="#fff" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"'
MEDALS = {
    "gold": ("#f2c230", "#a87908"),
    "silver": ("#d5dae2", "#7d8794"),
    "bronze": ("#c9824a", "#7a4720"),
}


def polar(
    center: tuple[float, float], radius: float, degrees: float
) -> tuple[float, float]:
    """Point on a circle; 0 degrees points right, angles grow clockwise on screen."""
    angle = math.radians(degrees)
    return (center[0] + radius * math.cos(angle), center[1] + radius * math.sin(angle))


def points(pairs: list[tuple[float, float]]) -> str:
    return " ".join(f"{x:.1f},{y:.1f}" for x, y in pairs)


def star(center: tuple[float, float], outer: float, inner: float, tips: int = 5) -> str:
    """Polygon points of a star with its first tip up."""
    pairs = []
    for index in range(tips * 2):
        radius = outer if index % 2 == 0 else inner
        pairs.append(polar(center, radius, -90 + index * 180 / tips))
    return points(pairs)


def tile(color: str, glyph: str, desk: bool = True) -> str:
    """The referee's-desk tile (Hallmark redesign, 07/12/2026): a square
    graphite plate with a hairline, the glyph in ink and the category colour
    only as a short rule under it. `desk=False` keeps the coloured plate for
    the three local sponsors, whose tiles stand in for their logos."""
    if not desk:
        return f'<rect x="2" y="2" width="92" height="92" fill="{color}"/>{glyph}'
    return (
        f'<rect x="3" y="3" width="90" height="90" fill="{DESK}" stroke="{RULE}" stroke-width="2"/>'
        f'<rect x="36" y="84" width="24" height="4" fill="{color}"/>'
        + inked(glyph)
    )


def inked(glyph: str) -> str:
    """Glyph drawn in the desk's ink instead of pure white."""
    return glyph.replace('"#fff"', f'"{INK}"')


def document(body: str) -> str:
    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{SIZE}" height="{SIZE}" '
        f'viewBox="0 0 {SIZE} {SIZE}">{body}</svg>\n'
    )


def arc_arrow(start_deg: float, end_deg: float) -> str:
    """Clockwise arc around the tile centre ending in an arrowhead."""
    center, radius = (48.0, 48.0), 22.0
    start, end = polar(center, radius, start_deg), polar(center, radius, end_deg)
    tip = polar(end, 11.0, end_deg + 90)
    left, right = polar(end, 9.0, end_deg), polar(end, 9.0, end_deg + 180)
    return (
        f'<path d="M{start[0]:.1f} {start[1]:.1f} A{radius} {radius} 0 0 1 {end[0]:.1f} {end[1]:.1f}" {STROKE}/>'
        f'<polygon points="{points([tip, left, right])}" fill="#fff"/>'
    )


def glyph_drill() -> str:
    """Repetition: two arrows chasing each other around a rep counter dot."""
    return (
        arc_arrow(200, 330)
        + arc_arrow(20, 150)
        + '<circle cx="48" cy="48" r="6" fill="#fff"/>'
    )


def glyph_sparring() -> str:
    """Two grapplers tied up: heads, leaning torsos, arms meeting in the middle."""
    half = (
        '<circle cx="31" cy="26" r="8" fill="#fff"/>'
        f'<path d="M35 39 L25 62 L31 80 M25 62 L15 76 M35 39 L48 46" {STROKE}/>'
    )
    return half + f'<g transform="translate(96 0) scale(-1 1)">{half}</g>'


def glyph_private_class() -> str:
    """Coach and student, one to one."""
    return (
        '<circle cx="36" cy="34" r="12" fill="#fff"/>'
        '<path d="M14 78 A22 22 0 0 1 58 78 Z" fill="#fff"/>'
        '<circle cx="68" cy="46" r="8" fill="#fff" opacity="0.85"/>'
        '<path d="M54 78 A14 14 0 0 1 82 78 Z" fill="#fff" opacity="0.85"/>'
    )


def glyph_referee() -> str:
    """Whistle."""
    return (
        '<path d="M24 56 A18 18 0 1 0 58 48 L82 48 L82 36 L42 36 A18 18 0 0 0 24 56 Z" fill="#fff"/>'
        '<circle cx="42" cy="56" r="6" fill="#000" opacity="0.35"/>'
        f'<path d="M30 28 L24 18 M42 26 L42 14" {THIN}/>'
    )


def glyph_seminar() -> str:
    """A board and the crowd in front of it."""
    heads = "".join(
        f'<circle cx="{x}" cy="72" r="8" fill="#fff"/>' for x in (26, 48, 70)
    )
    return (
        f'<rect x="18" y="16" width="60" height="34" rx="5" {STROKE}/><path d="M32 33 H64" {THIN}/>'
        + heads
    )


def glyph_recovery() -> str:
    """Medical cross."""
    return (
        '<rect x="38" y="18" width="20" height="60" rx="5" fill="#fff"/>'
        '<rect x="18" y="38" width="60" height="20" rx="5" fill="#fff"/>'
    )


def glyph_podcast() -> str:
    """Studio microphone."""
    return (
        '<rect x="37" y="14" width="22" height="40" rx="11" fill="#fff"/>'
        f'<path d="M26 44 A22 22 0 0 0 70 44 M48 66 V80 M34 80 H62" {STROKE}/>'
    )


def glyph_instructional() -> str:
    """A screen with a play button."""
    return (
        f'<rect x="14" y="20" width="68" height="46" rx="7" {STROKE}/>'
        '<polygon points="41,32 41,54 60,43" fill="#fff"/>'
        f'<path d="M34 80 H62" {STROKE}/>'
    )


def glyph_teaching() -> str:
    """Graduation cap."""
    return (
        '<polygon points="48,20 88,40 48,60 8,40" fill="#fff"/>'
        f'<path d="M26 54 V68 Q48 82 70 68 V54 M88 40 V62" {THIN}/>'
    )


def glyph_lock() -> str:
    """Padlock (contract exclusivity)."""
    return (
        f'<path d="M32 44 V34 A16 16 0 0 1 64 34 V44" {STROKE}/>'
        '<rect x="24" y="44" width="48" height="36" rx="7" fill="#fff"/>'
        '<circle cx="48" cy="58" r="5" fill="#000" opacity="0.45"/>'
        '<rect x="45.5" y="58" width="5" height="12" rx="2" fill="#000" opacity="0.45"/>'
    )


def glyph_hydration() -> str:
    """Water drop."""
    return '<path d="M48 14 C62 34 72 46 72 58 A24 24 0 0 1 24 58 C24 46 34 34 48 14 Z" fill="#fff"/>'


def glyph_alert() -> str:
    """Bell."""
    return (
        '<path d="M28 62 V46 A20 20 0 0 1 68 46 V62 L76 72 H20 Z" fill="#fff"/>'
        '<circle cx="48" cy="80" r="6" fill="#fff"/><rect x="45" y="14" width="6" height="12" rx="3" fill="#fff"/>'
    )


def glyph_offer() -> str:
    """Price tag (sponsor offer)."""
    return (
        '<polygon points="18,50 46,20 78,20 78,52 50,80" fill="#fff"/>'
        '<circle cx="64" cy="34" r="6" fill="#000" opacity="0.4"/>'
    )


def glyph_invite() -> str:
    """Envelope (media invite)."""
    return f'<rect x="14" y="26" width="68" height="46" rx="6" {STROKE}/><path d="M16 30 L48 54 L80 30" {STROKE}/>'


def glyph_contract() -> str:
    """Signed sheet (organization contract)."""
    return (
        '<rect x="24" y="14" width="48" height="68" rx="6" fill="#fff"/>'
        '<path d="M34 32 H62 M34 44 H62 M34 56 H50" fill="none" stroke="#000" stroke-opacity="0.45" '
        'stroke-width="5" stroke-linecap="round"/>'
        '<path d="M50 70 Q56 60 60 70 T68 68" fill="none" stroke="#000" stroke-opacity="0.6" stroke-width="3"/>'
    )


def glyph_money() -> str:
    """Stack of coins (debt, rent)."""
    rows = "".join(
        f'<ellipse cx="48" cy="{y}" rx="26" ry="9" fill="#fff" stroke="#000" stroke-opacity="0.3" stroke-width="2"/>'
        for y in (66, 54, 42, 30)
    )
    return rows


def medal(kind: str) -> str:
    """Ribbon and disc with a star; no tile behind it."""
    light, dark = MEDALS[kind]
    return (
        '<polygon points="26,4 44,4 50,40 36,46" fill="#1e62d0"/>'
        '<polygon points="70,4 52,4 46,40 60,46" fill="#d92332"/>'
        f'<circle cx="48" cy="62" r="28" fill="{dark}"/><circle cx="48" cy="62" r="22" fill="{light}"/>'
        f'<polygon points="{star((48.0, 62.0), 14.0, 6.0)}" fill="{dark}"/>'
    )


def trophy() -> str:
    """Cup on a base (tournament title)."""
    return (
        '<path d="M28 14 H68 V38 A20 20 0 0 1 28 38 Z" fill="#f2c230"/>'
        '<path d="M28 20 H16 A12 14 0 0 0 30 42 M68 20 H80 A12 14 0 0 1 66 42" fill="none" stroke="#f2c230" stroke-width="6"/>'
        '<rect x="43" y="56" width="10" height="14" fill="#a87908"/>'
        '<rect x="28" y="70" width="40" height="12" rx="3" fill="#a87908"/>'
        f'<polygon points="{star((48.0, 32.0), 10.0, 4.5)}" fill="#a87908"/>'
    )


def belt() -> str:
    """Championship belt: leather strap, gold plates."""
    return (
        '<rect x="4" y="36" width="88" height="24" rx="6" fill="#23262d"/>'
        '<rect x="12" y="40" width="14" height="16" rx="3" fill="#f2c230"/>'
        '<rect x="70" y="40" width="14" height="16" rx="3" fill="#f2c230"/>'
        '<circle cx="48" cy="48" r="24" fill="#a87908"/><circle cx="48" cy="48" r="19" fill="#f2c230"/>'
        f'<polygon points="{star((48.0, 48.0), 12.0, 5.0)}" fill="#a87908"/>'
    )


def creonte_seal() -> str:
    """Serrated red seal around a ring broken in two: the broken bond."""
    teeth = [
        polar((48.0, 48.0), 46.0 if index % 2 == 0 else 39.0, index * 360 / 36)
        for index in range(36)
    ]
    left = (polar((44.0, 52.0), 19.0, 115), polar((44.0, 52.0), 19.0, 245))
    right = (polar((52.0, 44.0), 19.0, -65), polar((52.0, 44.0), 19.0, 65))
    ring = 'fill="none" stroke="#fff" stroke-width="8" stroke-linecap="round"'
    return (
        f'<polygon points="{points(teeth)}" fill="#b91c1c"/>'
        '<circle cx="48" cy="48" r="32" fill="none" stroke="#fff" stroke-width="2.5"/>'
        f'<path d="M{left[0][0]:.1f} {left[0][1]:.1f} A19 19 0 0 1 {left[1][0]:.1f} {left[1][1]:.1f}" {ring}/>'
        f'<path d="M{right[0][0]:.1f} {right[0][1]:.1f} A19 19 0 0 1 {right[1][0]:.1f} {right[1][1]:.1f}" {ring}/>'
        '<path d="M52 30 L44 44 L52 50 L44 66" fill="none" stroke="#fff" stroke-width="4" '
        'stroke-linecap="round" stroke-linejoin="round"/>'
    )


def yellow_card() -> str:
    return '<rect x="30" y="16" width="38" height="56" rx="6" fill="#facc15" stroke="#a16207" stroke-width="3" transform="rotate(12 48 48)"/>'


def gym_crest() -> str:
    """Neighbourhood academy: slate shield, belt stripe and a star."""
    shield = "M48 6 L86 18 V46 C86 68 68 82 48 92 C28 82 10 68 10 46 V18 Z"
    return (
        f'<path d="{shield}" fill="#1f2733" stroke="#94a3b8" stroke-width="4" stroke-linejoin="round"/>'
        '<path d="M14 50 L82 30 V42 L16 62 Z" fill="#94a3b8"/>'
        '<path d="M58 37 L70 33.5 V45.5 L58 49 Z" fill="#d92332"/>'
        f'<polygon points="{star((36.0, 30.0), 9.0, 4.0)}" fill="#f8fafc"/>'
        '<path d="M34 70 H62 M40 78 H56" fill="none" stroke="#94a3b8" stroke-width="4" stroke-linecap="round"/>'
    )


def glyph_acai() -> str:
    """Açaí bowl with fruit on top."""
    fruit = "".join(
        f'<circle cx="{x}" cy="{y}" r="7" fill="#fff"/>'
        for x, y in ((34, 36), (48, 30), (62, 36))
    )
    return (
        fruit
        + '<path d="M18 46 H78 A30 30 0 0 1 18 46 Z" fill="#fff"/><rect x="38" y="76" width="20" height="6" rx="3" fill="#fff"/>'
    )


def glyph_pharmacy() -> str:
    """Mortar and pestle."""
    return (
        f'<path d="M44 42 L66 16" {STROKE}/>'
        '<path d="M20 44 H76 L68 76 H28 Z" fill="#fff"/><rect x="16" y="40" width="64" height="8" rx="4" fill="#fff"/>'
    )


def glyph_barber() -> str:
    """Barber pole."""
    stripes = "".join(
        f'<polygon points="36,{y} 60,{y - 14} 60,{y - 6} 36,{y + 8}" fill="{color}"/>'
        for y, color in ((40, "#d92332"), (56, "#1e62d0"), (72, "#d92332"))
    )
    return (
        '<clipPath id="pole"><rect x="36" y="22" width="24" height="52" rx="4"/></clipPath>'
        '<rect x="36" y="22" width="24" height="52" rx="4" fill="#fff"/>'
        f'<g clip-path="url(#pole)">{stripes}</g>'
        '<rect x="32" y="14" width="32" height="10" rx="4" fill="#fff"/><rect x="32" y="72" width="32" height="10" rx="4" fill="#fff"/>'
    )


TRAIT_SHIELD = "M48 4 L88 16 V48 C88 70 70 84 48 94 C26 84 8 70 8 48 V16 Z"
## Trait groups (FighterTraits.GROUPS): the shield rim tells the group, the
## glyph the trait; the level is drawn by the game around the icon.
TRAIT_GROUP_COLORS = {
    # Red and blue belong to the corners (DESIGN.md): the groups use the
    # other hues of the desk.
    "standing": "#8fb3a2",
    "top": "#d8b46a",
    "guard": "#0d9488",
    "submission": "#9333ea",
    "physical": "#d97706",
}


def trait_shield(color: str, glyph: str) -> str:
    """Create a Fighter trait: charcoal shield, coloured rim and stripe, white glyph."""
    return (
        '<defs><linearGradient id="t" x1="0" y1="0" x2="0" y2="1">'
        '<stop offset="0" stop-color="#fff" stop-opacity="0.16"/>'
        '<stop offset="1" stop-color="#000" stop-opacity="0.25"/></linearGradient></defs>'
        f'<path d="{TRAIT_SHIELD}" fill="{DESK}" stroke="{color}" stroke-width="5" stroke-linejoin="round"/>'
        f'<path d="M14 20 L48 9 L82 20 V27 L48 16 L14 27 Z" fill="{color}"/>'
        f'<path d="{TRAIT_SHIELD}" fill="url(#t)"/>'
        + inked(glyph)
    )


def glyph_trait_scrambler() -> str:
    """Scrambler: three arrows spinning round, the fighter always moving."""
    center, radius = (48.0, 54.0), 19.0
    parts = []
    for start in (210, 330, 90):
        end = start + 80
        a, b = polar(center, radius, start), polar(center, radius, end)
        tip = polar(b, 9.0, end + 90)
        left, right = polar(b, 7.0, end), polar(b, 7.0, end + 180)
        parts.append(
            f'<path d="M{a[0]:.1f} {a[1]:.1f} A{radius} {radius} 0 0 1 {b[0]:.1f} {b[1]:.1f}" {THIN}/>'
            f'<polygon points="{points([tip, left, right])}" fill="#fff"/>'
        )
    return "".join(parts) + '<circle cx="48" cy="54" r="5" fill="#fff"/>'


def arrow(x1: float, y1: float, x2: float, y2: float, style: str = THIN) -> str:
    """Straight arrow with a filled head at (x2, y2)."""
    angle = math.degrees(math.atan2(y2 - y1, x2 - x1))
    tip = (x2, y2)
    left, right = polar(tip, 11.0, angle + 150), polar(tip, 11.0, angle - 150)
    return f'<path d="M{x1} {y1} L{x2} {y2}" {style}/><polygon points="{points([tip, left, right])}" fill="#fff"/>'


def arc(center: tuple[float, float], radius: float, start: float, end: float, head: bool = True) -> str:
    """Clockwise arc (degrees, 0 = right) with an optional arrowhead at the end."""
    a, b = polar(center, radius, start), polar(center, radius, end)
    large = 1 if (end - start) % 360 > 180 else 0
    body = f'<path d="M{a[0]:.1f} {a[1]:.1f} A{radius} {radius} 0 {large} 1 {b[0]:.1f} {b[1]:.1f}" {THIN}/>'
    if not head:
        return body
    tip = polar(b, 9.0, end + 90)
    left, right = polar(b, 7.0, end), polar(b, 7.0, end + 180)
    return body + f'<polygon points="{points([tip, left, right])}" fill="#fff"/>'


TRAIT_GLYPHS = {
    # Standing
    "pummeler": ("standing", '<path d="M24 70 C30 42 50 38 60 52" {t}/><path d="M72 38 C66 66 46 70 36 56" {t}/>'),
    "shot_specialist": ("standing", '{a1}<path d="M24 40 H44 M30 50 H46" {t}/>'),
    "clinch_thrower": ("standing", '{arc_throw}<circle cx="48" cy="72" r="5" fill="#fff"/>'),
    "sprawl_wall": ("standing", '<rect x="22" y="40" width="52" height="10" rx="3" fill="#fff"/>{a_up}'),
    "guard_puller": ("standing", '{a_down}<path d="M24 76 H72" {t}/>'),
    # Passing & top
    "pressure_passer": ("top", '<path d="M28 36 L48 52 L68 36 M28 54 L48 70 L68 54" {s}/>'),
    "speed_passer": ("top", '<circle cx="40" cy="62" r="9" fill="#fff"/>{arc_around}'),
    "heavy_top": ("top", '<path d="M38 40 A10 10 0 0 1 58 40" {t}/><polygon points="30,46 66,46 74,76 22,76" fill="#fff"/>'),
    "back_taker": ("top", '<circle cx="48" cy="38" r="8" fill="#fff"/><path d="M34 52 C26 64 30 74 40 76 M62 52 C70 64 66 74 56 76" {t}/>'),
    "quick_stabilizer": ("top", '<circle cx="48" cy="58" r="20" {t}/><path d="M48 58 L48 46 M48 58 L57 63" {t}/><rect x="43" y="28" width="10" height="7" rx="2" fill="#fff"/>'),
    # Guard & defense
    "sweeper": ("guard", '{arc_sweep_a}{arc_sweep_b}'),
    "guard_retention": ("guard", '<path d="M28 34 V56 C28 70 38 76 48 76 C58 76 68 70 68 56 V34" {s}/><circle cx="48" cy="48" r="6" fill="#fff"/>'),
    "framer": ("guard", '<path d="M20 54 H50" {s}/><polygon points="50,42 62,54 50,66" fill="#fff"/><rect x="66" y="32" width="10" height="44" rx="4" fill="#fff"/>'),
    "escape_artist": ("guard", '<path d="M56 36 H30 V74 H56" {t}/>{a_out}'),
    "iron_defense": ("guard", '<rect x="30" y="50" width="36" height="26" rx="4" fill="#fff"/><path d="M38 50 V42 A10 10 0 0 1 58 42 V50" {t}/>'),
    # Submissions
    "finisher": ("submission", '<polygon points="48,30 72,72 24,72" fill="none" stroke="#fff" stroke-width="7" stroke-linejoin="round"/><circle cx="48" cy="58" r="7" fill="#fff"/>'),
    "choke_artist": ("submission", '<circle cx="48" cy="56" r="8" fill="#fff"/>{arc_choke}'),
    "arm_hunter": ("submission", '<path d="M22 66 L48 54 L74 66" {s}/>{arc_elbow}'),
    "leg_locker": ("submission", '<path d="M30 28 L44 62 L72 64" {s}/>{arc_ankle}'),
    "chain_attacker": ("submission", '<rect x="22" y="44" width="30" height="18" rx="9" {t}/><rect x="44" y="44" width="30" height="18" rx="9" {t}/>'),
    "rolling_entry": ("submission", '{arc_roll}{a_roll}'),
    # Physical & mental
    "scrambler": ("physical", None),
    "second_wind": ("physical", '<path d="M24 42 C34 34 42 50 52 42 S66 34 72 40 M24 56 C34 48 42 64 52 56 S66 48 72 54 M24 70 C34 62 42 78 52 70" {t}/>'),
    "clutch": ("physical", '<polygon points="54,28 32,58 46,58 40,80 64,48 50,48" fill="#fff"/>'),
    "point_fighter": ("physical", '<rect x="22" y="38" width="52" height="34" rx="4" {t}/><path d="M36 48 V62 M29 55 H43 M56 46 V64" {t}/>'),
    "tournament_grinder": ("physical", '<path d="M22 34 H38 V50 H22 M38 42 H54 M22 58 H38 V74 H22 M38 66 H54 M54 42 V66 M54 54 H74" {t}/>'),
    "crowd_favorite": ("physical", '<polygon points="{star}" fill="#fff"/>'),
}


def glyph_for(name: str) -> str:
    if name == "scrambler":
        return glyph_trait_scrambler()
    body = TRAIT_GLYPHS[name][1]
    return body.format(
        t=THIN,
        s=STROKE,
        a1=arrow(22, 62, 72, 62),
        a_up=arrow(48, 80, 48, 58),
        a_down=arrow(48, 28, 48, 62),
        a_out=arrow(44, 55, 76, 55),
        arc_throw=arc((48.0, 66.0), 24.0, 180, 350),
        arc_around=arc((44.0, 58.0), 22.0, 120, 380),
        arc_sweep_a=arc((48.0, 54.0), 20.0, 200, 340),
        arc_sweep_b=arc((48.0, 54.0), 20.0, 20, 160),
        arc_choke=arc((48.0, 56.0), 18.0, 210, 500),
        arc_elbow=arc((48.0, 54.0), 14.0, 200, 340),
        arc_ankle=arc((46.0, 62.0), 15.0, 150, 420),
        arc_roll=arc((40.0, 54.0), 16.0, 120, 420, head=False),
        a_roll=arrow(54, 62, 76, 62),
        star=star((48.0, 56.0), 24.0, 10.0),
    )


def glyph_trait_framing() -> str:
    """Framing: an arrow stopped by a forearm frame."""
    return (
        f'<path d="M20 54 H50" {STROKE}/>'
        '<polygon points="50,42 62,54 50,66" fill="#fff"/>'
        '<rect x="66" y="32" width="10" height="44" rx="4" fill="#fff"/>'
    )


def glyph_trait_finisher() -> str:
    """Finisher: a triangle choke closing on the neck."""
    return (
        '<polygon points="48,30 72,72 24,72" fill="none" stroke="#fff" stroke-width="7" stroke-linejoin="round"/>'
        '<circle cx="48" cy="58" r="7" fill="#fff"/>'
    )


def icons() -> dict[str, str]:
    """File stem -> SVG body, following the operator's checklist names."""
    tiles = {
        "act_drill": ("#8fb3a2", glyph_drill()),
        "act_sparring": ("#d8b46a", glyph_sparring()),
        "act_private_class": ("#16a34a", glyph_private_class()),
        "act_referee": ("#d97706", glyph_referee()),
        "act_seminar": ("#9333ea", glyph_seminar()),
        "act_recovery": ("#0d9488", glyph_recovery()),
        "act_podcast": ("#db2777", glyph_podcast()),
        "act_instructional": ("#d8b46a", glyph_instructional()),
        "act_teaching": ("#475569", glyph_teaching()),
        "icon_contract_lock": ("#334155", glyph_lock()),
        "icon_hydration": ("#0284c7", glyph_hydration()),
        "icon_alert": ("#d97706", glyph_alert()),
        "icon_offer": ("#16a34a", glyph_offer()),
        "icon_invite": ("#8fb3a2", glyph_invite()),
        "icon_contract": ("#334155", glyph_contract()),
        "icon_money": ("#d8b46a", glyph_money()),
        "sponsor_acai": ("#6d28d9", glyph_acai()),
        "sponsor_pharmacy": ("#047857", glyph_pharmacy()),
        "sponsor_barber": ("#92400e", glyph_barber()),
    }
    result = {name: tile(color, glyph, not name.startswith("sponsor_")) for name, (color, glyph) in tiles.items()}
    result.update({f"medal_{kind}": medal(kind) for kind in MEDALS})
    result.update(
        {
            "trophy_title": trophy(),
            "belt_champion": belt(),
            "badge_creonte": creonte_seal(),
            "icon_yellow_card": yellow_card(),
            "local_gym": gym_crest(),
        }
    )
    result.update(
        {
            f"trait_{name}": trait_shield(TRAIT_GROUP_COLORS[group], glyph_for(name))
            for name, (group, _body) in TRAIT_GLYPHS.items()
        }
    )
    return result


def build(output_dir: Path) -> list[Path]:
    """Write every icon; returns the written paths."""
    output_dir.mkdir(parents=True, exist_ok=True)
    written = []
    for name, body in sorted(icons().items()):
        path = output_dir / f"{name}.svg"
        path.write_text(document(body), encoding="utf-8")
        written.append(path)
    return written


def main(arguments: list[str]) -> int:
    output_dir = Path(arguments[1]) if len(arguments) > 1 else DEFAULT_DIR
    for path in build(output_dir):
        print(path)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))

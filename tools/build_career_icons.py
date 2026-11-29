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
STROKE = 'fill="none" stroke="#fff" stroke-width="7" stroke-linecap="round" stroke-linejoin="round"'
THIN = 'fill="none" stroke="#fff" stroke-width="5" stroke-linecap="round" stroke-linejoin="round"'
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


def tile(color: str, glyph: str) -> str:
    """Rounded tile with a soft top-to-bottom shade and the glyph on top."""
    return (
        '<defs><linearGradient id="g" x1="0" y1="0" x2="0" y2="1">'
        '<stop offset="0" stop-color="#fff" stop-opacity="0.22"/>'
        '<stop offset="1" stop-color="#000" stop-opacity="0.22"/></linearGradient></defs>'
        f'<rect x="2" y="2" width="92" height="92" rx="18" fill="{color}"/>'
        '<rect x="2" y="2" width="92" height="92" rx="18" fill="url(#g)"/>'
        f"{glyph}"
    )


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


def icons() -> dict[str, str]:
    """File stem -> SVG body, following the operator's checklist names."""
    tiles = {
        "act_drill": ("#1e62d0", glyph_drill()),
        "act_sparring": ("#d92332", glyph_sparring()),
        "act_private_class": ("#16a34a", glyph_private_class()),
        "act_referee": ("#d97706", glyph_referee()),
        "act_seminar": ("#9333ea", glyph_seminar()),
        "act_recovery": ("#0d9488", glyph_recovery()),
        "act_podcast": ("#db2777", glyph_podcast()),
        "act_instructional": ("#b91c1c", glyph_instructional()),
        "act_teaching": ("#475569", glyph_teaching()),
        "icon_contract_lock": ("#334155", glyph_lock()),
        "icon_hydration": ("#0284c7", glyph_hydration()),
        "icon_alert": ("#d97706", glyph_alert()),
        "icon_offer": ("#16a34a", glyph_offer()),
        "icon_invite": ("#1e62d0", glyph_invite()),
        "icon_contract": ("#334155", glyph_contract()),
        "icon_money": ("#b91c1c", glyph_money()),
        "sponsor_acai": ("#6d28d9", glyph_acai()),
        "sponsor_pharmacy": ("#047857", glyph_pharmacy()),
        "sponsor_barber": ("#92400e", glyph_barber()),
    }
    result = {name: tile(color, glyph) for name, (color, glyph) in tiles.items()}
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

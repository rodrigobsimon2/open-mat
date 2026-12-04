#!/usr/bin/env python3
"""Write the DualSense button glyphs as SVG (godot/assets/ui/pad).

Every on-screen prompt draws its buttons from this one set (operator,
30/11/2026: "decida se vão ser os botões oficiais do PlayStation ou botões
desenhados em Godot, tem que haver padronização"). The game used to mix
Unicode characters from different fonts (a hollow box for square in the
modals, a plain "X" letter in tips, "START" for a pad that only has
OPTIONS). These are original drawings in the DualSense look, not Sony
artwork: a graphite button, a light rim and the PlayStation colour of each
face symbol (cross blue, circle red, square pink, triangle green); the
shoulder, stick and OPTIONS buttons carry white stroked letters, so no font
is needed and they stay sharp at any size.

Usage: python3 tools/build_pad_glyphs.py [output_dir]
"""

from __future__ import annotations

import sys
from pathlib import Path

HEIGHT = 64
DEFAULT_DIR = Path(__file__).resolve().parent.parent / "godot/assets/ui/pad"
BODY = "#1c2029"
RIM = "#5a6274"
INK = "#f5f7fa"
DIM_ARM = "#6b7486"
FACE = {
    "cross": "#7ea6ff",
    "circle": "#ff5c6c",
    "square": "#ff7ad5",
    "triangle": "#3ee08f",
}
# Stroked letters in a 10 x 16 box (y down).
LETTERS = {
    "L": "M1 0 V16 H9.5",
    "R": "M1 16 V0 H6 C10.5 0 10.5 8 6 8 H1 M5.5 8 L9.8 16",
    "S": "M9.2 2.6 C7.6 -0.3 1 -0.4 1 4 C1 8.2 9.4 7.6 9.4 12 C9.4 16.6 2.2 16.6 0.6 13.4",
    "1": "M1.6 3.6 L5.6 0 V16",
    "2": "M0.9 4 C1.1 -1.2 9.6 -1.2 9.4 4.4 C9.1 8.2 0.6 11.8 0.6 16 H9.6",
    "3": "M0.9 1.8 C3.8 -1 9.5 -0.2 9.1 4 C8.8 7 5.4 7.7 3.6 7.8 C7.2 8 9.9 9.6 9.6 12.4 C9.2 16.9 2.6 16.9 0.5 14",
}
LETTER_W = 10.0
LETTER_H = 16.0
LETTER_GAP = 3.4


def svg(width: float, body: str) -> str:
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width:g}" height="{HEIGHT}" '
        f'viewBox="0 0 {width:g} {HEIGHT}">{body}</svg>\n'
    )


def stroke(color: str, width: float) -> str:
    return (
        f'fill="none" stroke="{color}" stroke-width="{width:g}" '
        'stroke-linecap="round" stroke-linejoin="round"'
    )


def disc(radius: float = 29.0) -> str:
    return f'<circle cx="32" cy="32" r="{radius:g}" fill="{BODY}" stroke="{RIM}" stroke-width="2.5"/>'


def label(text: str, center_x: float, center_y: float, height: float, width: float = 4.2) -> str:
    """White stroked letters centred on (center_x, center_y), `height` px tall."""
    scale = height / LETTER_H
    total = len(text) * LETTER_W + (len(text) - 1) * LETTER_GAP
    left = center_x - total * scale / 2.0
    top = center_y - height / 2.0
    parts = []
    for index, char in enumerate(text):
        x = left + index * (LETTER_W + LETTER_GAP) * scale
        parts.append(
            f'<path transform="translate({x:.2f} {top:.2f}) scale({scale:.4f})" d="{LETTERS[char]}" '
            f'{stroke(INK, width / scale)}/>'
        )
    return "".join(parts)


def face(name: str) -> str:
    color = FACE[name]
    line = stroke(color, 6)
    symbol = {
        "cross": f'<path d="M21 21 L43 43 M43 21 L21 43" {line}/>',
        "circle": f'<circle cx="32" cy="32" r="12.5" {line}/>',
        "square": f'<rect x="20.5" y="20.5" width="23" height="23" {line}/>',
        "triangle": f'<path d="M32 18.5 L45.5 42 H18.5 Z" {line}/>',
    }[name]
    return svg(64, disc() + symbol)


def bumper(text: str) -> str:
    """L1 / R1: a flat rounded bar."""
    body = f'<rect x="3" y="7" width="82" height="50" rx="15" fill="{BODY}" stroke="{RIM}" stroke-width="2.5"/>'
    return svg(88, body + label(text, 44, 32, 26, 4.8))


def trigger(text: str) -> str:
    """L2 / R2: a taller key rounded on top, like the DualSense triggers."""
    body = (
        f'<path d="M3 56 V22 C3 8 16 3 44 3 C72 3 85 8 85 22 V56 Q85 61 80 61 H8 Q3 61 3 56 Z" '
        f'fill="{BODY}" stroke="{RIM}" stroke-width="2.5"/>'
    )
    return svg(88, body + label(text, 44, 34, 26, 4.8))


def stick(text: str) -> str:
    """LS / RS / L3 / R3: the stick cap with its rim."""
    return svg(64, disc() + label(text, 32, 32, 22, 4.4))


def options() -> str:
    """OPTIONS: the small pill with three lines."""
    body = f'<rect x="10" y="8" width="44" height="48" rx="14" fill="{BODY}" stroke="{RIM}" stroke-width="2.5"/>'
    lines = f'<path d="M22 22 H42 M22 32 H42 M22 42 H42" {stroke(INK, 4.5)}/>'
    return svg(64, body + lines)


def dpad(lit: str) -> str:
    """D-pad; `lit` is "", "ud" (up/down arms white), "lr", "up", "down", "left" or "right"."""
    arms = {
        "up": "M26 10 H38 V24 L32 30 L26 24 Z",
        "down": "M26 54 H38 V40 L32 34 L26 40 Z",
        "left": "M10 26 V38 H24 L30 32 L24 26 Z",
        "right": "M54 26 V38 H40 L34 32 L40 26 Z",
    }
    bright = {"ud": ("up", "down"), "lr": ("left", "right"), "up": ("up",), "down": ("down",), "left": ("left",), "right": ("right",)}.get(lit, ())
    body = disc()
    for name, path in arms.items():
        fill = INK if name in bright else DIM_ARM
        body += f'<path d="{path}" fill="{fill}" stroke-linejoin="round"/>'
    return svg(64, body)


def glyphs() -> dict[str, str]:
    out = {name: face(name) for name in FACE}
    for text in ("L1", "R1"):
        out[text.lower()] = bumper(text)
    for text in ("L2", "R2"):
        out[text.lower()] = trigger(text)
    for text in ("LS", "RS", "L3", "R3"):
        out[text.lower()] = stick(text)
    out["options"] = options()
    out["dpad"] = dpad("")
    out["dpad_ud"] = dpad("ud")
    out["dpad_lr"] = dpad("lr")
    out["dpad_up"] = dpad("up")
    out["dpad_down"] = dpad("down")
    out["dpad_left"] = dpad("left")
    out["dpad_right"] = dpad("right")
    return out


def main() -> None:
    target = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_DIR
    target.mkdir(parents=True, exist_ok=True)
    for name, text in glyphs().items():
        (target / f"{name}.svg").write_text(text, encoding="utf-8")
    print(f"wrote {len(glyphs())} glyphs to {target}")


if __name__ == "__main__":
    main()

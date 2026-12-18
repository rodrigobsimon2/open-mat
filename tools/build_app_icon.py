"""App icons cut from the badge of the Open Mat logo (operator, 15/12/2026:
"mude os icones do executavel também, temos as imagens no nosso repo").

The badge of the logo of 17/12/2026 is almost twice as wide as tall, so its inside
is kept whole and its blue and its red are carried on above and below it to make the
square; the white frame is drawn again around it. Nothing is stretched or cut. Small sizes get a
frame of at least one pixel, which would vanish if the big icon were shrunk.

    .venv-face/bin/python -m tools.build_app_icon godot/assets/app

writes icon.png (project icon, 1024 px), icon.ico (Windows file, window and
taskbar) and icon.icns (macOS: the plate takes 824 of 1024 px, as Apple's grid).
"""

from dataclasses import dataclass
from pathlib import Path
import sys

from PIL import Image, ImageDraw

LOGO: Path = Path(__file__).resolve().parents[1] / "godot/assets/presentation/open-mat-logo.png"
# Inside of the badge in the logo, without its frame.
# 13 px in from the sides, past the round corners, and 3 px in from the frame.
INSIDE: tuple[int, int, int, int] = (40, 30, 415, 244)
COLOUR_SPREAD: int = 40  # channels further apart than this are the blue or the red
RED_OVER_BLUE: int = 60
FRAME_SHARE: float = 21.0 / 809.0
SMOOTH: int = 4  # masks are drawn this many times larger, then reduced
WINDOWS_SIZES: tuple[int, ...] = (16, 24, 32, 48, 64, 128, 256)
MACOS_SIZES: tuple[int, ...] = (32, 64, 128, 256, 512, 1024)


@dataclass(frozen=True)
class Plate:
    """How the badge sits on the icon: share of the canvas and of its own side."""

    fill: float
    corner: float


WINDOWS: Plate = Plate(fill=1.0, corner=0.132)
MACOS: Plate = Plate(fill=824.0 / 1024.0, corner=185.4 / 824.0)


def rounded_mask(size: int, inset: float, side: float, radius: float) -> Image.Image:
    """Antialiased mask of a rounded square, e.g. rounded_mask(256, 0, 256, 34)."""
    big: Image.Image = Image.new("L", (size * SMOOTH, size * SMOOTH), 0)
    start: float = inset * SMOOTH
    end: float = (inset + side) * SMOOTH - 1
    ImageDraw.Draw(big).rounded_rectangle((start, start, end, end), radius * SMOOTH, fill=255)
    return big.resize((size, size), Image.Resampling.LANCZOS)


def draw_icon(inside: Image.Image, size: int, plate: Plate) -> Image.Image:
    """The badge at one size: white rounded square with the fighters inside it."""
    side: int = round(size * plate.fill)
    inset: int = (size - side) // 2
    frame: int = max(1, round(side * FRAME_SHARE))
    radius: float = side * plate.corner
    icon: Image.Image = Image.new("RGBA", (size, size), (255, 255, 255, 0))
    icon.putalpha(rounded_mask(size, inset, side, radius))
    inner: int = side - 2 * frame
    art: Image.Image = Image.new("RGBA", (size, size), (255, 255, 255, 0))
    art.paste(inside.resize((inner, inner), Image.Resampling.LANCZOS), (inset + frame, inset + frame))
    icon.paste(art, (0, 0), rounded_mask(size, inset + frame, inner, max(radius - frame, 0.0)))
    return icon


def is_red(pixel: tuple[int, int, int]) -> bool:
    return pixel[0] > pixel[2] + RED_OVER_BLUE


def rim_colours(row: Image.Image) -> Image.Image:
    """A rim row in the badge's two flat colours: its median blue and median red.

    White pixels (a grappler touching the rim) and the soft ones around them take
    the side of the nearest coloured pixel, and the red is one run on the right, so no
    stripe goes on to the edge.
    """
    pixels: list[tuple[int, int, int]] = list(row.get_flattened_data())
    coloured: list[int] = [x for x, pixel in enumerate(pixels) if max(pixel) - min(pixel) > COLOUR_SPREAD]
    flat: dict[bool, tuple[int, ...]] = {}
    for red in (False, True):
        side: list[tuple[int, int, int]] = [pixels[x] for x in coloured if is_red(pixels[x]) == red]
        flat[red] = tuple(sorted(pixel[channel] for pixel in side)[len(side) // 2] for channel in range(3))
    filled: Image.Image = Image.new("RGB", row.size)
    reds: int = sum(1 for x in range(len(pixels)) if is_red(pixels[min(coloured, key=lambda near: abs(near - x))]))
    filled.putdata([flat[x >= len(pixels) - reds] for x in range(len(pixels))])
    return filled


def square_inside(badge: Image.Image) -> Image.Image:
    """The badge's inside on a square: its top and bottom rows go on to the edges.

    Every column keeps the colour it has at the badge's rim, so the blue and the red
    meet where they meet in the badge, e.g. a 375 x 214 inside gives 375 x 375.
    """
    width, height = badge.size
    top: int = (width - height) // 2
    square: Image.Image = Image.new("RGB", (width, width))
    upper: Image.Image = rim_colours(badge.crop((0, 0, width, 1)))
    lower: Image.Image = rim_colours(badge.crop((0, height - 1, width, height)))
    square.paste(upper.resize((width, top), Image.Resampling.NEAREST), (0, 0))
    square.paste(lower.resize((width, width - top - height), Image.Resampling.NEAREST), (0, top + height))
    square.paste(badge, (0, top))
    return square.convert("RGBA")


def build(out: Path) -> None:
    """Write the three files into `out`, made if needed."""
    out.mkdir(parents=True, exist_ok=True)
    logo: Image.Image = Image.open(LOGO).convert("RGBA")
    flat: Image.Image = Image.new("RGBA", logo.size, (255, 255, 255, 255))
    flat.alpha_composite(logo)
    inside: Image.Image = square_inside(flat.convert("RGB").crop(INSIDE))
    draw_icon(inside, 1024, WINDOWS).save(out / "icon.png", optimize=True)
    windows: list[Image.Image] = [draw_icon(inside, size, WINDOWS) for size in WINDOWS_SIZES]
    windows[-1].save(out / "icon.ico", sizes=[(size, size) for size in WINDOWS_SIZES], append_images=windows[:-1])
    macos: list[Image.Image] = [draw_icon(inside, size, MACOS) for size in MACOS_SIZES]
    macos[-1].save(out / "icon.icns", append_images=macos[:-1])


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: python -m tools.build_app_icon <output folder>")
    build(Path(sys.argv[1]))

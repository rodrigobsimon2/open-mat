"""App icons cut from the badge of the Open Mat logo (operator, 15/12/2026:
"mude os icones do executavel também, temos as imagens no nosso repo").

The badge is wider than tall, so its inside is cropped to a square and the
white frame is drawn again around it: nothing is stretched. Small sizes get a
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
# Inside of the badge in the logo, without its frame: x 65..865, y 65..832.
INSIDE: tuple[int, int, int, int] = (81, 65, 848, 832)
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


def build(out: Path) -> None:
    """Write the three files into `out`, made if needed."""
    out.mkdir(parents=True, exist_ok=True)
    inside: Image.Image = Image.open(LOGO).convert("RGB").crop(INSIDE).convert("RGBA")
    draw_icon(inside, 1024, WINDOWS).save(out / "icon.png", optimize=True)
    windows: list[Image.Image] = [draw_icon(inside, size, WINDOWS) for size in WINDOWS_SIZES]
    windows[-1].save(out / "icon.ico", sizes=[(size, size) for size in WINDOWS_SIZES], append_images=windows[:-1])
    macos: list[Image.Image] = [draw_icon(inside, size, MACOS) for size in MACOS_SIZES]
    macos[-1].save(out / "icon.icns", append_images=macos[:-1])


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: python -m tools.build_app_icon <output folder>")
    build(Path(sys.argv[1]))

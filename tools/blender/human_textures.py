"""Copies the base human's CC0 MakeHuman textures into the game.

Hair and eyebrow strands are made grey (mean 0.5 under their alpha), so the
game can colour them: a brown or black texture only darkens under a tint. The
brown iris is recoloured: MakeHuman's is a pure dark red.

Usage: ~/tools/blender/blender --background --python tools/blender/human_textures.py -- \\
    ~/tools/mpfb/user/extensions/.user/user_default/mpfb/data godot/assets/humans/textures
"""

from __future__ import annotations

import shutil
import sys
from pathlib import Path

import bpy
import numpy as np

HAIRCUTS = ("short01", "short02", "short04", "afro01", "bob01", "bob02", "braid01", "long01", "ponytail01")
EYES = ("brown", "brownlight", "blue", "green", "grey")
BEARD = "jartur69_middleage_slavic_male_with_genitals_and_beard"
GREY_MEAN = 0.5
## A brown iris per unit of its strands' brightness (operator, 15/12/2026: "meus olhos
## saíram meio que carne viva"; the original's median is RGB 71, 11, 1).
BROWN = (1.15, 0.7, 0.43)


def only(folder: Path, pattern: str) -> Path:
    found = sorted(folder.glob(pattern))
    if not found:
        raise FileNotFoundError(f"no {pattern} in {folder}; run tools/setup_mpfb.sh")
    return found[0]


def grey(source: Path, target: Path) -> None:
    image = bpy.data.images.load(str(source))
    image.colorspace_settings.name = "Non-Color"
    image.alpha_mode = "CHANNEL_PACKED"
    pixels = np.empty(image.size[0] * image.size[1] * 4, np.float32)
    image.pixels.foreach_get(pixels)
    pixels = pixels.reshape(-1, 4)
    light = pixels[:, :3] @ np.array([0.299, 0.587, 0.114], np.float32)
    mean = float((light * pixels[:, 3]).sum() / max(pixels[:, 3].sum(), 1e-6))
    pixels[:, :3] = np.clip(light * (GREY_MEAN / max(mean, 1e-3)), 0.0, 1.0)[:, None]
    image.pixels.foreach_set(pixels.ravel())
    image.filepath_raw, image.file_format = str(target), "PNG"
    image.save()


def brown_iris(rgb: np.ndarray) -> np.ndarray:
    """The red iris in brown, its strands brighter; the white of the eye and its
    veins, never this saturated, stay. rgb is [N,3], 0 to 1.
    Example: brown_iris(np.array([[0.28, 0.04, 0.0]])) -> about [[0.25, 0.15, 0.09]]"""
    light = rgb.max(axis=1)
    purity = (light - rgb.min(axis=1)) / np.maximum(light, 1e-3)
    share = np.clip((purity - 0.5) / 0.2, 0.0, 1.0)[:, None]
    strands = (0.6 * rgb[:, 0] + 1.2 * rgb[:, 1])[:, None]
    brown = np.clip(strands * np.array(BROWN, np.float32), 0.0, 1.0)
    return rgb + (brown - rgb) * share


def recoloured(source: Path, target: Path, change) -> None:
    """Rewrites an image with change(rgb [N,3]); the alpha stays."""
    image = bpy.data.images.load(str(source))
    image.colorspace_settings.name = "Non-Color"
    image.alpha_mode = "CHANNEL_PACKED"
    pixels = np.empty(image.size[0] * image.size[1] * 4, np.float32)
    image.pixels.foreach_get(pixels)
    pixels = pixels.reshape(-1, 4)
    pixels[:, :3] = change(pixels[:, :3])
    image.pixels.foreach_set(pixels.ravel())
    image.filepath_raw, image.file_format = str(target), "PNG"
    image.save()


## Shirt islands of the two-piece suits: (x0, y0, x1, y1) of the image, 0 to
## 1 from the top left; the rest is trousers.
SHIRTS = {
    "male_casualsuit04": [(0.0, 0.0, 1.0, 0.40)],
    "male_casualsuit06": [(0.0, 0.0, 1.0, 0.41)],
    "female_casualsuit01": [(0.0, 0.0, 1.0, 0.42), (0.72, 0.57, 1.0, 0.86)],
}
## Plain versions, without the MakeHuman print: name -> (suit, shirt colour,
## keep the jeans or paint the trousers black).
PLAIN = {
    "outfit_tee_black": ("male_casualsuit04", (0.045, 0.045, 0.05), False),
    "outfit_tee_blue": ("male_casualsuit04", (0.10, 0.22, 0.62), False),
    "outfit_tee_red": ("male_casualsuit04", (0.72, 0.10, 0.14), False),
    "outfit_white_tee": ("male_casualsuit06", (0.82, 0.82, 0.80), True),
    "outfit_woman_tee": ("female_casualsuit01", (0.16, 0.17, 0.19), True),
}
AS_IS = {"suit": "male_elegantsuit01", "shirt": "male_casualsuit01", "striped": "male_casualsuit03", "jacket": "male_casualsuit05",
         "shoes_black": "shoes03", "shoes_brown": "shoes01", "shoes_white": "shoes05", "shoes_blue": "shoes06"}
NORMALS = {"tee": "male_casualsuit04", "white_tee": "male_casualsuit06", "woman_tee": "female_casualsuit01", "shirt": "male_casualsuit01",
           "striped": "male_casualsuit03", "jacket": "male_casualsuit05"}
OUTFIT_PX = 1024
BLACK_CLOTH = 0.05


def pixels_of(path: Path) -> np.ndarray:
    """Image as rows of RGBA from the top, OUTFIT_PX square."""
    image = bpy.data.images.load(str(path))
    image.colorspace_settings.name = "Non-Color"
    image.scale(OUTFIT_PX, OUTFIT_PX)
    flat = np.empty(OUTFIT_PX * OUTFIT_PX * 4, np.float32)
    image.pixels.foreach_get(flat)
    return flat.reshape(OUTFIT_PX, OUTFIT_PX, 4)[::-1].copy()


def save(rows: np.ndarray, target: Path) -> None:
    image = bpy.data.images.new(target.stem, OUTFIT_PX, OUTFIT_PX)
    image.colorspace_settings.name = "Non-Color"
    image.pixels.foreach_set(rows[::-1].astype(np.float32).ravel())
    image.filepath_raw, image.file_format = str(target), "PNG"
    image.save()


def plain(root: Path, suit: str, shirt: tuple, jeans: bool) -> np.ndarray:
    """The suit in one shirt colour, its folds from the occlusion map."""
    rows = pixels_of(root / "clothes" / suit / f"{suit}_diffuse.png")
    shade = pixels_of(root / "clothes" / suit / f"{suit}_ao.png")[:, :, :1]
    if not jeans:
        light = rows[:, :, :3].mean(axis=2, keepdims=True)
        rows[:, :, :3] = BLACK_CLOTH * (0.6 + 0.8 * light)
    for x0, y0, x1, y1 in SHIRTS[suit]:
        box = (slice(int(y0 * OUTFIT_PX), int(y1 * OUTFIT_PX)), slice(int(x0 * OUTFIT_PX), int(x1 * OUTFIT_PX)))
        rows[box][:, :, :3] = np.array(shirt, np.float32) * shade[box]
    rows[:, :, 3] = 1.0
    return rows


def outfits(root: Path, target: Path) -> None:
    for name, (suit, shirt, jeans) in PLAIN.items():
        save(plain(root, suit, shirt, jeans), target / f"{name}.png")
    for name, asset in AS_IS.items():
        save(pixels_of(root / "clothes" / asset / f"{asset}_diffuse.png"), target / f"outfit_{name}.png")
    for name, asset in NORMALS.items():
        save(pixels_of(root / "clothes" / asset / f"{asset}_normal.png"), target / f"outfit_{name}_normal.png")


def main(data: str, out: str) -> None:
    root, target = Path(data), Path(out)
    target.mkdir(parents=True, exist_ok=True)
    for age in ("young", "middleage"):
        for race in ("african", "asian", "caucasian"):
            for sex in ("male", "female"):
                shutil.copyfile(only(root / f"skins/{age}_{race}_{sex}", "*.png"), target / f"skin_{age}_{race}_{sex}.png")
    shutil.copyfile(only(root / "skins" / BEARD, "*.png"), target / "skin_middleage_beard_male.png")
    for eye in EYES:
        shutil.copyfile(root / f"eyes/materials/{eye}_eye.png", target / f"eye_{eye}.png")
    recoloured(root / "eyes/materials/brown_eye.png", target / "eye_brown.png", brown_iris)
    for part, folder, pattern in (("eyelashes", "eyelashes/eyelashes01", "*.png"), ("teeth", "teeth/teeth_base", "*.png")):
        shutil.copyfile(only(root / folder, pattern), target / f"{part}.png")
    grey(only(root / "eyebrows/eyebrow001", "*.png"), target / "eyebrows.png")
    for hair in HAIRCUTS:
        grey(only(root / "hair" / hair, "*diffuse.png"), target / f"hair_{hair}.png")
    outfits(root, target)
    print(f"human_textures: {len(list(target.glob('*.png')))} textures in {target}")


def check() -> None:
    """Run without arguments: the red iris turns brown; the white, its veins and the pupil stay."""
    red, green, blue = brown_iris(np.array([[71, 11, 1]]) / 255)[0]
    assert red > green > blue and green / red > 0.5, (red, green, blue)
    kept = np.array([[200, 170, 165], [220, 150, 145], [0, 0, 0]]) / 255
    assert np.allclose(brown_iris(kept), kept), brown_iris(kept)
    print("human_textures: ok")


if __name__ == "__main__":
    if "--" in sys.argv:
        main(*sys.argv[sys.argv.index("--") + 1:])
    else:
        check()

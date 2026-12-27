"""Paints the gi's three colours (black, blue, white) from the sculpture's own texture.

The folds, the weave and the seams of the Tripo's white gi stay; the shoulder
patches and the grey of its shading go. The belt is black in all three, with its
red bar (operator 27/12/2026: "preto, um azul e um branco acompanhado de uma
faixa preta").

Usage: ~/tools/blender/blender --background --python tools/blender/gi_textures.py -- \\
    godot/assets/humans/textures
"""

from __future__ import annotations

import sys
from pathlib import Path

import bpy
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import human_gi  # noqa: E402

## sRGB of the cloth.
COLOURS = {"black": (0.105, 0.105, 0.115), "blue": (0.085, 0.215, 0.520), "white": (0.880, 0.885, 0.890)}
BELT = np.array((0.060, 0.058, 0.058))
RED = np.array((0.640, 0.050, 0.060))
## Where the belt and its hanging ends are, in the sculpture's units.
BELT_Z, BELT_X = (0.485, 0.668), 0.20
DARK, RED_PURITY = 0.30, 0.45
## The maker's white tags at the ends of the belt: how light, and how much belt is around them.
TAG_LIGHT, TAG_Z, TAG_REACH, TAG_BELT = 0.78, 0.560, 14, 0.12
## Texels averaged for the light around one; the detail is what differs from it.
AROUND = 24
DETAIL = {"black": 1.30, "blue": 1.10, "white": 0.80}


def inside(corners: np.ndarray, low: np.ndarray, high: np.ndarray) -> np.ndarray:
    """Which texels of the box have their centre in the triangle, or a hair outside."""
    x, y = np.meshgrid(np.arange(low[0], high[0]) + 0.5, np.arange(low[1], high[1]) + 0.5)
    first, second = corners[1] - corners[0], corners[2] - corners[0]
    area = first[0] * second[1] - first[1] * second[0]
    if abs(area) < 1e-9:
        return np.zeros(x.shape, bool)
    u = ((x - corners[0][0]) * second[1] - (y - corners[0][1]) * second[0]) / area
    v = (first[0] * (y - corners[0][1]) - first[1] * (x - corners[0][0])) / area
    return (u >= -0.05) & (v >= -0.05) & (u + v <= 1.05)


def places_of(obj: bpy.types.Object, size: int) -> tuple[np.ndarray, np.ndarray]:
    """For every texel, the place (x, z) of the sculpture it paints, and which paint any."""
    mesh = obj.data
    mesh.calc_loop_triangles()
    points = human_gi.points_of(obj)
    uvs = np.array([loop.uv for loop in mesh.uv_layers.active.data]) * size
    places, covered = np.zeros((size, size, 2), np.float32), np.zeros((size, size), bool)
    for triangle in mesh.loop_triangles:
        corners = uvs[list(triangle.loops)]
        low = np.clip(np.floor(corners.min(axis=0)).astype(int), 0, size - 1)
        high = np.clip(np.ceil(corners.max(axis=0)).astype(int) + 1, 1, size)
        mask = inside(corners, low, high)
        places[low[1]:high[1], low[0]:high[0]][mask] = points[list(triangle.vertices)].mean(axis=0)[[0, 2]]
        covered[low[1]:high[1], low[0]:high[0]] |= mask
    return places, covered


def pixels_of(image: bpy.types.Image) -> np.ndarray:
    values = np.empty(image.size[0] * image.size[1] * 4, np.float32)
    image.pixels.foreach_get(values)
    return values.reshape(image.size[1], image.size[0], 4)[:, :, :3]


def blurred(values: np.ndarray, reach: int) -> np.ndarray:
    """Mean of the square of `reach` texels to each side."""
    out = values.astype(np.float64)
    for axis in (0, 1):
        padded = np.concatenate([np.take(out, [0] * (reach + 1), axis), out, np.take(out, [-1] * reach, axis)], axis)
        total = np.cumsum(padded, axis)
        width = 2 * reach + 1
        out = (np.take(total, range(width, total.shape[axis]), axis) - np.take(total, range(0, total.shape[axis] - width), axis)) / width
    return out


def detail_of(light: np.ndarray, cloth: np.ndarray) -> np.ndarray:
    """How much lighter or darker than its surroundings each texel of cloth is; 1 where there is none."""
    share = blurred(cloth, AROUND)
    around = blurred(np.where(cloth, light, 0.0), AROUND) / np.maximum(share, 1e-3)
    return np.where(cloth & (share > 0.02), light / np.maximum(around, 1e-3), 1.0)


def painted(colour: str, detail: np.ndarray, belt: np.ndarray, red: np.ndarray, light: np.ndarray) -> np.ndarray:
    cloth = np.array(COLOURS[colour])[None, None] * (np.clip(detail, 0.55, 1.45)[:, :, None] ** DETAIL[colour])
    ribs = np.clip(0.6 + np.where(light < DARK, light, 0.08) * 5.0, 0.6, 1.7)[:, :, None]
    out = cloth * (1.0 - belt[:, :, None]) + BELT * ribs * belt[:, :, None]
    return np.clip(np.where(red[:, :, None], RED * np.clip(0.7 + light, 0.7, 1.2)[:, :, None], out), 0.0, 1.0)


def save(rgb: np.ndarray, path: Path) -> None:
    size = rgb.shape[0]
    image = bpy.data.images.new(path.stem, size, size)
    image.pixels.foreach_set(np.dstack([rgb, np.ones((size, size))]).astype(np.float32).ravel())
    image.filepath_raw, image.file_format = str(path), "PNG"
    image.save()


def linked_image(material: bpy.types.Material, name: str) -> bpy.types.Image:
    """The picture that feeds an input of the material, straight or through a normal map."""
    shader = next(node for node in material.node_tree.nodes if node.type == "BSDF_PRINCIPLED")
    node = shader.inputs[name].links[0].from_node
    while node.type != "TEX_IMAGE":
        node = next(entry for entry in node.inputs if entry.is_linked).links[0].from_node
    return node.image


def masks(rgb: np.ndarray, light: np.ndarray, places: np.ndarray, covered: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Belt and red bar. The dark bleed between the islands is the belt's too."""
    z = places[:, :, 1]
    held = ~covered | ((z > BELT_Z[0]) & (z < BELT_Z[1]) & (np.abs(places[:, :, 0]) < BELT_X))
    purity = (rgb.max(axis=2) - rgb.min(axis=2)) / np.maximum(rgb.max(axis=2), 1e-3)
    red = held & (purity > RED_PURITY) & (rgb[:, :, 0] > 0.35)
    dark = held & (light < DARK)
    tag = held & (light > TAG_LIGHT) & (z < TAG_Z) & (blurred(dark | red, TAG_REACH) > TAG_BELT)
    return (dark | tag) & ~red, red


def main(folder: Path) -> None:
    obj = human_gi.sculpture()
    material = obj.data.materials[0]
    rgb = pixels_of(linked_image(material, "Base Color"))
    light = rgb @ np.array([0.299, 0.587, 0.114], np.float32)
    belt, red = masks(rgb, light, *places_of(obj, rgb.shape[0]))
    detail = detail_of(light, (light >= DARK) & ~belt & ~red)
    soft = np.clip(blurred(belt, 1), 0.0, 1.0)
    for colour in COLOURS:
        save(painted(colour, detail, soft, red, light), folder / f"gi_{colour}.png")
    save(pixels_of(linked_image(material, "Normal")), folder / "gi_normal.png")


if __name__ == "__main__":
    main(Path(sys.argv[sys.argv.index("--") + 1]))

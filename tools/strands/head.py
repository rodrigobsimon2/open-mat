"""The plain head the strands grow on, as Godot draws it (build_strands.gd head)."""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path

import numpy as np
from PIL import Image

COAT_SIZE = 1024
## Skin samples behind one coat.
COAT_SAMPLES = 260_000
CHUNK = 4096


def unit(vectors: np.ndarray) -> np.ndarray:
    """Rows scaled to length 1. Example: unit(np.array([[0, 2, 0]])) -> [[0, 1, 0]]"""
    return vectors / np.maximum(np.linalg.norm(vectors, axis=-1, keepdims=True), 1e-9)


def ramp(values: np.ndarray, low: float, high: float) -> np.ndarray:
    """0 at `low`, 1 at `high`, smooth between (also downwards). Example: ramp(y, 1.70, 1.75)"""
    share = np.clip((np.asarray(values, float) - low) / (high - low), 0.0, 1.0)
    return share * share * (3.0 - 2.0 * share)


def nearest(points: np.ndarray, targets: np.ndarray, count: int = 1) -> tuple[np.ndarray, np.ndarray]:
    """Indices (n, count) of the targets nearest to each point, and their distances."""
    index = np.empty((len(points), count), np.int64)
    distance = np.empty((len(points), count))
    squares = (targets**2).sum(1)
    for start in range(0, len(points), CHUNK):
        part = points[start : start + CHUNK]
        gap = (part**2).sum(1)[:, None] + squares - 2.0 * part @ targets.T
        found = np.argpartition(gap, count - 1, axis=1)[:, :count] if count > 1 else gap.argmin(1)[:, None]
        index[start : start + CHUNK] = found
        distance[start : start + CHUNK] = np.sqrt(np.maximum(np.take_along_axis(gap, found, axis=1), 0.0))
    return index, distance


@dataclass
class Skin:
    """Places on the skin: position, normal and UV of each."""

    points: np.ndarray
    normals: np.ndarray
    uv: np.ndarray

    def where(self, mask: np.ndarray) -> "Skin":
        return Skin(self.points[mask], self.normals[mask], self.uv[mask])


@dataclass
class Head:
    """Positions and normals in metres, y up, z forward, +x the person's left."""

    positions: np.ndarray
    normals: np.ndarray
    uv: np.ndarray
    triangles: np.ndarray

    @staticmethod
    def read(folder: Path) -> "Head":
        def floats(name: str, width: int) -> np.ndarray:
            return np.fromfile(folder / f"head_{name}.f32", np.float32).reshape(-1, width).astype(float)

        triangles = np.fromfile(folder / "head_triangles.i32", np.int32).reshape(-1, 3)
        return Head(floats("positions", 3), floats("normals", 3), floats("uv", 2), triangles)

    def sample(self, count: int, rng: np.random.Generator) -> Skin:
        """`count` places spread evenly over the skin."""
        corners = self.positions[self.triangles]
        area = np.linalg.norm(np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0]), axis=1)
        picked = self.triangles[rng.choice(len(area), count, p=area / area.sum())]
        root = np.sqrt(rng.random(count))
        side = rng.random(count)
        share = np.stack([1.0 - root, root * (1.0 - side), root * side], axis=1)[..., None]
        return Skin(
            (self.positions[picked] * share).sum(1),
            unit((self.normals[picked] * share).sum(1)),
            (self.uv[picked] * share).sum(1),
        )

    def above(self, points: np.ndarray, count: int = 4) -> tuple[np.ndarray, np.ndarray]:
        """Height of each point over the skin and the skin's normal there."""
        index, distance = nearest(points, self.positions, count)
        pull = 1.0 / (distance + 0.002) ** 2
        pull /= pull.sum(1, keepdims=True)
        normals = self.normals[index]
        gaps = ((points[:, None] - self.positions[index]) * normals).sum(2)
        return (gaps * pull).sum(1), unit((normals * pull[..., None]).sum(1))

    def nearest_vertex(self, points: np.ndarray) -> np.ndarray:
        return nearest(points, self.positions)[0][:, 0]


def coat(skin: Skin, shade: np.ndarray, sigma: float = 2.5) -> Image.Image:
    """The shade (0..1) of evenly spread skin places over the head's UV: white, as opaque as the shade."""
    at = np.clip((skin.uv * COAT_SIZE).astype(int), 0, COAT_SIZE - 1)
    total, weight = np.zeros((COAT_SIZE, COAT_SIZE)), np.zeros((COAT_SIZE, COAT_SIZE))
    np.add.at(total, (at[:, 1], at[:, 0]), shade)
    np.add.at(weight, (at[:, 1], at[:, 0]), 1.0)
    painted = blurred(total, sigma) / np.maximum(blurred(weight, sigma), 1e-6)
    opaque = (np.clip(painted, 0.0, 1.0) * 255).astype(np.uint8)
    return Image.fromarray(np.stack([np.full_like(opaque, 255), opaque], axis=2), "LA")


def blurred(image: np.ndarray, sigma: float) -> np.ndarray:
    reach = int(np.ceil(sigma * 3))
    kernel = np.exp(-0.5 * (np.arange(-reach, reach + 1) / sigma) ** 2)
    kernel /= kernel.sum()
    for axis in (0, 1):
        image = np.apply_along_axis(np.convolve, axis, image, kernel, mode="same")
    return image

"""A small bumpy patch seen by three cameras: input of the texture tests."""

import numpy as np

import context  # noqa: F401
import face_core
import mesh
import raster


def case(size=128, photo=160):
    rng = np.random.default_rng(7)
    side = 9
    u, v = np.meshgrid(np.linspace(0, 1, side), np.linspace(0, 1, side))
    x, y = (u - 0.5) * 0.16, (v - 0.5) * 0.16
    z = -0.05 * np.cos(x * 18) * np.cos(y * 18)
    positions = np.stack([x, y, z], axis=2).reshape(-1, 3)
    triangles = []
    for row in range(side - 1):
        for column in range(side - 1):
            a = row * side + column
            triangles += [[a, a + 1, a + side], [a + 1, a + side + 1, a + side]]
    triangles = np.array(triangles)
    uv = np.stack([u, v], axis=2).reshape(-1, 2) * 0.9 + 0.05
    normals = mesh.normals(positions, triangles)
    views = []
    for yaw in (-0.5, 0.0, 0.5):
        camera = (photo * 2.2, photo * 2.2, photo / 2, photo / 2)
        views.append({"rgb": rng.integers(0, 256, (photo, photo, 3), np.uint8),
                      "mask": rng.random((photo, photo)) > 0.05, "camera": camera,
                      "pose": np.array([0.0, yaw, 0.0, 0.0, 0.0, 0.45]), "quality": 0.5 + abs(yaw)})
    base = rng.integers(60, 200, (size, size, 3), np.uint8)
    mask = np.clip(1.6 - np.linalg.norm(positions[:, :2], axis=1) * 16, 0, 1)
    return positions, normals, triangles, uv, mask, views, base


__all__ = ["case", "face_core", "raster"]

"""The head exported by godot/tools/export_face_mesh.gd, and the camera maths."""

import json
import pathlib
from dataclasses import dataclass

import numpy as np

# Head pivot of godot/tools/render_scan_views.gd; fitting coordinates are around it.
CENTRE = np.array([0.0, 1.66, 0.02])


@dataclass
class Mesh:
    version: str
    base: np.ndarray       # [V,3] metres, camera-like axes: x right, y down, z away
    deltas: np.ndarray     # [M,V,3]
    uv: np.ndarray         # [V,2], origin top left
    triangles: np.ndarray  # [F,3]
    morphs: list
    surface: int = 0       # the head's surface index in the game's body part

    def shaped(self, weights):
        return self.base + np.einsum("i,ijk->jk", weights, self.deltas)

    def sliders(self, weights):
        """Morph weights as the game's slider values: "_pos" minus "_neg"."""
        out = {}
        for name, weight in zip(self.morphs, weights):
            slider, side = name.removeprefix("face_").rsplit("_", 1)
            out[slider] = out.get(slider, 0.0) + (weight if side == "pos" else -weight)
        return {k: round(float(np.clip(v, -1, 1)), 4) for k, v in sorted(out.items())}


# Godot (Y up, face towards +Z) to the fitting frame (Y down, face towards -Z).
FLIP = np.array([1.0, -1.0, -1.0])


def load(folder):
    folder = pathlib.Path(folder)
    meta = json.loads((folder / "mesh.json").read_text())
    count = meta["vertices"]

    def read(name, kind, shape):
        return np.fromfile(folder / name, dtype=kind).reshape(shape)

    positions = read("positions.f32", "<f4", (count, 3)).astype(float)
    deltas = read("deltas.f32", "<f4", (len(meta["morphs"]), count, 3)).astype(float)
    return Mesh(meta["mesh_version"], (positions - CENTRE) * FLIP, deltas * FLIP,
                read("uv.f32", "<f4", (count, 2)).astype(float),
                read("triangles.i32", "<i4", (-1, 3)), meta["morphs"], meta.get("surface", 0))


def normals(vertices, triangles):
    """Outward vertex normals. Godot winds clockwise and FLIP keeps handedness."""
    a, b, c = (vertices[triangles[:, i]] for i in range(3))
    face = np.cross(c - a, b - a)
    out = np.zeros_like(vertices)
    for corner in range(3):
        np.add.at(out, triangles[:, corner], face)
    return out / np.maximum(np.linalg.norm(out, axis=1, keepdims=True), 1e-12)

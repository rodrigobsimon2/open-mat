"""The head exported by godot/tools/export_face_mesh.gd, and the camera maths."""

import json
import pathlib
from dataclasses import dataclass

import numpy as np
from PIL import Image

# Head pivot of godot/tools/render_scan_views.gd; fitting coordinates are around it.
CENTRE = np.array([0.0, 1.66, 0.02])


@dataclass
class Eyes:
    """The eyeballs, a piece of their own in the game: only the preview draws them."""
    base: np.ndarray       # as in Mesh
    deltas: np.ndarray
    uv: np.ndarray
    triangles: np.ndarray
    texture: np.ndarray    # [H,W,4] uint8, transparent over the cornea

    def shaped(self, weights):
        return self.base + np.einsum("i,ijk->jk", weights, self.deltas)


@dataclass
class Mesh:
    version: str
    base: np.ndarray       # [V,3] metres, camera-like axes: x right, y down, z away
    deltas: np.ndarray     # [M,V,3]
    uv: np.ndarray         # [V,2], origin top left
    triangles: np.ndarray  # [F,3]
    morphs: list
    surface: int = 0       # the head's surface index in the game's body part
    eyes: Eyes | None = None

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
    morphs = meta["morphs"]
    texture = np.array(Image.open(folder / "eyes.png").convert("RGBA"))
    return Mesh(meta["mesh_version"], *pieces(folder, "", len(morphs)), morphs, meta.get("surface", 0),
                Eyes(*pieces(folder, "eyes_", len(morphs)), texture))


def pieces(folder, prefix, morphs):
    """Positions, morph offsets, UVs and triangles written by export_face_mesh.gd."""
    def read(name, kind, shape):
        return np.fromfile(folder / (prefix + name), dtype=kind).reshape(shape)

    positions = read("positions.f32", "<f4", (-1, 3)).astype(float)
    deltas = read("deltas.f32", "<f4", (morphs, -1, 3)).astype(float)
    return ((positions - CENTRE) * FLIP, deltas * FLIP, read("uv.f32", "<f4", (-1, 2)).astype(float),
            read("triangles.i32", "<i4", (-1, 3)))


def normals(vertices, triangles):
    """Outward vertex normals. Godot winds clockwise and FLIP keeps handedness."""
    a, b, c = (vertices[triangles[:, i]] for i in range(3))
    face = np.cross(c - a, b - a)
    out = np.zeros_like(vertices)
    for corner in range(3):
        np.add.at(out, triangles[:, corner], face)
    return out / np.maximum(np.linalg.norm(out, axis=1, keepdims=True), 1e-12)

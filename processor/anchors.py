"""The table of anatomical points (plan v4, section 5, item 4): for each one the
iBUG number EOS expects, the MediaPipe index and the point of the game's head, as
barycentric coordinates on a triangle. Built once per mesh version from a front
render of the neutral head; the jaw outline slides with the view and stays out.

    godot ... -s tools/render_scan_views.gd -- <renders> targets
    python anchors.py <mesh dir> <renders>/0000.png   # writes <mesh dir>/anchors.npz
"""

import math
import pathlib
import sys

import numpy as np
from PIL import Image

import face_core
import mesh as meshes
from eos_fit import IBUG, mapped_ibug

# As in godot/tools/render_scan_views.gd.
DISTANCE_M, FOV_DEG = 0.78, 32.0
# Seen head on or nearly so; below this the point is hidden in that view.
MIN_FACING = 0.2


def render_camera(width, height):
    focal = height / 2 / math.tan(math.radians(FOV_DEG) / 2)
    return (focal, focal, width / 2 - 0.5, height / 2 - 0.5)


def cast(pixel, projected, z, triangles):
    """The nearest triangle under a pixel: (index, barycentric weights) or None."""
    a, b, c = (projected[triangles[:, i]] for i in range(3))
    area = (b - a)[:, 0] * (c - a)[:, 1] - (c - a)[:, 0] * (b - a)[:, 1]
    area = np.where(np.abs(area) < 1e-12, np.nan, area)
    p = pixel - a
    v = (p[:, 0] * (c - a)[:, 1] - (c - a)[:, 0] * p[:, 1]) / area
    w = ((b - a)[:, 0] * p[:, 1] - p[:, 0] * (b - a)[:, 1]) / area
    share = np.stack([1 - v - w, v, w], axis=1)
    inside = np.nonzero((share >= -1e-6).all(axis=1))[0]
    if len(inside) == 0:
        return None
    screen = share[inside] / z[triangles[inside]]
    depth = 1.0 / screen.sum(axis=1)
    best = int(depth.argmin())
    return int(inside[best]), screen[best] * depth[best]


def build(mesh, frontal, detector):
    """frontal: RGB render of the neutral head, head on."""
    face = detector(frontal)
    if face is None:
        raise RuntimeError("no face in the neutral render")
    camera = render_camera(frontal.shape[1], frontal.shape[0])
    projected, z = face_core.projetar(mesh.base, np.r_[0, 0, 0, 0, 0, DISTANCE_M], camera)
    rows = []
    for ibug in mapped_ibug():
        hit = cast(face.points[IBUG[ibug - 1]], projected, z, mesh.triangles)
        if hit:
            rows.append((ibug, IBUG[ibug - 1], mesh.triangles[hit[0]], hit[1]))
    ibug, points, corners, shares = zip(*rows)
    return {"mesh_version": mesh.version, "ibug": np.array(ibug), "points": np.array(points),
            "corners": np.array(corners), "shares": np.array(shares)}


class Table:
    """The anchors of one mesh: positions and morph offsets, from the mesh itself."""

    def __init__(self, mesh, rows):
        self.ibug, self.points = rows["ibug"], rows["points"]
        self.corners, self.shares = rows["corners"], rows["shares"]
        self.neutral = self.on(mesh.base)
        self.deltas = np.stack([self.on(delta) for delta in mesh.deltas])

    def on(self, per_vertex):
        """[P,3]: any per-vertex array of the mesh, at the anchors."""
        return np.einsum("pc,pcj->pj", self.shares, per_vertex[self.corners])

    def vertices(self):
        """The mesh vertex nearest to each anchor, for the residual."""
        return self.corners[np.arange(len(self.corners)), self.shares.argmax(axis=1)]

    def facing(self, mesh_normals, pose):
        """[P] bool: the anchors a view with that pose can see."""
        from scipy.spatial.transform import Rotation

        turn = Rotation.from_rotvec(pose[:3])
        view = -(turn.apply(self.neutral) + pose[3:])
        view /= np.linalg.norm(view, axis=1, keepdims=True)
        return (view * turn.apply(self.on(mesh_normals))).sum(axis=1) > MIN_FACING


def load(mesh, folder):
    with np.load(pathlib.Path(folder) / "anchors.npz") as rows:
        if str(rows["mesh_version"]) != mesh.version:
            raise ValueError(f"anchors.npz is of {rows['mesh_version']}, the mesh is {mesh.version}")
        return Table(mesh, rows)


if __name__ == "__main__":
    from detect import Detector

    folder = pathlib.Path(sys.argv[1])
    result = build(meshes.load(folder), np.array(Image.open(sys.argv[2]).convert("RGB")), Detector())
    np.savez_compressed(folder / "anchors.npz", **result)
    print(f"{folder}/anchors.npz: {len(result['points'])} points")

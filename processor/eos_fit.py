"""EOS per view (plan v4, section 5). Each photo is fitted on the Surrey Face
Model with expressions; the 3D points of that fitted mesh, scaled onto the game's
head, give the photo's first pose with cv2.solvePnP, and the expression
coefficients tell a grimace. The shape coefficients belong to EOS and stay here."""

import re

import cv2
import eos
import numpy as np

from fetch_models import FOLDER

# MediaPipe index of each of the 68 iBUG points, in iBUG order: jaw 1-17,
# brows 18-27, nose 28-36, eyes 37-48, mouth 49-68 (subject's right first).
IBUG = [162, 234, 93, 58, 172, 136, 149, 148, 152, 377, 378, 365, 397, 288, 323, 454, 389,
        71, 63, 105, 66, 107, 336, 296, 334, 293, 301,
        168, 197, 5, 4, 98, 97, 2, 326, 327,
        33, 160, 158, 133, 153, 144, 362, 385, 387, 263, 373, 380,
        61, 39, 37, 0, 267, 269, 291, 405, 314, 17, 84, 181, 78, 82, 13, 312, 308, 317, 14, 87]
# A head turned further than this from the camera is a slipped pose.
MAX_TURN = np.radians(80)


def mapped_ibug(folder=FOLDER):
    """The iBUG numbers with a fixed EOS vertex, without the jaw outline."""
    text = (folder / "ibug_to_sfm.txt").read_text().split("[contour_landmarks]")[0]
    return sorted(int(n) for n in re.findall(r"^\s*(\d+)\s*=\s*\d+", text, re.M))


def vertex_of(folder=FOLDER):
    text = (folder / "ibug_to_sfm.txt").read_text().split("[contour_landmarks]")[0]
    return {int(a): int(b) for a, b in re.findall(r"^\s*(\d+)\s*=\s*(\d+)", text, re.M)}


class Eos:
    def __init__(self, folder=FOLDER):
        base = eos.morphablemodel.load_model(str(folder / "sfm_shape_3448.bin"))
        blendshapes = eos.morphablemodel.load_blendshapes(str(folder / "expression_blendshapes_3448.bin"))
        self.model = eos.morphablemodel.MorphableModel(
            base.get_shape_model(), blendshapes, color_model=eos.morphablemodel.PcaModel(),
            vertex_definitions=None, texture_coordinates=base.get_texture_coordinates())
        self.mapper = eos.core.LandmarkMapper(str(folder / "ibug_to_sfm.txt"))
        self.topology = eos.morphablemodel.load_edge_topology(str(folder / "sfm_3448_edge_topology.json"))
        self.contour = eos.fitting.ContourLandmarks.load(str(folder / "ibug_to_sfm.txt"))
        self.model_contour = eos.fitting.ModelContour.load(str(folder / "sfm_model_contours.json"))
        self.vertex = vertex_of(folder)

    def fit(self, points, width, height):
        """points: MediaPipe [478,2] pixels. Returns (vertices [V,3] mm, expression)."""
        landmarks = [eos.core.Landmark(str(i + 1), [float(points[mp][0]), float(points[mp][1])])
                     for i, mp in enumerate(IBUG)]
        mesh, _, _, expression = eos.fitting.fit_shape_and_pose(
            self.model, landmarks, self.mapper, width, height, self.topology, self.contour, self.model_contour)
        return np.array(mesh.vertices)[:, :3], np.array(expression)

    def points(self, vertices, ibug):
        return vertices[[self.vertex[int(n)] for n in ibug]]


def similar(a, b):
    """a [P,3] moved by the best rotation, scale and translation onto b."""
    ma, mb = a.mean(axis=0), b.mean(axis=0)
    p, q = a - ma, b - mb
    u, s, vt = np.linalg.svd(q.T @ p)
    sign = np.diag([1.0, 1.0, np.sign(np.linalg.det(u @ vt))])
    rotation = u @ sign @ vt
    scale = (s * np.diag(sign)).sum() / (p ** 2).sum()
    return scale * p @ rotation.T + mb


def solve_pose(object_points, pixels, camera):
    """(pose [rx,ry,rz,tx,ty,tz], median pixel error), or None when inverted."""
    fx, fy, cx, cy = camera
    matrix = np.array([[fx, 0, cx], [0, fy, cy], [0, 0, 1.0]])
    found, rotation, shift = cv2.solvePnP(object_points, pixels.astype(float), matrix, None,
                                          flags=cv2.SOLVEPNP_SQPNP)
    if not found:
        return None
    _, rotation, shift = cv2.solvePnP(object_points, pixels.astype(float), matrix, None, rotation, shift,
                                      useExtrinsicGuess=True, flags=cv2.SOLVEPNP_ITERATIVE)
    pose = np.r_[rotation.ravel(), shift.ravel()]
    if not np.isfinite(pose).all() or pose[5] <= 0 or np.linalg.norm(pose[:3]) > MAX_TURN:
        return None
    seen, _ = cv2.projectPoints(object_points, rotation, shift, matrix, None)
    return pose, float(np.median(np.linalg.norm(seen[:, 0] - pixels, axis=1)))

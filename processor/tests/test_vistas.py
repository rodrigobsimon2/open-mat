"""The fit's exact derivative against finite differences, and a known face recovered."""

import unittest

import numpy as np

import context  # noqa: F401
import face_core


def scene(seed=3, views=4, points=12, morphs=3):
    rng = np.random.default_rng(seed)
    base = rng.uniform(-0.08, 0.08, (points, 3))
    deltas = rng.normal(0, 0.01, (morphs, points, 3))
    weights = rng.uniform(0.2, 0.8, morphs)
    face = base + np.einsum("i,ijk->jk", weights, deltas)
    camera = np.array([900.0, 900.0, 320.0, 400.0])
    poses = np.c_[np.zeros(views), np.linspace(-0.6, 0.6, views), np.zeros((views, 3)), np.full(views, 0.6)]
    photos = [(face_core.projetar(face, pose, camera)[0], rng.uniform(0.3, 1, points), camera, pose) for pose in poses]
    return base, deltas, photos, weights, poses


class VistasTest(unittest.TestCase):
    def test_the_derivative_matches_finite_differences(self):
        base, deltas, photos, weights, poses = scene()
        poses[1, 5] = 0.09  # some points closer than 2 cm: the depth penalty is active
        poses[2, :3] = 0.0  # no rotation at all
        vistas = face_core.Vistas(base, deltas, photos, np.zeros(3), 4000.0)
        x = np.r_[weights, poses.ravel()]
        self.assertTrue((vistas.residuos(x)[-48:] < 0).any())
        exact, step = vistas.jacobiana(x), 1e-6
        for column in range(len(x)):
            move = np.zeros(len(x))
            move[column] = step
            slope = (vistas.residuos(x + move) - vistas.residuos(x - move)) / (2 * step)
            np.testing.assert_allclose(exact[:, column], slope, atol=2e-2, rtol=1e-4)

    def test_a_known_face_is_recovered(self):
        base, deltas, photos, weights, poses = scene()
        shifted = [(xy, peso, camera, pose + 0.02) for xy, peso, camera, pose in photos]
        found, where = face_core.ajustar(base, deltas, shifted, np.zeros(3), (np.zeros(3), np.ones(3)), 1e-6)
        np.testing.assert_allclose(found, weights, atol=1e-2)
        np.testing.assert_allclose(where, poses, atol=1e-3)


if __name__ == "__main__":
    unittest.main()

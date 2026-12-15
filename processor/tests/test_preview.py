"""The picture the player sees before Apply."""

import unittest

import numpy as np

import context  # noqa: F401
import mesh as meshes
import pipeline

SOCKET, EYE = (200, 40, 40), (90, 60, 40)
UV = np.array([[0, 0], [1, 0], [0, 1], [1, 1]], float)
TWO = np.array([[0, 1, 2], [1, 3, 2]])


def square(half, depth):
    return np.array([[x, y, depth] for y in (-half, half) for x in (-half, half)], float)


def plain(colour, alpha=None):
    return np.full((4, 4, 3 if alpha is None else 4), (*colour, *(() if alpha is None else (alpha,))), np.uint8)


def head(eye_depth, alpha=255):
    eyes = meshes.Eyes(square(0.02, eye_depth), np.zeros((0, 4, 3)), UV, TWO, plain(EYE, alpha))
    return meshes.Mesh("test", square(0.05, 0.0), np.zeros((0, 4, 3)), UV, TWO, [], eyes=eyes)


def centre(mesh):
    picture = pipeline.preview(mesh, mesh.base, plain(SOCKET), np.zeros(0))
    return tuple(int(v) for v in picture[192, 192])


class PreviewTest(unittest.TestCase):
    def test_the_eyeball_covers_the_red_socket(self):
        self.assertEqual(centre(head(-0.01)), EYE)

    def test_an_eyeball_behind_the_lids_stays_hidden(self):
        self.assertEqual(centre(head(0.01)), SOCKET)

    def test_the_transparent_cornea_hides_nothing(self):
        self.assertEqual(centre(head(-0.01, alpha=0)), SOCKET)


if __name__ == "__main__":
    unittest.main()

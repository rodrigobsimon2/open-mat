"""The photo cut to the face before painting."""

import unittest

import numpy as np

import context  # noqa: F401
import face_core
import pipeline


class FaceWindowTest(unittest.TestCase):
    def test_the_same_point_keeps_its_colour(self):
        rgb = np.random.default_rng(1).integers(0, 256, (200, 120, 3), np.uint8)
        mask = np.zeros((200, 120), bool)
        mask[90:150, 40:80] = True
        camera = (300.0, 300.0, 60.0, 100.0)
        cut = pipeline.face_window(rgb, mask, camera)
        self.assertEqual((cut["rgb"].shape[:2], int(cut["mask"].sum())), ((64, 44), int(mask.sum())))
        point, pose = np.array([[0.0, 0.05, 0.0]]), np.array([0, 0, 0, 0, 0, 1.0])
        for picture, lens in ((rgb, camera), (cut["rgb"], cut["camera"])):
            (x, y), = np.rint(face_core.projetar(point, pose, lens)[0]).astype(int)
            np.testing.assert_array_equal(picture[y, x], rgb[115, 60])

    def test_a_photo_without_a_face_paints_nothing(self):
        cut = pipeline.face_window(np.zeros((20, 20, 3), np.uint8), np.zeros((20, 20), bool), (1, 1, 0, 0))
        self.assertFalse(cut["mask"].any())


if __name__ == "__main__":
    unittest.main()

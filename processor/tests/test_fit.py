"""Pose, anchor and residual maths of the fit, without the EOS model or a photo."""

import struct
import unittest

import numpy as np

import context  # noqa: F401  puts processor/ on the path

import anchors
import face_core
import mesh as meshes
import residual_mesh
from eos_fit import mapped_ibug, similar, solve_pose

CAMERA = (900.0, 900.0, 359.5, 479.5)


def points(count=30, seed=7):
    return np.random.default_rng(seed).uniform(-0.06, 0.06, (count, 3))


class PoseTest(unittest.TestCase):
    def test_eos_points_are_scaled_onto_the_head(self):
        head = points()
        turn = np.array([[1.0, 0, 0], [0, -1.0, 0], [0, 0, -1.0]])
        millimetres = 1000 * head @ turn + [3.0, 4.0, 5.0]
        np.testing.assert_allclose(similar(millimetres, head), head, atol=1e-9)

    def test_solvepnp_recovers_the_pose(self):
        head = points()
        pose = np.array([0.05, 0.4, 0.0, 0.01, -0.02, 0.7])
        pixels, _ = face_core.projetar(head, pose, CAMERA)
        found, error = solve_pose(head, pixels, CAMERA)
        np.testing.assert_allclose(found, pose, atol=1e-4)
        self.assertLess(error, 0.01)


class ResidualTest(unittest.TestCase):
    def test_seam_vertices_move_as_one(self):
        first, welded = residual_mesh.weld(np.array([[0, 0, 0], [1, 0, 0], [0, 0, 0.0]]))
        self.assertEqual(welded[0], welded[2])
        self.assertEqual(len(first), 2)

    def test_the_file_is_omf1_with_20_byte_records(self):
        move = np.array([[0, 0, 0], [0.001, 0, -0.002]])
        data, count = residual_mesh.encode(move, 3)
        self.assertEqual((data[:4], count, len(data)), (b"OMF1", 1, 28))
        self.assertEqual(struct.unpack("<II", data[8:16]), (3, 1))

    def test_one_view_is_not_enough_to_triangulate(self):
        pose = np.array([0, 0, 0, 0, 0, 0.7])
        self.assertIsNone(residual_mesh.triangulated([(np.zeros(2), CAMERA, pose, 1.0)]))

    def test_a_point_is_triangulated_from_three_turns(self):
        point = np.array([0.02, -0.01, 0.03])
        observations = []
        for yaw in (-0.5, 0.0, 0.5):
            pose = np.array([0, yaw, 0, 0, 0, 0.7])
            observations.append((face_core.projetar(point[None], pose, CAMERA)[0][0], CAMERA, pose, 1.0))
        np.testing.assert_allclose(residual_mesh.triangulated(observations), point, atol=1e-6)


class AnchorTest(unittest.TestCase):
    def test_anchors_follow_the_mesh_morphs(self):
        base = np.array([[0, 0, 0], [1, 0, 0], [0, 1, 0.0]])
        delta = np.zeros((1, 3, 3))
        delta[0, 1] = [0, 0, 3]
        mesh = meshes.Mesh("m", base, delta, np.zeros((3, 2)), np.array([[0, 1, 2]]), ["face_x_pos"])
        rows = {"ibug": np.array([31]), "points": np.array([4]), "corners": np.array([[0, 1, 2]]),
                "shares": np.array([[0.25, 0.5, 0.25]])}
        table = anchors.Table(mesh, rows)
        np.testing.assert_allclose(table.neutral, [[0.5, 0.25, 0]])
        np.testing.assert_allclose(table.deltas[0], [[0, 0, 1.5]])
        self.assertEqual(table.vertices()[0], 1)

    def test_the_jaw_outline_is_left_out(self):
        if not (anchors.pathlib.Path(__file__).parents[1] / "models/eos/ibug_to_sfm.txt").exists():
            self.skipTest("python fetch_models.py first")
        numbers = mapped_ibug()
        self.assertFalse(set(numbers) & (set(range(1, 9)) | set(range(10, 18))))
        self.assertEqual(len(numbers), 50)


if __name__ == "__main__":
    unittest.main()

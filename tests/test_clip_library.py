import unittest

try:
    import numpy as np

    from tools.clip_library import BONES, track
except ModuleNotFoundError:  # numpy only in .venv; the exporter needs it, the game does not
    np = None


@unittest.skipIf(np is None, "numpy ausente (use .venv/bin/python)")
class ClipLibraryTest(unittest.TestCase):
    def test_track_interpolates_one_row_per_frame(self):
        h = 0.5**0.5
        rows = track([(0, (0.0, 0.0, 0.0, 1.0)), (4, (0.0, 0.0, h, h))], 4)
        self.assertEqual(rows.shape, (5, 4))
        np.testing.assert_allclose(np.linalg.norm(rows, axis=1), 1.0, atol=1e-6)
        np.testing.assert_allclose(rows[4], (0.0, 0.0, h, h), atol=1e-6)

    def test_track_keeps_sign_continuity(self):
        rows = track([(0, (0.0, 0.0, 0.0, 1.0)), (2, (0.0, 0.0, 0.0, -1.0))], 2)
        np.testing.assert_allclose(rows[1], (0.0, 0.0, 0.0, 1.0), atol=1e-6)

    def test_scored_bones_exclude_the_root(self):
        self.assertNotIn("Bip", BONES)
        self.assertEqual(len(BONES), 22)


if __name__ == "__main__":
    unittest.main()

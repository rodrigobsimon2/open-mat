import unittest

import numpy as np

import head_case
import texture

try:
    import openmat_face
except ImportError:
    openmat_face = None


class Texture(unittest.TestCase):
    def test_photos_paint_the_face_and_leave_the_rest(self):
        *parts, base = head_case.case()
        albedo, coverage = texture.bake(*parts, base, backend="python")
        self.assertGreater(coverage.mean(), 0.2)
        self.assertTrue((albedo[~coverage][0:50] == base[~coverage][0:50]).all())
        self.assertTrue((albedo != base)[coverage].any())

    def test_finish_keeps_unpainted_skin(self):
        base = np.full((64, 64, 3), 120, np.uint8)
        painted = np.zeros((64, 64), bool)
        painted[:, :32] = True
        out = texture.finish(np.full_like(base, 200), painted, base)
        self.assertTrue((out[:, 32:] == 120).all())

    def test_tone_follows_the_photos(self):
        base = np.full((4, 4, 3), 200, np.uint8)
        photo = np.full((10, 3), 100.0)
        out = texture.tone(base, np.full((10, 3), 200.0), photo)
        self.assertTrue((out == 100).all())

    @unittest.skipIf(openmat_face is None, "openmat_face not built (maturin develop --release)")
    def test_rust_matches_numpy(self):
        case = head_case.case(size=384)
        for view in case[5]:  # True as 255, as PIL writes it
            view["mask"] = np.where(view["mask"], 255, 0).astype(np.uint8).view(bool)
        slow, seen = texture.bake(*case, backend="python")
        fast, seen_fast = texture.bake(*case, backend="rust")
        self.assertEqual(int((seen != seen_fast).sum()), 0)
        difference = np.abs(slow.astype(int) - fast.astype(int))
        self.assertLessEqual(np.percentile(difference[seen], 99), 1)


if __name__ == "__main__":
    unittest.main()

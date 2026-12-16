import unittest

try:
    import numpy as np
    import scipy  # noqa: F401
except ImportError:  # the generator runs in .venv-face; the rest of tests/ needs neither
    np = None


@unittest.skipUnless(np, "numpy or scipy is not installed")
class StrandsTest(unittest.TestCase):
    def head(self):
        """A sphere of a head: 9 cm round, where the game's head is."""
        from tools.strands.head import Head
        from tools.strands.tied import CENTRE

        rings, turns = np.meshgrid(np.linspace(0.02, np.pi - 0.02, 40), np.linspace(0, 2 * np.pi, 60, endpoint=False), indexing="ij")
        out = np.stack([np.sin(rings) * np.sin(turns), np.cos(rings), np.sin(rings) * np.cos(turns)], axis=2).reshape(-1, 3)
        at = np.arange(40 * 60).reshape(40, 60)
        a, b = at[:-1], at[1:]
        c, d = np.roll(a, -1, axis=1), np.roll(b, -1, axis=1)
        triangles = np.concatenate([np.stack([a, b, c], 2).reshape(-1, 3), np.stack([c, b, d], 2).reshape(-1, 3)])
        uv = np.stack([turns.ravel() / 6.3, rings.ravel() / 3.2], axis=1)
        return Head(CENTRE + out * 0.09, out, uv, triangles)

    def test_cut_shortens_every_strand_and_keeps_its_points(self):
        from tools.strands.groom import Groom

        line = np.zeros((2, 5, 3))
        line[:, :, 1] = np.linspace(0, 0.04, 5)
        cut = Groom(line).cut(np.array([0.01, 0.5]))
        np.testing.assert_allclose(cut.lengths(), [0.01, 0.04])
        self.assertEqual(cut.points.shape, (2, 5, 3))

    def test_grown_strands_start_on_the_skin_and_have_their_length(self):
        from tools.strands.grow import Comb, grow

        head = self.head()
        hair = grow(head, Comb(length=lambda p: np.full(len(p), 0.02), density=lambda p: np.ones(len(p)), count=300, uneven=0.0))
        height, _ = head.above(hair.roots)
        self.assertLess(np.abs(height).max(), 0.003)
        self.assertAlmostEqual(float(np.median(hair.lengths())), 0.02, delta=0.006)

    def test_loose_hair_leaves_the_face_clear(self):
        from tools.strands.tied import BESIDE, off_the_face

        line = np.zeros((20, 30, 3))
        line[:, :, 0] = np.linspace(-0.03, 0.03, 20)[:, None]
        line[:, :, 1] = np.linspace(1.79, 1.55, 30)
        line[:, :, 2] = 0.13
        swept = off_the_face(self.head(), line, np.random.default_rng(1))
        np.testing.assert_allclose(swept[:, 0], line[:, 0])
        low = swept[swept[:, :, 1] < 1.70]
        self.assertGreater(np.abs(low[:, 0]).min(), BESIDE * 0.9)
        self.assertLess(low[:, 2].max(), 0.09)

    def test_tied_hair_paints_no_sideburns(self):
        from tools.strands.styles import combed_shade

        before_the_ear = np.array([[0.072, 1.685, 0.045]])
        self.assertEqual(float(combed_shade(before_the_ear)[0]), 0.0)


if __name__ == "__main__":
    unittest.main()

"""The reader and the converter of a hairstyle pack, on small files and meshes made here."""

import io
import json
import tempfile
import unittest
import zipfile
from pathlib import Path

try:
    import numpy as np
    import scipy  # noqa: F401
    from PIL import Image
except ImportError:  # the generator runs in .venv-face; the rest of tests/ needs neither
    np = None


def tube(line, radius, sides=8):
    """A closed tube of mesh round a line: points and triangles."""
    turn = np.linspace(0, 2 * np.pi, sides, endpoint=False)
    rings = [centre + radius * np.stack([np.cos(turn), 0 * turn, np.sin(turn)], 1) for centre in line]
    points = np.concatenate([*rings, line[:1], line[-1:]])
    at = np.arange(len(line) * sides).reshape(-1, sides)
    a, b, c, d = at[:-1], at[1:], np.roll(at[:-1], -1, 1), np.roll(at[1:], -1, 1)
    top, bottom = len(points) - 2, len(points) - 1
    caps = [[top, at[0, k], at[0, (k + 1) % sides]] for k in range(sides)]
    caps += [[bottom, at[-1, (k + 1) % sides], at[-1, k]] for k in range(sides)]
    return points, np.concatenate([np.stack([a, c, b], 2).reshape(-1, 3), np.stack([c, d, b], 2).reshape(-1, 3), np.array(caps)])


@unittest.skipUnless(np, "numpy, scipy or Pillow is not installed")
class PackTest(unittest.TestCase):
    def pack(self, folder):
        """One square card in a file laid out like the pack's, with a two-colour texture."""
        corner = np.array([[0, 170, 5], [2, 170, 5], [0, 160, 5], [2, 160, 5]], "<f4")
        uv = np.array([[0, 0], [32767, 0], [0, 32767], [32767, 32767]], "<i2")
        scene = {
            "Model": {
                "hair": {
                    "VertexFormat": {
                        "POSITION0": {"Format": "R32G32B32_FLOAT"},
                        "TEXCOORD0": {"Format": "R16G16_SNORM", "Stream": 1, "Scale": [0.5, 0.5], "Offset": [0.25, 0.0]},
                    },
                    "Prim": [{"Mesh": "cardShape", "Material": "hair_shader", "Start": 0, "Count": 6}],
                    "IndexBuffer": {"Format": "R16_UINT", "Binary": "index.gz"},
                    "VertexStream": "STREAMS",
                }
            }
        }
        streams = '{"VertexBuffer": {"Stride": 12, "Binary": "a.gz"}, "VertexBuffer": {"Stride": 4, "Binary": "b.gz"}}'
        text = '"part": ' + json.dumps(scene).replace('"STREAMS"', streams) + ",\nnull,\n"
        picture = io.BytesIO()
        Image.new("RGBA", (4, 4), (10, 20, 30, 40)).save(picture, "DDS")
        path = Path(folder) / "hair.iff"
        with zipfile.ZipFile(path, "w") as out:
            out.writestr("hair.SCNE", text)
            out.writestr("a.bin", corner.tobytes())
            out.writestr("b.bin", uv.tobytes())
            out.writestr("index.bin", np.array([0, 1, 2, 2, 1, 3], "<u2").tobytes())
            out.writestr("hair_color.dds", picture.getvalue())
        return path

    def test_reads_a_mesh_and_a_texture_of_the_pack(self):
        from tools.strands.iff import read_cards, read_texture

        with tempfile.TemporaryDirectory() as folder:
            path = self.pack(folder)
            card = read_cards(path)["cardShape"]
            self.assertEqual(card.material, "hair_shader")
            self.assertEqual(card.triangles.shape, (2, 3))
            np.testing.assert_allclose(card.uv[3], [0.75, 0.5], atol=1e-4)
            self.assertEqual(tuple(read_texture(path, "hair_color")[0, 0]), (10, 20, 30, 40))
            self.assertIsNone(read_texture(path, "hair_tangent"))

    def test_drawn_hairs_are_followed_from_root_to_tip(self):
        from tools.strands.cards import read_atlas

        stripes = np.tile((np.sin(np.arange(200) * 0.9) * 0.5 + 0.5)[None], (300, 1))
        opacity = np.zeros((300, 200))
        opacity[20:280, 10:190] = 1.0
        hairs = read_atlas(opacity, stripes).hairs * np.array([200, 300])
        self.assertGreater(len(hairs), 1000)
        self.assertTrue((hairs[:, 0, 1] < hairs[:, -1, 1]).all())
        self.assertLess(np.median(np.abs(hairs[:, 0, 0] - hairs[:, -1, 0])), 6.0)

    def test_strands_lie_on_their_card(self):
        from tools.strands.cards import drawn_along, strands_on

        points = np.array([[0, 1.7, 0.1], [0.02, 1.7, 0.1], [0, 1.6, 0.1], [0.02, 1.6, 0.1]])
        uv = np.array([[0.1, 0.1], [0.3, 0.1], [0.1, 0.9], [0.3, 0.9]])
        triangles = np.array([[0, 1, 2], [2, 1, 3]])
        strands = strands_on(points, uv, triangles, drawn_along(uv, triangles), 200)
        self.assertGreater(len(strands), 120)
        self.assertLess(np.abs(strands[:, :, 2] - 0.1).max(), 0.006)
        self.assertGreater(float(np.median(strands[:, 0, 1] - strands[:, -1, 1])), 0.04)

    def test_a_tube_becomes_one_rope_from_the_skin_down(self):
        from tools.strands.cards import islands
        from tools.strands.ropes import ropes_in, tubes, welded

        line = np.stack([np.zeros(30), np.linspace(1.6, 1.75, 30), np.full(30, -0.1)], 1)
        points, triangles = tube(line, 0.005)
        card = np.array([[0.1, 1.7, 0], [0.12, 1.7, 0], [0.1, 1.6, 0]])
        triangles = np.concatenate([triangles, [[len(points), len(points) + 1, len(points) + 2]]])
        points = np.concatenate([points, card])
        whole = welded(points, triangles)
        part, height = islands(whole, len(points)), 1.76 - points[:, 1]
        closed = tubes(points, whole, part, height)
        self.assertEqual((int(closed.sum()), bool(closed[-1])), (len(triangles) - 1, False))
        ropes = ropes_in(points, whole[closed], part[closed], height)
        self.assertEqual(len(ropes), 1)
        self.assertGreater(ropes[0].line[0, 1], ropes[0].line[-1, 1])
        self.assertAlmostEqual(ropes[0].length(), 0.15, delta=0.015)
        self.assertAlmostEqual(float(np.median(ropes[0].radius)), 0.005, delta=0.0008)

    def test_hair_wound_round_a_rope_stays_on_it(self):
        from tools.strands.ropes import Rope, wound

        line = np.stack([np.zeros(30), np.linspace(1.75, 1.6, 30), np.zeros(30)], 1)
        rope = Rope(line, np.full(30, 0.005))
        for plaited in (False, True):
            hair = wound([rope], 400, 12, plaited)
            self.assertEqual(hair.shape, (400, 12, 3))
            self.assertLess(np.hypot(hair[:, :, 0], hair[:, :, 2]).max(), 0.0075)
            self.assertGreater(np.ptp(hair[:, :, 1]), 0.14)

    def test_points_are_stored_in_65535ths_of_the_box(self):
        from tools.strands.groom import Groom
        from tools.strands.styles import BOX_CORNER, BOX_SIZE, stored

        class Nothing:
            def nearest_vertex(self, points):
                return np.full(len(points), 7)

        line = np.stack([BOX_CORNER, BOX_CORNER + BOX_SIZE / 2, BOX_CORNER + BOX_SIZE])[None]
        self.assertEqual(stored(Groom(line), Nothing(), "x").tolist(), [[0, 0, 0, 7], [32768, 32768, 32768, 7], [65535, 65535, 65535, 7]])
        with self.assertRaisesRegex(ValueError, "long one reaches"):
            stored(Groom(line * 2), Nothing(), "long one")


if __name__ == "__main__":
    unittest.main()

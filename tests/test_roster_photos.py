import tempfile
import unittest
from pathlib import Path

from tools.roster_scrape.photos import neutral_photos, photo_url, replace_shapes
from tools.roster_scrape.apply_faces import reviewed


class RosterPhotosTest(unittest.TestCase):
    def test_profile_photo_only(self):
        self.assertIsNone(photo_url("heroes", '<img src="ad.jpg">'))
        self.assertIsNone(photo_url("nogipedia", '<img src="/images/countries/br.png">'))
        url = "https://www.bjjheroes.com/wp-content/uploads/2026/10/Test.jpg"
        self.assertEqual(photo_url("heroes", f'<meta property="og:image" content="{url}">'), url)
        path = "/images/players/profile_pic/test.png"
        self.assertEqual(photo_url("nogipedia", f'<img src="{path}">'), "https://nogipedia.com" + path)
        self.assertIsNone(photo_url("heroes", '<meta property="og:image" content="https://other.test/img">'))

    def test_neutral_photos_go_by_roster_id(self):
        with tempfile.TemporaryDirectory() as cache:
            self.assertEqual(neutral_photos(Path(cache)), {})
            folder = Path(cache) / "photos/neutras"
            folder.mkdir(parents=True)
            for name in ["middle_07.jpg", "rooster_12.png", "relatorio.txt"]:
                (folder / name).touch()
            self.assertEqual(neutral_photos(Path(cache)), {
                "middle_07": folder / "middle_07.jpg", "rooster_12": folder / "rooster_12.png"})

    def test_fitted_heads_never_replace_a_moulded_one(self):
        with tempfile.TemporaryDirectory() as faces:
            folder = Path(faces)
            for name in ["rooster_12.bin", "rooster_12.webp", "heavy_06.bin"]:
                (folder / name).write_bytes(b"old")
            self.assertEqual(replace_shapes(folder, {"rooster_12": b"new", "heavy_12": b"new"}), ["heavy_12"])
            self.assertEqual((folder / "rooster_12.bin").read_bytes(), b"old")
            self.assertEqual((folder / "heavy_12.bin").read_bytes(), b"new")
            self.assertFalse((folder / "heavy_06.bin").exists())

    def test_review_only_applies_accepted_photo_once(self):
        photo = {"photo": "photos/test.png", "reason": "", "options": [
            {"face": 0, "shape": {}, "rms": 4}, {"face": 1, "shape": {}, "rms": 11}]}
        report = {"a": [photo], "b": [photo]}
        line = "a test.png 2 1 3 0"
        result, error = reviewed(report, [line])["a"]
        self.assertEqual(error, 4)
        self.assertNotIn("rms", result)
        self.assertEqual(result["hair_style"], 3)
        # Two roster entries may be one athlete listed twice, with one photo.
        self.assertEqual(len(reviewed(report, [line, "b test.png 2 1 3 0 green"])), 2)
        for bad in [["a test.png 6 1 3 0"], ["a test.png 0 1 44 0"],
                    [line, line], ["a wrong.png 0 1 2 3"], ["a test.png 2 1 3 0 purple"]]:
            with self.assertRaises(ValueError):
                reviewed(report, bad)
        photo["reason"] = "angle"
        with self.assertRaises(ValueError):
            reviewed(report, [line])

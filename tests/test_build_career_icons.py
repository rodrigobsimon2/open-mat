"""Career icon generator: every checklist name becomes a well-formed SVG."""

import tempfile
import unittest
import xml.etree.ElementTree as ElementTree
from pathlib import Path

from tools import build_career_icons


class BuildCareerIconsTest(unittest.TestCase):
    def test_covers_the_checklist_names(self) -> None:
        names = set(build_career_icons.icons())
        actions = {"drill", "sparring", "private_class", "referee", "seminar"}
        actions |= {"recovery", "podcast", "instructional"}
        self.assertTrue({f"act_{name}" for name in actions} <= names)
        self.assertTrue({"medal_gold", "medal_silver", "medal_bronze"} <= names)
        self.assertTrue({"badge_creonte", "icon_yellow_card", "icon_hydration"} <= names)
        self.assertTrue({"icon_contract_lock", "local_gym", "sponsor_acai"} <= names)
        self.assertTrue({"sponsor_pharmacy", "sponsor_barber"} <= names)
        traits = {
            "pummeler", "shot_specialist", "clinch_thrower", "sprawl_wall", "guard_puller",
            "pressure_passer", "speed_passer", "heavy_top", "back_taker", "quick_stabilizer",
            "sweeper", "guard_retention", "framer", "escape_artist", "iron_defense",
            "finisher", "choke_artist", "arm_hunter", "leg_locker", "chain_attacker",
            "rolling_entry", "scrambler", "second_wind", "clutch", "point_fighter",
            "tournament_grinder", "crowd_favorite",
        }
        self.assertTrue({f"trait_{name}" for name in traits} <= names)

    def test_writes_well_formed_square_svgs(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            written = build_career_icons.build(Path(folder))
            self.assertEqual(len(written), len(build_career_icons.icons()))
            for path in written:
                root = ElementTree.parse(path).getroot()
                self.assertTrue(root.tag.endswith("svg"), path.name)
                self.assertEqual(root.get("viewBox"), "0 0 96 96", path.name)

    def test_polar_and_star_geometry(self) -> None:
        x, y = build_career_icons.polar((48.0, 48.0), 10.0, 90.0)
        self.assertAlmostEqual(x, 48.0)
        self.assertAlmostEqual(y, 58.0)
        tips = build_career_icons.star((48.0, 48.0), 10.0, 4.0).split(" ")
        self.assertEqual(len(tips), 10)
        self.assertEqual(tips[0], "48.0,38.0")

    def test_tile_keeps_colour_and_glyph(self) -> None:
        body = build_career_icons.tile("#123456", "<circle/>")
        self.assertIn('fill="#123456"', body)
        self.assertTrue(body.endswith("<circle/>"))
        self.assertIn("<svg", build_career_icons.document(body))

    def test_desk_tile_inks_the_glyph_and_sponsors_keep_their_plate(self) -> None:
        desk = build_career_icons.tile("#123456", '<circle fill="#fff"/>')
        self.assertIn(build_career_icons.DESK, desk)
        self.assertIn(f'fill="{build_career_icons.INK}"', desk)
        self.assertNotIn('rx=', desk.split("<circle")[0])
        plate = build_career_icons.tile("#123456", '<circle fill="#fff"/>', desk=False)
        self.assertNotIn(build_career_icons.DESK, plate)
        self.assertIn('fill="#fff"', plate)

    def test_main_prints_written_paths(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            self.assertEqual(build_career_icons.main(["tool", folder]), 0)
            self.assertTrue((Path(folder) / "act_drill.svg").exists())


if __name__ == "__main__":
    unittest.main()

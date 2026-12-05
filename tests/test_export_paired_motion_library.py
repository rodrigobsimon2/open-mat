import unittest

from tools.export_paired_motion_library import defense_variants


class DefenseVariantTests(unittest.TestCase):
    def test_block_and_reversal_of_playable_transitions_with_both_roles(self) -> None:
        routes = {"routes": [
            {"clip": "HA200_00", "kind": "T", "playable": True},
            {"clip": "HD201_00", "kind": "T", "playable": False},
            {"clip": "HJ250_00", "kind": "S", "playable": True},
        ]}
        curated = '"minor": {"clip": "HG200_00", "next": "GROUND_NORTHSOUTHNORMAL"}'
        leaves = {"H/A200/01A", "H/A200/01B", "H/A200/02A", "H/A200/02B", "H/D201/01A", "H/D201/01B",
                  "H/J250/01A", "H/J250/01B", "H/G200/02A", "H/G200/02B", "H/G200/01A"}
        self.assertEqual(defense_variants(routes, curated, leaves), ("HA200_01", "HA200_02", "HG200_02"))


if __name__ == "__main__":
    unittest.main()

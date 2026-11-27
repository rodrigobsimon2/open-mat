"""Paired original motion library export: leaf indexing, both roles, YATR events."""

from __future__ import annotations

import unittest
from unittest.mock import patch

from tools.export_paired_motion_library import (
    GUARD_ATTACK_CLIPS,
    GUARD_PULL_CLIPS,
    LEG_LOCK_CLIPS,
    LeafRef,
    SINGLE_LEG_CLIPS,
    export_clips,
    index_leaves,
    manifest_of,
    variant_of,
)
from tools.jboy_to_glb import JboyModel
from tools.yanm_decoder import YanmClip


class FakeYatrEvent:
    def __init__(self, kind: int, frame: int) -> None:
        self.kind, self.frame, self.a, self.b, self.c = kind, frame, 0, 0, 0


class PairedMotionLibraryTests(unittest.TestCase):
    def test_variant_names_follow_glb_convention(self) -> None:
        self.assertEqual(variant_of("H/A250/00A"), "HA250_00")
        self.assertEqual(variant_of("2/9700/00B"), "29700_00")
        with self.assertRaises(ValueError):
            variant_of("0001/00A")

    def test_index_keeps_only_paired_three_part_leaves(self) -> None:
        leaves = {
            "common_d.mpc": [
                {"path": "H/A250/00A", "offset": 4, "size": 8},
                {"path": "H/A250/00B", "offset": 12, "size": 8},
                {"path": "K/J021/00C", "offset": 20, "size": 8},
                {"path": "0001/00A", "offset": 28, "size": 8},
            ],
            "summary": 3,
        }
        index = index_leaves(leaves)
        self.assertEqual(sorted(index), ["HA250_00_A", "HA250_00_B"])
        self.assertEqual(index["HA250_00_B"], LeafRef("common_d.mpc", "H/A250/00B", 12, 8))

    def test_export_reads_both_roles_and_events(self) -> None:
        index = {
            "LA000_00_A": LeafRef("common_h.mpc", "L/A000/00A", 0, 4),
            "LA000_00_B": LeafRef("common_h.mpc", "L/A000/00B", 4, 4),
        }
        reads: list[str] = []

        def read_mpc(name: str) -> bytes:
            reads.append(name)
            return b"AAAABBBB"

        with patch("tools.export_paired_motion_library.split_chunks", return_value={"YANM": b"y", "YATR": b"t"}), \
                patch("tools.export_paired_motion_library.decode_yanm", return_value=YanmClip(0, 120, ())), \
                patch("tools.export_paired_motion_library.parse_yatr", return_value=[FakeYatrEvent(0, 0), FakeYatrEvent(1, 100)]), \
                patch("tools.export_paired_motion_library.asdict", side_effect=lambda e: {"kind": e.kind, "frame": e.frame}):
            motion = export_clips(("LA000_00",), index, read_mpc, JboyModel((), (), ()))
        names = [clip["name"] for clip in motion["clips"]]
        self.assertEqual(names, ["LA000_00_A", "LA000_00_B"])
        self.assertEqual(motion["clips"][0]["length"], 2.0)
        self.assertEqual(motion["clips"][1]["events"][1], {"kind": 1, "frame": 100})
        self.assertEqual(reads, ["common_h.mpc", "common_h.mpc"])
        manifest = manifest_of(motion, "leg_locks")
        self.assertNotIn("tracks", manifest["clips"][0])
        self.assertEqual(manifest["events"]["LA000_00_A"][0], {"kind": 0, "frame": 0})

    def test_missing_role_names_expected_source(self) -> None:
        with self.assertRaisesRegex(ValueError, "HA250_00_A"):
            export_clips(("HA250_00",), {}, lambda name: b"", JboyModel((), (), ()))

    def test_presets_cover_entry_hold_finish_and_release(self) -> None:
        for family in ("LA", "LP", "LQ", "LR"):
            for suffix in ("000", "020", "040", "060"):
                self.assertIn(f"{family}{suffix}_00", LEG_LOCK_CLIPS)
        self.assertIn("10302_00", GUARD_PULL_CLIPS)
        self.assertIn("HB226_00", GUARD_PULL_CLIPS)

    def test_guard_attacks_cover_armbar_family_and_bottom_entries(self) -> None:
        for clip in ("LH020_00", "LH040_00", "LH060_00", "LF060_00", "LS060_00", "HA262_00", "HA264_00"):
            self.assertIn(clip, GUARD_ATTACK_CLIPS)
        # CB800 (flying armbar) ships in the GLB; LS040 is absent from the technique graph.
        self.assertNotIn("CB800_00", GUARD_ATTACK_CLIPS)
        self.assertNotIn("LS040_00", GUARD_ATTACK_CLIPS)

    def test_single_leg_preset_has_entry_hold_finishes_and_body_lock(self) -> None:
        for clip in ("EL000_00", "EL010_00", "EL700_00", "63100_00", "63102_00", "EL402_00", "CD501_00", "CG010_00"):
            self.assertIn(clip, SINGLE_LEG_CLIPS)

    def test_solo_roles_export_only_track_a(self) -> None:
        index = {"AA700_00_A": LeafRef("common_1.mpc", "A/A700/00A", 0, 4)}
        with patch("tools.export_paired_motion_library.split_chunks", return_value={"YANM": b"y"}), \
                patch("tools.export_paired_motion_library.decode_yanm", return_value=YanmClip(0, 20, ())):
            motion = export_clips(("AA700_00",), index, lambda name: b"AAAA", JboyModel((), (), ()), ("A",))
        self.assertEqual([clip["name"] for clip in motion["clips"]], ["AA700_00_A"])

if __name__ == "__main__":
    unittest.main()

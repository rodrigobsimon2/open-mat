"""Unit tests for tools.grappling_catalog (pure no-gi BJJ catalog & DualSense map)."""

from __future__ import annotations

import struct
import unittest

from tools.grappling_catalog import (
    GrapplingCatalogError,
    build_catalog,
    build_dualsense_map,
    classify_grappling_edge,
    decode_reversal_window,
    decode_stamina_drain_rates,
)


def make_wdat_kind2(reversal_frames: int, clinch_pct: int, ground_pct: int) -> bytes:
    """Build a minimal 104-byte kind-2 wdat payload with reversal & stamina fields."""
    buf = bytearray(104)
    w28 = ((clinch_pct & 0x7F) << 9) | (ground_pct & 0x7F)
    struct.pack_into(">I", buf, 0x28, w28)
    signed7 = reversal_frames & 0x7F
    struct.pack_into(">I", buf, 0x60, signed7 << 25)
    return bytes(buf)


class TestGrapplingCatalog(unittest.TestCase):
    def test_decode_reversal_window_positive_and_negative_one(self) -> None:
        self.assertEqual(decode_reversal_window(make_wdat_kind2(18, 0, 0)), 18)
        self.assertEqual(decode_reversal_window(make_wdat_kind2(25, 0, 0)), 25)
        self.assertIsNone(decode_reversal_window(make_wdat_kind2(-1, 0, 0)))

    def test_decode_reversal_window_rejects_short_buffer(self) -> None:
        with self.assertRaises(GrapplingCatalogError):
            decode_reversal_window(b"\x00" * 16)

    def test_decode_stamina_drain_rates(self) -> None:
        raw = make_wdat_kind2(15, 25, 12)
        self.assertEqual(decode_stamina_drain_rates(raw), (0.25, 0.12))

    def test_classify_excludes_striking_and_classifies_grappling(self) -> None:
        self.assertIsNone(classify_grappling_edge("STRIKE", "NEUTRAL"))
        self.assertIsNone(classify_grappling_edge("GROUND_MOUNT_A", "DOWN_STRIKE"))
        self.assertEqual(classify_grappling_edge("NEUTRAL", "CLINCH_OVERUNDER_A"), "stand_to_clinch")
        self.assertEqual(classify_grappling_edge("CLINCH_OVERUNDER_A", "GROUND_SIDECTRL_A"), "takedown")
        self.assertEqual(classify_grappling_edge("GROUND_MOUNTCLINCH_A", "GROUND_MOUNT_A"), "posture_change")
        self.assertEqual(classify_grappling_edge("GROUND_MOUNT_A", "SUBMIT_LINEAR_ARMBAR_A"), "submission_linear")
        self.assertEqual(classify_grappling_edge("GROUND_OPENGUARD_A", "NEUTRAL"), "escape")

    def test_build_catalog_filters_kind1_and_attaches_metadata(self) -> None:
        states = {
            0: "NEUTRAL",
            108: "CLINCH_OVERUNDER_A",
            220: "GROUND_MOUNT_A",
            222: "GROUND_MOUNTCLINCH_A",
        }
        rows: list[dict[str, object]] = [
            {"technique": 1, "kind": 1, "motion": "S0001", "start_number": 0, "end_number_a": 0},
            {
                "technique": 2,
                "kind": 2,
                "motion": "G0100",
                "variant_used": "G0100_00",
                "start_number": 108,
                "end_number_a": 220,
                "inverts_role": True,
            },
        ]
        wdat = {(2, "G0100"): make_wdat_kind2(20, 30, 10)}
        result = build_catalog(rows, wdat, states)
        self.assertEqual(len(result), 1)
        tech = result[0]
        self.assertEqual(tech.category, "takedown")
        self.assertEqual(tech.reversal_window_frames, 20)
        self.assertEqual(tech.max_stamina_drain_clinch, 0.3)
        self.assertEqual(tech.max_stamina_drain_ground, 0.1)
        self.assertTrue(tech.inverts_role)

    def test_dualsense_map_contains_core_grappling_commands(self) -> None:
        cmd_ids = {b.cmd_id for b in build_dualsense_map()}
        self.assertTrue({1000, 2000, 1003, 1004, 1060, 1070}.issubset(cmd_ids))

    def test_hex_string_technique_keys_are_accepted(self) -> None:
        states = {108: "CLINCH_OVERUNDER_A", 220: "GROUND_MOUNT_A"}
        rows: list[dict[str, object]] = [
            {"technique": "a00400", "kind": 2, "motion": "G0100", "start_number": 108, "end_number_a": 220}
        ]
        wdat = {(0xA00400, "G0100"): make_wdat_kind2(16, 20, 5)}
        result = build_catalog(rows, wdat, states)
        self.assertEqual(len(result), 1)
        self.assertEqual(result[0].technique_key, 0xA00400)
        self.assertEqual(result[0].reversal_window_frames, 16)


if __name__ == "__main__":
    unittest.main()

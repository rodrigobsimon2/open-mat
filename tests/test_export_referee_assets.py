"""Unit tests for tools.export_referee_assets (synthetic refd)."""

from __future__ import annotations

import struct
import unittest

from tools.export_referee_assets import read_refd, state_codes


class TestRefereeAssets(unittest.TestCase):
    def test_reads_records_with_named_fields(self) -> None:
        fields = (350, 130, 280, 80) + (0,) * 12
        blob = struct.pack(">HH", 2, 0) + struct.pack(">4s16h", b"A00\0", *fields)
        blob += struct.pack(
            ">4s16h", b"A00\0", *((1,) * 16)
        )  # duplicate keeps the first
        records = read_refd(blob)
        self.assertEqual(list(records), ["A00"])
        self.assertEqual(records["A00"]["side_radius_cm"], 350)
        self.assertEqual(records["A00"]["orbit_clearance_cm"], 80)

    def test_rejects_truncated_table(self) -> None:
        with self.assertRaisesRegex(ValueError, "esperado"):
            read_refd(struct.pack(">HH", 3, 0) + bytes(36))

    def test_state_codes_strip_proc_and_role(self) -> None:
        names = {
            "0": "NEUTRAL",
            "200": "GROUND_OPENGUARD_A",
            "139": "PROC_CLINCH_BACK_B",
        }
        rows = [[0, "A00"], [200, "C05"], [139, "B33"], [5, ""]]
        self.assertEqual(
            state_codes(names, rows),
            {"NEUTRAL": "A00", "GROUND_OPENGUARD": "C05", "CLINCH_BACK": "B33"},
        )


if __name__ == "__main__":
    unittest.main()

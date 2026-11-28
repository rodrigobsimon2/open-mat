"""Unit tests for tools.export_caf_physique (synthetic table, no game bytes)."""

from __future__ import annotations

import struct
import unittest

from tools.export_caf_physique import (
    SLOT_BONES,
    TABLE_BYTES,
    build_document,
    parse_table,
)


def synthetic_table() -> bytes:
    values: list[float] = []
    for corner in range(4):
        for slot in range(27):
            values += [corner, slot, 0.5, 1.0, 1.0 + corner / 10, 1.0, 1.0]
    return struct.pack(f">{len(values)}f", *values)


class TestCafPhysique(unittest.TestCase):
    def test_slot_order_matches_ragdoll_list(self) -> None:
        self.assertEqual(len(SLOT_BONES), 27)
        self.assertEqual(SLOT_BONES[1], "Bip Pelvis")
        self.assertEqual(SLOT_BONES[14], "Bip Head")
        self.assertEqual(SLOT_BONES[19:21], ("Bip L Forearm", "Bip R Forearm"))

    def test_table_is_four_corners_of_27_slots(self) -> None:
        corners = parse_table(synthetic_table())
        self.assertEqual(len(corners), 4)
        self.assertEqual(len(corners[3]), 27)
        self.assertEqual(corners[2][5]["t"], [2.0, 5.0, 0.5])
        self.assertAlmostEqual(corners[3][0]["s"][1], 1.3, places=5)

    def test_rejects_wrong_size(self) -> None:
        with self.assertRaisesRegex(ValueError, str(TABLE_BYTES)):
            parse_table(b"\0" * 12)

    def test_document_keeps_original_ranges(self) -> None:
        document = build_document(synthetic_table())
        self.assertEqual(document["height_cm"], {"min": 165, "max": 228, "reference": 185})
        self.assertEqual(document["grid"], {"cells": 40, "step": 2.5})
        self.assertEqual(document["head_alignment_slot"], 14)


if __name__ == "__main__":
    unittest.main()

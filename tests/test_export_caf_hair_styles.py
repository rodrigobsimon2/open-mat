"""Unit tests for tools.export_caf_hair_styles (synthetic record, no game bytes)."""

from __future__ import annotations

import struct
import unittest

from tools.export_caf_hair_styles import SOURCE_RECORDS, hair_item, with_hair
from tools.export_caf_characters import FACE_RECORDS


def synthetic_record(hair: int, variant: int = 3) -> bytes:
    """A record with the hair item (category 3, slot 0) at rec + 8 + 4 * 9."""
    record = bytearray(8 + 4 * 18 * 3 + 64)
    struct.pack_into(">H", record, 8 + 4 * 9, hair)
    record[8 + 4 * 9 + 2] = variant
    struct.pack_into(">H", record, 8 + 4 * 15, 8001)  # trunks, left untouched
    return bytes(record)


class TestHairStyles(unittest.TestCase):
    def test_reads_the_hair_item(self) -> None:
        self.assertEqual(hair_item(synthetic_record(46)), 46)

    def test_replaces_only_the_hair_item(self) -> None:
        original = synthetic_record(46)
        swapped = with_hair(original, 9)
        self.assertEqual(hair_item(swapped), 9)
        self.assertEqual(swapped[8 + 4 * 9 + 2], 0)  # complete variant 00 (full scalp cap)
        self.assertEqual(struct.unpack_from(">H", swapped, 8 + 4 * 15)[0], 8001)
        self.assertEqual(
            swapped[: 8 + 4 * 9] + swapped[8 + 4 * 9 + 3 :],
            original[: 8 + 4 * 9] + original[8 + 4 * 9 + 3 :],
        )

    def test_sources_are_the_generic_records(self) -> None:
        self.assertEqual(SOURCE_RECORDS[: len(FACE_RECORDS)], FACE_RECORDS)
        self.assertEqual(len(set(SOURCE_RECORDS)), len(SOURCE_RECORDS))


if __name__ == "__main__":
    unittest.main()

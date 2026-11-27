"""Synthetic image holding the 65-record panel table at its fixed address."""

import struct
import unittest

from tools.position_names import (
    IMAGE_BASE,
    RECORD_COUNT,
    TABLE_ADDRESS,
    panel_positions,
    read_panel_table,
)


def make_image(records: list[tuple[int, int, int]]) -> bytes:
    image = bytearray(TABLE_ADDRESS - IMAGE_BASE + RECORD_COUNT * 16)
    for i, (number, tag, side) in enumerate(records):
        at = TABLE_ADDRESS - IMAGE_BASE + i * 16
        struct.pack_into(">h", image, at, number)
        image[at + 7] = tag
        struct.pack_into(">i", image, at + 8, side)
    return bytes(image)


def pptb(entries: list[tuple[int, bytes]]) -> bytes:
    body = b"".join(struct.pack(">I4s", n, c) for n, c in entries)
    return struct.pack(">HH", len(entries), 0) + body


class PositionNamesTest(unittest.TestCase):
    def setUp(self) -> None:
        records = [(220, 0x56, -1), (208, 0x51, 0)] + [(0, 0x15, -1)] * (RECORD_COUNT - 2)
        self.image = make_image(records)
        self.names = ["Mount_A", "HalfGuard_L_A"] + [f"n{i}" for i in range(RECORD_COUNT - 2)]

    def test_reads_number_side_and_tag(self) -> None:
        rows = read_panel_table(self.image, self.names)
        self.assertEqual(rows[0][:5], (0, "Mount_A", 220, -1, 0x56))
        self.assertEqual(rows[1][3], 0)

    def test_joins_pptb_code(self) -> None:
        rows = panel_positions(self.image, self.names, pptb([(220, b"I05"), (208, b"G05")]))
        self.assertEqual((rows[0].code, rows[1].code), ("I05", "G05"))
        self.assertIsNone(rows[2].code)

    def test_rejects_wrong_name_count(self) -> None:
        with self.assertRaisesRegex(ValueError, "expected 65 names"):
            read_panel_table(self.image, ["x"])


if __name__ == "__main__":
    unittest.main()

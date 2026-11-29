"""Unit tests for tools.caf_parts and tools.caf_skin (synthetic catalog/record)."""

from __future__ import annotations

import struct
import unittest

from tools.caf_parts import MESH_FILES, Catalog, record_slots, resolve
from tools.caf_skin import parse_regions, record_color


def catalog_blob() -> bytes:
    """15 category records; category 3 (hair) slot 0 -> mesh type 1 (ha), one item."""
    records = bytearray()
    items_at = 8 + 36 * 15
    for group in range(15):
        counts = (1, 0, 0) if group == 3 else (0, 0, 0)
        types = [b"\x01\x01\xff\xff" if group == 3 else b"\x00\xff\xff\xff", b"\x00\xff\xff\xff", b"\x00\xff\xff\xff"]
        offsets = (items_at - 8, 0, 0) if group == 3 else (0, 0, 0)
        records += struct.pack(">3I", *counts) + b"".join(types) + struct.pack(">3I", *offsets)
    item = struct.pack(">4H", 58, 1, 7, 58) + b"0058_short_stand".ljust(0x20, b"\0")
    return b"DATA" + struct.pack(">I", 0) + bytes(records) + item


def record_blob(colors: dict[int, int]) -> bytes:
    record = bytearray(22488)
    struct.pack_into(">H", record, 8 + 4 * (3 * 3 + 0), 58)  # hair item 58
    record[8 + 4 * (3 * 3) + 2] = 1  # variant 01
    for index, word in colors.items():
        struct.pack_into(">I", record, (0x60 + index) * 4, word)
    return bytes(record)


class TestCafParts(unittest.TestCase):
    def test_record_slots(self) -> None:
        self.assertEqual(record_slots(record_blob({}))[(3, 0)], (58, 1))

    def test_resolve_hair_path(self) -> None:
        parts = resolve(record_blob({}), Catalog(catalog_blob()))
        self.assertEqual(len(parts), 1)
        self.assertEqual(parts[0].directory, "model/mh0/00058/01/")
        self.assertEqual(parts[0].stem, "ha")
        self.assertEqual(parts[0].item.texture, 7)

    def test_mesh_tables(self) -> None:
        self.assertEqual(len(MESH_FILES), 25)
        self.assertEqual(MESH_FILES[19], "rg")  # rash guard


class TestCafSkin(unittest.TestCase):
    def test_hsv_colour_unpacking(self) -> None:
        # hue 42 (s32 >> 22), sat 66 (rotl 10 top byte), val 47 (rotl 18 top byte)
        word = (42 << 22) | (66 << 14) | (47 << 6)
        h, s, v = record_color(record_blob({2: word}), 2)
        self.assertEqual(h, 42.0)
        self.assertAlmostEqual(s, 0.66)
        self.assertAlmostEqual(v, 0.47)

    def test_region_layers(self) -> None:
        values = [64, 32, 10, 20] + [0, 0, (9 << 8), 0, 16, 8, 1, 2] + [0, 0, 0xFF00, 0, 0, 0, 0, 0] * 10
        blob = b"face".ljust(16, b"\0") + struct.pack(">96H", *(values + [0] * (96 - len(values))))
        region = parse_regions(blob)[0]
        self.assertEqual((region["w"], region["h"], region["x"], region["y"]), (64, 32, 10, 20))
        self.assertEqual(region["layers"], [{"slot": 9, "w": 16, "h": 8, "x": 1, "y": 2}])


if __name__ == "__main__":
    unittest.main()

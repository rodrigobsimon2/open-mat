"""Unit tests for tools.ytx_reader and tools.export_caf_archetypes (synthetic data)."""

from __future__ import annotations

import struct
import unittest

from tools.export_caf_archetypes import build_document, clean, parse_moves, parse_templates
from tools.ytx_reader import read_ytx


def synthetic_ytx(texts: dict[int, str]) -> bytes:
    table = b""
    strings = b""
    string_base = 0x28 + 12 + 8 * len(texts) - 0x20
    for key, text in texts.items():
        table += struct.pack(">II", key, string_base + len(strings))
        strings += text.encode("utf-16-be") + b"\0\0"
    head = b"DUMY" + struct.pack(">I", 16) + b"\0" * 16 + b"POF0" + struct.pack(">I", 0)
    banks = struct.pack(">II", 1, 8) + struct.pack(">III", 0xABC, len(texts), 0x28 + 12 - 0x20)
    return head + banks + table + strings


def move_record(move_id: int, name: int, group: int, category: int, flags: int) -> bytes:
    return (
        struct.pack(">I4I", move_id, name, 0x22, 0, 0)
        + struct.pack(">H3H", 0, 100, 200, 300)
        + struct.pack(">5H", 0, group, category, 0xFFFF, flags)
        + struct.pack(">HHH", 0xFFFF, move_id, move_id)
    )


def careermove(records: list[bytes]) -> bytes:
    # Real header: "Move", u32 0, u32 0x4600, u32 count, u32 0 (0x14 bytes).
    return b"Move" + struct.pack(">IIII", 0, 0x4600, len(records), 0) + b"".join(records)


def tectemp(name: int, levels: dict[int, int]) -> bytes:
    ids = list(levels) + [0] * (128 - len(levels))
    lv = list(levels.values()) + [0] * (128 - len(levels))
    body = struct.pack(">II", name, len(levels)) + struct.pack(">128H", *ids) + struct.pack(
        ">128H", *lv
    )
    return b"DATA" + b"\0" * 0x14 + body


class TestYtx(unittest.TestCase):
    def test_reads_hash_to_text(self) -> None:
        texts = read_ytx(synthetic_ytx({0x11: "Armbar", 0x22: "Mount, Top"}))
        self.assertEqual(texts, {0x11: "Armbar", 0x22: "Mount, Top"})

    def test_rejects_other_files(self) -> None:
        with self.assertRaises(ValueError):
            read_ytx(b"\0" * 64)


class TestCafTechniques(unittest.TestCase):
    TEXTS = {0x11: "Direct Catch to Armbar", 0x12: "Hook", 0x13: "JUDO", 0x22: "Mount, Top"}

    def test_record_layout(self) -> None:
        moves = parse_moves(careermove([move_record(7, 0x11, 11, 308, 0x201)]), self.TEXTS)
        self.assertEqual(moves[0]["costs"], [100, 200, 300])
        self.assertEqual((moves[0]["group"], moves[0]["family"]), (11, "top"))
        self.assertTrue(moves[0]["editable"])
        self.assertEqual(moves[0]["position"], "Mount, Top")

    def test_keeps_grappling_and_grappling_styles_only(self) -> None:
        moves = careermove(
            [move_record(7, 0x11, 11, 308, 0x201), move_record(8, 0x12, 7, 308, 0x201)]
        )
        document = build_document(moves, tectemp(0x13, {7: 3, 8: 2}), self.TEXTS)
        self.assertEqual([t["id"] for t in document["techniques"]], [7])
        self.assertEqual(document["styles"], {"JUDO": {"7": 3}})

    def test_templates_and_markup(self) -> None:
        templates = parse_templates(tectemp(0x13, {7: 2}), self.TEXTS)
        self.assertEqual(templates[0], {"name": "JUDO", "levels": {"7": 2}})
        self.assertEqual(clean("Transition to Mount<#POS_CHANGE_L>, Top"), "Transition to Mount, Top")


if __name__ == "__main__":
    unittest.main()

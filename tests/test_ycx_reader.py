"""Unit tests for tools.ycx_reader (.pac, YZLI, bone_hash, and YCX colliders)."""

from __future__ import annotations

import struct
import unittest
import zlib

from tools.ycx_reader import (
    CORE_BONE_HASHES,
    YcxFormatError,
    bone_hash,
    decompress_yzli,
    extract_pac_entry,
    parse_pac,
    parse_ycx,
)


def make_ycx_record(
    bhash: int,
    group_id: int,
    shape_id: int,
    pos: tuple[float, float, float],
    rot: tuple[float, float, float, float],
    size: tuple[float, float, float],
) -> bytes:
    header = struct.pack(">4I", bhash, group_id, 0, shape_id)
    body = struct.pack(">12f", pos[0], pos[1], pos[2], 0.0, rot[0], rot[1], rot[2], rot[3], size[0], size[1], size[2], 0.0)
    return header + body


class TestYcxReader(unittest.TestCase):
    def test_bone_hash_matches_verified_game_hashes(self) -> None:
        self.assertEqual(bone_hash("Bip"), 0x0010B4F0)
        self.assertEqual(bone_hash("Bip Pelvis"), 0x347D3654)
        self.assertEqual(bone_hash("Bip Head"), 0x099CD766)
        self.assertEqual(bone_hash("Bip L Hand"), 0x60F8F527)
        self.assertEqual(bone_hash("Bip R Hand"), 0x60F8F5D7)
        self.assertEqual(CORE_BONE_HASHES[0x099CD766], "Bip Head")

    def test_parse_ycx_and_convert_to_godot_meters(self) -> None:
        wall = make_ycx_record(0, 0, 1, (0.0, -100.0, 463.0), (0.707, 0.0, 0.0, 0.707), (420.0, 20.0, 200.0))
        head = make_ycx_record(bone_hash("Bip Head"), 5, 0, (8.34, -0.04, 2.86), (0.0, 0.0, 0.0, 1.0), (8.87, 0.0, 0.0))
        blob = struct.pack(">4I", 2, 0, 0, 0) + wall + head
        colliders = parse_ycx(blob)
        self.assertEqual(len(colliders), 2)
        self.assertEqual(colliders[0].shape, "box")
        self.assertEqual(colliders[1].bone_name, "Bip Head")
        godot_wall = colliders[0].to_godot_meters()
        self.assertEqual(godot_wall["position_m"], [0.0, 1.0, 4.63])
        self.assertEqual(godot_wall["size_m"], [4.2, 0.2, 2.0])

    def test_parse_pac_and_extract(self) -> None:
        payload = b"HELLO_YCX"
        header = struct.pack(">4I", 1, 0x10000, 0, 16)
        entry = b"test".ljust(16, b"\x00") + b"ycx\x00" + struct.pack(">3I", len(payload), 48, 0)
        blob = header + entry + payload
        self.assertEqual(len(parse_pac(blob)), 1)
        self.assertEqual(extract_pac_entry(blob, "test.ycx"), payload)

    def test_decompress_yzli_valid_and_bad_magic(self) -> None:
        raw = b"JBOY" + b"\x01\x02\x03\x04" * 8
        yzli = b"YZLI" + struct.pack("<I", len(raw)) + b"temp\x00\x00\x00\x00" + zlib.compress(raw)
        self.assertEqual(decompress_yzli(yzli), raw)
        with self.assertRaises(YcxFormatError):
            decompress_yzli(b"BAD!" + yzli[4:])


if __name__ == "__main__":
    unittest.main()

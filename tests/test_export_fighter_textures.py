"""Unit tests for tools.export_fighter_textures and the XMem LZX frame decoder."""

from __future__ import annotations

import struct
import tempfile
import unittest
import zlib
from pathlib import Path

from tools.export_fighter_textures import (
    normal_from_dxt5nm,
    rgb_of,
    roughness_from_specular,
    write_png,
)
from tools.lzx_texture import decode_xmem_packet


class TestFighterTextures(unittest.TestCase):
    def test_rgb_drops_alpha(self) -> None:
        self.assertEqual(rgb_of(bytes([1, 2, 3, 4, 5, 6, 7, 8])), bytes([1, 2, 3, 5, 6, 7]))

    def test_specular_lowers_roughness(self) -> None:
        dull, shiny = roughness_from_specular(bytes([0, 0, 0, 0, 0, 0, 0, 255]))
        self.assertGreater(dull, shiny)
        self.assertEqual(dull, round(255 * 0.92))

    def test_flat_normal_points_out(self) -> None:
        # X (alpha) and Y (green) at the unsigned midpoint -> +Z.
        texel = normal_from_dxt5nm(bytes([0, 128, 0, 128]))
        self.assertEqual(texel[2], 255)
        self.assertAlmostEqual(texel[0], 128, delta=1)

    def test_green_is_flipped_to_opengl(self) -> None:
        up = normal_from_dxt5nm(bytes([0, 255, 0, 128]))
        self.assertLess(up[1], 10)

    def test_png_roundtrip_header(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "a.png"
            write_png(path, 2, 1, bytes([255, 0, 0, 0, 255, 0]), 3)
            data = path.read_bytes()
            self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
            self.assertEqual(struct.unpack(">II", data[16:24]), (2, 1))
            idat = data.index(b"IDAT")
            size = struct.unpack(">I", data[idat - 4 : idat])[0]
            self.assertEqual(zlib.decompress(data[idat + 4 : idat + 4 + size]), b"\0" + bytes([255, 0, 0, 0, 255, 0]))


class TestXmemPacket(unittest.TestCase):
    def uncompressed_frame(self, payload: bytes) -> bytes:
        """LZX stream: header bit 0, block type 3 (raw), 24-bit size, R0..R2, data."""
        bits = "0" + "011" + format(len(payload), "024b")
        bits += "0" * (-len(bits) % 16)
        words = [int(bits[i : i + 16], 2) for i in range(0, len(bits), 16)]
        head = b"".join(struct.pack("<H", w) for w in words)
        return head + struct.pack("<3I", 1, 1, 1) + payload

    def test_ff_frame_then_terminator(self) -> None:
        payload = b"open mat"
        frame = self.uncompressed_frame(payload)
        packet = b"\xff" + struct.pack(">HH", len(payload), len(frame)) + frame + b"\0\0"
        self.assertEqual(decode_xmem_packet(packet), payload)


if __name__ == "__main__":
    unittest.main()

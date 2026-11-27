"""Original HUD conversion: tile addressing, endianness and nested provenance."""

from __future__ import annotations

import hashlib
import json
import struct
import tempfile
import unittest
from pathlib import Path

from tools.export_stamina_hud_assets import (
    XenosTexture,
    convert_texture,
    export_hud,
    linear_blocks,
    standard_dds,
    texture_header,
    tiled_block_offset,
)


def texture_blob(format_id: int = 20, endian: int = 1, tiled: bool = True) -> bytes:
    words = [0] * 13
    words[0] = int.from_bytes(b"360\0", "big")
    words[7] = 0x80000000 if tiled else 0
    words[8] = format_id | endian << 6
    words[9] = 127 | 127 << 13
    size = 8 if format_id == 18 else 16
    payload = bytearray(32768)
    for y in range(32):
        for x in range(32):
            at = tiled_block_offset(x, y, 32, size) if tiled else (y * 32 + x) * size
            block = struct.pack("<2I", x, y) * (size // 8)
            if endian == 1:
                block = bytes(
                    value
                    for n in range(0, size, 2)
                    for value in (block[n + 1], block[n])
                )
            payload[at : at + size] = block
    return struct.pack(">13I", *words) + payload


def pac(entries: dict[str, bytes]) -> bytes:
    offset = 16 + 32 * len(entries)
    records = []
    payloads = []
    for name, payload in entries.items():
        stem, extension = name.rsplit(".", 1)
        records.append(
            stem.encode().ljust(16, b"\0")
            + extension.encode().ljust(4, b"\0")
            + struct.pack(">3I", len(payload), offset, 0)
        )
        payloads.append(payload)
        offset += len(payload)
    return struct.pack(">4I", len(entries), 0x10000, 0, 16) + b"".join(
        records + payloads
    )


class StaminaHudAssetsTests(unittest.TestCase):
    def test_header_formats_and_errors(self) -> None:
        for format_id, fourcc in ((18, "DXT1"), (19, "DXT3"), (20, "DXT5")):
            header = texture_header(texture_blob(format_id))
            self.assertEqual(
                (header.width, header.height, header.fourcc), (128, 128, fourcc)
            )
        for blob in (b"bad", texture_blob(17), texture_blob(endian=2)):
            with self.assertRaises(ValueError):
                texture_header(blob)
        source = bytearray(texture_blob())
        struct.pack_into(">I", source, 36, 126 | 127 << 13)
        with self.assertRaisesRegex(ValueError, "multiples of four"):
            texture_header(source)

    def test_tile_known_addresses_and_unique_blocks(self) -> None:
        self.assertEqual(
            [tiled_block_offset(x, 0, 32, 16) for x in range(4)], [0, 32, 256, 288]
        )
        for size in (8, 16):
            offsets = [
                tiled_block_offset(x, y, 64, size) for y in range(64) for x in range(64)
            ]
            self.assertEqual(len(set(offsets)), 4096)
            self.assertTrue(all(offset % size == 0 for offset in offsets))
        for args in ((-1, 0, 32, 16), (0, 0, 0, 16), (0, 0, 32, 4)):
            with self.assertRaises(ValueError):
                tiled_block_offset(*args)

    def test_tiling_endian_and_dds(self) -> None:
        for format_id in (18, 20):
            for endian in (0, 1):
                for tiled in (False, True):
                    original = texture_blob(format_id, endian, tiled)
                    header = texture_header(original)
                    pixels = linear_blocks(original, header)
                    expected = b"".join(
                        struct.pack("<2I", x, y) * (header.block_bytes // 8)
                        for y in range(32)
                        for x in range(32)
                    )
                    self.assertEqual(pixels, expected)
                    dds = standard_dds(header, pixels)
                    self.assertEqual(convert_texture(original), dds)
                    self.assertEqual(dds[:4], b"DDS ")
                    self.assertEqual(dds[84:88], header.fourcc.encode())
                    self.assertEqual(struct.unpack_from("<2I", dds, 12), (128, 128))
        with self.assertRaisesRegex(ValueError, "texture block"):
            linear_blocks(b"\0" * 52, XenosTexture(4, 4, 16, "DXT5", 1, True))

    def test_nested_export_provenance(self) -> None:
        texture = texture_blob()
        outer = pac(
            {
                f"S_bar1_{side}.pac": pac(
                    {
                        f"S_bar1_{side}.tex": pac(
                            {f"S_bar1_{side}.dds": texture, "S_barSub.dds": texture}
                        )
                    }
                )
                for side in ("left", "right")
            }
        )
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            manifest = export_hud(outer, output)
            self.assertEqual(
                manifest["source_sha256"], hashlib.sha256(outer).hexdigest()
            )
            self.assertEqual(len(manifest["textures"]), 4)
            self.assertEqual(
                json.loads((output / "manifest.json").read_text()), manifest
            )
            for entry in manifest["textures"]:
                self.assertEqual(
                    hashlib.sha256((output / entry["file"]).read_bytes()).hexdigest(),
                    entry["dds_sha256"],
                )

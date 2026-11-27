"""Original compressed-eye regression plus independently constructed LZX blocks."""

from __future__ import annotations

import hashlib
import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools.export_fighter_eye_assets import (
    Bc1Planes,
    bc1_palette,
    decode_component,
    decode_mct2,
    decode_mip,
    export_eye,
    recompose_mips,
    rgb565,
    rgba_dds_header,
    main,
    complete_runtime_mips,
    half_rgba,
)
from tools.lzx_texture import LzxBits, LzxHuffman, TextureLzxDecoder, read_lengths

FIXTURE = Path(__file__).parent / "fixtures/original_eye.mct2"


def raw_lzx(payload: bytes) -> bytes:
    bits = "0" + "011" + f"{len(payload):024b}"
    bits = bits.ljust((len(bits) + 15) // 16 * 16, "0")
    header = b"".join(
        int(bits[i : i + 16], 2).to_bytes(2, "little") for i in range(0, len(bits), 16)
    )
    return (
        header
        + struct.pack("<3I", 1, 1, 1)
        + payload
        + (b"\0" if len(payload) & 1 else b"")
    )


class FakeBits(LzxBits):
    def __init__(self, values: list[int]) -> None:
        super().__init__(b"")
        self.values = iter(values)

    def read(self, count: int) -> int:
        return next(self.values)


class EyeTextureTests(unittest.TestCase):
    def test_runtime_tail_preserves_original_levels(self) -> None:
        original = decode_mct2(FIXTURE.read_bytes())
        runtime = complete_runtime_mips(original)
        self.assertEqual(runtime[128 : len(original)], original[128:])
        self.assertEqual(struct.unpack_from("<I", runtime, 28)[0], 8)
        self.assertEqual(len(runtime), 87508)
        self.assertEqual(
            half_rgba(bytes([20, 40, 60, 80]) * 4, 2, 2), bytes([20, 40, 60, 80])
        )
        self.assertEqual(
            half_rgba(bytes([20, 40, 60, 80]) * 2, 1, 2), bytes([20, 40, 60, 80])
        )
        with self.assertRaises(ValueError):
            half_rgba(b"", 2, 2)

    def test_original_eye_regression_and_complete_mip_chain(self) -> None:
        source = FIXTURE.read_bytes()
        self.assertEqual(
            hashlib.sha256(source).hexdigest(),
            "a028988e7e2062e872402a88ca1118300abf6ac2d94978b7f2f074bb1c881cee",
        )
        dds = decode_mct2(source)
        self.assertEqual(
            hashlib.sha256(dds).hexdigest(),
            "22607971c82a29f19122a3d89a9b2ce192bd5e9aee3b5e87da01ef50b1bb031a",
        )
        self.assertEqual(len(dds), 87168)
        self.assertEqual(struct.unpack_from("<I", dds, 28)[0], 4)
        center = 128 + (64 * 128 + 64) * 4
        self.assertLess(max(dds[center : center + 3]), 10)
        self.assertGreater(max(dds[128:131]), 40)

    def test_word_bits_and_raw_alignment(self) -> None:
        bits = LzxBits(b"\x34\x12hello")
        self.assertEqual(bits.read(8), 0x12)
        self.assertEqual(bits.read(8), 0x34)
        self.assertEqual(bits.raw(5), b"hello")
        with self.assertRaises(ValueError):
            bits.read(1)
        with self.assertRaises(ValueError):
            LzxBits(b"").raw(2)

    def test_raw_lzx_packets_and_window_validation(self) -> None:
        self.assertEqual(
            TextureLzxDecoder().decode(raw_lzx(b"Original eye"), 12), b"Original eye"
        )
        self.assertEqual(TextureLzxDecoder().decode(raw_lzx(b"odd"), 3), b"odd")
        for size in [0, -1, 32769]:
            with self.assertRaises(ValueError):
                TextureLzxDecoder().decode(b"\0" * 8, size)
        with self.assertRaises(ValueError):
            TextureLzxDecoder(14)
        with self.assertRaises(ValueError):
            TextureLzxDecoder().decode(b"\0\x80", 10)

    def test_huffman_canonical_and_invalid_code(self) -> None:
        tree = LzxHuffman([1, 2, 2])
        self.assertEqual(tree.symbol(FakeBits([0])), 0)
        self.assertEqual(tree.symbol(FakeBits([1, 0])), 1)
        self.assertEqual(tree.symbol(FakeBits([1, 1])), 2)
        with self.assertRaises(ValueError):
            LzxHuffman([1, 1, 1])
        with self.assertRaises(ValueError):
            LzxHuffman([]).symbol(FakeBits([]))

    def test_read_lengths_delta_run_and_bounds(self) -> None:
        lengths = [0] * 4
        with patch.object(LzxHuffman, "symbol", side_effect=[17]):
            read_lengths(FakeBits([0] * 20 + [0]), lengths, 0, 4)
        self.assertEqual(lengths, [0] * 4)
        with patch.object(LzxHuffman, "symbol", side_effect=[19, 16]):
            read_lengths(FakeBits([0] * 20 + [0]), lengths, 0, 4)
        self.assertEqual(lengths, [1] * 4)
        with patch.object(LzxHuffman, "symbol", side_effect=[18]):
            with self.assertRaises(ValueError):
                read_lengths(FakeBits([0] * 20 + [0]), lengths, 0, 4)

    def test_repeat_and_aligned_offsets(self) -> None:
        decoder = TextureLzxDecoder()
        recent = [7, 9, 11]
        self.assertEqual(decoder._offset(FakeBits([]), 1, None, recent), 9)
        self.assertEqual(recent, [9, 7, 11])
        self.assertEqual(decoder._offset(FakeBits([]), 2, None, recent), 11)
        self.assertEqual(decoder._offset(FakeBits([]), 0, None, recent), 11)
        self.assertEqual(decoder._offset(FakeBits([1]), 4, None, recent), 3)
        self.assertEqual(
            decoder._offset(FakeBits([0, 0]), 8, LzxHuffman([1]), recent),
            decoder.bases[8] - 2,
        )

    def test_verbatim_literal_block(self) -> None:
        def lengths(_bits: LzxBits, target: list[int], first: int, end: int) -> None:
            if first == 0 and end == 256:
                target[65] = 1

        out = bytearray()
        with patch("tools.lzx_texture.read_lengths", side_effect=lengths):
            TextureLzxDecoder()._block(
                FakeBits([0]), out, 1, 1, [0] * 560, [0] * 249, [1] * 3
            )
        self.assertEqual(out, b"A")
        with self.assertRaises(ValueError):
            TextureLzxDecoder()._block(FakeBits([]), out, 0, 1, [], [], [])

    def test_bc1_palette_and_green_alpha_recomposition(self) -> None:
        self.assertEqual(rgb565(0xFFFF), (255, 255, 255))
        self.assertEqual(bc1_palette(struct.pack("<2H", 0, 0xFFFF))[3], (0, 0, 0))
        color = Bc1Planes(struct.pack("<2H", 0xF800, 0), b"\0" * 4)
        alpha = Bc1Planes(struct.pack("<2H", 0x7E0, 0), b"\0" * 4)
        pixels = decode_mip(4, 4, 0, color, alpha)
        self.assertEqual(pixels, bytes((255, 0, 0, 255)) * 16)
        dds = recompose_mips(4, 4, 1, color, alpha)
        self.assertEqual(len(dds), 192)
        self.assertEqual(rgba_dds_header(4, 4, 1)[:4], b"DDS ")
        with self.assertRaises(ValueError):
            recompose_mips(8, 8, 1, color, alpha)

    def test_invalid_component_and_mct2_ranges(self) -> None:
        for malformed in [b"", b"DDS " + b"\0" * 160]:
            with self.assertRaises(ValueError):
                decode_mct2(malformed)
        source = bytearray(FIXTURE.read_bytes())
        struct.pack_into(">I", source, 8, len(source) + 1)
        with self.assertRaises(ValueError):
            decode_mct2(bytes(source))
        with self.assertRaises(ValueError):
            decode_component(b"bad", TextureLzxDecoder())

    def test_export_provenance_and_cli(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder) / "eye.dds"
            original = Path(folder) / "evidence/original.dds"
            report = export_eye(FIXTURE.read_bytes(), target, original)
            self.assertEqual(len(target.read_bytes()), 87508)
            self.assertEqual(
                target.read_bytes(), target.with_name("eye_runtime.dds").read_bytes()
            )
            self.assertEqual(original.read_bytes(), decode_mct2(FIXTURE.read_bytes()))
            self.assertEqual(
                hashlib.sha256(target.read_bytes()).hexdigest(), report["output_sha256"]
            )
            self.assertFalse(report["generated_artwork"])
            self.assertEqual(report["format"], "RGBA8 DDS, 128x128, 4 original + derived mip levels")
            lash = export_eye(FIXTURE.read_bytes(), Path(folder) / "lash.dds", original, "001_eyelash.dds")
            self.assertTrue(lash["source"].endswith("all.tex/001_eyelash.dds"))
            self.assertEqual(
                json.loads(target.with_suffix(".json").read_text()), report
            )
            with patch("sys.argv", ["export_eye", "--help"]):
                with self.assertRaises(SystemExit) as result:
                    main()
            self.assertEqual(result.exception.code, 0)

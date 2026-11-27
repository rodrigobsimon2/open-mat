"""Synthetic format checks; no copyrighted game bytes are needed."""

import struct
import subprocess
import sys
import json
import tempfile
from pathlib import Path
import unittest

from tools.xex_image import (
    ImageLayout,
    ImageSection,
    OpenSslDecryptor,
    RETAIL_KEY,
    build_carrier,
    decode_xex,
    elf_header,
    expand_blocks,
    optional_headers,
    parse_image,
    parse_section,
    read_u32,
    require_slice,
)


class FakeAesDecryptor:
    def __init__(self) -> None:
        self.keys: list[bytes] = []

    def decrypt(self, ciphertext: bytes, key: bytes) -> bytes:
        self.keys.append(key)
        return b"s" * 16 if len(self.keys) == 1 else ciphertext


class FakeRetailXex:
    @staticmethod
    def make_image() -> bytearray:
        """Build a miniature memory image; e.g. FakeRetailXex.make_image()."""
        image = bytearray(512)
        image[:2] = b"MZ"
        struct.pack_into("<I", image, 60, 64)
        image[64:68] = b"PE\0\0"
        struct.pack_into("<HH", image, 68, 0x1F2, 1)
        struct.pack_into("<H", image, 84, 96)
        struct.pack_into("<I", image, 104, 0x100)
        struct.pack_into("<I", image, 116, 0x82000000)
        image[184:192] = b".text\0\0\0"
        struct.pack_into("<II", image, 192, 16, 256)
        struct.pack_into("<I", image, 220, 0x60000020)
        return image

    @staticmethod
    def encrypt(payload: bytes, key: bytes) -> bytes:
        """Produce deterministic fixture blocks; e.g. encrypt(image, session_key)."""
        return subprocess.run(
            [
                "openssl",
                "enc",
                "-e",
                "-aes-128-cbc",
                "-K",
                key.hex(),
                "-iv",
                "00" * 16,
                "-nopad",
            ],
            input=payload,
            capture_output=True,
            check=True,
        ).stdout

    @classmethod
    def make_xex(cls) -> bytes:
        """Create a real encrypted fixture; e.g. FakeRetailXex.make_xex()."""
        header = bytearray(512)
        header[:4] = b"XEX2"
        struct.pack_into(">IIII", header, 8, 512, 0, 64, 1)
        struct.pack_into(">II", header, 24, 0x3FF, 432)
        struct.pack_into(">IHHII", header, 432, 16, 1, 1, 512, 0)
        header[400:416] = cls.encrypt(b"s" * 16, RETAIL_KEY)
        return bytes(header) + cls.encrypt(bytes(cls.make_image()), b"s" * 16)


class XexImageTests(unittest.TestCase):
    def test_checked_slice_and_integer_endianness(self) -> None:
        self.assertEqual(require_slice(b"abcd", 1, 2), b"bc")
        self.assertEqual(read_u32(b"\0\0\0\x02", 0), 2)
        self.assertEqual(read_u32(b"\x02\0\0\0", 0, "<"), 2)
        with self.assertRaisesRegex(ValueError, "expected within 4"):
            require_slice(b"abcd", 3, 2)

    def test_basic_zero_runs_preserve_source_order(self) -> None:
        self.assertEqual(expand_blocks(b"abcd", ((2, 3), (2, 1))), b"ab\0\0\0cd\0")
        with self.assertRaisesRegex(ValueError, "consumed 2"):
            expand_blocks(b"abcd", ((2, 0),))

    def test_xex_decodes_session_key_before_payload(self) -> None:
        header = bytearray(512)
        header[:4] = b"XEX2"
        struct.pack_into(">IIII", header, 8, 512, 0, 64, 1)
        struct.pack_into(">II", header, 24, 0x3FF, 400)
        struct.pack_into(">IHHII", header, 400, 16, 1, 1, 16, 4)
        cipher = FakeAesDecryptor()
        self.assertEqual(optional_headers(header), {0x3FF: 400})
        self.assertEqual(
            decode_xex(bytes(header) + b"A" * 16, cipher), b"A" * 16 + bytes(4)
        )
        self.assertEqual(cipher.keys, [RETAIL_KEY, b"s" * 16])
        struct.pack_into(">H", header, 406, 2)
        with self.assertRaisesRegex(ValueError, "expected .*1, 1"):
            decode_xex(bytes(header), FakeAesDecryptor())

    def test_rejects_bad_xex_magic(self) -> None:
        with self.assertRaisesRegex(ValueError, "expected XEX2"):
            optional_headers(bytes(24))

    def test_pe_memory_layout_and_xenon_machine(self) -> None:
        image = FakeRetailXex.make_image()
        section = parse_section(bytes(image), 184)
        self.assertEqual(section, ImageSection(".text", 256, 16, 0x60000020))
        self.assertEqual(
            parse_image(bytes(image)), ImageLayout(0x82000000, 0x82000100, (section,))
        )
        struct.pack_into("<H", image, 68, 0x14C)
        with self.assertRaisesRegex(ValueError, "expected Xenon"):
            parse_image(bytes(image))

    def test_carrier_copies_rva_not_pe_raw_offsets(self) -> None:
        image = b"RAW!" + bytes(252) + b"CODE"
        sections = (
            ImageSection(".text", 256, 4, 0x60000020),
            ImageSection(".reloc", 9000, 50, 0x42000040),
        )
        carrier, mappings = build_carrier(
            image, ImageLayout(0x82000000, 0x82000100, sections)
        )
        self.assertEqual(carrier[4096:], b"CODE")
        self.assertEqual(mappings[0]["address"], 0x82000100)
        self.assertEqual(len(mappings), 1)
        self.assertEqual(struct.unpack_from(">I", carrier, 52 + 24)[0], 5)
        self.assertEqual(struct.unpack_from(">I", carrier, 24)[0], 0x82000100)

    def test_carrier_header_table_cannot_overlap_payload(self) -> None:
        self.assertEqual(elf_header(0x1000, 1)[:7], b"\x7fELF\x01\x02\x01")
        with self.assertRaisesRegex(ValueError, "expected at most 126"):
            elf_header(0, 127)

    def test_cli_writes_consistent_derivatives_and_manifest(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            xex = Path(directory) / "fixture.xex"
            xex.write_bytes(FakeRetailXex.make_xex())
            subprocess.run([sys.executable, "tools/xex_image.py", str(xex)], check=True)
            image = xex.with_suffix(".memory.bin").read_bytes()
            carrier = xex.with_suffix(".analysis.elf").read_bytes()
            manifest = json.loads(xex.with_suffix(".mapping.json").read_text())
            self.assertEqual(image, bytes(FakeRetailXex.make_image()))
            self.assertEqual(carrier[4096:], image[256:272])
            self.assertEqual(manifest["entry"], 0x82000100)

    def test_openssl_decrypts_standard_aes_cbc_vector(self) -> None:
        # NIST SP 800-38A: adjust the first plaintext for the zero-IV interface.
        key = bytes.fromhex("2b7e151628aed2a6abf7158809cf4f3c")
        block = bytes.fromhex("7649abac8119b246cee98e9b12e9197d")
        expected = bytes(
            a ^ b
            for a, b in zip(
                bytes.fromhex("6bc1bee22e409f96e93d7e117393172a"), bytes(range(16))
            )
        )
        self.assertEqual(OpenSslDecryptor().decrypt(block, key), expected)


if __name__ == "__main__":
    unittest.main()

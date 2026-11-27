"""Exercise chain ordering, corruption detection and bounded tail reconstruction."""

import hashlib
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tools.xex_integrity import (
    check_digest,
    import_table_ranges,
    verify_image_chain,
    verify_import_chain,
)


class FakeSignedLayout:
    @staticmethod
    def build() -> tuple[bytearray, bytes]:
        """Create embedded hashes, without RSA signing; e.g. FakeSignedLayout.build()."""
        xex: bytearray = bytearray(1024)
        image: bytes = b"A" * 32768
        struct.pack_into(">4s5I", xex, 0, b"XEX2", 1, 1024, 0, 0x80, 1)
        struct.pack_into(">II", xex, 24, 0x103FF, 0x280)
        struct.pack_into(">II", xex, 0x80, 0x19C, 65536)
        struct.pack_into(">I", xex, 0x190, 0x82000000)
        struct.pack_into(">I", xex, 0x200, 1)
        descriptor: bytes = struct.pack(">I20s", 0x13, bytes(20))
        xex[0x204:0x21C] = descriptor
        xex[0x194:0x1A8] = hashlib.sha1(image + bytes(32768) + descriptor).digest()
        struct.pack_into(">III8sI", xex, 0x280, 64, 8, 1, b"xam.xex\0", 44)
        xex[0x1AC:0x1C0] = hashlib.sha1(xex[0x298:0x2C0]).digest()
        return xex, image


class XexIntegrityTests(unittest.TestCase):
    def test_second_page_uses_digest_from_previous_descriptor(self) -> None:
        xex, _ = FakeSignedLayout.build()
        image: bytes = b"A" * 65536 + b"B" * 32768
        final: bytes = struct.pack(">I20s", 0x13, bytes(20))
        second_hash: bytes = hashlib.sha1(image[65536:] + bytes(32768) + final).digest()
        first: bytes = struct.pack(">I20s", 0x13, second_hash)
        struct.pack_into(">II", xex, 0x80, 0x1B4, 131072)
        struct.pack_into(">I", xex, 0x200, 2)
        xex[0x204:0x234] = first + final
        xex[0x194:0x1A8] = hashlib.sha1(image[:65536] + first).digest()
        report = verify_image_chain(bytes(xex), image)
        self.assertEqual(len(report.checks), 2)
        self.assertTrue(all(check.matches for check in report.checks))
        self.assertEqual(report.checks[1].expected_sha1, second_hash.hex())

    def test_chains_match_and_explicit_padding_is_reported(self) -> None:
        xex, image = FakeSignedLayout.build()
        report = verify_image_chain(bytes(xex), image)
        self.assertEqual(report.zero_filled_tail, 32768)
        self.assertTrue(all(check.matches for check in report.checks))
        self.assertTrue(verify_import_chain(bytes(xex))[0].matches)
        self.assertEqual(import_table_ranges(bytes(xex)), ((0x294, 44),))

    def test_mutated_image_and_import_bytes_are_detected(self) -> None:
        xex, image = FakeSignedLayout.build()
        self.assertFalse(
            verify_image_chain(bytes(xex), b"B" + image[1:]).checks[0].matches
        )
        xex[0x2BF] ^= 1
        self.assertFalse(verify_import_chain(bytes(xex))[0].matches)

    def test_invalid_page_coverage_and_missing_pages_are_rejected(self) -> None:
        xex, image = FakeSignedLayout.build()
        with self.assertRaisesRegex(ValueError, "missing image tail 65536"):
            verify_image_chain(bytes(xex), b"")
        struct.pack_into(">I", xex, 0x204, 0x23)
        with self.assertRaisesRegex(ValueError, "page range"):
            verify_image_chain(bytes(xex), image)

    def test_metadata_bounds_and_tail_allocation_are_checked(self) -> None:
        xex, image = FakeSignedLayout.build()
        struct.pack_into(">I", xex, 0x200, 2)
        with self.assertRaisesRegex(ValueError, "security size/count"):
            verify_image_chain(bytes(xex), image)
        with self.assertRaisesRegex(ValueError, "zero tail 65536"):
            check_digest(0, bytes(20), b"", zero_tail=65536)

    def test_import_size_and_unconsumed_descriptor_are_rejected(self) -> None:
        xex, _ = FakeSignedLayout.build()
        struct.pack_into(">I", xex, 0x294, 1000)
        with self.assertRaisesRegex(ValueError, "import table size 1000"):
            verify_import_chain(bytes(xex))
        struct.pack_into(">I", xex, 0x294, 40)
        with self.assertRaisesRegex(ValueError, "import end"):
            verify_import_chain(bytes(xex))

    def test_cli_writes_report_and_returns_failure_for_corruption(self) -> None:
        xex, image = FakeSignedLayout.build()
        with tempfile.TemporaryDirectory() as directory:
            root: Path = Path(directory)
            (root / "game.xex").write_bytes(xex)
            (root / "image.bin").write_bytes(b"B" + image[1:])
            result = subprocess.run(
                [
                    sys.executable,
                    "-m",
                    "tools.xex_integrity",
                    str(root / "game.xex"),
                    str(root / "image.bin"),
                    str(root / "report.json"),
                ],
                capture_output=True,
                text=True,
            )
            self.assertEqual(result.returncode, 1, result.stderr)
            self.assertIn("Pages: 0/1; imports: 1/1", result.stdout)
            self.assertTrue((root / "report.json").is_file())

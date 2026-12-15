from pathlib import Path
import struct
import tempfile
import unittest

from tools.pe_checksum import checksum_offset, pe_checksum, stamp


def executable(stored: int = 0, tail: bytes = b"") -> bytes:
    """The smallest file with the headers the checksum needs: PE header at 0x40."""
    image = bytearray(0x40 + 4 + 20 + 64 + 4)
    image[:2] = b"MZ"
    struct.pack_into("<I", image, 0x3C, 0x40)
    image[0x40:0x44] = b"PE\0\0"
    struct.pack_into("<I", image, 0x40 + 88, stored)
    return bytes(image) + tail


class PeChecksumTest(unittest.TestCase):
    def test_sum_is_the_words_folded_plus_the_length(self):
        image = executable()
        words = struct.unpack(f"<{len(image) // 2}H", image)
        self.assertEqual(pe_checksum(image), sum(words) + len(image))

    def test_carry_is_folded_and_an_odd_byte_counts(self):
        base = pe_checksum(executable())
        # 0xFFFF is zero in this sum, and a lone last byte is a whole word.
        self.assertEqual(pe_checksum(executable(tail=b"\xff\xff")), base + 2)
        self.assertEqual(pe_checksum(executable(tail=b"\x05")), base + 5 + 1)

    def test_stored_value_does_not_change_the_result(self):
        self.assertEqual(pe_checksum(executable(stored=0x683EDF2)), pe_checksum(executable()))

    def test_stamp_corrects_only_the_field(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "game.exe"
            before = executable(stored=0x683EDF2, tail=b"code")
            path.write_bytes(before)
            value = stamp(path)
            after = path.read_bytes()
        offset = checksum_offset(after)
        self.assertEqual(struct.unpack_from("<I", after, offset)[0], value)
        self.assertEqual(value, pe_checksum(after))
        self.assertEqual(after[:offset] + after[offset + 4:], before[:offset] + before[offset + 4:])

    def test_other_files_are_refused(self):
        for image in [b"", b"PK\x03\x04" + bytes(100), b"MZ" + bytes(100)]:
            with self.assertRaises(ValueError):
                pe_checksum(image)


if __name__ == "__main__":
    unittest.main()

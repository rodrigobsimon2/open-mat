"""Synthetic wtbp packs: index + YZLI(zlib) + 24-byte ASCII rows."""

import struct
import unittest
import zlib

from tools.waza_table import WazaTableError, parse_rows, read_index, unwrap_yzli


def make_table(rows: list[bytes]) -> bytes:
    """Rows are 22 ASCII bytes; e.g. b"A00000??A0200000000010"."""
    return struct.pack(">I", len(rows)) + b"".join(r + b"\0\0" for r in rows)


def make_yzli(data: bytes) -> bytes:
    return b"YZLI" + struct.pack("<I", len(data)) + b"wazatbl0" + zlib.compress(data)


def make_pack(files: list[tuple[bytes, bytes]]) -> bytes:
    header_bytes = 0x10 + 32 * len(files)
    index, body = b"", b""
    for name, packed in files:
        offset = header_bytes + len(body)
        index += struct.pack(">16s4sIII", name, b"bin", len(packed), offset, 0)
        body += packed
    return struct.pack(">I", len(files)).ljust(0x10, b"\0") + index + body


class WazaTableTest(unittest.TestCase):
    def test_round_trip_rows(self) -> None:
        table = make_table([b"A00000??A0200000000010", b"A070d493????????D07040"])
        pack = make_pack([(b"wazatbl000", make_yzli(table))])
        ((name, offset, size),) = read_index(pack)
        rows = parse_rows(unwrap_yzli(pack[offset : offset + size]))
        self.assertEqual(name, "wazatbl000")
        self.assertEqual(rows[1].key, "A070d493")
        self.assertEqual(rows[1].field_b, "????????")
        self.assertEqual(rows[1].field_c, "D07040")

    def test_yzli_size_mismatch_is_reported(self) -> None:
        packed = b"YZLI" + struct.pack("<I", 99) + b"x" * 8 + zlib.compress(b"abc")
        with self.assertRaisesRegex(WazaTableError, "inflated 3 bytes, header says 99"):
            unwrap_yzli(packed)

    def test_row_count_mismatch_is_reported(self) -> None:
        with self.assertRaisesRegex(WazaTableError, "2 rows need 52 bytes, got 28"):
            parse_rows(struct.pack(">I", 2) + b"x" * 24)


if __name__ == "__main__":
    unittest.main()

"""Synthetic wdms/acms blobs: little-endian count, big-endian s16 records."""

import struct
import unittest

from tools.ms_table import MsTableError, read_records, record_count


def make_blob(rows: list[tuple[int, ...]], padding: int = 8) -> bytes:
    body = b"".join(struct.pack(">10h", *row) for row in rows)
    return struct.pack("<I", len(rows)) + body + bytes(padding)


class MsTableTest(unittest.TestCase):
    def test_reads_records_and_ignores_padding(self) -> None:
        rows = [(-1,) * 10, (5, 1, 600, 607, -1, -1, 0, -1, -1, -1)]
        self.assertEqual(read_records(make_blob(rows)), rows)

    def test_count_is_little_endian(self) -> None:
        self.assertEqual(record_count(make_blob([(0,) * 10] * 3)), 3)

    def test_rejects_count_past_end(self) -> None:
        blob = struct.pack("<I", 2) + bytes(20)
        with self.assertRaisesRegex(MsTableError, "count 2 needs 44 bytes"):
            read_records(blob)

    def test_rejects_short_blob(self) -> None:
        with self.assertRaisesRegex(MsTableError, "expected a 4-byte count"):
            record_count(b"\x01")


if __name__ == "__main__":
    unittest.main()

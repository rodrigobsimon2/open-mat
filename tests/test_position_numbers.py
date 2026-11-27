"""Synthetic pptb blobs: u16 count, then {u32 number, char[4] code}."""

import struct
import unittest

from tools.position_numbers import (
    PositionNumbersError,
    code_for_number,
    read_entries,
)


def make_pptb(entries: list[tuple[int, bytes]]) -> bytes:
    body = b"".join(struct.pack(">I4s", n, c) for n, c in entries)
    return struct.pack(">HH", len(entries), 0xE301) + body + bytes(12)


class PositionNumbersTest(unittest.TestCase):
    def test_reads_pairs_and_empty_codes(self) -> None:
        blob = make_pptb([(100, b"B04"), (101, b"B04"), (600, b"")])
        self.assertEqual(read_entries(blob), [(100, "B04"), (101, "B04"), (600, "")])

    def test_lookup_skips_empty_and_returns_first(self) -> None:
        entries = [(0, ""), (0, "A00"), (0, "N00")]
        self.assertEqual(code_for_number(entries, 0), "A00")
        self.assertIsNone(code_for_number(entries, 7))

    def test_rejects_count_past_end(self) -> None:
        blob = struct.pack(">HH", 3, 0) + bytes(8)
        with self.assertRaisesRegex(PositionNumbersError, "count 3 needs 28"):
            read_entries(blob)

    def test_rejects_short_blob(self) -> None:
        with self.assertRaisesRegex(PositionNumbersError, "expected a header"):
            read_entries(b"\x00")


if __name__ == "__main__":
    unittest.main()

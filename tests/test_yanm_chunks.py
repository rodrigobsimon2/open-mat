"""Synthetic chunk streams in the YANM/POF0/YATR layout."""

import struct
import unittest

from tools.yanm_chunks import ChunkFormatError, parse_yatr, split_chunks


def chunk(tag: bytes, payload: bytes) -> bytes:
    """Wrap a payload; e.g. chunk(b"POF0", b"B\\0\\0\\0")."""
    return struct.pack(">4sI", tag, len(payload)) + payload


def yatr(events: list[tuple[int, int, int, int, int]]) -> bytes:
    header = struct.pack(">4I", 0x100, len(events), 0x10, 0)
    rows = b"".join(
        struct.pack(">I3i", k << 24 | f, a, b, c) for k, f, a, b, c in events
    )
    return header + rows


class YanmChunksTest(unittest.TestCase):
    def test_split_chunks_stops_at_padding(self) -> None:
        blob = chunk(b"YANM", b"\1" * 8) + chunk(b"YATR", yatr([])) + b"\0" * 16
        self.assertEqual(sorted(split_chunks(blob)), ["YANM", "YATR"])

    def test_split_chunks_rejects_oversized_chunk(self) -> None:
        blob = struct.pack(">4sI", b"YANM", 64) + b"\0" * 8
        with self.assertRaisesRegex(ChunkFormatError, "size 64 exceeds"):
            split_chunks(blob)

    def test_parse_yatr_splits_kind_and_frame(self) -> None:
        events = parse_yatr(yatr([(0x34, 7, 0, 4, 6), (0xDF, 0x36, 21, 20, 0)]))
        self.assertEqual([(e.kind, e.frame) for e in events], [(0x34, 7), (0xDF, 0x36)])
        self.assertEqual(events[0].c, 6)

    def test_parse_yatr_rejects_truncated_table(self) -> None:
        payload = struct.pack(">4I", 0x100, 5, 0x10, 0)
        with self.assertRaisesRegex(ChunkFormatError, "count 5: needs 96 of 16"):
            parse_yatr(payload)


if __name__ == "__main__":
    unittest.main()

"""Synthetic posTbl/posMv blobs built with the layouts read by the game setters."""

import struct
import unittest

from tools.position_tables import (
    TableFormatError,
    decode_code,
    index_matches_moves,
    parse_pos_mv,
    parse_pos_tbl,
    unpack_key,
)


def pad(blob: bytes) -> bytes:
    """MPC leaves are padded to 32-byte units; e.g. pad(b"x") has 32 bytes."""
    return blob + b"\0" * (-len(blob) % 32)


def make_pos_tbl(codes: list[bytes]) -> bytes:
    header = struct.pack(">I", len(codes)).ljust(0x20, b"\0")
    return pad(
        header + b"".join(c.ljust(4, b"\0") + b"\x00\x0f\x00\x00" for c in codes)
    )


def make_pos_mv(
    side0: list[tuple[int, bytes]], side1: list[tuple[int, bytes]]
) -> bytes:
    def moves(side: list[tuple[int, bytes]]) -> bytes:
        return b"".join(struct.pack(">i4sii", k, c, 0, 1) for k, c in side)

    def index(side: list[tuple[int, bytes]]) -> list[tuple[bytes, int]]:
        codes = sorted({c for _, c in side})
        return [(c, sum(1 for _, x in side if x == c)) for c in codes]

    idx0, idx1 = index(side0), index(side1)
    counts = (len(side0), len(side1), len(idx0), len(idx1), 2, 0)
    header = struct.pack(">7I", 1, *counts).ljust(0x20, b"\0")
    body = moves(side0) + moves(side1)
    body += b"".join(struct.pack(">4si", c, n) for c, n in idx0 + idx1)
    return pad(header + body + struct.pack(">2I", 7, 9))


class PositionTablesTest(unittest.TestCase):
    def test_decode_code_stops_at_nul(self) -> None:
        self.assertEqual(decode_code(b"A02\0"), "A02")

    def test_pos_tbl_reads_count_and_codes(self) -> None:
        states = parse_pos_tbl(make_pos_tbl([b"A020", b"B061"]))
        self.assertEqual([s.code for s in states], ["A020", "B061"])
        self.assertEqual(states[0].tail_hex, "000f0000")

    def test_pos_tbl_rejects_count_beyond_blob(self) -> None:
        blob = struct.pack(">I", 99).ljust(0x40, b"\0")
        with self.assertRaisesRegex(TableFormatError, "needs 824 bytes, got 64"):
            parse_pos_tbl(blob)

    def test_pos_mv_splits_sides_and_words(self) -> None:
        blob = make_pos_mv(
            [(5, b"A02\0"), (6, b"A02\0"), (5, b"N01\0")], [(9, b"Z99\0")]
        )
        side0, side1 = parse_pos_mv(blob)
        self.assertEqual([m.code for m in side0.moves], ["A02", "A02", "N01"])
        self.assertEqual(side0.code_counts, {"A02": 2, "N01": 1})
        self.assertEqual(side0.words, [7, 9])
        self.assertEqual(side1.moves[0].key, 9)

    def test_unpack_key_inverts_game_packer(self) -> None:
        self.assertEqual(unpack_key(0x14128A), "AA141_00")
        self.assertEqual(unpack_key(0x1014128A), "AA141_01")

    def test_unpack_key_rejects_letter_out_of_base36(self) -> None:
        with self.assertRaisesRegex(TableFormatError, "letter field 63 > 35"):
            unpack_key(0x3F)

    def test_index_matches_moves_detects_mismatch(self) -> None:
        side0, _ = parse_pos_mv(make_pos_mv([(1, b"A02\0")], []))
        self.assertTrue(index_matches_moves(side0))
        side0.code_counts["A02"] = 3
        self.assertFalse(index_matches_moves(side0))


if __name__ == "__main__":
    unittest.main()

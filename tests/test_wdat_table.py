"""Synthetic wdat blobs: header, one internal node, two leaves, chained records."""

import struct
import unittest

from tools.wdat_table import WdatError, pack_key, read_records, tree_leaves


def record(key: int, nxt: int, kind: int, motion: bytes) -> bytes:
    size = {1: 156, 2: 104}[kind]
    head = struct.pack(">IiII8s", key, nxt, kind, 1, motion)
    return head.ljust(size, b"\0")


def make_wdat() -> bytes:
    """Root at 0x20 (internal, 2 children) -> leaves at 0x40 and 0x50."""
    data = record(0xA02030, 156, 1, b"00304") + record(0xA02031, -1, 2, b"AA220")
    data += record(0xA03000, -1, 2, b"AA141")
    base = 0x60
    tree = bytearray(base)
    struct.pack_into(">II", tree, 0, 0x20, base)
    struct.pack_into(">IIII", tree, 0x20, 1, 2, 0x38, 0x48)  # children at +8
    struct.pack_into(">III", tree, 0x40, 0, 0xA020, 0)
    struct.pack_into(">III", tree, 0x50, 0, 0xA030, 156 + 104)
    return bytes(tree) + data


class WdatTableTest(unittest.TestCase):
    def test_pack_key_matches_game_example(self) -> None:
        self.assertEqual(pack_key("A02030"), 0xA02030)

    def test_tree_leaves_visits_children_in_order(self) -> None:
        self.assertEqual(tree_leaves(make_wdat()), [(0xA020, 0), (0xA030, 260)])

    def test_read_records_follows_chains(self) -> None:
        records = read_records(make_wdat())
        self.assertEqual([r.motion for r in records], ["00304", "AA220", "AA141"])
        self.assertEqual([len(r.raw_hex) // 2 for r in records], [156, 104, 104])

    def test_unknown_kind_is_rejected(self) -> None:
        blob = bytearray(make_wdat())
        struct.pack_into(">I", blob, 0x60 + 8, 7)
        with self.assertRaisesRegex(WdatError, "kind 7, expected 1 or 2"):
            read_records(bytes(blob))


if __name__ == "__main__":
    unittest.main()

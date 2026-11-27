"""Synthetic ai.pac trees: 48-byte nodes, 40-byte conditions, level masks."""

import struct
import unittest

from tools.ai_tree import NODE, parse_conditions, parse_tree, pac_files, summarize
from tools.waza_table import WazaTableError


def make_tree(nodes: list[tuple[str, int, int]]) -> bytes:
    body = b"".join(NODE.pack(p.encode(), 0, w, m, b"\xff" * 8, 0) for p, w, m in nodes)
    return struct.pack(">I", len(nodes)) + body


def make_condition(node: int, sequence: int, op: int, source: int, value: int) -> bytes:
    record = struct.pack(">BBHIII", op, 2, 0, source, value, 0).ljust(32, b"\0")
    return record + struct.pack(">HB", node, sequence).ljust(8, b"\0")


class AiTreeTest(unittest.TestCase):
    def test_nodes_and_level_masks(self) -> None:
        nodes = parse_tree(make_tree([("50000", 0, 0x3F), ("50000_1", 100, 0x07), ("50000_2", 600, 0x03)]))
        self.assertEqual(nodes[1].path, "50000_1")
        self.assertEqual(nodes[1].depth, 1)
        self.assertFalse(nodes[1].enabled_at(2))
        self.assertTrue(nodes[1].enabled_at(3))
        self.assertTrue(nodes[2].enabled_at(4) and not nodes[2].enabled_at(3))
        summary = summarize(nodes)
        self.assertEqual(summary["weighted_leaves"], 2)
        self.assertEqual(summary["leaves_per_level"][0], 0)
        self.assertEqual(summary["leaves_per_level"][5], 2)

    def test_size_mismatch_is_reported(self) -> None:
        with self.assertRaisesRegex(WazaTableError, "needs 52 bytes, got 51"):
            parse_tree(make_tree([("50000", 0, 0x3F)])[:-1])

    def test_conditions_keep_node_link(self) -> None:
        data = b"\0" * 8 + make_condition(3, 1, 5, 0x18, 205) + make_condition(4, 0, 4, 0x23, 11)
        first, second = parse_conditions(data)
        self.assertEqual((first.node, first.sequence, first.op, first.source, first.value), (3, 1, 5, 0x18, 205))
        self.assertEqual(second.node, 4)

    def test_pac_index(self) -> None:
        tree = make_tree([("1", 100, 0x3F)])
        header = 0x10 + 32
        pack = struct.pack(">I", 1).ljust(0x10, b"\0") + struct.pack(">16s4sIII", b"GrdAction", b"bin", len(tree), header, 0) + tree
        self.assertEqual(pac_files(pack)["GrdAction"], tree)


if __name__ == "__main__":
    unittest.main()

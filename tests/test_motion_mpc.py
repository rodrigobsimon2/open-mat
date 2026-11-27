"""Synthetic motion containers using the 12-byte directory layout."""

import struct
import unittest

from tools.motion_mpc import MotionMpcError, list_leaves, motion_variants


def make_container(rows: list[tuple[int, int, bytes, int]], payload: bytes) -> bytes:
    """Build header + rows + payload; e.g. one root and one leaf."""
    directory = b"".join(struct.pack(">HH4sI", *row) for row in rows)
    payload_offset = 0x20 + len(directory)
    header = struct.pack(">4I", len(directory), 0, 0x20, payload_offset)
    return header.ljust(0x20, b"\0") + directory + payload


class MotionMpcTest(unittest.TestCase):
    def build_sample(self) -> bytes:
        rows = [
            (0, 1, b"root", 1),
            (0, 1, b"AA\0\0", 2),
            (0, 2, b"141\0", 3),
            (0xFF00, 1, b"00A\0", 0),
            (0xFF00, 2, b"01A\0", 32),
        ]
        return make_container(rows, b"\x11" * 96)

    def test_list_leaves_builds_paths_and_sizes(self) -> None:
        leaves = list_leaves(self.build_sample())
        self.assertEqual([x.path for x in leaves], ["AA/141/00A", "AA/141/01A"])
        self.assertEqual([x.size for x in leaves], [32, 64])

    def test_motion_variants_groups_by_id(self) -> None:
        variants = motion_variants(list_leaves(self.build_sample()))
        self.assertEqual(variants, {"AA141": {"00A", "01A"}})

    def test_leaf_beyond_blob_is_rejected(self) -> None:
        rows = [(0, 1, b"root", 1), (0xFF00, 9, b"00A\0", 0)]
        with self.assertRaisesRegex(MotionMpcError, "00A: .* exceeds"):
            list_leaves(make_container(rows, b"\0" * 32))

    def test_directory_cycle_is_rejected(self) -> None:
        rows = [(0, 1, b"root", 1), (0, 1, b"AA\0\0", 1)]
        with self.assertRaisesRegex(MotionMpcError, "out of order"):
            list_leaves(make_container(rows, b""))


if __name__ == "__main__":
    unittest.main()

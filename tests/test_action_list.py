"""Synthetic ActionListData blobs mirroring the observed alist header."""

import struct
import unittest

from tools.action_list import (
    ActionListError,
    ActionRecord,
    actions_for_position,
    read_actions,
)


def make_alist(records: list[tuple[str, int]]) -> bytes:
    payload = struct.pack(">I", len(records))
    payload += b"".join(t.encode() + struct.pack(">I", p) for t, p in records)
    header = bytearray(0x30)
    header[0x10:0x1E] = b"ActionListData"
    header[0x20:0x23] = b"bin"
    struct.pack_into(">II", header, 0x24, len(payload), 0x30)
    return bytes(header) + payload + bytes(12)


class ActionListTest(unittest.TestCase):
    def test_reads_records_and_splits_packed_word(self) -> None:
        packed = 5 * 1600 + 3 * 16 + 4
        records = read_actions(make_alist([("B06000000010", packed)]))
        self.assertEqual(records[0].action, "B06000000010")
        self.assertEqual(
            (records[0].group_a, records[0].group_b, records[0].flags), (5, 3, 4)
        )

    def test_position_filter_keeps_only_selectable_same_prefix(self) -> None:
        records = [
            ActionRecord("B06000000010", 4),
            ActionRecord("B06010000020", 1),
            ActionRecord("B07000000010", 4),
        ]
        found = actions_for_position(records, "B060")
        self.assertEqual([r.action for r in found], ["B06000000010"])

    def test_non_ascii_bytes_keep_twelve_positions(self) -> None:
        blob = bytearray(make_alist([("C070Xa000000", 0)]))
        blob[0x34 + 4] = 0x82
        record = read_actions(bytes(blob))[0]
        self.assertEqual((len(record.action), record.position), (12, "C070"))

    def test_rejects_missing_magic(self) -> None:
        with self.assertRaisesRegex(ActionListError, "missing"):
            read_actions(bytes(0x40))

    def test_rejects_count_that_disagrees_with_size(self) -> None:
        blob = bytearray(make_alist([("A00000000010", 0)]))
        struct.pack_into(">I", blob, 0x30, 2)
        with self.assertRaisesRegex(ActionListError, "count 2"):
            read_actions(bytes(blob))


if __name__ == "__main__":
    unittest.main()

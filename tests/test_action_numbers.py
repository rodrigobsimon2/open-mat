"""Synthetic jatb/acno blobs mirroring the observed layouts."""

import struct
import unittest

from tools.action_numbers import (
    ActionNumbersError,
    action_number,
    read_actions,
    read_jump_table,
)


def record(name: bytes, acms_index: int, number: int) -> bytes:
    body = bytearray(32)
    body[0:8] = name.ljust(8, b"\0")
    struct.pack_into(">H", body, 0x10, acms_index)
    struct.pack_into(">I", body, 0x18, number)
    return bytes(body)


def make_acno(groups: list[tuple[int, list[bytes]]]) -> bytes:
    directory_end = 0x10 + 12 * len(groups)
    directory, data = b"", b""
    for base, records in groups:
        directory += struct.pack(">3I", base, len(records), directory_end + len(data))
        data += b"".join(records)
    header = struct.pack(">4I", len(groups), 0x10, 0x22, directory_end + len(data))
    return header + directory + data


class ActionNumbersTest(unittest.TestCase):
    def test_jump_table_and_side_bit(self) -> None:
        blob = struct.pack(">I4I", 2, 20, 1, 21, 0x80000001)
        jumps = read_jump_table(blob)
        self.assertEqual(jumps, {20: 1, 21: 0x80000001})
        self.assertEqual(action_number(jumps[21]), 1)
        self.assertIsNone(action_number(0xFFFFFFFF))

    def test_groups_number_records_from_their_base(self) -> None:
        blob = make_acno([(0, [record(b"I020", 0, 0)]), (5, [record(b"AJ010", 1, 5), record(b"AJ011", 2, 6)])])
        actions = read_actions(blob)
        self.assertEqual(sorted(actions), [0, 5, 6])
        self.assertEqual((actions[6].name, actions[6].acms_index), ("AJ011", 2))

    def test_rejects_short_jump_table(self) -> None:
        with self.assertRaisesRegex(ActionNumbersError, "jatb count 3"):
            read_jump_table(struct.pack(">I", 3))

    def test_rejects_group_past_end(self) -> None:
        blob = bytearray(make_acno([(0, [record(b"A", 0, 0)])]))
        struct.pack_into(">I", blob, 0x10 + 4, 9)
        with self.assertRaisesRegex(ActionNumbersError, "group 0"):
            read_actions(bytes(blob))


if __name__ == "__main__":
    unittest.main()

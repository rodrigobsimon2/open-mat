"""Synthetic image with the {id, name pointer} table and its end marker."""

import struct
import unittest

from tools.state_names import (
    IMAGE_BASE,
    TABLE_ADDRESS,
    StateNamesError,
    base_state,
    read_states,
)

STRINGS_AT = 0x1000


def make_image(records: list[tuple[int, bytes]], terminate: bool = True) -> bytes:
    table_at = TABLE_ADDRESS - IMAGE_BASE
    image = bytearray(table_at + 8 * (len(records) + 1))
    cursor = STRINGS_AT
    for index, (state_id, name) in enumerate(records):
        image[cursor : cursor + len(name) + 1] = name + b"\0"
        struct.pack_into(">II", image, table_at + 8 * index, state_id, IMAGE_BASE + cursor)
        cursor += len(name) + 1
    if not terminate:
        return bytes(image[:-8])  # image ends right after the last record
    struct.pack_into(">II", image, table_at + 8 * len(records), 0xFFFFFFFF, IMAGE_BASE + STRINGS_AT)
    return bytes(image)


class StateNamesTest(unittest.TestCase):
    def test_reads_until_end_marker(self) -> None:
        image = make_image([(220, b"GROUND_MOUNT_A"), (221, b"GROUND_MOUNT_B")])
        self.assertEqual(read_states(image), {220: "GROUND_MOUNT_A", 221: "GROUND_MOUNT_B"})

    def test_base_state_strips_prefix_and_role(self) -> None:
        self.assertEqual(base_state("PROC_GROUND_CRUCIFIX_B"), "GROUND_CRUCIFIX")
        self.assertEqual(base_state("NEUTRAL"), "NEUTRAL")

    def test_rejects_missing_end_marker(self) -> None:
        with self.assertRaisesRegex(StateNamesError, "no end marker"):
            read_states(make_image([(0, b"NEUTRAL")], terminate=False))


if __name__ == "__main__":
    unittest.main()

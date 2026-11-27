"""Unit tests for tools.export_crowd_assets (synthetic aud_config / voltage)."""

from __future__ import annotations

import struct
import unittest

from tools.export_crowd_assets import (
    STATE_COLUMNS,
    needed_clips,
    read_aud_config,
    read_voltage,
)


def name(text: str) -> bytes:
    return text.encode().ljust(8, b"\0")


def aud_config() -> bytes:
    # 2 rows x 3 columns (counts 2, 1, 1), then 2 groups of 4 ints.
    counts = (2, 1, 1)
    table = struct.pack(">II", 0, 2)
    table += name("A001") + name("") + name("A011") + name("X040")
    table += name("C001") + name("C002") + name("") + name("X062")
    off_table = 0x10
    off_counts = off_table + len(table)
    counts_blob = struct.pack(">I3I", 3, *counts)
    off_groups = off_counts + len(counts_blob)
    groups = struct.pack(">II", 4, 2)
    groups += b"aud_000".ljust(32, b"\0") + struct.pack(">4i", 0, 1, -1, -1)
    groups += b"osp_001_01".ljust(32, b"\0") + struct.pack(">4i", 1, -1, -1, -1)
    off_osp = off_groups + len(groups)
    return (
        struct.pack(">4I", off_table, off_counts, off_groups, off_osp)
        + table
        + counts_blob
        + groups
    )


class TestCrowdAssets(unittest.TestCase):
    def test_reads_rows_columns_variants_and_groups(self) -> None:
        config = read_aud_config(aud_config())
        self.assertEqual(config["rows"][0], [["A001", ""], ["A011"], ["X040"]])
        self.assertEqual(config["rows"][1], [["C001", "C002"], [""], ["X062"]])
        self.assertEqual(config["groups"], {"aud_000": [0, 1], "osp_001_01": [1]})

    def test_needed_clips_skip_empty_names(self) -> None:
        config = read_aud_config(aud_config())
        self.assertEqual(
            needed_clips(config, ["aud_000"]),
            {"A001", "A011", "X040", "C001", "C002", "X062"},
        )

    def test_reads_voltage_records(self) -> None:
        header = struct.pack(">4II", 0x14, 0x14, 0x14, 0x20, 2) + bytes(12)
        records = struct.pack(">HBBI8s", 9001, 6, 1, 0x6F701AC2, bytes(8))
        records += struct.pack(">HBBI8s", 9012, 0, 0, 0, bytes(8))
        voltage = read_voltage(header + records)
        self.assertEqual(
            voltage["records"][0],
            {"id": 9001, "type": 5, "side": 0, "event": "0x6f701ac2", "raw": "00" * 8},
        )
        self.assertEqual(
            voltage["records"][1]["type"], 10
        )  # 0 = no reaction (0x82bdfae8 default 10)

    def test_state_columns_follow_0x82d5f280(self) -> None:
        self.assertEqual(len(STATE_COLUMNS), 14)
        self.assertEqual(STATE_COLUMNS[6], (8, 14))
        self.assertEqual(STATE_COLUMNS[8], (9, 15))
        self.assertEqual(STATE_COLUMNS[13], (13,))


if __name__ == "__main__":
    unittest.main()

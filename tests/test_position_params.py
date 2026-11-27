"""Synthetic psbb blobs: table directory, 12-byte records, raw value words."""

import struct
import unittest

from tools.position_params import PositionParamsError, read_tables


def make_psbb(tables: list[list[tuple[bytes, tuple[int, ...]]]]) -> bytes:
    head = 4 + 8 * len(tables)
    record_area = sum(len(t) for t in tables) * 12
    values_at = head + record_area
    directory, records, values = [], b"", b""
    for table in tables:
        directory.append(head + len(records))
        for code, words in table:
            records += struct.pack(">4sII", code, values_at + len(values), len(words))
            values += struct.pack(f">{len(words)}I", *words)
    sizes = [len(t) for t in tables]
    header = struct.pack(f">I{len(tables)}I{len(tables)}I", len(tables), *directory, *sizes)
    return header + records + values


class PositionParamsTest(unittest.TestCase):
    def test_reads_two_tables_with_variable_lengths(self) -> None:
        blob = make_psbb([[(b"A00", (50, 50)), (b"D05", (40, 60))], [(b"A00", (1, 2, 3))]])
        tables = read_tables(blob)
        self.assertEqual(tables[0], [("A00", (50, 50)), ("D05", (40, 60))])
        self.assertEqual(tables[1], [("A00", (1, 2, 3))])

    def test_rejects_values_past_end(self) -> None:
        blob = bytearray(make_psbb([[(b"A00", (50, 50))]]))
        struct.pack_into(">I", blob, 4 + 8 + 8, 9)  # value_count of the only record
        with self.assertRaisesRegex(PositionParamsError, "values of A00"):
            read_tables(bytes(blob))

    def test_rejects_truncated_directory(self) -> None:
        with self.assertRaisesRegex(PositionParamsError, "table directory"):
            read_tables(struct.pack(">I", 5))


if __name__ == "__main__":
    unittest.main()

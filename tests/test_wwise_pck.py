"""Unit tests for tools.wwise_pck (synthetic AKPK, no game bytes)."""

from __future__ import annotations

import io
import struct
import tempfile
import unittest
from pathlib import Path

from tools.wwise_pck import extract, read_index


def make_package(bank: bytes, stream: bytes) -> bytes:
    names = b"english(us)\0sfx\0"
    langs = struct.pack(">I", 2) + struct.pack(">II", 20, 1) + struct.pack(">II", 32, 0)
    langs += b"\0" * (20 - len(langs)) + names
    langs += b"\0" * (-len(langs) % 4)
    banks = struct.pack(">I5I", 1, 0xAA, 0x800, len(bank), 1, 1)
    streams = struct.pack(">I5I", 1, 0xBB, 0x800, len(stream), 2, 0)
    externals = struct.pack(">I", 0)
    header = struct.pack(
        ">4s6I", b"AKPK", 0, 1, len(langs), len(banks), len(streams), len(externals)
    )
    blob = header + langs + banks + streams + externals
    blob += b"\0" * (0x800 - len(blob)) + bank.ljust(0x800, b"\0") + stream
    return blob


class TestWwisePck(unittest.TestCase):
    def test_reads_languages_and_tables(self) -> None:
        index = read_index(io.BytesIO(make_package(b"BKHD", b"RIFX")))
        self.assertEqual(index.languages, {1: "english(us)", 0: "sfx"})
        kinds = [(f.kind, f.file_id, f.offset, f.size) for f in index.files]
        self.assertEqual(kinds, [("bank", 0xAA, 0x800, 4), ("stream", 0xBB, 0x1000, 4)])

    def test_extracts_by_language(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            package = Path(folder) / "t.pck"
            package.write_bytes(make_package(b"BKHD", b"RIFX"))
            extract(package, Path(folder) / "out", {"bank", "stream"})
            self.assertEqual(
                (Path(folder) / "out/english(us)/170.bnk").read_bytes(), b"BKHD"
            )
            self.assertEqual((Path(folder) / "out/sfx/187.wem").read_bytes(), b"RIFX")

    def test_rejects_other_magic(self) -> None:
        with self.assertRaisesRegex(ValueError, "AKPK"):
            read_index(io.BytesIO(b"RIFF" + bytes(24)))


if __name__ == "__main__":
    unittest.main()

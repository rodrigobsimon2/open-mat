"""Exercise directory safety and actual nonzero padding found in MPC names."""

import hashlib
import json
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tools.mpc_catalog import inventory_mpc, read_mpc_table


class FakeMpcArchive:
    @staticmethod
    def build() -> bytearray:
        """Create a deterministic tree; e.g. FakeMpcArchive.build()."""
        payload: bytearray = bytearray(224)
        struct.pack_into(">4I", payload, 0, 120, 64, 32, 160)
        struct.pack_into(">I32sI", payload, 32, 2, b"root\0JUNK", 1)
        struct.pack_into(">I32sI", payload, 72, 0xFF000001, b"first", 0)
        struct.pack_into(">I32sI", payload, 112, 0xFF000001, b"second", 32)
        payload[160:] = b"A" * 32 + b"B" * 32
        return payload


class MpcCatalogTests(unittest.TestCase):
    def test_tree_offsets_sizes_and_nonzero_name_padding(self) -> None:
        payload: bytes = bytes(FakeMpcArchive.build())
        leaves = inventory_mpc(payload)
        self.assertEqual([leaf.path for leaf in leaves], ["root/first", "root/second"])
        self.assertEqual(leaves[0].offset, 160)
        self.assertEqual(leaves[1].size, 32)
        self.assertEqual(leaves[0].sha256, hashlib.sha256(b"A" * 32).hexdigest())

    def test_directory_cycle_is_rejected(self) -> None:
        payload: bytearray = FakeMpcArchive.build()
        struct.pack_into(">I", payload, 68, 0)
        with self.assertRaisesRegex(ValueError, "tree index 0; expected unvisited"):
            inventory_mpc(bytes(payload))

    def test_leaf_cannot_escape_file_or_output_directory(self) -> None:
        payload: bytearray = FakeMpcArchive.build()
        struct.pack_into(">I", payload, 108, 1000)
        with self.assertRaisesRegex(ValueError, "expected within 224"):
            inventory_mpc(bytes(payload))
        payload = FakeMpcArchive.build()
        payload[76:108] = b"../escape".ljust(32, b"\0")
        with self.assertRaisesRegex(ValueError, "expected one safe path component"):
            read_mpc_table(bytes(payload))

    def test_bad_declared_length_or_table_shape_is_rejected(self) -> None:
        payload: bytearray = FakeMpcArchive.build()
        struct.pack_into(">I", payload, 4, 63)
        with self.assertRaisesRegex(
            ValueError, "payload end 223; expected file length 224"
        ):
            read_mpc_table(bytes(payload))
        struct.pack_into(">I", payload, 0, 119)
        with self.assertRaisesRegex(ValueError, "expected 40-byte rows"):
            read_mpc_table(bytes(payload))

    def test_directory_child_count_is_bounded_before_allocation(self) -> None:
        payload: bytearray = FakeMpcArchive.build()
        struct.pack_into(">I", payload, 32, 0xFFFFFF)
        with self.assertRaisesRegex(ValueError, "child range .*expected within 0..3"):
            inventory_mpc(bytes(payload))

    def test_cli_extracts_raw_leaves_and_preserves_source(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            source: Path = Path(directory) / "fixture.mpc"
            destination: Path = Path(directory) / "output"
            payload: bytes = bytes(FakeMpcArchive.build())
            source.write_bytes(payload)
            subprocess.run(
                [
                    sys.executable,
                    "-m",
                    "tools.mpc_catalog",
                    str(source),
                    str(destination),
                ],
                check=True,
            )
            self.assertEqual((destination / "root/first").read_bytes(), b"A" * 32)
            self.assertEqual(source.read_bytes(), payload)
            self.assertEqual(
                len(json.loads((destination / "catalog.json").read_text())), 2
            )


if __name__ == "__main__":
    unittest.main()

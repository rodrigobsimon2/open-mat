"""Provenance of derived anatomical reflection: exact source leaf identities."""

from __future__ import annotations

import hashlib
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools.export_turtle_side_assets import manifest, source_records


class FakeMotionLeaf:
    def __init__(self, path: str, offset: int, size: int) -> None:
        self.path = path
        self.offset = offset
        self.size = size


class TurtleSideAssetsTests(unittest.TestCase):
    def test_selected_leaf_hashes_and_report(self) -> None:
        leaves = [
            FakeMotionLeaf("H/T000/00A", 0, 4),
            FakeMotionLeaf("H/R201/00B", 4, 4),
            FakeMotionLeaf("H/T000/01A", 0, 4),
            FakeMotionLeaf("other", 0, 1),
        ]
        with tempfile.TemporaryDirectory() as folder:
            motion, fighter, output = [
                Path(folder) / name for name in ("motion", "fighter", "output")
            ]
            motion.write_bytes(b"ABCDwxyz")
            fighter.write_bytes(b"fighter")
            output.write_bytes(b"library")
            with patch(
                "tools.export_turtle_side_assets.list_leaves", return_value=leaves
            ):
                records = source_records(motion)
                report = manifest(output, fighter, motion)
            self.assertEqual(len(records), 2)
            self.assertEqual(records[0]["sha256"], hashlib.sha256(b"ABCD").hexdigest())
            self.assertEqual(records[1]["sha256"], hashlib.sha256(b"wxyz").hexdigest())
            self.assertEqual(
                report["library_sha256"], hashlib.sha256(b"library").hexdigest()
            )
            self.assertTrue(report["derived_animation"])
            self.assertEqual(records[0]["mpc"], "motion")
            self.assertEqual(report["source_motion"], [str(motion)])
            self.assertFalse(report["original_artwork_modified"])

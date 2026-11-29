"""Original hand poses (sys/anim l_handNNN / r_handNNN)."""

import struct
import unittest

from tools.export_hand_poses import export_poses, hand_pose, pac_entries
from tools.ycx_reader import bone_hash


def _pose_clip(bone: str, angle_step: int) -> bytes:
    """One-track YANM keying `bone` with a coarse X rotation."""
    header = struct.pack(">HHI", 0x0400, 1, 8)
    track = struct.pack(">HHI", 0x4000, 16, bone_hash(bone)) + struct.pack(">II", 24, 1)
    return header + track + struct.pack(">bbbB", angle_step, 0, 0, 0)


def _pac(entries: dict[str, bytes]) -> bytes:
    rows = b""
    body = b""
    base = 0x10 + 0x20 * len(entries)
    for name, payload in entries.items():
        rows += name.encode().ljust(16, b"\0") + b"yax\0"
        rows += struct.pack(">II", len(payload), base + len(body)) + bytes(4)
        body += payload
    return struct.pack(">I", len(entries)) + bytes(12) + rows + body


class HandPoseExportTest(unittest.TestCase):
    def test_pac_entries_are_read_by_name(self) -> None:
        pack = _pac({"l_hand001": b"abc", "face_000": b"zz"})
        self.assertEqual(pac_entries(pack), {"l_hand001": b"abc", "face_000": b"zz"})

    def test_a_truncated_pac_names_the_row(self) -> None:
        with self.assertRaisesRegex(ValueError, "PAC row 1 at 0x30"):
            pac_entries(struct.pack(">I", 2) + bytes(12 + 0x20))

    def test_pose_keeps_only_this_hands_fingers(self) -> None:
        pose = hand_pose("L", _pose_clip("Bip L Finger11", 32))
        self.assertEqual(list(pose), ["Bip L Finger11"])
        self.assertAlmostEqual(pose["Bip L Finger11"][3], 0.92388, places=4)
        self.assertEqual(hand_pose("R", _pose_clip("Bip L Finger11", 32)), {})

    def test_ids_come_from_the_entry_names(self) -> None:
        entries = {
            "l_hand021": _pose_clip("Bip L Finger1", 8),
            "r_hand002": _pose_clip("Bip R Finger1", 8),
            "face_000": b"ignored",
        }
        poses = export_poses(entries)
        self.assertEqual(sorted(poses["L"]), ["21"])
        self.assertEqual(sorted(poses["R"]), ["2"])


if __name__ == "__main__":
    unittest.main()

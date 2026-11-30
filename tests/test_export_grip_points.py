import struct
import unittest

from tools.export_grip_points import bip_names, bone_hash, read_points


def record(bone: int, point: int, offset: tuple[float, float, float]) -> bytes:
    body = struct.pack(">II8x3f4x4ff12x", bone, point, *offset, 0.0, 0.0, 0.0, 1.0, 1.0)
    return body


class ExportGripPointsTest(unittest.TestCase):
    def test_bone_hash_matches_original_ragdoll_names(self) -> None:
        self.assertEqual(bone_hash("Ragdoll_Bip R Hand"), 0x3754AD84)
        self.assertEqual(bone_hash("Ragdoll_Bip L Hand"), 0x3754AD74)

    def test_wrist_and_ankle_map_to_bip_bones(self) -> None:
        names = bip_names()
        self.assertEqual(names[bone_hash("Ragdoll_Bip R Wrist")], "Bip R Hand")
        self.assertEqual(names[bone_hash("Ragdoll_Bip L Ankle")], "Bip L Foot")
        self.assertEqual(names[bone_hash("Ragdoll_Bip Neck")], "Bip Neck")

    def test_read_points_converts_centimetres(self) -> None:
        blob = struct.pack(">I12x", 1) + record(bone_hash("Ragdoll_Bip Neck"), 860, (14.0, 7.5, -3.0))
        self.assertEqual(len(blob), 0x10 + 0x40)
        points = read_points(blob)
        self.assertEqual(points["860"]["bone"], "Bip Neck")
        self.assertEqual(points["860"]["offset_m"], [0.14, 0.075, -0.03])

    def test_unknown_bone_and_short_table_fail_loudly(self) -> None:
        with self.assertRaisesRegex(ValueError, "unknown bone hash"):
            read_points(struct.pack(">I12x", 1) + record(0x12345678, 5, (0.0, 0.0, 0.0)))
        with self.assertRaisesRegex(ValueError, "records need"):
            read_points(struct.pack(">I12x", 2))


if __name__ == "__main__":
    unittest.main()

"""Original camera shots (DAT/motion/CURCamera) and the 0x0100 vector channel."""

import struct
import unittest

from tools.export_camera_shots import sample_vectors, shot_name
from tools.yanm_decoder import TranslationKey, YanmDecodeError, read_vector_keys


class VectorChannelTest(unittest.TestCase):
    def test_keys_are_absolute_offsets_from_the_origin(self) -> None:
        blob = struct.pack(">hhhH", 0, 0, 0, 0) + struct.pack(">hhhH", 2, -4, 6, 3)
        keys = read_vector_keys(blob, 0, 2, (0.5, 10.0, 20.0, 30.0))
        self.assertEqual(keys[0], TranslationKey(0, (10.0, 20.0, 30.0)))
        self.assertEqual(keys[1], TranslationKey(3, (11.0, 18.0, 33.0)))

    def test_a_truncated_channel_names_the_key_and_offset(self) -> None:
        with self.assertRaisesRegex(YanmDecodeError, "vector key 1 at 0x8"):
            read_vector_keys(bytes(12), 0, 2, (1.0, 0.0, 0.0, 0.0))


class ShotExportTest(unittest.TestCase):
    def test_shot_name_follows_the_motion_family(self) -> None:
        self.assertEqual(shot_name("H/A181/00A"), "HA181_00A")

    def test_a_malformed_leaf_path_is_rejected(self) -> None:
        with self.assertRaisesRegex(ValueError, "expected 'X/NNNN/VVR'"):
            shot_name("H/A181")

    def test_samples_are_godot_metres_thinned_by_frame(self) -> None:
        keys = tuple(
            TranslationKey(f, (100.0, -200.0, -50.0 - f)) for f in range(0, 31, 5)
        )
        rows = sample_vectors(keys, 15)
        self.assertEqual([row[0] for row in rows], [0, 15, 30])
        self.assertEqual(rows[0][1:], [1.0, 2.0, 0.5])

    def test_the_last_key_is_always_kept(self) -> None:
        keys = tuple(TranslationKey(f, (0.0, 0.0, 0.0)) for f in (0, 4, 8))
        self.assertEqual([row[0] for row in sample_vectors(keys, 15)], [0, 8])


if __name__ == "__main__":
    unittest.main()

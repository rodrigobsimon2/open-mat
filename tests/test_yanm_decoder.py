"""Unit tests for tools.yanm_decoder."""

from __future__ import annotations

import math
import struct
import unittest

from tools.yanm_decoder import (
    SCALE_COARSE,
    YanmDecodeError,
    axis_angle_to_quat,
    decode_yanm,
    euler_zyx_to_quat,
)
from tools.ycx_reader import bone_hash


class TestYanmDecoder(unittest.TestCase):
    def test_s16_rotation_channel_0x0004(self) -> None:
        # One Bip Pelvis track with only flag 0x0004 (16 B record); keys at 0x18.
        header = struct.pack(">HHI", 0x0400, 1, 8)
        track = struct.pack(">HHI", 0x0004, 16, bone_hash("Bip Pelvis")) + struct.pack(">II", 0x18, 2)
        key0 = struct.pack(">hhhh", 0, 0, 0, 0) + bytes(12)
        key1 = struct.pack(">hhhh", 120, 0, 16384, 0) + bytes(12)  # ry = PI/2 after 120 frames
        clip = decode_yanm(header + track + key0 + key1)
        rotations = clip.tracks[0].rotations
        self.assertEqual(clip.duration_frames, 120)
        self.assertEqual([k.frame for k in rotations], [0, 120])
        qx, qy, qz, qw = rotations[1].quat_xyzw
        self.assertAlmostEqual(qy, math.sqrt(0.5), places=4)
        self.assertAlmostEqual(qw, math.sqrt(0.5), places=4)

    def test_s16_key8_rotation_channel_0x2000(self) -> None:
        # Referee layout: 0x4000 descriptor (empty) then 0x2000 {ptr, count};
        # keys {s16 rx, ry, rz, u16 delta_frame}; 0x2000 replaces 0x4000.
        header = struct.pack(">HHI", 0x0400, 1, 8)
        track = struct.pack(">HHI", 0x6000, 24, bone_hash("Bip Pelvis"))
        track += struct.pack(">II", 0, 0) + struct.pack(">II", 0x20, 2)
        keys = struct.pack(">hhhH", 0, 0, 0, 0) + struct.pack(">hhhH", 0, 16384, 0, 50)
        clip = decode_yanm(header + track + keys)
        rotations = clip.tracks[0].rotations
        self.assertEqual(clip.duration_frames, 50)
        self.assertEqual([k.frame for k in rotations], [0, 50])
        _, qy, _, qw = rotations[1].quat_xyzw
        self.assertAlmostEqual(qy, math.sqrt(0.5), places=4)
        self.assertAlmostEqual(qw, math.sqrt(0.5), places=4)

    def test_s16_key8_truncated_raises(self) -> None:
        header = struct.pack(">HHI", 0x0400, 1, 8)
        track = struct.pack(">HHI", 0x2000, 16, bone_hash("Bip Pelvis")) + struct.pack(">II", 0x18, 3)
        with self.assertRaises(YanmDecodeError):
            decode_yanm(header + track + bytes(8))

    def test_euler_zyx_identity_and_y_180(self) -> None:
        qx, qy, qz, qw = euler_zyx_to_quat(0.0, 0.0, 0.0)
        self.assertAlmostEqual(qw, 1.0, places=6)
        self.assertAlmostEqual(qx + qy + qz, 0.0, places=6)
        # Track B root has ry = -128 * PI/128 = -PI (-180 deg)
        qx2, qy2, qz2, qw2 = euler_zyx_to_quat(0.0, -128 * SCALE_COARSE, 0.0)
        self.assertAlmostEqual(abs(qy2), 1.0, places=5)
        self.assertAlmostEqual(qw2, 0.0, places=5)

    def test_axis_angle_hinge(self) -> None:
        qx, qy, qz, qw = axis_angle_to_quat(1, math.pi / 2.0)
        self.assertAlmostEqual(qx, 0.0, places=6)
        self.assertAlmostEqual(qy, math.sqrt(0.5), places=5)
        self.assertAlmostEqual(qw, math.sqrt(0.5), places=5)

    def test_decode_synthetic_yanm_translation_and_hinge(self) -> None:
        # 2 tracks: Bip (0x8000+0x4000 = 0xc000, 40 B) + Bip L Calf (0x0800, 16 B)
        # Track table: 8 + 40 + 16 = 64 (0x40)
        t_ptr = 0x40
        r_ptr = 0x48
        h_ptr = 0x50
        header = struct.pack(">HHI", 0x0400, 2, 8)
        track0 = struct.pack(
            ">HHIII4fII",
            0xC000,
            40,
            bone_hash("Bip"),
            t_ptr,
            2,
            0.5,
            0.0,
            80.0,
            -10.0,
            r_ptr,
            2,
        )
        track1 = struct.pack(">HHI IHH", 0x0800, 16, bone_hash("Bip L Calf"), h_ptr, 2, 1)
        t_keys = struct.pack(">bbbB bbbB", 0, 0, 0, 0, 10, -4, 2, 20)
        r_keys = struct.pack(">bbbB bbbB", 0, 0, 0, 0, 0, 64, 0, 20)
        h_keys = struct.pack(">bB bB", 0, 0, 32, 20)
        clip = decode_yanm(header + track0 + track1 + t_keys + r_keys + h_keys)
        self.assertEqual(clip.duration_frames, 20)
        self.assertEqual(len(clip.tracks), 2)
        self.assertEqual(clip.tracks[0].bone_name, "Bip")
        self.assertEqual(clip.tracks[0].translations[1].pos_cm, (5.0, 78.0, -9.0))
        self.assertEqual(clip.tracks[1].bone_name, "Bip L Calf")
        self.assertEqual(len(clip.tracks[1].rotations), 2)

    def test_rejects_bad_version(self) -> None:
        with self.assertRaises(YanmDecodeError):
            decode_yanm(struct.pack(">HHI", 0x0100, 0, 8))

    def test_navigation_descriptor_seek_tables_do_not_shift_keys(self) -> None:
        keys_offset = 8 + 8 + 36 + 16
        track = struct.pack(">HHI", 0xC020, 60, bone_hash("Bip"))
        track += struct.pack(">II4f", keys_offset, 2, 0.5, 0.0, 80.0, 0.0)
        track += struct.pack(">IHHI", 0xFFFFFFFF, 4, 4, 0xFFFFFFFF)
        track += struct.pack(">IIIHH", keys_offset + 8, 2, 0xFFFFFFFF, 4, 4)
        keys = struct.pack(">bbbB bbbB", 0, 0, 0, 0, 10, -4, 2, 20)
        keys += struct.pack(">bbbB bbbB", 0, 0, 0, 0, 0, 64, 0, 20)
        for version, count in ((0x0400, 1), (0x0201, 0)):
            with self.subTest(version=hex(version)):
                header = struct.pack(">HHI", version, count, 8)
                clip = decode_yanm(header + track + keys)
                self.assertEqual(clip.duration_frames, 20)
                (bip,) = clip.tracks
                self.assertEqual(bip.translations[-1].pos_cm, (5.0, 78.0, 1.0))
                self.assertAlmostEqual(bip.rotations[-1].quat_xyzw[1], math.sqrt(0.5))

    def test_compact_header_rejects_conflicting_count(self) -> None:
        with self.assertRaisesRegex(YanmDecodeError, "0x0201/0x0001"):
            decode_yanm(struct.pack(">HHI", 0x0201, 1, 8))


if __name__ == "__main__":
    unittest.main()

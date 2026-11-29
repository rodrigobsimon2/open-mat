"""Residual rotation layers of YANM tracks (REA yanm_refine_probe, 29/11/2026)."""

import math
import struct
import unittest

from tools.yanm_decoder import (
    SCALE_COARSE,
    SCALE_MID,
    RotationKey,
    decode_yanm,
    descriptor_offsets,
    euler_zyx_to_quat,
    quat_mul,
    refine_rotations,
    sample_rotation,
)


def _angle(q: tuple[float, float, float, float]) -> float:
    return 2.0 * math.acos(min(1.0, abs(q[3])))


def _one_track_clip(flags: int, descriptors: bytes, keys: bytes) -> bytes:
    """A YANM payload with one track; key pointers count from the payload start
    (8 B header + 8 B track header + descriptors)."""
    record = 8 + len(descriptors)
    header = struct.pack(">HHI", 0x0400, 1, 8)
    track = struct.pack(">HHI", flags, record, 0x0010B4F0) + descriptors
    return header + track + keys


class DescriptorLayoutTest(unittest.TestCase):
    def test_order_follows_the_original_accessors(self) -> None:
        offsets = descriptor_offsets(0x8000 | 0x4000 | 0x1000 | 0x0800 | 0x0400, 0, 200)
        self.assertEqual(
            offsets, {0x8000: 8, 0x4000: 32, 0x1000: 40, 0x0800: 48, 0x0400: 56}
        )

    def test_wide_tracks_add_the_seek_index(self) -> None:
        offsets = descriptor_offsets(0x8000 | 0x4000 | 0x1000 | 0x20, 0, 200)
        self.assertEqual(offsets, {0x8000: 8, 0x4000: 44, 0x1000: 60})

    def test_the_24_byte_descriptor_shifts_the_late_ones(self) -> None:
        offsets = descriptor_offsets(0x0100 | 0x0004, 0, 200)
        self.assertEqual(offsets, {0x0100: 8, 0x0004: 32})

    def test_a_descriptor_past_the_record_is_left_out(self) -> None:
        self.assertEqual(descriptor_offsets(0x4000 | 0x1000, 0, 16), {0x4000: 8})


class RefinementTest(unittest.TestCase):
    def test_sampling_is_linear_between_keys_and_held_outside(self) -> None:
        keys = [
            RotationKey(0, euler_zyx_to_quat(0.0, 0.0, 0.0)),
            RotationKey(10, euler_zyx_to_quat(0.2, 0.0, 0.0)),
        ]
        self.assertAlmostEqual(_angle(sample_rotation(keys, 5)), 0.1, places=3)
        self.assertAlmostEqual(_angle(sample_rotation(keys, 40)), 0.2, places=6)

    def test_residual_is_multiplied_after_the_coarse_rotation(self) -> None:
        coarse = [RotationKey(0, euler_zyx_to_quat(0.0, 1.0, 0.0))]
        residual = [RotationKey(0, euler_zyx_to_quat(0.01, 0.0, 0.0))]
        refined = refine_rotations(coarse, residual)
        expected = quat_mul(coarse[0].quat_xyzw, residual[0].quat_xyzw)
        for got, want in zip(refined[0].quat_xyzw, expected):
            self.assertAlmostEqual(got, want, places=9)

    def test_keys_are_the_union_of_both_timelines(self) -> None:
        coarse = [RotationKey(f, euler_zyx_to_quat(0.0, 0.0, 0.0)) for f in (0, 6, 12)]
        residual = [
            RotationKey(f, euler_zyx_to_quat(0.0, 0.0, 0.0)) for f in (0, 2, 4, 12)
        ]
        self.assertEqual(
            [k.frame for k in refine_rotations(coarse, residual)], [0, 2, 4, 6, 12]
        )

    def test_no_residual_keeps_the_coarse_keys(self) -> None:
        coarse = [RotationKey(0, euler_zyx_to_quat(0.3, 0.0, 0.0))]
        self.assertIs(refine_rotations(coarse, []), coarse)


class DecodeWithResidualTest(unittest.TestCase):
    def test_three_axis_residual_uses_the_pi_over_4608_scale(self) -> None:
        descriptors = struct.pack(">II", 32, 1) + struct.pack(">II", 36, 1)
        keys = struct.pack(">bbbB", 10, 0, 0, 0) + struct.pack(">bbbB", 9, 0, 0, 0)
        clip = decode_yanm(_one_track_clip(0x4000 | 0x1000, descriptors, keys))
        angle = _angle(clip.tracks[0].rotations[0].quat_xyzw)
        self.assertAlmostEqual(angle, 10 * SCALE_COARSE + 9 * SCALE_MID, places=6)

    def test_hinge_residual_adds_on_its_axis(self) -> None:
        descriptors = struct.pack(">IHH", 32, 1, 2) + struct.pack(">IHH", 34, 1, 2)
        keys = struct.pack(">bB", 4, 0) + struct.pack(">bB", -18, 0)
        clip = decode_yanm(_one_track_clip(0x0800 | 0x0400, descriptors, keys))
        quat = clip.tracks[0].rotations[0].quat_xyzw
        self.assertAlmostEqual(
            _angle(quat), 4 * SCALE_COARSE - 18 * SCALE_MID, places=6
        )
        self.assertAlmostEqual(quat[0], 0.0, places=9)
        self.assertGreater(quat[2], 0.0)

    def test_a_track_without_residual_decodes_as_before(self) -> None:
        descriptors = struct.pack(">II", 24, 1)
        keys = struct.pack(">bbbB", 0, 8, 0, 0)
        clip = decode_yanm(_one_track_clip(0x4000, descriptors, keys))
        self.assertAlmostEqual(
            _angle(clip.tracks[0].rotations[0].quat_xyzw), 8 * SCALE_COARSE, places=6
        )


if __name__ == "__main__":
    unittest.main()

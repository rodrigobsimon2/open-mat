"""Unit tests for tools.audience_motion (synthetic DUMY/POF0 crowd clips)."""

from __future__ import annotations

import math
import struct
import unittest

from tools.audience_motion import (
    ANGLE_STEP,
    POSITION_BASE_CM,
    AudienceMotionError,
    decode_audience_clip,
    decode_block,
)
from tools.yanm_decoder import euler_zyx_to_quat


def block(components: list[tuple[int, list[int]]], scale: int) -> bytes:
    """Three ``{s8 base, s8 samples[4]}`` components + ``u8 scale`` (16 bytes)."""
    return b"".join(
        struct.pack(">b4b", base, *samples) for base, samples in components
    ) + bytes([scale])


def clip(
    bones: int,
    samples: int,
    rot_blocks: list[bytes],
    pos_blocks: list[bytes],
    flags: list[tuple[int, int]],
    pairs: list[tuple[int, int]],
    table: bytes,
) -> bytes:
    segments = (samples + 3) // 4
    off_flags = 0x30
    off_pairs = off_flags + 2 * bones
    off_rot = (off_pairs + 4 * bones + 15) & ~15
    off_pos = off_rot + 16 * len(rot_blocks)
    off_table = off_pos + 16 * len(pos_blocks)
    header = struct.pack(
        ">HHIIIIf5I",
        bones,
        segments,
        samples,
        len(rot_blocks),
        len(pos_blocks),
        len(table),
        0.5,
        off_flags,
        off_pairs,
        off_rot,
        off_pos,
        off_table,
    )
    body = bytearray(header.ljust(off_flags, b"\0"))
    body += b"".join(bytes(f) for f in flags)
    body += b"".join(struct.pack(">hh", *p) for p in pairs)
    body = body.ljust(off_rot, b"\0")
    body += b"".join(rot_blocks) + b"".join(pos_blocks) + table
    return (
        b"DUMY"
        + struct.pack(">I", 16)
        + bytes(16)
        + b"POF0"
        + struct.pack(">I", len(body))
        + bytes(body)
    )


class TestAudienceMotion(unittest.TestCase):
    def test_block_dequantization_matches_sampler(self) -> None:
        raw = block([(10, [0, 64, -64, 127]), (0, [0] * 4), (-127, [0] * 4)], 255)
        x, y, z = decode_block(raw, 1, ANGLE_STEP, ANGLE_STEP)
        self.assertAlmostEqual(x, (64 + 10) * ANGLE_STEP, places=6)
        self.assertEqual(y, 0.0)
        self.assertAlmostEqual(z, -127 * ANGLE_STEP, places=6)

    def test_static_bone_and_segment_table(self) -> None:
        still = block([(0, [0] * 4)] * 3, 0)
        moving_a = block([(20, [0] * 4), (0, [0] * 4), (0, [0] * 4)], 0)
        moving_b = block([(40, [0] * 4), (0, [0] * 4), (0, [0] * 4)], 0)
        pos = block([(50, [0] * 4), (0, [0] * 4), (0, [0] * 4)], 0)
        leaf = clip(
            2,
            6,
            [still, moving_a, moving_b],
            [pos, pos],
            flags=[(1, 1), (0, 1)],
            pairs=[(0, 0), (1, 1)],
            table=bytes([0, 0, 0, 1]),
        )
        decoded = decode_audience_clip(leaf, ["null", "Bip"])
        self.assertEqual(decoded.duration_frames, 12)  # 6 samples at 30 Hz
        bip = decoded.tracks[1]
        self.assertEqual([k.frame for k in bip.rotations], [0, 2, 4, 6, 8, 10])
        expected_a = euler_zyx_to_quat(20 * ANGLE_STEP, 0.0, 0.0)
        expected_b = euler_zyx_to_quat(40 * ANGLE_STEP, 0.0, 0.0)
        for got, want in zip(bip.rotations[0].quat_xyzw, expected_a):
            self.assertAlmostEqual(got, want, places=6)
        for got, want in zip(
            bip.rotations[4].quat_xyzw, expected_b
        ):  # segment 1 -> table 1
            self.assertAlmostEqual(got, want, places=6)
        self.assertAlmostEqual(
            bip.translations[0].pos_cm[0], 50 * POSITION_BASE_CM, places=4
        )
        self.assertEqual(decoded.tracks[0].bone_name, "null")

    def test_angles_wrap_to_pi(self) -> None:
        raw = block([(127, [127] * 4), (0, [0] * 4), (0, [0] * 4)], 255)
        leaf = clip(
            1, 1, [raw], [block([(0, [0] * 4)] * 3, 0)], [(1, 1)], [(0, 0)], b""
        )
        q = decode_audience_clip(leaf, ["null"]).tracks[0].rotations[0].quat_xyzw
        angle = (127 + 127) * ANGLE_STEP  # ~4 pi: wraps twice to ~0
        while angle > math.pi:
            angle -= 2 * math.pi
        self.assertLess(abs(angle), math.pi)
        for got, want in zip(q, euler_zyx_to_quat(angle, 0.0, 0.0)):
            self.assertAlmostEqual(got, want, places=6)

    def test_rejects_other_containers(self) -> None:
        with self.assertRaisesRegex(AudienceMotionError, "DUMY"):
            decode_audience_clip(b"YANM" + bytes(64), [])


if __name__ == "__main__":
    unittest.main()

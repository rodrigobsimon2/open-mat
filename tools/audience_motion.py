"""Decode the crowd's compressed motion clips (``DAT/motion/audience_comp.mpc``).

Confirmed in the code (REA/Ghidra Xenon, docs/torcida.md):

- ``0x82237548`` reads the header that follows the ``DUMY`` (16 B) and ``POF0``
  tags: ``u16 bones, u16 segments, u32 samples, u32 rotation_blocks,
  u32 position_blocks, u32 table_bytes, f32 rate (0.5)``, then five offsets
  (relative to the header): per-bone flags ``{u8 rot_static, u8 pos_static}``,
  per-bone ``{s16 rot_block, s16 pos_block}``, rotation blocks, position
  blocks and a ``u8`` table ``[bone][segment]``.
- ``0x82236550`` samples it: ``sample = floor(rate * frame60)`` (30 samples/s),
  ``segment = sample >> 2``, ``sub = sample & 3``. A 16-byte block holds three
  components ``{s8 base, s8 s[4]}`` and a ``u8 scale`` in byte 15.
  Rotation: block = rot_block (static) or rot_block + table[bone][segment];
  ``angle = (s[sub] * scale / 255 + base) * 0.0494739`` (= pi / 63.5), wrapped
  to [-pi, pi]. Position: block = pos_block (static) or pos_block + segment;
  ``bind + s[sub] * scale / 255 * 150/127 + base * 250/127`` (cm).
- ``0x82235f58`` builds ``Rx * Ry * Rz`` (row vectors): the same order as
  ``euler_zyx_to_quat``.

Example::

    clip = decode_audience_clip(leaf_bytes, bone_names)
"""

from __future__ import annotations

import math
import struct

from tools.yanm_decoder import (
    RotationKey,
    TranslationKey,
    YanmClip,
    YanmTrack,
    euler_zyx_to_quat,
)

HEADER = struct.Struct(">HHIIIIf5I")
ANGLE_STEP = 0.049473900347948074  # pi / 63.5
POSITION_BASE_CM = 1.9685039520263672  # 250 / 127
POSITION_RANGE_CM = 1.1811023950576782  # 150 / 127
BLOCK_BYTES = 16


class AudienceMotionError(ValueError):
    """Raised when a leaf is not a DUMY/POF0 compressed crowd clip."""


def _wrap(angle: float) -> float:
    while angle > math.pi:
        angle -= 2.0 * math.pi
    while angle < -math.pi:
        angle += 2.0 * math.pi
    return angle


def _component(block: bytes, axis: int, sub: int) -> tuple[int, int]:
    base = struct.unpack_from(">b", block, 5 * axis)[0]
    sample = struct.unpack_from(">b", block, 5 * axis + 1 + sub)[0]
    return base, sample


def decode_block(
    block: bytes, sub: int, base_step: float, range_step: float
) -> tuple[float, float, float]:
    """Three components of one 16-byte block at sample ``sub`` (0..3)."""
    scale = block[15] / 255.0 * range_step
    values = []
    for axis in range(3):
        base, sample = _component(block, axis, sub)
        values.append(sample * scale + base * base_step)
    return values[0], values[1], values[2]


def decode_audience_clip(leaf: bytes, bone_names: list[str]) -> YanmClip:
    """Sampled tracks (one key per 30 Hz sample, frames in 60 Hz units)."""
    if leaf[:4] != b"DUMY" or leaf[0x18:0x1C] != b"POF0":
        raise AudienceMotionError(
            f"leaf starts {leaf[:4]!r}/{leaf[0x18:0x1C]!r}; expected DUMY/POF0"
        )
    data = leaf[0x20:]
    if len(data) < HEADER.size:
        raise AudienceMotionError(f"header needs {HEADER.size} bytes, got {len(data)}")
    (
        bones,
        segments,
        samples,
        _rot,
        _pos,
        _table,
        rate,
        off_flags,
        off_pairs,
        off_rot,
        off_pos,
        off_table,
    ) = HEADER.unpack_from(data, 0)
    if rate <= 0.0 or samples <= 0:
        raise AudienceMotionError(f"rate {rate} / samples {samples}; expected positive")
    step = round(1.0 / rate)
    tracks: list[YanmTrack] = []
    for bone in range(bones):
        rot_static, pos_static = (
            data[off_flags + 2 * bone],
            data[off_flags + 2 * bone + 1],
        )
        rot_block, pos_block = struct.unpack_from(">hh", data, off_pairs + 4 * bone)
        rotations: list[RotationKey] = []
        translations: list[TranslationKey] = []
        for index in range(samples):
            segment, sub = index >> 2, index & 3
            rot = (
                rot_block
                if rot_static == 1
                else rot_block + data[off_table + segments * bone + segment]
            )
            at = off_rot + rot * BLOCK_BYTES
            rx, ry, rz = decode_block(
                data[at : at + BLOCK_BYTES], sub, ANGLE_STEP, ANGLE_STEP
            )
            rotations.append(
                RotationKey(
                    index * step, euler_zyx_to_quat(_wrap(rx), _wrap(ry), _wrap(rz))
                )
            )
            pos = pos_block if pos_static == 1 else pos_block + segment
            at = off_pos + pos * BLOCK_BYTES
            delta = decode_block(
                data[at : at + BLOCK_BYTES], sub, POSITION_BASE_CM, POSITION_RANGE_CM
            )
            translations.append(TranslationKey(index * step, delta))
        name = bone_names[bone] if bone < len(bone_names) else None
        tracks.append(YanmTrack(0, name, 0, tuple(translations), tuple(rotations)))
    return YanmClip(0, samples * step, tuple(tracks))

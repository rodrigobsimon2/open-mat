"""Decode YANM skeletal animation chunks into quaternions and translations.

Verified via REA/Ghidra Xenon (docs/fisica_animacao_3d.md):
- Header: {u16 version=0x0400, u16 num_tracks, u32 first_track_offset=0x08}.
  Compact headers in navigation.mpc store the count in the low byte of
  the first u16 (0x0218 or 0x021a), with the second u16 zero.
- Track header: {u16 flags, u16 record_size, u32 bone_hash (rol32(h,7)^byte)}.
- Channels ordered by flag bits:
  * 0x8000 (24 B): 3D translation {u32 ptr, u32 count, f32 scale, ox, oy, oz}
    + count * {s8 dx, s8 dy, s8 dz, u8 delta_frame}.
  * 0x4000 (8 B): 3-axis coarse rotation {u32 ptr, u32 count}
    + count * {s8 rx, s8 ry, s8 rz, u8 delta_frame}, scale PI/128 (0x8223edc8).
  * 0x1000 (8 B): 3-axis fine residual rotation {u32 ptr, u32 count}.
  * 0x0800 (8 B): 1-axis coarse hinge {u32 ptr, u16 count, u16 axis (0=X,1=Y,2=Z)}
    + count * {s8 angle, u8 delta_frame}, scale PI/128 (0x8223f780).
  * 0x0400 (8 B): 1-axis fine hinge, scale PI/11520 (0x82240080).
  * 0x0004 (8 B): 3-axis s16 rotation {u32 ptr, u32 count} + count * 20 B
    {s16 delta_frame, s16 rx, ry, rz, 12 B spline tangents}; angle = s16 * PI/32768
    (sampler 0x822455d8, key decode 0x8223ee48; probes yanm_flag4/yanm_quat18).
    Only 43 of 9045 leaves use it (e.g. LH000 armbar hold, GC000 crucifix).
- Flag 0x20 adds a seek index to the descriptors (translation 24 -> 36 B,
  rotation 8 -> 16 B; dispatch 0x822458f8, seek 0x82240da8). Sequential key
  decoding uses the same key records and can skip the index.
  * 0x2000 (8 B): 3-axis s16 rotation {u32 ptr, u32 count} + count * 8 B
    {s16 rx, ry, rz, u16 delta_frame}, same s16 * PI/32768 decode (0x8223ee48),
    linear between keys (sampler 0x82244c78, key init 0x822442c0; dispatch
    0x822458f8 places it right after the 0x4000 descriptor and uses it instead
    of 0x4000). Probe yanm_flag2000_probe; used by the referee (referee.mpc).
- Fine residual rotation remains unsupported.
- Euler-to-quaternion order (0x827a46c8): q = qZ * qY * qX.
"""

from __future__ import annotations

import math
import struct
from dataclasses import dataclass

from tools.ycx_reader import CM_TO_METERS, CORE_BONE_HASHES

YANM_VERSION = 0x0400
COMPACT_HEADER = 0x0200
SCALE_COARSE = math.pi / 128.0  # 0.024543693 rad (0x82001828)
SCALE_FINE = math.pi / 11520.0  # 0.0002727077 rad (0x82240080)
SCALE_S16 = 9.58738e-05  # PI / 32768 (0x8223ee48)
QUAT_KEY_BYTES = 20

Vec3 = tuple[float, float, float]
Quat = tuple[float, float, float, float]


class YanmDecodeError(ValueError):
    """Raised when a YANM block has an unexpected header or truncated channel."""


@dataclass(frozen=True)
class TranslationKey:
    frame: int
    pos_cm: Vec3

    def pos_godot_m(self) -> Vec3:
        x, y, z = self.pos_cm
        return (x * CM_TO_METERS, -y * CM_TO_METERS, -z * CM_TO_METERS)


@dataclass(frozen=True)
class RotationKey:
    frame: int
    quat_xyzw: Quat

    def quat_godot_xyzw(self) -> Quat:
        qx, qy, qz, qw = self.quat_xyzw
        return (qx, -qy, -qz, qw)


@dataclass(frozen=True)
class YanmTrack:
    bone_hash: int
    bone_name: str | None
    flags: int
    translations: tuple[TranslationKey, ...]
    rotations: tuple[RotationKey, ...]


@dataclass(frozen=True)
class YanmClip:
    version: int
    duration_frames: int
    tracks: tuple[YanmTrack, ...]


def quat_mul(a: Quat, b: Quat) -> Quat:
    """Hamilton product a * b in (x, y, z, w) order."""
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (
        aw * bx + ax * bw + ay * bz - az * by,
        aw * by - ax * bz + ay * bw + az * bx,
        aw * bz + ax * by - ay * bx + az * bw,
        aw * bw - ax * bx - ay * by - az * bz,
    )


def euler_zyx_to_quat(rx: float, ry: float, rz: float) -> Quat:
    """Mirror 0x827a46c8: q = qZ * qY * qX in (x, y, z, w) order."""
    qx = (math.sin(rx * 0.5), 0.0, 0.0, math.cos(rx * 0.5))
    qy = (0.0, math.sin(ry * 0.5), 0.0, math.cos(ry * 0.5))
    qz = (0.0, 0.0, math.sin(rz * 0.5), math.cos(rz * 0.5))
    return quat_mul(quat_mul(qz, qy), qx)


def axis_angle_to_quat(axis: int, angle_rad: float) -> Quat:
    """Mirror 0x827a3e88: single-axis rotation (0=X, 1=Y, 2=Z) to (x, y, z, w)."""
    s = math.sin(angle_rad * 0.5)
    c = math.cos(angle_rad * 0.5)
    if axis == 0:
        return (s, 0.0, 0.0, c)
    if axis == 1:
        return (0.0, s, 0.0, c)
    return (0.0, 0.0, s, c)


def _read_translation_keys(blob: bytes, ptr: int, count: int, f4: tuple[float, ...]) -> list[TranslationKey]:
    scale, ox, oy, oz = f4
    keys: list[TranslationKey] = []
    frame = 0
    x, y, z = ox, oy, oz
    for i in range(count):
        at = ptr + i * 4
        if at + 4 > len(blob):
            raise YanmDecodeError(f"translation key {i} at {at:#x} past {len(blob):#x}")
        dx, dy, dz, delta = struct.unpack_from(">bbbB", blob, at)
        frame += delta
        x += dx * scale
        y += dy * scale
        z += dz * scale
        keys.append(TranslationKey(frame, (x, y, z)))
    return keys


def _read_rot3_keys(blob: bytes, ptr: int, count: int, scale: float) -> list[RotationKey]:
    keys: list[RotationKey] = []
    frame = 0
    for i in range(count):
        at = ptr + i * 4
        if at + 4 > len(blob):
            raise YanmDecodeError(f"rot3 key {i} at {at:#x} past {len(blob):#x}")
        rx, ry, rz, delta = struct.unpack_from(">bbbB", blob, at)
        frame += delta
        keys.append(RotationKey(frame, euler_zyx_to_quat(rx * scale, ry * scale, rz * scale)))
    return keys


def _read_hinge_keys(blob: bytes, ptr: int, count: int, axis: int, scale: float) -> list[RotationKey]:
    keys: list[RotationKey] = []
    frame = 0
    for i in range(count):
        at = ptr + i * 2
        if at + 2 > len(blob):
            raise YanmDecodeError(f"hinge key {i} at {at:#x} past {len(blob):#x}")
        val, delta = struct.unpack_from(">bB", blob, at)
        frame += delta
        keys.append(RotationKey(frame, axis_angle_to_quat(axis, val * scale)))
    return keys


def _read_s16_rotation_keys(blob: bytes, ptr: int, count: int) -> list[RotationKey]:
    """Flag 0x0004 keys: {s16 delta_frame, s16 rx, ry, rz, 12 B tangents}."""
    keys: list[RotationKey] = []
    frame = 0
    for i in range(count):
        at = ptr + i * QUAT_KEY_BYTES
        if at + QUAT_KEY_BYTES > len(blob):
            raise YanmDecodeError(f"s16 rotation key {i} at {at:#x} past {len(blob):#x}")
        delta, rx, ry, rz = struct.unpack_from(">hhhh", blob, at)
        frame += delta
        keys.append(RotationKey(frame, euler_zyx_to_quat(rx * SCALE_S16, ry * SCALE_S16, rz * SCALE_S16)))
    return keys


def _read_s16_key8_rotations(blob: bytes, ptr: int, count: int) -> list[RotationKey]:
    """Flag 0x2000 keys: {s16 rx, ry, rz, u16 delta_frame} (8 B)."""
    keys: list[RotationKey] = []
    frame = 0
    for i in range(count):
        at = ptr + i * 8
        if at + 8 > len(blob):
            raise YanmDecodeError(f"0x2000 rotation key {i} at {at:#x} past {len(blob):#x}")
        rx, ry, rz, delta = struct.unpack_from(">hhhH", blob, at)
        frame += delta
        keys.append(RotationKey(frame, euler_zyx_to_quat(rx * SCALE_S16, ry * SCALE_S16, rz * SCALE_S16)))
    return keys


def decode_yanm(payload: bytes) -> YanmClip:
    """Decode a raw YANM chunk payload (bytes after the 8-byte tag+size header).

    Example: clip = decode_yanm(split_chunks(leaf_blob)["YANM"])
    """
    if len(payload) < 8:
        raise YanmDecodeError(f"YANM payload too small ({len(payload)} B)")
    version, num_tracks, cursor = struct.unpack_from(">HHI", payload, 0)
    if version != YANM_VERSION:
        if (version & 0xFF00) != COMPACT_HEADER or num_tracks or not (version & 0xFF):
            raise YanmDecodeError(
                f"YANM header {version:#06x}/{num_tracks:#06x}; expected "
                "0x0400 with a track count or 0x02NN/0x0000 with NN > 0"
            )
        num_tracks = version & 0xFF
    tracks: list[YanmTrack] = []
    max_frame = 0
    for _ in range(num_tracks):
        if cursor + 8 > len(payload):
            raise YanmDecodeError(f"track header at {cursor:#x} exceeds {len(payload):#x}")
        flags, rsize, bhash = struct.unpack_from(">HHI", payload, cursor)
        if rsize < 8 or cursor + rsize > len(payload):
            raise YanmDecodeError(f"track size {rsize} at {cursor:#x} out of range")
        track = _decode_track(payload, cursor, flags, rsize, bhash)
        tracks.append(track)
        for k in track.translations:
            max_frame = max(max_frame, k.frame)
        for k in track.rotations:
            max_frame = max(max_frame, k.frame)
        cursor += rsize
    return YanmClip(version=version, duration_frames=max_frame, tracks=tuple(tracks))


def _decode_track(payload: bytes, start: int, flags: int, rsize: int, bhash: int) -> YanmTrack:
    off = start + 8
    end = start + rsize
    wide = bool(flags & 0x20)
    translation_size = 36 if wide else 24
    rotation_size = 16 if wide else 8
    trans: list[TranslationKey] = []
    rots: list[RotationKey] = []
    if (flags & 0x8000) and off + translation_size <= end:
        ptr, cnt = struct.unpack_from(">II", payload, off)
        f4 = struct.unpack_from(">4f", payload, off + 8)
        if ptr and cnt:
            trans = _read_translation_keys(payload, ptr, cnt, f4)
        off += translation_size
    if (flags & 0x4000) and off + rotation_size <= end:
        ptr, cnt = struct.unpack_from(">II", payload, off)
        if ptr and cnt:
            rots = _read_rot3_keys(payload, ptr, cnt, SCALE_COARSE)
        off += rotation_size
    if (flags & 0x2000) and off + rotation_size <= end:
        ptr, cnt = struct.unpack_from(">II", payload, off)
        if ptr and cnt:
            rots = _read_s16_key8_rotations(payload, ptr, cnt)
        off += rotation_size
    if (flags & 0x1000) and off + rotation_size <= end:
        off += rotation_size  # Fine residual channel (optional refinement layer)
    if (flags & 0x0800) and off + rotation_size <= end:
        ptr, cnt, axis = struct.unpack_from(">IHH", payload, off)
        if ptr and cnt and not rots:
            rots = _read_hinge_keys(payload, ptr, cnt, axis, SCALE_COARSE)
        off += rotation_size
    if (flags & 0x0400) and off + rotation_size <= end:
        ptr, cnt, axis = struct.unpack_from(">IHH", payload, off)
        if ptr and cnt and not rots:
            rots = _read_hinge_keys(payload, ptr, cnt, axis, SCALE_FINE)
        off += rotation_size
    if (flags & 0x0004) and off + rotation_size <= end:
        ptr, cnt = struct.unpack_from(">II", payload, off)
        if ptr and cnt and not rots:
            rots = _read_s16_rotation_keys(payload, ptr, cnt)
    return YanmTrack(
        bone_hash=bhash,
        bone_name=CORE_BONE_HASHES.get(bhash),
        flags=flags,
        translations=tuple(trans),
        rotations=tuple(rots),
    )

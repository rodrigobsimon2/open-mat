"""Read Yuke's .pac archives, YZLI blobs, and YCX collision files (cage & fighter).

Verified on DAT/stage/octagon_00.pac (octagon.ycx: 1 floor + 8 cage walls,
apothem 463 cm, panel 420x20x200 cm) and DAT/chara/001/001.pac -> col.pac
(0.ycx: 42 spheres, 1.ycx: 16 spheres). See docs/fisica_animacao_3d.md.

Coordinate conversion to Godot 4.x:
- Game units are centimeters with -Y up.
- Godot units are meters with +Y up: (x, y, z)_godot = (x/100, -y/100, z/100).

Example:
    python3 -m tools.ycx_reader octagon.ycx octagon_godot.json
"""

from __future__ import annotations

import json
import struct
import sys
import zlib
from dataclasses import asdict, dataclass
from pathlib import Path

PAC_ENTRY_BYTES = 32
YCX_HEADER_BYTES = 16
YCX_RECORD_BYTES = 64
YZLI_MAGIC = b"YZLI"
CM_TO_METERS = 0.01

CORE_BONE_NAMES: tuple[str, ...] = (
    "Bip",
    "Bip Pelvis",
    "Bip L Thigh",
    "Bip L Calf",
    "Bip L Foot",
    "Bip L Toe0",
    "Bip R Thigh",
    "Bip R Calf",
    "Bip R Foot",
    "Bip R Toe0",
    "Bip Spine",
    "Bip Spine1",
    "Bip Spine2",
    "Bip Neck",
    "Bip Head",
    "Bip L Clavicle",
    "Bip L UpperArm",
    "Bip L Forearm",
    "Bip L Hand",
    "Bip R Clavicle",
    "Bip R UpperArm",
    "Bip R Forearm",
    "Bip R Hand",
)


class YcxFormatError(ValueError):
    """Raised when a .pac, YZLI, or .ycx payload is truncated or malformed."""


def bone_hash(name: str) -> int:
    """Compute Yuke's 32-bit bone name hash: rol32(h, 7) ^ byte.

    Example: bone_hash("Bip Pelvis") == 0x347D3654.
    """
    value = 0
    for byte in name.encode("ascii"):
        value = (((value << 7) | (value >> 25)) & 0xFFFFFFFF) ^ byte
    return value


CORE_BONE_HASHES: dict[int, str] = {
    **{bone_hash(name): name for name in CORE_BONE_NAMES},
    0x3E8B9726: "root_A",
    0x3E8B97A6: "root_B",
}


@dataclass(frozen=True)
class PacEntry:
    name: str
    ext: str
    size: int
    offset: int
    flags: int

    @property
    def filename(self) -> str:
        return f"{self.name}.{self.ext}" if self.ext else self.name


@dataclass(frozen=True)
class YcxCollider:
    bone_hash: int
    bone_name: str | None
    group_id: int
    shape: str
    pos_cm: tuple[float, float, float]
    rot_xyzw: tuple[float, float, float, float]
    size_cm: tuple[float, float, float]

    def to_godot_meters(self) -> dict[str, object]:
        """Convert cm / Y-down collider into Godot meters / Y-up dictionary."""
        px, py, pz = self.pos_cm
        qx, qy, qz, qw = self.rot_xyzw
        sx, sy, sz = self.size_cm
        return {
            "bone_hash": f"0x{self.bone_hash:08x}",
            "bone_name": self.bone_name,
            "group_id": self.group_id,
            "shape": self.shape,
            "position_m": [round(px * CM_TO_METERS, 4), round(-py * CM_TO_METERS, 4), round(pz * CM_TO_METERS, 4)],
            "rotation_xyzw": [round(-qx, 5), round(qy, 5), round(-qz, 5), round(qw, 5)],
            "size_m": [round(sx * CM_TO_METERS, 4), round(sy * CM_TO_METERS, 4), round(sz * CM_TO_METERS, 4)],
        }


def parse_pac(blob: bytes) -> list[PacEntry]:
    """Parse a 32-byte-entry Yuke's .pac container header."""
    if len(blob) < 16:
        raise YcxFormatError(f"pac too small ({len(blob)} B); expected >= 16 B")
    count, _ver, _pad, hdr_off = struct.unpack_from(">4I", blob, 0)
    end = hdr_off + count * PAC_ENTRY_BYTES
    if end > len(blob):
        raise YcxFormatError(f"pac directory {hdr_off}+{count}*32 exceeds {len(blob)} B")
    entries: list[PacEntry] = []
    for index in range(count):
        at = hdr_off + index * PAC_ENTRY_BYTES
        name = blob[at : at + 16].split(b"\x00", 1)[0].decode("ascii", "ignore")
        ext = blob[at + 16 : at + 20].split(b"\x00", 1)[0].decode("ascii", "ignore")
        size, offset, flags = struct.unpack_from(">3I", blob, at + 20)
        if offset + size > len(blob):
            raise YcxFormatError(f"pac entry {name}.{ext} ({offset}+{size}) exceeds {len(blob)} B")
        entries.append(PacEntry(name, ext, size, offset, flags))
    return entries


def extract_pac_entry(blob: bytes, filename: str) -> bytes:
    """Return raw bytes for one named entry inside a .pac archive."""
    for entry in parse_pac(blob):
        if entry.filename == filename:
            return blob[entry.offset : entry.offset + entry.size]
    raise YcxFormatError(f"entry {filename!r} not found in pac")


def decompress_yzli(blob: bytes) -> bytes:
    """Decompress a YZLI-wrapped payload (16-byte header + zlib stream)."""
    if len(blob) < 16 or blob[:4] != YZLI_MAGIC:
        raise YcxFormatError(f"expected YZLI magic; got {blob[:4]!r}")
    expected_size = struct.unpack_from("<I", blob, 4)[0]
    raw = zlib.decompress(blob[16:])
    if len(raw) != expected_size:
        raise YcxFormatError(f"YZLI size {len(raw)}; expected {expected_size}")
    return raw


def parse_ycx(blob: bytes) -> list[YcxCollider]:
    """Parse a YCX collision file (16 B header + N * 64 B records)."""
    if len(blob) < YCX_HEADER_BYTES:
        raise YcxFormatError(f"ycx too small ({len(blob)} B); expected >= 16 B")
    count = struct.unpack_from(">I", blob, 0)[0]
    expected = YCX_HEADER_BYTES + count * YCX_RECORD_BYTES
    if len(blob) < expected:
        raise YcxFormatError(f"ycx count {count} needs {expected} B; got {len(blob)} B")
    colliders: list[YcxCollider] = []
    for index in range(count):
        at = YCX_HEADER_BYTES + index * YCX_RECORD_BYTES
        bhash, group_id, _pad, shape_id = struct.unpack_from(">4I", blob, at)
        fl = struct.unpack_from(">12f", blob, at + 16)
        shape = {0: "sphere", 1: "box"}.get(shape_id, f"unknown_{shape_id}")
        colliders.append(
            YcxCollider(
                bone_hash=bhash,
                bone_name=CORE_BONE_HASHES.get(bhash),
                group_id=group_id,
                shape=shape,
                pos_cm=(fl[0], fl[1], fl[2]),
                rot_xyzw=(fl[4], fl[5], fl[6], fl[7]),
                size_cm=(fl[8], fl[9], fl[10]),
            )
        )
    return colliders


def main(input_path: Path, output_path: Path) -> None:
    blob = input_path.read_bytes()
    colliders = parse_ycx(blob)
    payload = {
        "source": str(input_path),
        "units": "meters_y_up_godot",
        "count": len(colliders),
        "colliders": [c.to_godot_meters() for c in colliders],
    }
    output_path.write_text(json.dumps(payload, indent=2) + "\n")
    print(f"Exported {len(colliders)} YCX colliders -> {output_path}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.ycx_reader <input.ycx> <output.json>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

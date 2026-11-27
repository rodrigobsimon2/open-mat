"""Recover original S_bar1 HUD atlases from UFC3's Xenos texture containers.

Only converts texture layout/endianness; no drawing or recoloring is performed.
The original MAD definitions and texture identities are retained for provenance.
Usage: python3 -m tools.export_stamina_hud_assets godot/assets/hud/stamina_original
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.ycx_reader import extract_pac_entry


@dataclass(frozen=True)
class XenosTexture:
    width: int
    height: int
    block_bytes: int
    fourcc: str
    endian: int
    tiled: bool


def texture_header(blob: bytes) -> XenosTexture:
    """Read the 52-byte '360' wrapper and its six Xenos fetch words."""
    if len(blob) < 52 or blob[:4] != b"360\0":
        raise ValueError(f"texture prefix {blob[:4]!r}; expected 52-byte 360 header")
    words = struct.unpack_from(">13I", blob)
    format_id = words[8] & 63
    if format_id not in (18, 19, 20):
        raise ValueError(f"GPU format {format_id}; expected DXT1/3/5 (18/19/20)")
    width, height = (words[9] & 8191) + 1, ((words[9] >> 13) & 8191) + 1
    if width % 4 or height % 4:
        raise ValueError(f"dimensions {width}x{height}; expected multiples of four")
    endian = (words[8] >> 6) & 3
    if endian not in (0, 1):
        raise ValueError(f"endian mode {endian}; expected none(0) or 8in16(1)")
    return XenosTexture(
        width,
        height,
        8 if format_id == 18 else 16,
        {18: "DXT1", 19: "DXT3", 20: "DXT5"}[format_id],
        endian,
        bool(words[7] & 0x80000000),
    )


def tiled_block_offset(x: int, y: int, pitch: int, block_bytes: int) -> int:
    """Xenos TiledOffset2D address in bytes; x/y/pitch are compressed blocks.

    Bit-layout reference: Xenia texture_address.h / texture_util.cc.
    """
    if x < 0 or y < 0 or pitch <= 0 or block_bytes not in (8, 16):
        raise ValueError(
            f"tile arguments {(x, y, pitch, block_bytes)}; expected nonnegative x/y, positive pitch and 8/16-byte blocks"
        )
    log_bpp = block_bytes.bit_length() - 1
    pitch = (pitch + 31) & ~31
    macro = ((y >> 5) * (pitch >> 5) + (x >> 5)) << (log_bpp + 7)
    micro = ((x & 7) + ((y & 6) << 2)) << log_bpp
    offset = macro + ((micro & ~15) << 1) + (micro & 15)
    offset += ((y & 8) << (3 + log_bpp)) + ((y & 1) << 4)
    return (
        ((offset & ~511) << 3)
        + ((offset & 448) << 2)
        + (offset & 63)
        + ((y & 16) << 7)
        + ((((y & 8) >> 2) + (x >> 3)) & 3) * 64
    )


def linear_blocks(blob: bytes, header: XenosTexture) -> bytes:
    """Read only mip zero, discarding tile padding outside declared dimensions."""
    payload = blob[52:]
    width, height = header.width // 4, header.height // 4
    result = bytearray(width * height * header.block_bytes)
    for y in range(height):
        for x in range(width):
            source = (
                tiled_block_offset(x, y, width, header.block_bytes)
                if header.tiled
                else (y * width + x) * header.block_bytes
            )
            if source + header.block_bytes > len(payload):
                raise ValueError(
                    f"texture block at {source}; expected {header.block_bytes} bytes within payload {len(payload)}"
                )
            block = payload[source : source + header.block_bytes]
            if header.endian == 1:
                block = bytes(
                    value
                    for at in range(0, len(block), 2)
                    for value in (block[at + 1], block[at])
                )
            target = (y * width + x) * header.block_bytes
            result[target : target + header.block_bytes] = block
    return bytes(result)


def standard_dds(header: XenosTexture, pixels: bytes) -> bytes:
    """Wrap linear DXT blocks in a standard DDS mip-zero header."""
    result = bytearray(128)
    result[:4] = b"DDS "
    struct.pack_into(
        "<7I", result, 4, 124, 0x81007, header.height, header.width, len(pixels), 0, 1
    )
    struct.pack_into("<2I", result, 76, 32, 4)
    result[84:88] = header.fourcc.encode("ascii")
    struct.pack_into("<I", result, 108, 0x1000)
    return bytes(result) + pixels


def convert_texture(blob: bytes) -> bytes:
    """Convert a supported original HUD Xenos texture into DDS without artwork edits."""
    header = texture_header(blob)
    return standard_dds(header, linear_blocks(blob, header))


def export_hud(outer_pac: bytes, output: Path) -> dict[str, object]:
    """Export both original side atlases and shared segments with exact source hashes."""
    output.mkdir(parents=True, exist_ok=True)
    records = []
    for side in ("left", "right"):
        basename = f"S_bar1_{side}"
        nested = extract_pac_entry(outer_pac, basename + ".pac")
        texture_pac = extract_pac_entry(nested, basename + ".tex")
        for stem in (basename, "S_barSub"):
            original = extract_pac_entry(texture_pac, stem + ".dds")
            name = f"{side}_{stem}.dds"
            converted = convert_texture(original)
            (output / name).write_bytes(converted)
            records.append(
                {
                    "file": name,
                    "source_sha256": hashlib.sha256(original).hexdigest(),
                    "dds_sha256": hashlib.sha256(converted).hexdigest(),
                    **asdict(texture_header(original)),
                }
            )
    manifest: dict[str, object] = {
        "source": "DAT/hud/exh_ppv.pac",
        "source_sha256": hashlib.sha256(outer_pac).hexdigest(),
        "textures": records,
        "conversion": "Xenos 2D tiled DXT mip0, 8in16 endian swap; source artwork unchanged",
    }
    (output / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "output",
        type=Path,
        nargs="?",
        default=Path("godot/assets/hud/stamina_original"),
    )
    args = parser.parse_args()
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(
        item for item in inventory["entries"] if item["path"] == "DAT/hud/exh_ppv.pac"
    )
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        original = stream.read(entry["size"])
    print(json.dumps(export_hud(original, args.output), indent=2))


if __name__ == "__main__":
    main()

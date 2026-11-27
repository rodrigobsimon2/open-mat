"""Decode the original MCT2 eye texture into lossless RGBA DDS for Godot.

MCT2 stores two BC1 component streams (RGB and green-channel alpha), with
endpoints/selectors independently LZX-framed. No generated artwork is used.
Usage: python3 -m tools.export_fighter_eye_assets
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from dataclasses import dataclass
from pathlib import Path

from tools.lzx_texture import TextureLzxDecoder
from tools.ycx_reader import extract_pac_entry

Rgb = tuple[int, int, int]


@dataclass(frozen=True)
class Bc1Planes:
    endpoints: bytes
    selectors: bytes


def decode_component(source: bytes, decoder: TextureLzxDecoder) -> Bc1Planes:
    """Decode the two independent LZX planes in an MCT2 component region."""
    if len(source) < 28 or source[:4] != bytes.fromhex("46af0081"):
        raise ValueError(
            f"MCT2 component prefix {source[:4].hex()}; expected 46af0081 and 24-byte header"
        )
    cursor, planes = 24, []
    while cursor + 9 <= len(source):
        packet_size = struct.unpack_from(">I", source, cursor)[0]
        if (
            packet_size < 10
            or cursor + 4 + packet_size > len(source)
            or source[cursor + 4] != 255
        ):
            raise ValueError(
                f"MCT2 packet at {cursor}, size {packet_size}; expected bounded FF-prefixed packet"
            )
        unpacked, compressed = struct.unpack_from(">HH", source, cursor + 5)
        if compressed + 5 > packet_size:
            raise ValueError(
                f"MCT2 compressed size {compressed}; expected <= {packet_size-5}"
            )
        planes.append(
            decoder.decode(source[cursor + 9 : cursor + 9 + compressed], unpacked)
        )
        cursor += 4 + packet_size
    if cursor != len(source) or len(planes) != 2 or len(planes[0]) != len(planes[1]):
        raise ValueError(
            f"MCT2 planes {len(planes)}, consumed {cursor}/{len(source)}; expected two equal complete planes"
        )
    return Bc1Planes(planes[0], planes[1])


def rgb565(value: int) -> Rgb:
    """Expand BC1 RGB565 endpoints to GPU-style 8-bit channels."""
    red, green, blue = (value >> 11) & 31, (value >> 5) & 63, value & 31
    return (
        (red << 3) | (red >> 2),
        (green << 2) | (green >> 4),
        (blue << 3) | (blue >> 2),
    )


def bc1_palette(endpoints: bytes) -> tuple[Rgb, Rgb, Rgb, Rgb]:
    """Decode the four BC1 colors, including the three-color/zero case."""
    first, second = struct.unpack("<2H", endpoints)
    a, b = rgb565(first), rgb565(second)
    if first > second:
        return (
            a,
            b,
            tuple((2 * x + y) // 3 for x, y in zip(a, b)),
            tuple((x + 2 * y) // 3 for x, y in zip(a, b)),
        )
    return a, b, tuple((x + y) // 2 for x, y in zip(a, b)), (0, 0, 0)


def decode_mip(
    width: int, height: int, block_start: int, color: Bc1Planes, alpha: Bc1Planes
) -> bytes:
    """Recombine original color/green-alpha component texels for one mip."""
    pixels = bytearray(width * height * 4)
    blocks_w = max(1, (width + 3) // 4)
    for by in range(max(1, (height + 3) // 4)):
        for bx in range(blocks_w):
            block = block_start + by * blocks_w + bx
            offset = block * 4
            colors, alphas = bc1_palette(
                color.endpoints[offset : offset + 4]
            ), bc1_palette(alpha.endpoints[offset : offset + 4])
            ci, ai = (
                struct.unpack_from("<I", color.selectors, offset)[0],
                struct.unpack_from("<I", alpha.selectors, offset)[0],
            )
            for texel in range(16):
                x, y = bx * 4 + texel % 4, by * 4 + texel // 4
                if x < width and y < height:
                    at = (y * width + x) * 4
                    pixels[at : at + 4] = bytes(
                        (
                            *colors[(ci >> (texel * 2)) & 3],
                            alphas[(ai >> (texel * 2)) & 3][1],
                        )
                    )
    return bytes(pixels)


def rgba_dds_header(width: int, height: int, levels: int) -> bytes:
    """Create a standard RGBA8 DDS header, retaining all decoded source mips."""
    header = bytearray(128)
    header[:4] = b"DDS "
    flags = 0x100F | (0x20000 if levels > 1 else 0)
    struct.pack_into("<7I", header, 4, 124, flags, height, width, width * 4, 0, levels)
    struct.pack_into(
        "<8I", header, 76, 32, 0x41, 0, 32, 0xFF, 0xFF00, 0xFF0000, 0xFF000000
    )
    struct.pack_into("<I", header, 108, 0x401008 if levels > 1 else 0x1000)
    return bytes(header)


def decode_mct2(source: bytes, decoder: TextureLzxDecoder | None = None) -> bytes:
    """Decode supported original BC3-source MCT2 packets without native dependencies."""
    if len(source) < 160 or source[:4] != b"MCT2" or source[28:32] != b"DDS ":
        raise ValueError(
            f"MCT2 header {source[:4]!r}; expected 160-byte wrapper with embedded DDS"
        )
    _, color_size, color_at, alpha_size, alpha_at, _, _ = struct.unpack_from(
        ">7I", source
    )
    height, width = struct.unpack_from("<2I", source, 28 + 12)
    levels = max(1, struct.unpack_from("<I", source, 28 + 28)[0])
    if source[28 + 84 : 28 + 88] != b"DXT5" or not (
        0 < width <= 4096 and 0 < height <= 4096 and levels <= 13
    ):
        raise ValueError(
            f"MCT2 image {width}x{height}/{levels}; expected bounded DXT5 source"
        )
    if min(color_at, alpha_at) < 160 or max(
        color_at + color_size, alpha_at + alpha_size
    ) > len(source):
        raise ValueError(
            "MCT2 component range outside source; expected bounded stream regions"
        )
    lzx = decoder or TextureLzxDecoder()
    color = decode_component(source[color_at : color_at + color_size], lzx)
    alpha = decode_component(source[alpha_at : alpha_at + alpha_size], lzx)
    return recompose_mips(width, height, levels, color, alpha)


def recompose_mips(
    width: int, height: int, levels: int, color: Bc1Planes, alpha: Bc1Planes
) -> bytes:
    """Validate plane extents and assemble the complete RGBA DDS mip chain."""
    count = sum(
        max(1, (max(1, width >> i) + 3) // 4) * max(1, (max(1, height >> i) + 3) // 4)
        for i in range(levels)
    )
    if any(
        len(plane) != count * 4
        for plane in (
            color.endpoints,
            color.selectors,
            alpha.endpoints,
            alpha.selectors,
        )
    ):
        raise ValueError(
            f"MCT2 plane extents; expected {count*4} bytes per component plane"
        )
    chunks = [rgba_dds_header(width, height, levels)]
    block = 0
    for index in range(levels):
        w, h = max(1, width >> index), max(1, height >> index)
        chunks.append(decode_mip(w, h, block, color, alpha))
        block += max(1, (w + 3) // 4) * max(1, (h + 3) // 4)
    return b"".join(chunks)


def complete_runtime_mips(recovered: bytes) -> bytes:
    """Retain original RGBA levels and append box-filtered tails required by Godot."""
    height, width = struct.unpack_from("<2I", recovered, 12)
    levels = struct.unpack_from("<I", recovered, 28)[0]
    w, h = max(1, width >> (levels - 1)), max(1, height >> (levels - 1))
    pixels = recovered[-w * h * 4 :]
    chunks = [recovered[128:]]
    while w > 1 or h > 1:
        pixels = half_rgba(pixels, w, h)
        w, h = max(1, w // 2), max(1, h // 2)
        chunks.append(pixels)
        levels += 1
    return rgba_dds_header(width, height, levels) + b"".join(chunks)


def half_rgba(pixels: bytes, width: int, height: int) -> bytes:
    """Average 2x2 RGBA texels, clamping the dimension already reduced to one."""
    if width < 1 or height < 1 or len(pixels) != width * height * 4:
        raise ValueError(
            f"RGBA mip {width}x{height}/{len(pixels)}; expected positive dimensions and width*height*4 bytes"
        )
    output = bytearray()
    for y in range(max(1, height // 2)):
        for x in range(max(1, width // 2)):
            indices = [
                (min(height - 1, y * 2 + dy) * width + min(width - 1, x * 2 + dx)) * 4
                for dy in range(2)
                for dx in range(2)
            ]
            output.extend(
                sum(pixels[at + channel] for at in indices) // 4 for channel in range(4)
            )
    return bytes(output)


def export_eye(
    source: bytes,
    destination: Path,
    original_destination: Path,
    source_name: str = "001_eye.dds",
) -> dict[str, object]:
    """Export loadable DDS files and retain the original mip chain outside Godot.

    Example: export_eye(lash_mct2, Path("eyelash_diffuse.dds"), Path("orig.dds"),
    "001_eyelash.dds") also serves the eyelash card texture (24/11/2026).
    """
    recovered = decode_mct2(source)
    height, width = struct.unpack_from("<2I", recovered, 12)
    levels = struct.unpack_from("<I", recovered, 28)[0]
    destination.parent.mkdir(parents=True, exist_ok=True)
    original_destination.parent.mkdir(parents=True, exist_ok=True)
    original_destination.write_bytes(recovered)
    runtime = complete_runtime_mips(recovered)
    destination.write_bytes(runtime)
    runtime_path = destination.with_name(destination.stem + "_runtime.dds")
    runtime_path.write_bytes(runtime)
    report: dict[str, object] = {
        "source": f"DAT/chara/001/001.pac/all.tex/{source_name}",
        "source_sha256": hashlib.sha256(source).hexdigest(),
        "output_sha256": hashlib.sha256(runtime).hexdigest(),
        "original_file": str(original_destination),
        "original_sha256": hashlib.sha256(recovered).hexdigest(),
        "output_bytes": len(runtime),
        "format": f"RGBA8 DDS, {width}x{height}, {levels} original + derived mip levels",
        "method": "MCT2 separate BC1 RGB/green-alpha planes, independent 19-bit-window LZX frames",
        "generated_artwork": False,
        "runtime_file": runtime_path.name,
        "runtime_sha256": hashlib.sha256(runtime).hexdigest(),
        "runtime_mips": f"{levels} original levels unchanged; smaller levels box-filtered from the last original level",
        "visual_validation": "pending human operator",
    }
    destination.with_suffix(".json").write_text(json.dumps(report, indent=2) + "\n")
    return report


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "output",
        type=Path,
        nargs="?",
        default=Path("godot/assets/fighters/001/eyes/eye_diffuse.dds"),
    )
    parser.add_argument(
        "--original-output",
        type=Path,
        default=Path("analysis/eye_assets/eye_diffuse_original.dds"),
        help="Preserve the four original mip levels outside the Godot asset tree",
    )
    args = parser.parse_args()
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(
        e for e in inventory["entries"] if e["path"] == "DAT/chara/001/001.pac"
    )
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        pac = stream.read(entry["size"])
    textures = extract_pac_entry(pac, "all.tex")
    eye = extract_pac_entry(textures, "001_eye.dds")
    print(json.dumps(export_eye(eye, args.output, args.original_output), indent=2))
    # The eyes part's yVMouthpiece mesh is the eyelash card; opaque it drew white
    # crescents around both eyes (render check 24/11/2026, docs/olhos_lutadores.md).
    lash = extract_pac_entry(textures, "001_eyelash.dds")
    lash_out = args.output.with_name("eyelash_diffuse.dds")
    lash_original = args.original_output.with_name("eyelash_diffuse_original.dds")
    print(json.dumps(export_eye(lash, lash_out, lash_original, "001_eyelash.dds"), indent=2))


if __name__ == "__main__":
    main()

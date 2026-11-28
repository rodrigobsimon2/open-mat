"""Export fighter 001's original skin and trunks textures as Godot-ready PNGs.

Source: DAT/chara/001/001.pac -> all.tex (MCT2 packets, decoded by
tools.export_fighter_eye_assets.decode_mct2 with XMemCompress frames).
Channels observed on the decoded images (28/11/2026):
- 001_skin: RGB diffuse atlas (body, face, ears, hands, feet, teeth), A = specular mask.
- 001_skin_n / 001_trunks_n / wrinkles_n: DXT5nm normals, X in A, Y in G (unsigned),
  B = 0 (R carries a separate mask). Detail is strong (pores, body hair): the game
  scales it in its skin shader, Open Mat uses normal_scale 0.25 (skin) / 0.1 (trunks,
  whose relief also embosses the printed branding) after a side-by-side render. Z is rebuilt as sqrt(1 - x^2 - y^2); Y is flipped from
  the Xbox (DirectX) convention to Godot's OpenGL convention.
- 001_trunks_c/_c2: printed trunks (real-fighter branding); not exported, the trunks
  keep the corner colour with the original fabric normal map.
Outputs: skin_diffuse.png, skin_roughness.png (1 - 0.55*spec), skin_normal.png,
trunks_normal.png and textures.json (hashes).

Example:
    python3 -m tools.export_fighter_textures godot/assets/fighters/001/textures
"""

from __future__ import annotations

import hashlib
import json
import math
import struct
import sys
import zlib
from pathlib import Path

from tools.export_fighter_eye_assets import decode_mct2
from tools.ycx_reader import extract_pac_entry

FIGHTER_PAC = "DAT/chara/001/001.pac"
SPECULAR_TO_ROUGHNESS = 0.55
ROUGHNESS_BASE = 0.92


def write_png(path: Path, width: int, height: int, pixels: bytes, channels: int) -> None:
    color_type = {1: 0, 3: 2, 4: 6}[channels]
    stride = width * channels
    raw = b"".join(b"\0" + pixels[y * stride : (y + 1) * stride] for y in range(height))

    def chunk(tag: bytes, data: bytes) -> bytes:
        return (
            struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
        )

    header = struct.pack(">IIBBBBB", width, height, 8, color_type, 0, 0, 0)
    path.write_bytes(
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", header)
        + chunk(b"IDAT", zlib.compress(raw, 9))
        + chunk(b"IEND", b"")
    )


def top_level(dds: bytes) -> tuple[int, int, bytes]:
    height, width = struct.unpack_from("<2I", dds, 12)
    return width, height, dds[128 : 128 + width * height * 4]


def rgb_of(rgba: bytes) -> bytes:
    out = bytearray(len(rgba) // 4 * 3)
    out[0::3], out[1::3], out[2::3] = rgba[0::4], rgba[1::4], rgba[2::4]
    return bytes(out)


def roughness_from_specular(rgba: bytes) -> bytes:
    """Godot cannot invert a channel: bake roughness = base - k * specular mask."""
    table = bytes(
        max(0, min(255, round(255 * (ROUGHNESS_BASE - SPECULAR_TO_ROUGHNESS * a / 255))))
        for a in range(256)
    )
    return rgba[3::4].translate(table)


def normal_from_dxt5nm(rgba: bytes) -> bytes:
    """Rebuild an OpenGL tangent-space normal map from X=A, Y=G (DirectX Y)."""
    lookup: dict[tuple[int, int], bytes] = {}
    out = bytearray(len(rgba) // 4 * 3)
    for index in range(len(rgba) // 4):
        key = (rgba[index * 4 + 3], rgba[index * 4 + 1])
        texel = lookup.get(key)
        if texel is None:
            x = key[0] / 127.5 - 1.0
            y = -(key[1] / 127.5 - 1.0)  # DirectX -> OpenGL
            z = math.sqrt(max(0.0, 1.0 - x * x - y * y))
            texel = bytes(round((v * 0.5 + 0.5) * 255) for v in (x, y, z))
            lookup[key] = texel
        out[index * 3 : index * 3 + 3] = texel
    return bytes(out)


def export(textures: bytes, output: Path) -> dict[str, object]:
    output.mkdir(parents=True, exist_ok=True)
    report: dict[str, object] = {"source": f"{FIGHTER_PAC}/all.tex", "files": {}}
    jobs = (
        ("001_skin.dds", "skin_diffuse.png", rgb_of, 3),
        ("001_skin.dds", "skin_roughness.png", roughness_from_specular, 1),
        ("001_skin_n.dds", "skin_normal.png", normal_from_dxt5nm, 3),
        ("001_trunks_n.dds", "trunks_normal.png", normal_from_dxt5nm, 3),
    )
    decoded: dict[str, tuple[int, int, bytes]] = {}
    for source, name, convert, channels in jobs:
        if source not in decoded:
            decoded[source] = top_level(decode_mct2(extract_pac_entry(textures, source)))
        width, height, rgba = decoded[source]
        target = output / name
        write_png(target, width, height, convert(rgba), channels)
        report["files"][name] = {
            "from": source,
            "size": [width, height],
            "sha256": hashlib.sha256(target.read_bytes()).hexdigest(),
        }
    (output / "textures.json").write_text(json.dumps(report, indent=2) + "\n")
    return report


def main(argv: list[str]) -> None:
    output = Path(argv[1] if len(argv) > 1 else "godot/assets/fighters/001/textures")
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(e for e in inventory["entries"] if e["path"] == FIGHTER_PAC)
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        pac = stream.read(entry["size"])
    print(json.dumps(export(extract_pac_entry(pac, "all.tex"), output), indent=2))


if __name__ == "__main__":
    main(sys.argv)

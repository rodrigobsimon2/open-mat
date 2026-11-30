#!/usr/bin/env python3
"""Export the original referee's uniform (black polo, trousers with belt,
shoes and grey latex gloves) for the generic referee.

Operator, 30/11/2026: "pode por os juizes com essas calças e camisa polo,
assim como está o herb dean ... veja como ele é montado". The original's
UFC referees are full models in DAT/chara/500-507 (yVHumanSkin skin,
yVFurSurface clothing, "glove" meshes); 501 wears the plain black polo
(no logo), trousers with belt and grey latex gloves. Only the clothing and
the gloved hands are taken, never his head, face, hair or skin: the
referee keeps his generic CAF head (tools/export_caf_characters.py
"referee_polo").

- 501.ymx meshes 0 and 1: the uniform, left and right halves (polo,
  trousers, belt, shoes). The gloved hands (501_g.ymx) are left out
  (operator 30/11/2026: no gloves).
- Texture: 501_color / 501_color_n (MCT2), masked to the texels those
  meshes use (everything else, his face included, is cleared), so no
  likeness is shipped. Normal: DXT5nm to an OpenGL normal map.
- The skin keeps the model's own inverse binds: CafCharacter re-binds the
  meshes by bone name ("keep_binds"), so the uniform follows the animated
  rig with the original's rest pose.

Outputs (godot/assets/referee/outfit): polo_outfit.glb, polo_color.png,
polo_normal.png, polo_outfit.json.

Usage: python3 -m tools.export_referee_outfit [output_dir]
"""

from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

from tools.export_fighter_eye_assets import decode_mct2
from tools.export_fighter_textures import normal_from_dxt5nm, rgb_of, top_level, write_png
from tools.export_godot_assets import extract_pac_entry, parse_pac
from tools.jboy_to_glb import JboyModel, build_glb, merge_rigged_models, parse_jboy

SOURCE = "DAT/chara/501/501.pac"
# Clothing only: the latex gloves made him look like a sanitation worker
# (operator 30/11/2026); the generic hands stay.
PARTS = (("501.ymx", (0, 1)),)
# The skin ring between forearm and hand (501.ymx mesh 2): the generic CAF arm
# and hand leave a gap there (a fighter's sleeve or tape hides it). Exported
# on its own and painted in the generic skin tone at runtime (no texture).
WRIST_PARTS = (("501.ymx", (2,)),)
DEFAULT_OUTPUT = Path(__file__).resolve().parent.parent / "godot/assets/referee/outfit"
DILATE_PX = 3
CLEAR_RGB = (8, 8, 9)
FLAT_NORMAL = (128, 128, 255)


def read_pac() -> bytes:
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(e for e in inventory["entries"] if e["path"] == SOURCE)
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        return stream.read(entry["size"])


def uniform_model(pac: bytes, parts: tuple = PARTS) -> JboyModel:
    entries = {e.filename: e for e in parse_pac(pac)}
    picked = []
    for filename, indices in parts:
        entry = entries[filename]
        model = parse_jboy(pac[entry.offset : entry.offset + entry.size])
        meshes = tuple(m for m in model.meshes if m.index in indices)
        picked.append((filename, JboyModel(bones=model.bones, meshes=meshes, textures=model.textures)))
    return merge_rigged_models(picked)


def uv_mask(model: JboyModel, width: int, height: int) -> bytearray:
    """1 where a kept triangle covers the texel (UV rasterised, then dilated)."""
    mask = bytearray(width * height)
    for mesh in model.meshes:
        uvs = mesh.uvs
        tris = mesh.triangles
        for t in range(0, len(tris) - 2, 3):
            pts = [(uvs[i][0] * width, uvs[i][1] * height) for i in tris[t : t + 3]]
            _fill_triangle(mask, width, height, pts)
    for _ in range(DILATE_PX):
        mask = _dilate(mask, width, height)
    return mask


def _fill_triangle(mask: bytearray, width: int, height: int, pts: list[tuple[float, float]]) -> None:
    (x0, y0), (x1, y1), (x2, y2) = pts
    min_x = max(int(min(x0, x1, x2)), 0)
    max_x = min(int(max(x0, x1, x2)) + 1, width - 1)
    min_y = max(int(min(y0, y1, y2)), 0)
    max_y = min(int(max(y0, y1, y2)) + 1, height - 1)
    area = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0)
    if abs(area) < 1e-9:
        return
    for y in range(min_y, max_y + 1):
        py = y + 0.5
        for x in range(min_x, max_x + 1):
            px = x + 0.5
            w0 = ((x1 - px) * (y2 - py) - (x2 - px) * (y1 - py)) / area
            w1 = ((x2 - px) * (y0 - py) - (x0 - px) * (y2 - py)) / area
            if w0 >= -0.01 and w1 >= -0.01 and 1.0 - w0 - w1 >= -0.01:
                mask[y * width + x] = 1


def _dilate(mask: bytearray, width: int, height: int) -> bytearray:
    out = bytearray(mask)
    for y in range(height):
        row = y * width
        for x in range(width):
            if mask[row + x]:
                continue
            if (x > 0 and mask[row + x - 1]) or (x < width - 1 and mask[row + x + 1]) or (
                y > 0 and mask[row - width + x]
            ) or (y < height - 1 and mask[row + width + x]):
                out[row + x] = 1
    return out


def masked(rgb: bytes, mask: bytearray, fill: tuple[int, int, int]) -> bytes:
    out = bytearray(rgb)
    for index, covered in enumerate(mask):
        if not covered:
            out[index * 3 : index * 3 + 3] = bytes(fill)
    return bytes(out)


def export(output: Path) -> dict[str, object]:
    output.mkdir(parents=True, exist_ok=True)
    pac = read_pac()
    model = uniform_model(pac)
    (output / "polo_outfit.glb").write_bytes(build_glb(model))
    (output / "polo_wrists.glb").write_bytes(build_glb(uniform_model(pac, WRIST_PARTS)))
    textures = extract_pac_entry(pac, "all.tex")
    width, height, color = top_level(decode_mct2(extract_pac_entry(textures, "501_color.dds")))
    mask = uv_mask(model, width, height)
    write_png(output / "polo_color.png", width, height, masked(rgb_of(color), mask, CLEAR_RGB), 3)
    n_width, n_height, normal = top_level(decode_mct2(extract_pac_entry(textures, "501_color_n.dds")))
    n_mask = mask if (n_width, n_height) == (width, height) else uv_mask(model, n_width, n_height)
    write_png(output / "polo_normal.png", n_width, n_height, masked(normal_from_dxt5nm(normal), n_mask, FLAT_NORMAL), 3)
    report = {
        "source": SOURCE,
        "parts": [{"file": f, "meshes": list(i)} for f, i in PARTS],
        "meshes": len(model.meshes),
        "bones": len(model.bones),
        "covered_texels": sum(mask),
        "files": {
            name: hashlib.sha256((output / name).read_bytes()).hexdigest()
            for name in ("polo_outfit.glb", "polo_wrists.glb", "polo_color.png", "polo_normal.png")
        },
    }
    (output / "polo_outfit.json").write_text(json.dumps(report, indent=1) + "\n")
    return report


def main(argv: list[str]) -> None:
    print(json.dumps(export(Path(argv[1]) if len(argv) > 1 else DEFAULT_OUTPUT), indent=1))


if __name__ == "__main__":
    main(sys.argv)

"""Batch-export pure-grappling assets (catalog, cage, fighter GLB, animations, DDS).

Produces a self-contained bundle ready to import into Godot 4.x without touching
godot/ or modifying the ISO. Uses only verified parsers in tools/.

Example:
    PYTHONPATH=. python3 -m tools.export_godot_assets analysis/motion_assets/godot_bundle
"""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import asdict
from pathlib import Path

from tools.grappling_catalog import export_catalog
from tools.jboy_to_glb import build_glb, merge_rigged_models, merge_static_models, parse_jboy
from tools.motion_mpc import list_leaves
from tools.yanm_chunks import parse_yatr, split_chunks
from tools.yanm_decoder import RotationKey, TranslationKey, YanmClip, YanmTrack, decode_yanm, euler_zyx_to_quat
from tools.ycx_reader import decompress_yzli, extract_pac_entry, parse_pac, parse_ycx

OCTAGON_PAC = "DAT/stage/octagon_00.pac"
DEFAULT_FIGHTER_PAC = "DAT/chara/001/001.pac"
CORE_GRAPPLING_CLIPS: tuple[str, ...] = (
    # Stationary position & submission hold idle loops
    "CA010_02", "CB010_00", "CB010_02", "CD010_00", "CE010_02",
    "HA000_00", "HB000_02", "HD000_00", "HG000_00",
    "HJ000_00", "HM000_00", "HT000_00", "HQ000_00", "HR000_00",
    "LB000_00", "LC000_00", "LD000_00", "LE000_00", "LF000_00",
    "LH000_00", "LJ000_00", "LL000_00", "LN000_00", "LT000_00", "KJ000_00",
    # One-shot transitions, takedowns, clinch entries, clinch break, submissions, and release exits
    "FB055_00", "FB052_00", "FB100_00", "FA200_00", "MD100_00", "MC101_00", "MC102_00",
    "CB501_00", "CB502_00", "CB900_00", "10601_00", "10600_00", "11601_00", "CB800_00",
    "CE501_00", "CE502_00", "12110_00", "12101_00", "CE800_00",
    "HA200_00", "HA202_00", "HA220_00", "HA263_00", "HA224_00",
    "HB202_00",
    "HD201_00", "HD203_00", "HD222_00", "HD250_00",
    "HG200_00", "HG203_00", "HG221_00", "HG250_00", "HG226_00",
    "HQ201_00", "HQ202_00", "HQ222_00", "HQ250_00",
    "HR201_00", "HR203_00", "HR251_00",
    "HJ201_00", "HJ221_00", "HJ223_00", "HJ250_00", "HJ251_00", "HJ226_00",
    "HM200_00", "HM201_00", "HM221_00", "HM223_00", "HM250_00",
    "HT200_00", "HT201_00", "HT203_00",
    "LB070_00", "LC070_00", "LE040_00", "LL040_00", "LN040_00", "LT040_00",
)
# Standing footwork (solo, Fighter A). A/A100 is a level-change shot (Bip drops 49 cm),
# NOT a walk; real steps keep Bip within the idle 6-12 cm band (verified 2026-11-23).
STANDING_SOLO_CLIPS: tuple[tuple[str, str, bool], ...] = (
    ("A/A000/00A", "AA000_00", False),  # stance idle
    ("A/A220/00A", "AA220_00", True),  # step forward (dZ -70 cm)
    ("A/A354/00A", "AA354_00", True),  # step back (dZ +58 cm)
    ("A/A700/00A", "AA700_00", True),  # side step to fighter's right (dX -19 cm)
    ("A/A702/00A", "AA702_00", True),  # side step to fighter's left (dX +21 cm)
)
_DXT_BLOCK_BYTES: dict[bytes, int] = {b"DXT1": 8, b"DXT3": 16, b"DXT5": 16}
_DDS_HEADER_SIZE = 128
_DDSD_MIPMAPCOUNT = 0x20000
_DDSCAPS_MIPMAP_COMPLEX = 0x400008
_DDSCAPS2_CUBEMAP = 0x200


def _dxt_full_chain_bytes(width: int, height: int, block_bytes: int) -> int:
    total = 0
    w, h = max(1, width), max(1, height)
    while True:
        total += max(1, (w + 3) // 4) * max(1, (h + 3) // 4) * block_bytes
        if w == 1 and h == 1:
            return total
        w, h = max(1, w // 2), max(1, h // 2)


def normalize_dds_for_godot(blob: bytes) -> bytes | None:
    """Return a Godot-compatible DDS payload, or None for non-DDS containers (e.g. MCT2)."""
    if blob[:4] != b"DDS " or len(blob) < _DDS_HEADER_SIZE:
        return None
    flags, height, width, _pitch, _depth, mip_count = struct.unpack_from("<6I", blob, 8)
    fourcc = blob[84:88]
    caps, caps2 = struct.unpack_from("<2I", blob, 108)
    block_bytes = _DXT_BLOCK_BYTES.get(fourcc)
    if block_bytes is None or (caps2 & _DDSCAPS2_CUBEMAP) or mip_count <= 1:
        return blob
    payload = blob[_DDS_HEADER_SIZE:]
    if len(payload) >= _dxt_full_chain_bytes(width, height, block_bytes):
        return blob
    mip0_bytes = max(1, (width + 3) // 4) * max(1, (height + 3) // 4) * block_bytes
    if len(payload) < mip0_bytes:
        return None
    header = bytearray(blob[:_DDS_HEADER_SIZE])
    struct.pack_into("<I", header, 8, flags & ~_DDSD_MIPMAPCOUNT)
    struct.pack_into("<I", header, 20, mip0_bytes)
    struct.pack_into("<I", header, 28, 1)
    struct.pack_into("<I", header, 108, caps & ~_DDSCAPS_MIPMAP_COMPLEX)
    return bytes(header) + payload[:mip0_bytes]


def export_tex_archive(tex_blob: bytes, out_dir: Path) -> list[str]:
    """Extract Godot-compatible DDS textures from a .tex (.pac) archive, skipping MCT2."""
    out_dir.mkdir(parents=True, exist_ok=True)
    written: list[str] = []
    for entry in parse_pac(tex_blob):
        raw = tex_blob[entry.offset : entry.offset + entry.size]
        unpacked = decompress_yzli(raw) if raw[:4] == b"YZLI" else raw
        normalized = normalize_dds_for_godot(unpacked)
        if normalized is None:
            continue
        (out_dir / entry.filename).write_bytes(normalized)
        written.append(entry.filename)
    return written


def export_cage_bundle(iso_path: Path, entry_info: dict[str, int], out_dir: Path) -> dict[str, int]:
    """Export complete octagon.glb (all oct*.ymx), DDS textures, and octagon_colliders.json."""
    out_dir.mkdir(parents=True, exist_ok=True)
    with iso_path.open("rb") as fp:
        fp.seek(entry_info["iso_offset"])
        pac_blob = fp.read(entry_info["size"])
    parts = []
    global_textures: tuple[str, ...] = ()
    for entry in parse_pac(pac_blob):
        if entry.ext == "ymx":
            raw = pac_blob[entry.offset : entry.offset + entry.size]
            parsed = parse_jboy(raw)
            if entry.name == "oct_i":
                global_textures = parsed.textures
                continue
            parts.append((entry.name, parsed))
    merged = merge_static_models(parts, shared_textures=global_textures or None)
    glb = build_glb(merged)
    (out_dir / "octagon.glb").write_bytes(glb)
    cols = parse_ycx(extract_pac_entry(pac_blob, "octagon.ycx"))
    (out_dir / "octagon_colliders.json").write_text(
        json.dumps({"units": "meters_y_up_godot", "colliders": [c.to_godot_meters() for c in cols]}, indent=2) + "\n"
    )
    tex_files = export_tex_archive(extract_pac_entry(pac_blob, "oct.tex"), out_dir / "textures")
    tex_lookup = {Path(f).stem.lower(): f for f in tex_files}
    mesh_materials: dict[str, str] = {}
    for m in merged.meshes:
        if m.diffuse_tex_index is None or m.diffuse_tex_index >= len(merged.textures):
            continue
        tname = merged.textures[m.diffuse_tex_index].lower()
        if tname == "mat":
            tname = "g_a_00_blue"
        if tname in tex_lookup:
            mesh_materials[f"Mesh_{m.index}"] = tex_lookup[tname]
    (out_dir / "octagon_materials.json").write_text(json.dumps(mesh_materials, indent=2) + "\n")
    return {"parts": len(parts), "meshes": len(merged.meshes), "colliders": len(cols), "textures": len(tex_files), "mapped_materials": len(mesh_materials), "glb_bytes": len(glb)}


def _make_inplace_walk(clip_a: YanmClip) -> YanmClip:
    """Lock horizontal X/Z translation on Bip so a walking clip steps in place."""
    new_tracks: list[YanmTrack] = []
    for t in clip_a.tracks:
        if t.bone_name == "Bip" and t.translations:
            ox, _oy, oz = t.translations[0].pos_cm
            locked = tuple(TranslationKey(k.frame, (ox, k.pos_cm[1], oz)) for k in t.translations)
            new_tracks.append(YanmTrack(t.bone_hash, t.bone_name, t.flags, locked, t.rotations))
        else:
            new_tracks.append(t)
    return YanmClip(version=clip_a.version, duration_frames=clip_a.duration_frames, tracks=tuple(new_tracks))


def _make_standing_idle_b(clip_a: YanmClip) -> YanmClip:
    """Create Fighter B's mirrored standing idle at (0, 0, -100 cm) rotated -180 deg Y."""
    q_180 = euler_zyx_to_quat(0.0, -3.14159265, 0.0)
    root_b = YanmTrack(
        bone_hash=0x3E8B97A6,
        bone_name="root_B",
        flags=0xC000,
        translations=(TranslationKey(0, (0.0, 0.0, -100.0)), TranslationKey(clip_a.duration_frames, (0.0, 0.0, -100.0))),
        rotations=(RotationKey(0, q_180), RotationKey(clip_a.duration_frames, q_180)),
    )
    other_tracks = tuple(t for t in clip_a.tracks if t.bone_name not in ("root_A", "root_B"))
    return YanmClip(version=clip_a.version, duration_frames=clip_a.duration_frames, tracks=(root_b, *other_tracks))


def load_paired_grappling_clips(
    motion_dir: Path, variant_names: list[str], max_pairs: int
) -> tuple[dict[str, YanmClip], dict[str, list[dict[str, int]]]]:
    """Load standing idle AA000_00 plus paired A/B YANM clips and YATR events."""
    wanted = {v for v in variant_names if v}
    clips: dict[str, YanmClip] = {}
    yatr_map: dict[str, list[dict[str, int]]] = {}
    pairs_found = 0
    for mpc_path in sorted(motion_dir.glob("*.mpc")):
        if mpc_path.name.endswith("_comp.mpc"):
            continue
        blob = mpc_path.read_bytes()
        leaves = {lf.path: lf for lf in list_leaves(blob)}
        if "A/A000/00A" in leaves and "AA000_00_A" not in clips:
            for solo_leaf, prefix, inplace in STANDING_SOLO_CLIPS:
                if solo_leaf not in leaves:
                    continue
                lf_stand = leaves[solo_leaf]
                chunks = split_chunks(blob[lf_stand.offset : lf_stand.offset + lf_stand.size])
                clip_a = decode_yanm(chunks["YANM"])
                if inplace:
                    clip_a = _make_inplace_walk(clip_a)
                clips[f"{prefix}_A"] = clip_a
                clips[f"{prefix}_B"] = _make_standing_idle_b(clip_a)
                ev = [asdict(e) for e in parse_yatr(chunks["YATR"])]
                yatr_map[f"{prefix}_A"] = ev
                yatr_map[f"{prefix}_B"] = ev
        for path, lf_a in sorted(leaves.items()):
            if pairs_found >= max_pairs or not path.endswith("A"):
                continue
            path_b = path[:-1] + "B"
            if path_b not in leaves:
                continue
            parts = path.split("/")
            if len(parts) != 3:
                continue
            variant = f"{parts[0]}{parts[1]}_{parts[2][:2]}"
            if wanted and variant not in wanted:
                continue
            lf_b = leaves[path_b]
            for suffix, lf in (("A", lf_a), ("B", lf_b)):
                chunks = split_chunks(blob[lf.offset : lf.offset + lf.size])
                key = f"{variant}_{suffix}"
                clips[key] = decode_yanm(chunks["YANM"])
                yatr_map[key] = [asdict(e) for e in parse_yatr(chunks["YATR"])]
            pairs_found += 1
    return clips, yatr_map


def select_diverse_variants(catalog_path: Path, per_category: int = 4) -> list[str]:
    """Pick representative pure-grappling variants across every grappling category."""
    data = json.loads(catalog_path.read_text())
    by_cat: dict[str, list[str]] = {}
    for tech in data["techniques"]:
        cat = str(tech["category"])
        var = tech.get("variant")
        if not var:
            continue
        bucket = by_cat.setdefault(cat, [])
        if var not in bucket and len(bucket) < per_category:
            bucket.append(str(var))
    return [v for bucket in by_cat.values() for v in bucket]


def export_fighter_bundle(
    iso_path: Path,
    entry_info: dict[str, int],
    clips: dict[str, YanmClip],
    yatr_map: dict[str, list[dict[str, int]]],
    out_dir: Path,
) -> dict[str, int]:
    """Export rigged fighter GLB (with embedded YANM clips), DDS textures, colliders & YATR."""
    out_dir.mkdir(parents=True, exist_ok=True)
    with iso_path.open("rb") as fp:
        fp.seek(entry_info["iso_offset"])
        pac_blob = fp.read(entry_info["size"])
    pac_entries = {e.filename: e for e in parse_pac(pac_blob)}
    base_name = next(e.name for e in pac_entries.values() if e.ext == "ymx" and "_" not in e.name)
    part_specs = (
        ("body", f"{base_name}.ymx"),
        ("shorts", f"{base_name}_s.ymx"),
        ("eyes", f"{base_name}_e.ymx"),
        ("teeth", f"{base_name}_t.ymx"),
    )
    rigged_parts = [
        (label, parse_jboy(pac_blob[pac_entries[fname].offset : pac_entries[fname].offset + pac_entries[fname].size]))
        for label, fname in part_specs
        if fname in pac_entries
    ]
    model = merge_rigged_models(rigged_parts)
    glb = build_glb(model, clips=clips)
    (out_dir / f"fighter_{base_name}.glb").write_bytes(glb)
    col_pac = extract_pac_entry(pac_blob, "col.pac")
    c0 = parse_ycx(extract_pac_entry(col_pac, "0.ycx"))
    c1 = parse_ycx(extract_pac_entry(col_pac, "1.ycx"))
    (out_dir / "colliders.json").write_text(
        json.dumps(
            {
                "units": "meters_y_up_godot",
                "primary_16": [c.to_godot_meters() for c in c1],
                "detailed_42": [c.to_godot_meters() for c in c0],
            },
            indent=2,
        )
        + "\n"
    )
    (out_dir / "yatr_events.json").write_text(json.dumps(yatr_map, indent=2) + "\n")
    tex_files = export_tex_archive(extract_pac_entry(pac_blob, "all.tex"), out_dir / "textures")
    return {"meshes": len(model.meshes), "bones": len(model.bones), "clips": len(clips), "textures": len(tex_files), "glb_bytes": len(glb)}


def export_all(output_root: Path, max_pairs: int = 64) -> dict[str, object]:
    """Export complete pure-grappling Godot-ready bundle to output_root."""
    output_root.mkdir(parents=True, exist_ok=True)
    inv = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    iso_path = Path(inv["source"])
    by_path = {e["path"]: e for e in inv["entries"] if not e["directory"]}

    catalog_path = output_root / "grappling_catalog.json"
    tech_count = export_catalog(Path("analysis/motion_assets"), catalog_path)
    variants = list(CORE_GRAPPLING_CLIPS)
    clips, yatr_map = load_paired_grappling_clips(Path("extracted/DAT/motion"), variants, max_pairs=max(max_pairs, len(variants)))

    cage_stats = export_cage_bundle(iso_path, by_path[OCTAGON_PAC], output_root / "cage")
    fighter_stats = export_fighter_bundle(iso_path, by_path[DEFAULT_FIGHTER_PAC], clips, yatr_map, output_root / "fighters/001")
    summary: dict[str, object] = {
        "techniques": tech_count,
        "cage": cage_stats,
        "fighter_001": fighter_stats,
    }
    (output_root / "bundle_manifest.json").write_text(json.dumps(summary, indent=2) + "\n")
    return summary


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output_dir", type=Path)
    parser.add_argument("--max-pairs", type=int, default=24, help="Max paired A/B grappling clips to embed")
    args = parser.parse_args()
    summary = export_all(args.output_dir, max_pairs=args.max_pairs)
    print(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()

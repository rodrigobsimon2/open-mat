"""Export original static venue parts as an empty, Godot-ready stadium.

No audience .ydp pools, characters, screen feeds or animated effects are loaded.
The X-reflected seating half is an explicit reconstruction choice, not a claim
about the game's runtime instancing. See docs/estadio_assets.md.

Example: python3 -m tools.export_stadium_assets godot/assets/stadium
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from collections.abc import Callable
from dataclasses import dataclass, replace
from pathlib import Path

from tools.export_godot_assets import export_tex_archive
from tools.jboy_to_glb import (
    JboyFormatError,
    JboyModel,
    build_glb,
    merge_static_models,
    parse_jboy,
)
from tools.ycx_reader import decompress_yzli, extract_pac_entry, parse_pac

DEFAULT_STAGE = "DAT/stage/0000.pac"
PART_SUFFIXES = ("", "_a", "_t", "_m", "_m_t")
MIRRORED_SUFFIXES = ("_m", "_m_t")
ModelDecoder = Callable[[bytes], JboyModel]


@dataclass(frozen=True)
class StageSource:
    """Identity and exact bytes read from one operator-supplied ISO member."""

    stage_path: str
    iso_path: str
    iso_offset: int
    blob: bytes


def global_texture_names(blob: bytes) -> tuple[str, ...]:
    """Recover the venue-wide 16-byte names table, e.g. 59 names in 0000.ymx."""
    raw = decompress_yzli(blob) if blob[:4] == b"YZLI" else blob
    if len(raw) < 64 or raw[:4] != b"JBOY":
        raise JboyFormatError(f"stadium header {raw[:4]!r}; expected >=64-byte JBOY")
    header = struct.unpack_from(">16I", raw)
    start, end, count = header[11] + 8, header[12] + 8, header[9]
    if start < 64 or end > len(raw) or end - start != count * 16:
        raise JboyFormatError(
            f"texture table [{start}, {end}) count {count}; expected count*16 bytes within {len(raw)}"
        )
    return tuple(
        raw[at : at + 16].split(b"\0", 1)[0].decode("ascii")
        for at in range(start, end, 16)
    )


def decode_stadium_part(blob: bytes, decoder: ModelDecoder = parse_jboy) -> JboyModel:
    """Reuse the verified geometry decoder and replace its truncated texture list."""
    parsed = decoder(blob)
    textures = global_texture_names(blob)
    meshes = tuple(
        mesh for mesh in parsed.meshes if mesh.triangles and mesh.positions_cm
    )
    for mesh in meshes:
        index = mesh.diffuse_tex_index
        if index is not None and not 0 <= index < len(textures):
            raise JboyFormatError(
                f"diffuse index {index}; expected 0..{len(textures)-1}"
            )
    return JboyModel(parsed.bones, meshes, textures)


def mirror_seating_half(model: JboyModel) -> JboyModel:
    """Reflect seating across X and reverse winding; preserve UVs/material indices."""
    meshes = []
    for mesh in model.meshes:
        indices = mesh.triangles
        triangles = tuple(
            value
            for at in range(0, len(indices), 3)
            for value in (indices[at], indices[at + 2], indices[at + 1])
        )
        meshes.append(
            replace(
                mesh,
                positions_cm=tuple((-x, y, z) for x, y, z in mesh.positions_cm),
                normals=tuple((-x, y, z) for x, y, z in mesh.normals),
                triangles=triangles,
            )
        )
    return JboyModel((), tuple(meshes), model.textures)


def select_stadium_parts(
    pac: bytes, stage_code: str, decoder: ModelDecoder = parse_jboy
) -> list[tuple[str, JboyModel]]:
    """Select architectural parts only and complete the half-bowl symmetrically."""
    available = {entry.filename for entry in parse_pac(pac)}
    if f"{stage_code}.ymx" not in available:
        raise ValueError(f"stage {stage_code!r}; expected {stage_code}.ymx in PAC")
    parts: list[tuple[str, JboyModel]] = []
    for suffix in PART_SUFFIXES:
        name = stage_code + suffix
        if name + ".ymx" not in available:
            continue
        model = decode_stadium_part(extract_pac_entry(pac, name + ".ymx"), decoder)
        parts.append((name, model))
        if suffix in MIRRORED_SUFFIXES:
            parts.append((name + "_mirror", mirror_seating_half(model)))
    return parts


def model_bounds_m(model: JboyModel) -> dict[str, list[float]]:
    """Return actual exported bounds in meters/Y-up, matching build_glb's axes."""
    points = [
        (x * 0.01, -y * 0.01, -z * 0.01)
        for mesh in model.meshes
        for x, y, z in mesh.positions_cm
    ]
    if not points:
        raise ValueError("stadium vertices 0; expected nonempty architectural geometry")
    return {
        "min": [min(point[axis] for point in points) for axis in range(3)],
        "max": [max(point[axis] for point in points) for axis in range(3)],
    }


def material_mapping(model: JboyModel, texture_files: list[str]) -> dict[str, str]:
    """Map Mesh_N to real DDS filenames without guessing absent textures."""
    lookup = {Path(filename).stem.casefold(): filename for filename in texture_files}
    mapping: dict[str, str] = {}
    for mesh in model.meshes:
        if mesh.diffuse_tex_index is None:
            continue
        name = model.textures[mesh.diffuse_tex_index].casefold()
        if name in lookup:
            mapping[f"Mesh_{mesh.index}"] = lookup[name]
    return mapping


def source_inventory(pac: bytes) -> list[dict[str, object]]:
    """Retain member names, byte ranges and hashes, including omitted crowd pools."""
    return [
        {
            "filename": entry.filename,
            "offset": entry.offset,
            "bytes": entry.size,
            "sha256": hashlib.sha256(
                pac[entry.offset : entry.offset + entry.size]
            ).hexdigest(),
        }
        for entry in parse_pac(pac)
    ]


def _write_json(path: Path, report: object) -> None:
    path.write_text(json.dumps(report, indent=2) + "\n")


def _bundle_manifest(
    source: StageSource,
    parts: list[tuple[str, JboyModel]],
    model: JboyModel,
    glb: bytes,
    mapping: dict[str, str],
    textures: list[str],
) -> dict[str, object]:
    selected = [name + ".ymx" for name, _ in parts if not name.endswith("_mirror")]
    omitted = [
        entry.filename
        for entry in parse_pac(source.blob)
        if entry.filename not in selected
        and entry.filename != Path(source.stage_path).stem + ".tex"
    ]
    return {
        "format_version": 1,
        "source_stage": source.stage_path,
        "source_iso_path": source.iso_path,
        "source_iso_offset": source.iso_offset,
        "source_pac_sha256": hashlib.sha256(source.blob).hexdigest(),
        "glb_sha256": hashlib.sha256(glb).hexdigest(),
        "glb_bytes": len(glb),
        "units": "meters_y_up",
        "bounds_m": model_bounds_m(model),
        "meshes": len(model.meshes),
        "selected_parts": selected,
        "mirrored_parts": [name for name, _ in parts if name.endswith("_mirror")],
        "omitted_entries": omitted,
        "mapped_materials": len(mapping),
        "textures": len(textures),
        "alpha_meshes": [
            f"Mesh_{mesh.index}"
            for mesh in model.meshes
            if "yVBackgroundA" in mesh.shader
        ],
        "unmapped_meshes": [
            f"Mesh_{mesh.index}"
            for mesh in model.meshes
            if f"Mesh_{mesh.index}" not in mapping
        ],
        "empty_policy": "No YDP audience/official/particle pools, fighter assets, monitor feeds or FX parts instantiated",
        "limitations": [
            "X-reflected seating half is a reconstruction choice; original runtime instancing is not established",
            "Geometry preserves authored static coordinates; original stage animation/lighting is not applied",
            "BackgroundA alpha treatment is a shader-name inference",
            "No visual audit of original texture contents or human visual approval",
            "No claim that static asset decoding observed original game execution",
        ],
    }


def export_stadium_bundle(
    source: StageSource, output: Path, decoder: ModelDecoder = parse_jboy
) -> dict[str, object]:
    """Write stadium.glb/material mapping/DDS/manifest from an identified stage PAC."""
    output.mkdir(parents=True, exist_ok=True)
    code = Path(source.stage_path).stem
    parts = select_stadium_parts(source.blob, code, decoder)
    shared_textures = parts[0][1].textures
    if any(model.textures != shared_textures for _, model in parts):
        raise ValueError(
            "stage texture tables differ; expected one shared venue-wide table"
        )
    model = merge_static_models(parts, shared_textures=shared_textures)
    glb = build_glb(model)
    textures = export_tex_archive(
        extract_pac_entry(source.blob, code + ".tex"), output / "textures"
    )
    mapping = material_mapping(model, textures)
    manifest = _bundle_manifest(source, parts, model, glb, mapping, textures)
    (output / "stadium.glb").write_bytes(glb)
    _write_json(output / "stadium_materials.json", mapping)
    _write_json(output / "manifest.json", manifest)
    _write_json(output / "source_inventory.json", source_inventory(source.blob))
    return manifest


def read_stage_source(inventory: Path, stage_path: str) -> StageSource:
    """Read only the selected ISO member through the retained XDVDFS inventory."""
    report = json.loads(inventory.read_text())
    entry = next(
        (
            entry
            for entry in report["entries"]
            if entry["path"] == stage_path and not entry["directory"]
        ),
        None,
    )
    if entry is None:
        raise ValueError(f"stage path {stage_path!r}; expected a file in {inventory}")
    with Path(report["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        blob = stream.read(entry["size"])
    if len(blob) != entry["size"]:
        raise ValueError(
            f"stage bytes {len(blob)}; expected {entry['size']} at ISO offset {entry['iso_offset']}"
        )
    return StageSource(stage_path, report["source"], entry["iso_offset"], blob)


def export_from_inventory(
    inventory: Path, stage_path: str, output: Path
) -> dict[str, object]:
    """Reproduce the venue bundle without modifying the ISO or extracted inputs."""
    return export_stadium_bundle(read_stage_source(inventory, stage_path), output)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "output", nargs="?", type=Path, default=Path("godot/assets/stadium")
    )
    parser.add_argument(
        "--inventory", type=Path, default=Path("analysis/xdvdfs_inventory.json")
    )
    parser.add_argument("--stage", default=DEFAULT_STAGE)
    args = parser.parse_args()
    report = export_from_inventory(args.inventory, args.stage, args.output)
    print(
        f"Exported empty stage {report['source_stage']}: {report['meshes']} meshes, {report['mapped_materials']} textured, {report['glb_bytes']} bytes"
    )


if __name__ == "__main__":
    main()

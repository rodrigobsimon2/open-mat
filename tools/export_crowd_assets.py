#!/usr/bin/env python3
"""Export the original crowd (models, motions, config, sounds) to Godot.

Evidence: docs/torcida.md (REA/Ghidra Xenon probes crowd_*_probe).

- Models: ``DAT/audience/aud_000.pac`` -> 12 people (``model_h.ymx`` or
  ``model.ymx``) with their own ``texture.tex`` (4 colour variants each).
  Two skeletons: male (bind of person 000) and female (person 003).
- Motions: ``DAT/motion/audience_comp.mpc`` decoded by tools/audience_motion.py.
  Only the 16 columns used by the 14-state seated crowd (0x82d5f280) of the
  rows allowed for aud_000..aud_011 (``sys/aud_config`` groups) are exported.
- ``sys/aud_config`` and ``sys/voltage`` are copied as JSON.
- Sounds: CROWD_BED event 0x9de3b203 and the reaction events of sys/voltage,
  resolved by tools/wwise_hirc.py, decoded with vgmstream.

Example::

    PYTHONPATH=. python3 -m tools.export_crowd_assets \
        --vgmstream ~/tools/_dl/vgmstream/bin/vgmstream-cli
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import subprocess
import tempfile
from pathlib import Path

from tools.audience_motion import decode_audience_clip
from tools.export_fight_audio import layers_for, wem_index
from tools.export_fighter_eye_assets import (
    Bc1Planes,
    complete_runtime_mips,
    decode_component,
    recompose_mips,
)
from tools.lzx_texture import TextureLzxDecoder
from tools.export_stadium_assets import read_stage_source
from tools.export_submission_finish_assets import native_tracks
from tools.jboy_to_glb import JboyModel, build_glb, parse_jboy
from tools.mpc_catalog import inventory_mpc
from tools.ycx_reader import extract_pac_entry, parse_pac

PEOPLE_PAC = "DAT/audience/aud_000.pac"
MOTION_MPC = "DAT/motion/audience_comp.mpc"
SYS_DIR = Path("extracted/mpc_catalogs/game_x/root/sys")
PEOPLE = 12
FEMALE = frozenset({3, 4, 5, 9, 10, 11})  # 168 cm skeleton (bind differs in 13 bones)
SEATED_COLUMNS = 16
# 0x82d5f280: state -> aud_config columns (states 6 and 8 mix two columns).
STATE_COLUMNS: tuple[tuple[int, ...], ...] = (
    (0,),
    (1,),
    (2,),
    (3,),
    (4,),
    (5,),
    (8, 14),
    (6,),
    (9, 15),
    (7,),
    (10,),
    (11,),
    (12,),
    (13,),
)
BED_EVENT = 0x9DE3B203  # 0x82bac5d8: posted on CROWD_BED when not already playing


def read_aud_config(blob: bytes) -> dict[str, object]:
    """``0x82d60670``: animation table (rows x columns x variants) and groups."""
    off_table, off_counts, off_groups, off_osp = struct.unpack_from(">4I", blob, 0)
    rows = struct.unpack_from(">I", blob, off_table + 4)[0]
    columns = struct.unpack_from(">I", blob, off_counts)[0]
    counts = struct.unpack_from(f">{columns}I", blob, off_counts + 4)
    per_row = sum(counts)
    table: list[list[list[str]]] = []
    at = off_table + 8
    for _ in range(rows):
        row: list[list[str]] = []
        for count in counts:
            names = [
                blob[at + 8 * k : at + 8 * k + 8].split(b"\0", 1)[0].decode()
                for k in range(count)
            ]
            row.append(names)
            at += 8 * count
        table.append(row)
    assert at == off_table + 8 + rows * per_row * 8
    width, total = struct.unpack_from(">2I", blob, off_groups)
    groups: dict[str, list[int]] = {}
    at = off_groups + 8
    for _ in range(total):
        name = blob[at : at + 32].split(b"\0", 1)[0].decode()
        values = struct.unpack_from(f">{width}i", blob, at + 32)
        groups[name] = [v for v in values if v >= 0]
        at += 32 + 4 * width
    return {"rows": table, "groups": groups, "osp_offset": off_osp}


def read_voltage(blob: bytes) -> dict[str, object]:
    """``sys/voltage``: 16-byte reaction records read by 0x82bdfae8."""
    offsets = struct.unpack_from(">4I", blob, 0)
    (count,) = struct.unpack_from(">I", blob, 0x10)
    records = []
    for index in range(count):
        at = offsets[3] + 16 * index
        rid, kind, side, event = struct.unpack_from(">HBBI", blob, at)
        records.append(
            {
                "id": rid,
                "type": kind - 1 if kind else 10,
                "side": side - 1,
                "event": f"{event:#010x}",
                "raw": blob[at + 8 : at + 16].hex(),
            }
        )
    return {
        "offsets": list(offsets),
        "records": records,
        "header_hex": blob[0x14 : offsets[3]].hex(),
    }


def decode_mct1(source: bytes, decoder: TextureLzxDecoder) -> bytes:
    """MCT1 = one LZX BC1 component (MCT2 without the alpha stream) -> opaque RGBA DDS."""
    if (
        source[:4] != b"MCT1"
        or source[28:32] != b"DDS "
        or source[28 + 84 : 28 + 88] != b"DXT1"
    ):
        raise ValueError(f"texture {source[:4]!r}; expected MCT1 wrapping a DXT1 DDS")
    size, start = struct.unpack_from(">2I", source, 4)
    height, width = struct.unpack_from("<2I", source, 28 + 12)
    levels = max(1, struct.unpack_from("<I", source, 28 + 28)[0])
    color = decode_component(source[start : start + size], decoder)
    blocks = len(color.endpoints) // 4
    opaque = Bc1Planes(b"\xff\xff\xff\xff" * blocks, bytes(4 * blocks))
    return complete_runtime_mips(recompose_mips(width, height, levels, color, opaque))


def export_textures(tex: bytes, folder: Path, decoder: TextureLzxDecoder) -> list[str]:
    """Colour variants ``NNN_0V.dds`` (normal maps ``_n`` are skipped)."""
    folder.mkdir(parents=True, exist_ok=True)
    names = []
    for entry in parse_pac(tex):
        if entry.filename.endswith("_n.dds"):
            continue
        (folder / entry.filename).write_bytes(
            decode_mct1(extract_pac_entry(tex, entry.filename), decoder)
        )
        names.append(entry.filename)
    return sorted(names)


def people_models(pac: bytes) -> list[tuple[JboyModel, bytes]]:
    people = []
    for index in range(PEOPLE):
        inner = extract_pac_entry(pac, f"{index:03d}.pac")
        names = {e.filename for e in parse_pac(inner)}
        model_name = "model_h.ymx" if "model_h.ymx" in names else "model.ymx"
        people.append(
            (
                parse_jboy(extract_pac_entry(inner, model_name)),
                extract_pac_entry(inner, "texture.tex"),
            )
        )
    return people


def needed_clips(config: dict[str, object], groups: list[str]) -> set[str]:
    rows = config["rows"]
    found: set[str] = set()
    for group in groups:
        for row in config["groups"][group]:
            for column in rows[row][:SEATED_COLUMNS]:
                found |= {n for n in column if n}
    return found


def decode_once(vgmstream: Path, source: Path, target: Path) -> None:
    """One pass of the stream (``-i``: no loop repeats or fade); Godot loops the bed."""
    target.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [str(vgmstream), "-i", "-o", str(target), str(source)],
        check=True,
        stdout=subprocess.DEVNULL,
    )


def _build_library(motion: dict[str, object], output: Path) -> None:
    with tempfile.TemporaryDirectory(prefix="crowd-") as folder:
        source = Path(folder) / "motion.json"
        source.write_text(json.dumps(motion))
        env = {
            **os.environ,
            "XDG_DATA_HOME": folder,
            "XDG_CONFIG_HOME": folder,
            "XDG_CACHE_HOME": folder,
        }
        subprocess.run(
            [
                "godot",
                "--headless",
                "--path",
                "godot",
                "-s",
                "tools/build_submission_finish_library.gd",
                "--",
                str(source),
                str(output.resolve()),
            ],
            check=True,
            env=env,
        )


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--vgmstream", type=Path, required=True)
    parser.add_argument(
        "--inventory", type=Path, default=Path("analysis/xdvdfs_inventory.json")
    )
    parser.add_argument("--out", type=Path, default=Path("godot/assets/crowd"))
    parser.add_argument("--sound-root", type=Path, default=Path("extracted/sound"))
    parser.add_argument(
        "--events", type=Path, default=Path("analysis/audio/wwise_events.json")
    )
    args = parser.parse_args()
    out: Path = args.out
    (out / "models").mkdir(parents=True, exist_ok=True)

    config = read_aud_config((SYS_DIR / "aud_config").read_bytes())
    voltage = read_voltage((SYS_DIR / "voltage").read_bytes())
    pac = read_stage_source(args.inventory, PEOPLE_PAC).blob
    people = people_models(pac)
    textures: dict[str, list[str]] = {}
    lzx = TextureLzxDecoder()
    for index, (model, tex) in enumerate(people):
        (out / "models" / f"aud_{index:03d}.glb").write_bytes(build_glb(model))
        textures[f"aud_{index:03d}"] = export_textures(tex, out / "textures", lzx)

    mpc = read_stage_source(args.inventory, MOTION_MPC).blob
    leaves = {leaf.path.split("/")[1]: leaf for leaf in inventory_mpc(mpc)}
    groups = {
        "male": [f"aud_{i:03d}" for i in range(PEOPLE) if i not in FEMALE],
        "female": [f"aud_{i:03d}" for i in sorted(FEMALE)],
    }
    skeleton_of = {"male": people[0][0], "female": people[3][0]}
    libraries: dict[str, list[str]] = {}
    for skeleton, members in groups.items():
        model = skeleton_of[skeleton]
        bone_names = [b.name for b in model.bones]
        clips = []
        for name in sorted(needed_clips(config, members)):
            leaf = leaves[name]
            clip = decode_audience_clip(
                mpc[leaf.offset : leaf.offset + leaf.size], bone_names
            )
            clips.append(
                {
                    "name": name,
                    "length": clip.duration_frames / 60,
                    "tracks": native_tracks(model, clip),
                }
            )
        _build_library({"clips": clips}, out / f"crowd_{skeleton}.res")
        libraries[skeleton] = [c["name"] for c in clips]

    events = json.loads(args.events.read_text())
    wems = wem_index(args.sound_root)
    reaction_events = sorted(
        {r["event"] for r in voltage["records"] if r["event"] != "0x00000000"}
    )
    sounds = {f"{BED_EVENT:#010x}": layers_for(BED_EVENT, events, wems)}
    for event in reaction_events:
        sounds[event] = layers_for(int(event, 16), events, wems)
    hashes = {}
    for layers in sounds.values():
        for layer in layers:
            for wem in layer:
                decode_once(args.vgmstream, wems[wem], out / "sounds" / f"{wem}.wav")
                hashes[f"{wem}.wem"] = hashlib.sha256(
                    wems[wem].read_bytes()
                ).hexdigest()

    report = {
        "source": f"{PEOPLE_PAC}, {MOTION_MPC}, game_x:sys/aud_config, game_x:sys/voltage, DAT/sound",
        "evidence": "docs/torcida.md (crowd_probe, crowd_module_probe, crowd_anim_probe, crowd_motion_probe, crowd_comp_probe, crowd_euler_probe)",
        "people": {
            f"aud_{i:03d}": {
                "skeleton": "female" if i in FEMALE else "male",
                "textures": textures[f"aud_{i:03d}"],
            }
            for i in range(PEOPLE)
        },
        "groups": {
            k: config["groups"][k] for k in config["groups"] if k.startswith("aud_")
        },
        "rows": {
            str(r): config["rows"][r][:SEATED_COLUMNS]
            for r in range(len(config["rows"]))
            if any(r in config["groups"].get(f"aud_{i:03d}", []) for i in range(PEOPLE))
        },
        "state_columns": [list(c) for c in STATE_COLUMNS],
        "libraries": libraries,
        "voltage": voltage,
        "bed_event": f"{BED_EVENT:#010x}",
        "sounds": {
            k: [[f"sounds/{w}.wav" for w in layer] for layer in v]
            for k, v in sounds.items()
        },
        "wem_sha256": hashes,
    }
    (out / "crowd.json").write_text(json.dumps(report, indent=1) + "\n")
    print(
        f"{PEOPLE} people, {sum(map(len, libraries.values()))} clips, {len(hashes)} sounds -> {out}"
    )


if __name__ == "__main__":
    main()

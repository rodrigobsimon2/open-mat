"""Export CAF grappling techniques and the original style templates to JSON.

REA evidence (docs/criar_lutador.md, probe analysis/motion_assets/caf_tec_probe):
- 0x82ed7eb0 loads static_x.mpc:sys/careermove into DAT_83577bac; lookups 0x82ef45b8.
- Record = 0x2c bytes after a 0x14-byte "Move" header (count at 0x0c). Code offsets are
  file offsets + 4: +0x1a/+0x1c/+0x1e level 1/2/3 cost (0x82a0f128), +0x22 skill group
  1..11 (0x82a10928 averages template levels per group), +0x24 position category
  (hundreds = family), +0x29 low byte 1 = editable in CAF.
- editmenu.pac:TecTemp.bin: 10 style templates of 0x208 bytes after a 0x18 header:
  {u32 name hash, u32 count, u16 technique id[128], u16 level[128]}.
Only grappling groups are kept (5 clinch throws, 6 takedowns, 9 clinch transitions,
10 ground transitions, 11 submissions) and the five grappling styles.

Example:
    python3 -m tools.export_caf_archetypes godot/assets/caf/caf_techniques.json
"""

from __future__ import annotations

import hashlib
import json
import re
import struct
import sys
import zlib
from pathlib import Path

from tools.mpc_catalog import inventory_mpc
from tools.ycx_reader import extract_pac_entry
from tools.ytx_reader import read_ytx

HEADER = 0x14
RECORD = 0x2C
TEMPLATE_HEADER = 0x18
TEMPLATE = 0x208
GRAPPLING_GROUPS = {5: "clinch_throw", 6: "takedown", 9: "clinch", 10: "ground", 11: "submission"}
GRAPPLING_STYLES = (
    "FREESTYLE WRESTLING",
    "GRECO-ROMAN WRESTLING",
    "BRAZILIAN JIU-JITSU",
    "SAMBO",
    "JUDO",
)
FAMILIES = {0: "standing", 1: "clinch", 2: "clinch_cage", 3: "top", 4: "bottom", 5: "chain"}
MARKUP = re.compile(r"<[^>]*>")


def clean(text: str) -> str:
    return re.sub(r"\s+", " ", MARKUP.sub("", text)).strip(" ,")


def parse_moves(blob: bytes, texts: dict[int, str]) -> list[dict[str, object]]:
    if blob[:4] != b"Move":
        raise ValueError("careermove: missing Move header")
    count = struct.unpack_from(">I", blob, 0x0C)[0]
    moves = []
    for index in range(count):
        at = HEADER + index * RECORD
        move_id = struct.unpack_from(">I", blob, at)[0]
        name_hash, position_hash = struct.unpack_from(">II", blob, at + 4)
        costs = struct.unpack_from(">3H", blob, at + 0x16)
        group, category, submission, flags = struct.unpack_from(">4H", blob, at + 0x1E)
        moves.append(
            {
                "id": move_id,
                "name": clean(texts.get(name_hash, "")),
                "position": clean(texts.get(position_hash, "")),
                "costs": list(costs),
                "group": group,
                "category": category,
                "family": FAMILIES.get(category // 100, "other"),
                "submission": -1 if submission == 0xFFFF else submission,
                "editable": bool(flags & 0xFF),
            }
        )
    return moves


def parse_templates(blob: bytes, texts: dict[int, str]) -> list[dict[str, object]]:
    templates = []
    for index in range((len(blob) - TEMPLATE_HEADER) // TEMPLATE):
        at = TEMPLATE_HEADER + index * TEMPLATE
        name_hash, count = struct.unpack_from(">II", blob, at)
        ids = struct.unpack_from(">128H", blob, at + 8)
        levels = struct.unpack_from(">128H", blob, at + 8 + 256)
        templates.append(
            {
                "name": texts.get(name_hash, f"{name_hash:#x}"),
                "levels": {str(ids[i]): levels[i] for i in range(min(count, 128))},
            }
        )
    return templates


def build_document(careermove: bytes, tectemp: bytes, texts: dict[int, str]) -> dict[str, object]:
    moves = [
        m
        for m in parse_moves(careermove, texts)
        if m["group"] in GRAPPLING_GROUPS and m["editable"] and m["name"]
    ]
    kept = {str(m["id"]) for m in moves}
    styles = {}
    for template in parse_templates(tectemp, texts):
        if template["name"] in GRAPPLING_STYLES:
            levels = template["levels"]
            styles[template["name"]] = {k: v for k, v in levels.items() if k in kept}
    return {
        "source": {
            "careermove_sha256": hashlib.sha256(careermove).hexdigest(),
            "tectemp_sha256": hashlib.sha256(tectemp).hexdigest(),
        },
        "groups": {str(k): v for k, v in GRAPPLING_GROUPS.items()},
        "level_costs": moves[0]["costs"] if moves else [],
        "techniques": moves,
        "styles": styles,
    }


def _iso_file(inventory: dict, path: str) -> bytes:
    entry = next(e for e in inventory["entries"] if e["path"] == path)
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        return stream.read(entry["size"])


def main(argv: list[str]) -> None:
    output = Path(argv[1] if len(argv) > 1 else "godot/assets/caf/caf_techniques.json")
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    static = _iso_file(inventory, "DAT/static_x.mpc")
    leaf = next(l for l in inventory_mpc(static) if l.path == "root/sys/careermove")
    careermove = static[leaf.offset : leaf.offset + leaf.size]
    tectemp = extract_pac_entry(_iso_file(inventory, "DAT/caf/editmenu.pac"), "TecTemp.bin")
    if tectemp[:4] == b"YZLI":
        tectemp = zlib.decompress(tectemp[16:])
    texts = read_ytx(_iso_file(inventory, "DAT/ytx/EN/caf.ytx"))
    document = build_document(careermove, tectemp, texts)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(document, indent=1, ensure_ascii=False) + "\n")
    print(output, len(document["techniques"]), "techniques", list(document["styles"]))


if __name__ == "__main__":
    main(sys.argv)

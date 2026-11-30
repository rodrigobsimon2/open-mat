"""Export the Create A Fighter hair styles: every face with every short haircut.

The original CAF builds a fighter from his record: the hair item (category 3,
slot 0) brings the hair meshes (mh0/<item>/00: ha scalp cap and ha_t cards) and
its th0 texture folder, whose layer is composed into the skin atlas with the
face (tools/caf_skin.py; 0x82800dc8 composes and tints the layers in the game).
A style is therefore exported the way the game would show it: the face record
with only its hair item replaced (override_items, as the exporter already does
for the trunks), composed by the same compositor.

The haircuts are the ones of the records already used for generic characters
(tools/export_caf_characters.py: FACE_RECORDS and the cornermen), short hair only
(operator). Shown in the game as STYLE 01..N: the item names are internal.

Writes godot/assets/caf/hair/:
- hair_<item>.glb: the haircut's meshes on the CAF skeleton;
- hair_<item>_hair_d.png: its strands (tinted by the hair colour in Godot);
- face_NN_hair_<item>_skin.png: the face's skin atlas composed with that haircut;
- hair_styles.json: the list, in menu order.

Example:
    python3 -m tools.export_caf_hair_styles            # everything (~20 min)
    python3 -m tools.export_caf_hair_styles face_00    # one face
    python3 -m tools.export_caf_hair_styles --skip-existing   # resume (atlases are deterministic)
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

import tools.export_caf_characters as characters
from tools.caf_parts import Catalog, record_slots, resolve
from tools.caf_skin import parse_regions
from tools.export_fighter_textures import write_png
from tools.jboy_to_glb import build_glb, merge_rigged_models, parse_jboy
from tools.mpc_catalog import inventory_mpc

OUTPUT = Path("godot/assets/caf/hair")
HAIR_PARTS = {"ha"}
# Records whose haircut is offered, in menu order (the CAF faces, then corner 905).
SOURCE_RECORDS = characters.FACE_RECORDS + (905,)


class Sources:
    """The disc data every export needs, read once."""

    def __init__(self) -> None:
        self.disc = characters.Disc()
        static = self.disc.read("DAT/static_x.mpc")
        inventory = {leaf.path: leaf for leaf in inventory_mpc(static)}
        cafdata = inventory["root/sys/cafdata"]
        self.catalog = Catalog(static[cafdata.offset : cafdata.offset + cafdata.size])
        texlist = inventory["root/sys/caftexlist"]
        self.regions = parse_regions(static[texlist.offset : texlist.offset + texlist.size])
        self.dirs = characters.texture_dirs()
        self.caf = self.disc.read("DAT/caf/cafdata_yz.mpc")
        self.leaves = {leaf.path: leaf for leaf in inventory_mpc(self.caf)}

    def record(self, number: int) -> bytes:
        raw = self.disc.read(f"DAT/chara/{number}/{number}.prm")
        return characters.override_items(characters.full_hair_variant(raw), characters.FIGHTER_ITEMS)


def hair_item(record: bytes) -> int:
    """Item id of the record's haircut (category 3, slot 0)."""
    return record_slots(record)[(characters.HAIR_CATEGORY, characters.HAIR_SLOT_INDEX)][0]


def with_hair(record: bytes, item: int) -> bytes:
    return characters.override_items(
        record, {(characters.HAIR_CATEGORY, characters.HAIR_SLOT_INDEX): item}
    )


def hair_model(src: Sources, record: bytes):
    """The haircut's meshes, merged by material like the characters."""
    models = []
    for part in resolve(record, src.catalog, HAIR_PARTS):
        for path in characters.part_files(src.leaves, part.directory, part.stem):
            leaf = src.leaves[path]
            models.append((Path(path).stem, parse_jboy(src.caf[leaf.offset : leaf.offset + leaf.size])))
    return characters.merge_by_material(merge_rigged_models(models)) if models else None


def export_style(src: Sources, item: int, record: bytes) -> dict[str, object] | None:
    model = hair_model(src, record)
    if model is None:
        return None
    OUTPUT.mkdir(parents=True, exist_ok=True)
    name = f"hair_{item:05d}"
    (OUTPUT / f"{name}.glb").write_bytes(build_glb(model))
    entry: dict[str, object] = {
        "item": item,
        "name": src.catalog.item(characters.HAIR_CATEGORY, characters.HAIR_SLOT_INDEX, item).name,
        "glb": f"{name}.glb",
        "skins": {},
    }
    strands = characters.hair_texture(name, record, src.catalog, src.caf, src.leaves, OUTPUT)
    if strands:
        entry["hair"] = strands
    entry["_scalp"] = characters.scalp_map(model)
    return entry


def export_skin(
    src: Sources, face: str, face_record: bytes, entry: dict[str, object], skip_existing: bool
) -> None:
    file_name = f"{face}_hair_{int(entry['item']):05d}_skin.png"
    if skip_existing and (OUTPUT / file_name).exists():
        entry["skins"][face] = file_name
        return
    record = with_hair(face_record, int(entry["item"]))
    atlas = characters.skin_atlas(
        record, src.catalog, src.caf, src.leaves, src.regions, src.dirs, entry["_scalp"]
    )
    write_png(OUTPUT / file_name, characters.SKIN_SIZE, characters.SKIN_SIZE, atlas, 3)
    entry["skins"][face] = file_name


def main(argv: list[str]) -> None:
    src = Sources()
    faces = {f"face_{i:02d}": n for i, n in enumerate(characters.FACE_RECORDS)}
    skip_existing = "--skip-existing" in argv
    wanted = [a for a in argv[1:] if a != "--skip-existing"] or list(faces)
    styles: list[dict[str, object]] = []
    seen: set[int] = set()
    for number in SOURCE_RECORDS:
        record = src.record(number)
        item = hair_item(record)
        if item in seen:
            continue
        seen.add(item)
        entry = export_style(src, item, record)
        if entry is not None:
            styles.append(entry)
            print("style", item, entry["name"], flush=True)
    for face in wanted:
        face_record = src.record(faces[face])
        for entry in styles:
            export_skin(src, face, face_record, entry, skip_existing)
            print(face, entry["item"], flush=True)
    manifest = OUTPUT / "hair_styles.json"
    old: dict[int, dict] = {}
    if manifest.exists():
        old = {int(e["item"]): e for e in json.loads(manifest.read_text())["styles"]}
    out = []
    for entry in styles:
        skins = dict(old.get(int(entry["item"]), {}).get("skins", {}))
        skins.update(entry["skins"])
        out.append({k: v for k, v in entry.items() if not k.startswith("_")} | {"skins": skins})
    manifest.write_text(json.dumps({"styles": out}, indent=1) + "\n")


if __name__ == "__main__":
    main(sys.argv)

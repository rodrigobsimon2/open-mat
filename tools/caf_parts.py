"""Resolve a CAF record into the generic part meshes of DAT/caf/cafdata_yz.mpc.

REA evidence (docs/modelos_genericos.md, probes analysis/motion_assets/caf_parts*_probe):
- Record (chara/NNN/NNN.prm, 22488 B; the CAF save uses the same layout):
  18 categories x 3 slots of 4 bytes from rec+8 = {u16 item id, u8 variant, u8}.
- 0x827f8d50 walks them: catalog (static_x.mpc:sys/cafdata, "DATA" + 15 records of
  9 u32 from +8: 3 item counts, 3 mesh-type triples, 3 item-list offsets) gives the
  1-based mesh types of each slot; category 8/10/15 pick the left mesh, 9/11/16 the right.
- 0x827f2640: the item (0x28 B: u16 id, u16, u16 texture folder, u16 model folder,
  char name[]) gives the folder; (4,1) uses the (4,0) list, (17,1)/(17,2) use (4,0)/(5,0).
- Path model/<dir>/<folder %05d>/<variant %02d>/<file>[suffix].dat (0x827f8b28).

Example:
    python3 -m tools.caf_parts DAT/chara/990/990.prm
"""

from __future__ import annotations

import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

# Mesh type index (bit) -> model dir and file stem (strings at 0x820f3754..0x820f37f8).
MESH_DIRS = (
    "mh0", "mf0", "mb0", "mb0", "mp0", "mh0", "ms0", "me0", "me0", "mk0", "mk0", "mf1",
    "mf1", "mm0", "mg0", "mc0", "mb1", "mm1", "ms1", "mr0", "mr0", "mg1", "mh1", "ms2", "mg2",
)
MESH_FILES = (
    "ha", "fa", "bo", "ne", "pa", "ha", "sh", "le", "re", "lk", "rk", "lf",
    "rf", "mo", "gl", "ca", "be", "mu", "sg", "rg", "rn", "bg", "hg", "sh", "pg",
)
CATEGORY_MAP = (0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 9, 9, 10, 11, 12, 13, 13, 14)
# acStack_2e0 in 0x827f8d50: paired categories keep only their side's mesh type.
SIDE_PICK = {(8, 0): 1, (9, 0): 2, (10, 0): 1, (11, 0): 2, (15, 0): 1, (16, 0): 2}
CATEGORIES = 18
SLOTS = 3
CATALOG_BASE = 8


@dataclass(frozen=True)
class Item:
    item_id: int
    texture: int
    model: int
    name: str


@dataclass(frozen=True)
class PartMesh:
    category: int
    slot: int
    item: Item
    mesh_type: int
    variant: int

    @property
    def directory(self) -> str:
        return f"model/{MESH_DIRS[self.mesh_type]}/{self.item.model:05d}/{self.variant:02d}/"

    @property
    def stem(self) -> str:
        return MESH_FILES[self.mesh_type]


class Catalog:
    def __init__(self, blob: bytes) -> None:
        if blob[:4] != b"DATA":
            raise ValueError("sys/cafdata: expected DATA container")
        self.blob = blob

    def _record(self, group: int) -> tuple[tuple[int, ...], list[list[int]], tuple[int, ...]]:
        at = CATALOG_BASE + 36 * group
        cells = struct.unpack_from(">9I", self.blob, at)
        types = []
        for slot in range(SLOTS):
            raw = self.blob[at + 12 + 4 * slot + 1 : at + 12 + 4 * slot + 4]
            types.append([t for t in raw if t != 0xFF])
        return cells[:3], types, cells[6:]

    def mesh_types(self, category: int, slot: int) -> list[int]:
        _, types, _ = self._record(CATEGORY_MAP[category])
        chosen = types[slot]
        pick = SIDE_PICK.get((category, slot))
        if pick:
            chosen = chosen[pick - 1 : pick] if len(chosen) >= pick else []
        return [t - 1 for t in chosen]

    def items(self, category: int, slot: int) -> list[Item]:
        counts, _, offsets = self._record(CATEGORY_MAP[category])
        if not offsets[slot]:
            return []
        out = []
        for index in range(counts[slot]):
            at = CATALOG_BASE + offsets[slot] + 0x28 * index
            item_id, _, texture, model = struct.unpack_from(">4H", self.blob, at)
            name = self.blob[at + 8 : at + 0x26].split(b"\0")[0].decode("latin1")
            out.append(Item(item_id, texture, model, name))
        return out

    def item(self, category: int, slot: int, item_id: int) -> Item | None:
        if category == 4 and slot == 1:
            slot = 0
        elif category == 17:
            category, slot = (4, 0) if slot == 1 else (5, 0)
        for item in self.items(category, slot):
            if item.item_id == item_id:
                return item
        return None


def record_slots(record: bytes) -> dict[tuple[int, int], tuple[int, int]]:
    return {
        (c, s): (
            struct.unpack_from(">H", record, 8 + 4 * (c * SLOTS + s))[0],
            record[8 + 4 * (c * SLOTS + s) + 2],
        )
        for c in range(CATEGORIES)
        for s in range(SLOTS)
    }


def resolve(record: bytes, catalog: Catalog, allowed: set[str] | None = None) -> list[PartMesh]:
    """Part meshes of a record; `allowed` filters by file stem (e.g. {"bo", "ha", "pa"})."""
    parts: list[PartMesh] = []
    seen: set[tuple[str, str]] = set()
    for (category, slot), (item_id, variant) in record_slots(record).items():
        if category == 17 or item_id in (0, 9999):
            continue
        item = catalog.item(category, slot, item_id)
        if item is None or item.model == 0:
            continue
        for mesh_type in catalog.mesh_types(category, slot):
            part = PartMesh(category, slot, item, mesh_type, variant)
            key = (part.directory, part.stem)
            if (allowed is None or part.stem in allowed) and key not in seen:
                seen.add(key)
                parts.append(part)
    return parts


def main(argv: list[str]) -> None:
    from tools.mpc_catalog import inventory_mpc

    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    stream = Path(inventory["source"]).open("rb")

    def iso(path: str) -> bytes:
        entry = next(e for e in inventory["entries"] if e["path"] == path)
        stream.seek(entry["iso_offset"])
        return stream.read(entry["size"])

    static = iso("DAT/static_x.mpc")
    leaf = next(l for l in inventory_mpc(static) if l.path == "root/sys/cafdata")
    catalog = Catalog(static[leaf.offset : leaf.offset + leaf.size])
    for part in resolve(iso(argv[1]), catalog):
        print(part.category, part.slot, part.item.name, part.directory + part.stem)


if __name__ == "__main__":
    main(sys.argv)

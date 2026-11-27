"""Resolve each motion's 0xdf event to a position code and compare with posMv.

Usage: PYTHONPATH=. python3 analysis/motion_assets/motion_end_positions.py > out.json
Chain (code: 0x82c644b0 -> 0x8223a410 -> 0x82c63b10 -> 0x82c5f948):
YATR 0xdf field a/b -> sys/jatb -> action number -> sys/acno record ->
acms index -> acms slot 0 (position number) -> sys/pptb code.
Compared with the posMv code of the same motion variant (side 0/1).
Leaves whose path is not "<letter>/<id>/<variant><track>" are counted apart.
Static data observation; no execution was observed.
"""

import json
import struct
from collections import Counter
from pathlib import Path

from tools.action_numbers import action_number, read_actions, read_jump_table
from tools.ms_table import read_records
from tools.position_numbers import code_for_number, read_entries
from tools.yanm_chunks import ChunkFormatError, parse_yatr, split_chunks

SYS = Path("extracted/mpc_catalogs")
END_EVENT = 0xDF
SPECIAL_KEYS = {200, 201, 210, 211, 3000, 3001}  # branches in 0x82c63b10


def load_posmv() -> dict[tuple[int, str], str]:
    tables = json.loads(Path("analysis/grappling_tables/position_tables.json").read_text())
    targets: dict[tuple[int, str], str] = {}
    for side, block in enumerate(tables["pos_mv_sides"]):
        for motion, code, _a, _b in block["rows"]:
            targets.setdefault((side, motion), code)
    return targets


class EndPositionResolver:
    def __init__(self) -> None:
        self.jumps = read_jump_table((SYS / "game_x/root/sys/jatb").read_bytes())
        self.actions = read_actions((SYS / "game_x/root/sys/acno").read_bytes())
        self.acms = read_records((SYS / "game_x/root/sys/acms").read_bytes())
        self.numbers = read_entries((SYS / "static_x/root/sys/pptb").read_bytes())

    def position_number(self, key: int) -> int | None:
        """Return acms slot 0 (position number) reached through a 0xdf key."""
        number = action_number(self.jumps.get(key, 0x7FFFFFFF))
        action = self.actions.get(number) if number is not None else None
        if action is None or action.acms_index >= len(self.acms):
            return None
        position = self.acms[action.acms_index][0]
        return position if position >= 0 else None

    def code(self, key: int) -> str | None:
        position = self.position_number(key)
        return code_for_number(self.numbers, position) if position is not None else None


def grade(found: str, expected: str) -> str:
    if found == expected:
        return "exact"
    return "same_family" if found[:2] == expected[:2] else "different"


def explain(key: int, found: str, expected: str) -> str:
    """Bucket one comparison; special keys and Z99 are not plain lookups."""
    if key in SPECIAL_KEYS:
        return "special_key"
    if expected == "Z99":
        return "posmv_z99"
    if found == expected:
        return "exact"
    if found == "A00" and expected.startswith("A"):
        return "standing_coarse"  # pptb maps numbers 0..15 to A00/N00
    return f"other:{found}>{expected}"


def end_events(blob: bytes, leaf: dict) -> list:
    data = blob[leaf["offset"] : leaf["offset"] + leaf["size"]]
    try:
        return [e for e in parse_yatr(split_chunks(data)["YATR"]) if e.kind == END_EVENT]
    except (ChunkFormatError, KeyError):
        return []


def main() -> None:
    resolver, targets, counts = EndPositionResolver(), load_posmv(), Counter()
    leaves = json.loads(Path("analysis/motion_assets/motion_leaves.json").read_text())
    for container, entries in leaves.items():
        if not isinstance(entries, list):
            continue
        blob = Path("extracted/DAT/motion", container).read_bytes()
        for leaf in entries:
            parts = leaf["path"].split("/")
            if len(parts) != 3 or len(parts[2]) < 3:
                counts["unparsed_path"] += 1
                continue
            motion, track = parts[0] + parts[1] + "_" + parts[2][:2], parts[2][2:]
            for event in end_events(blob, leaf):
                for field, key in (("a", event.a), ("b", event.b)):
                    found = resolver.code(key)
                    counts[f"{field}.resolved" if found else f"{field}.unresolved"] += 1
                    for side in (0, 1):
                        expected = targets.get((side, motion))
                        if found and expected:
                            counts[f"{field}.track{track}.side{side}.{grade(found, expected)}"] += 1
                            if field == "a" and track == "A" and side == 0:
                                counts["explained.a.trackA.side0." + explain(key, found, expected)] += 1
    print(json.dumps(dict(sorted(counts.items())), indent=2))


if __name__ == "__main__":
    main()

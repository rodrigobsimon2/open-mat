"""Test which sys/wdms slots hold position numbers that agree with posMv.

Usage: PYTHONPATH=. python3 analysis/motion_assets/wdms_position_columns.py > out.json
Chain: wdat record -> wdms index (+0x54 kind 1, +0x34 kind 2) -> slot value
-> pptb code (tools.position_numbers) -> compared with the posMv side-0
codes of the wdat motion (first 5 characters). Static data observation.
"""

import json
import struct
from pathlib import Path

from tools.ms_table import read_records
from tools.position_numbers import code_for_number, read_entries

INDEX_OFFSET = {1: 0x54, 2: 0x34}
ROOT = Path("extracted/mpc_catalogs")


def posmv_targets() -> dict[str, set[str]]:
    tables = json.loads(Path("analysis/grappling_tables/position_tables.json").read_text())
    targets: dict[str, set[str]] = {}
    for motion, code, _a, _b in tables["pos_mv_sides"][0]["rows"]:
        targets.setdefault(motion[:5], set()).add(code)
    return targets


def slot_agreement(slot: int, rows: list, wdms: list, entries: list, targets: dict) -> dict:
    compared = agreed = 0
    for _key, kind, _flag, motion, raw in rows:
        index = struct.unpack_from(">H", bytes.fromhex(raw), INDEX_OFFSET[kind])[0]
        value = wdms[index][slot]
        code = code_for_number(entries, value) if value >= 0 else None
        if code is None or motion[:5] not in targets:
            continue
        compared += 1
        agreed += code in targets[motion[:5]]
    return {"compared": compared, "agrees_with_posmv": agreed}


if __name__ == "__main__":
    rows = json.loads(Path("analysis/motion_assets/wdat_records.json").read_text())["rows"]
    wdms = read_records((ROOT / "game_x/root/sys/wdms").read_bytes())
    entries = read_entries((ROOT / "static_x/root/sys/pptb").read_bytes())
    targets = posmv_targets()
    result = {f"slot{s}(+{2 * s})": slot_agreement(s, rows, wdms, entries, targets) for s in range(10)}
    print(json.dumps(result, indent=2))

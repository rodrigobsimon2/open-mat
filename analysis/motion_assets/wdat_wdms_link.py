"""Cross wdat records with sys/wdms through the u16 index read by 0x82b97330.

Usage: PYTHONPATH=. python3 analysis/motion_assets/wdat_wdms_link.py > out.json
Index field: +0x54 for kind 1, +0x34 for kind 2 (0x82b97330/0x82b99578).
Groups by wdms slot 2 (record +4), which 0x82904738/0x82c5f040 compare.
Static data observation; the meaning of the groups is not established.
"""

import collections
import json
import struct
from pathlib import Path

from tools.ms_table import read_records

INDEX_OFFSET = {1: 0x54, 2: 0x34}


def link(wdat_rows: list[list], wdms: list[tuple[int, ...]]) -> dict:
    groups: dict[str, collections.Counter] = collections.defaultdict(
        collections.Counter
    )
    out_of_range = 0
    for _key, kind, _flag, motion, raw in wdat_rows:
        index = struct.unpack_from(">H", bytes.fromhex(raw), INDEX_OFFSET[kind])[0]
        if index >= len(wdms):
            out_of_range += 1
            continue
        groups[f"kind{kind}.wdms_slot2={wdms[index][2]}"][motion[:3]] += 1
    summary = {name: dict(c.most_common(12)) for name, c in sorted(groups.items())}
    return {"out_of_range": out_of_range, "motion_prefixes_by_group": summary}


if __name__ == "__main__":
    rows = json.loads(Path("analysis/motion_assets/wdat_records.json").read_text())
    blob = Path("extracted/mpc_catalogs/game_x/root/sys/wdms").read_bytes()
    print(json.dumps(link(rows["rows"], read_records(blob)), indent=2))

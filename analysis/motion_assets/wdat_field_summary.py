"""Summarize wdat fields read by 0x82904738 (recorte wdat_consumer_probe).

Usage: python3 analysis/motion_assets/wdat_field_summary.py > out.json

Fields (offsets inside one record of wdat_records.json raw_hex):
  +0x18 u32, bits 5..7: compared with '1'..'4' only when kind == 1;
  +0x24 s32, low 6 bits sign-extended: 10..13 selects mode 2 in 0x82c8ad30.
Counts are static data observations; meanings are not established.
"""

import collections
import json
import struct
from pathlib import Path


def low6_signed(value: int) -> int:
    return ((value & 63) ^ 32) - 32


def summarize(rows: list[list]) -> dict[str, dict[str, int]]:
    counts: dict[str, collections.Counter] = collections.defaultdict(
        collections.Counter
    )
    for key, kind, _flag, motion, raw in rows:
        record = bytes.fromhex(raw)
        bits = (struct.unpack_from(">I", record, 0x18)[0] >> 5) & 7
        group = low6_signed(struct.unpack_from(">i", record, 0x24)[0])
        counts[f"kind{kind}.u18_bits5_7"][str(bits)] += 1
        counts[f"kind{kind}.u24_low6"][str(group)] += 1
    return {name: dict(sorted(c.items())) for name, c in sorted(counts.items())}


if __name__ == "__main__":
    table = json.loads(Path("analysis/motion_assets/wdat_records.json").read_text())
    print(json.dumps(summarize(table["rows"]), indent=2))

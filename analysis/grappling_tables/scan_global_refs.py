"""Select candidate functions that touch the table-owner globals.

Static scan: `lis rX,hi` followed (within a window) by a D-form load/store/addi
with base rX and the matching low half. Hits are mapped to .pdata ranges.
Selection hints only; not REA xrefs and not execution evidence.
"""

import bisect
import json
import struct
from pathlib import Path

WINDOW = 16
GLOBALS = {
    0x8357498C: "position_tables_owner (posTbl/special_pos/posMv/posBackUp)",
    0x83574988: "IAdvTbl_owner",
    0x83576FF4: "tg_sub_owner",
}
D_FORM = {32: "lwz", 36: "stw", 14: "addi", 34: "lbz", 40: "lhz"}
image = Path("extracted/default.memory.bin").read_bytes()
BASE, TEXT_START, TEXT_END = 0x82000000, 0x82220000, 0x8324CE00
entries = json.loads(
    Path("analysis/preparation_audit/pdata_candidates.json").read_text()
)["entries"]
ranges = sorted((int(e["entry"], 16), int(e["end_exclusive"], 16)) for e in entries)
starts = [s for s, _ in ranges]


def word(addr: int) -> int:
    return struct.unpack_from(">I", image, addr - BASE)[0]


def containing(addr: int) -> str:
    i = bisect.bisect_right(starts, addr) - 1
    return hex(ranges[i][0]) if i >= 0 and addr < ranges[i][1] else "none"


def match(lis_addr: int, reg: int, high: int) -> list[dict[str, str]]:
    hits = []
    for step in range(1, WINDOW + 1):
        ins = word(lis_addr + 4 * step)
        op, ra, low = ins >> 26, (ins >> 16) & 31, ins & 0xFFFF
        if op not in D_FORM or ra != reg:
            continue
        target = (high + (low - 0x10000 if low & 0x8000 else low)) & 0xFFFFFFFF
        if target in GLOBALS:
            use = lis_addr + 4 * step
            hits.append(
                {
                    "use": hex(use),
                    "op": D_FORM[op],
                    "global": hex(target),
                    "function": containing(use),
                }
            )
    return hits


hits = []
for addr in range(TEXT_START, TEXT_END, 4):
    ins = word(addr)
    if ins >> 26 == 15 and (ins >> 16) & 31 == 0:
        hits += match(addr, (ins >> 21) & 31, (ins & 0xFFFF) << 16)
unique = {(h["use"], h["global"]): h for h in hits}
report = {
    "authority": "static byte-pattern scan; not REA xrefs",
    "globals": {hex(k): v for k, v in GLOBALS.items()},
    "hits": list(unique.values()),
}
Path("analysis/grappling_tables/global_refs.json").write_text(
    json.dumps(report, indent=2) + "\n"
)
for g in GLOBALS:
    fns = sorted({h["function"] for h in unique.values() if h["global"] == hex(g)})
    print(
        hex(g),
        len([h for h in unique.values() if h["global"] == hex(g)]),
        "uses in",
        len(fns),
        "functions:",
        fns,
    )

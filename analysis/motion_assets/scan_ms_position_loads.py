"""List calls to the action-record queries followed by s16 loads at +12/+14/+16.

Usage: PYTHONPATH=. python3 analysis/motion_assets/scan_ms_position_loads.py
Targets: 0x822c1278, 0x82b99578, 0x82b97330 (return a wdms/acms record).
Scans 24 instructions after each `bl` for lha/lhz rX,{12,14,16}(r3), stopping
at the next branch-and-link; follows `mr` copies of r3. Static selection hint, not REA xrefs.
"""

import bisect
import json
import struct
from pathlib import Path

from tools.xex_image import parse_image

TEXT = (0x82220000, 0x8324CE00)
TARGETS = (0x822C1278, 0x82B99578, 0x82B97330)
OFFSETS = (12, 14, 16)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
entries = json.loads(Path("analysis/preparation_audit/pdata_candidates.json").read_text())
pdata = sorted((int(e["entry"], 16), int(e["end_exclusive"], 16)) for e in entries["entries"])
starts = [s for s, _ in pdata]


def word(addr: int) -> int:
    return struct.unpack_from(">I", image, addr - layout.base)[0]


def containing(addr: int) -> int | None:
    i = bisect.bisect_right(starts, addr) - 1
    return pdata[i][0] if i >= 0 and addr < pdata[i][1] else None


def target_of(addr: int, ins: int) -> int:
    off = ins & 0x3FFFFFC
    return (addr + (off - 0x4000000 if off & 0x2000000 else off)) & 0xFFFFFFFF


def copied_register(ins: int, holders: set[int]) -> int | None:
    """Return rA for `mr rA,rS` (or rS,rS,rS) when rS holds the record."""
    is_or = ins >> 26 == 31 and (ins >> 1) & 0x3FF == 444
    source, dest = (ins >> 21) & 31, (ins >> 16) & 31
    if is_or and source == (ins >> 11) & 31 and source in holders:
        return dest
    return None


def loads_after(call: int) -> list[int]:
    found, holders = [], {3}
    for k in range(1, 25):
        ins = word(call + 4 * k)
        if ins >> 26 == 18 and ins & 1:
            break
        copy = copied_register(ins, holders)
        if copy is not None:
            holders.add(copy)
        elif ins >> 26 in (40, 42) and (ins >> 16) & 31 in holders and ins & 0xFFFF in OFFSETS:
            found.append(ins & 0xFFFF)
    return found


def main() -> None:
    for addr in range(*TEXT, 4):
        ins = word(addr)
        if ins >> 26 == 18 and ins & 1 and target_of(addr, ins) in TARGETS:
            offsets = loads_after(addr)
            if offsets:
                func = containing(addr)
                print(f"{addr:#x}\t{func and hex(func)}\t{target_of(addr, ins):#x}\t{offsets}")


if __name__ == "__main__":
    main()

"""List callers of the action-record query and the constants they compare.

Usage: PYTHONPATH=. python3 analysis/motion_assets/scan_ms_field_compares.py [target]
Static selection hint: after each `bl target` (default 0x822c1278), scan 24
instructions for lha/lhz rX,d(r3-copy) with d in {0,2,4,6,8,10,12} and the
following cmpwi/cmplwi immediates on rX. Not REA xrefs; no data flow proof.
"""

import struct
import sys
from pathlib import Path

from tools.xex_image import parse_image

TEXT = (0x82220000, 0x8324CE00)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)


def word(addr: int) -> int:
    return struct.unpack_from(">I", image, addr - layout.base)[0]


def branch_target(addr: int, ins: int) -> int:
    off = ins & 0x3FFFFFC
    return (addr + (off - 0x4000000 if off & 0x2000000 else off)) & 0xFFFFFFFF


def compares_after(call: int) -> list[str]:
    found, loaded = [], {}
    for k in range(1, 25):
        ins = word(call + 4 * k)
        op, rt, ra = ins >> 26, (ins >> 21) & 31, (ins >> 16) & 31
        if op in (40, 42) and (ins & 0xFFFF) <= 12:
            loaded[rt] = ins & 0xFFFF
        elif op in (10, 11) and ra in loaded:
            imm = ins & 0xFFFF
            imm = imm - 0x10000 if op == 11 and imm & 0x8000 else imm
            found.append(f"+{loaded[ra]}=={imm}")
        elif op == 18:
            break
    return found


def main() -> None:
    target = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x822C1278
    for addr in range(*TEXT, 4):
        ins = word(addr)
        if ins >> 26 == 18 and ins & 1 and branch_target(addr, ins) == target:
            hits = compares_after(addr)
            if hits:
                print(f"{addr:#x}\t{' '.join(hits)}")


if __name__ == "__main__":
    main()

"""Find functions that load both 'T' (0x54) and 'U' (0x55) immediates nearby.

Usage: PYTHONPATH=. python3 analysis/motion_assets/scan_role_letters.py
Static selection hint for code that builds sys/alist action keys (char 4 =
T/U/S/E/V). Reports the containing .pdata function and the letters seen
within a 16-instruction window. Not REA xrefs.
"""

import bisect
import json
import struct
from collections import defaultdict
from pathlib import Path

from tools.xex_image import parse_image

TEXT = (0x82220000, 0x8324CE00)
LETTERS = {0x54: "T", 0x55: "U", 0x53: "S", 0x45: "E", 0x56: "V"}
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
entries = json.loads(Path("analysis/preparation_audit/pdata_candidates.json").read_text())
pdata = sorted((int(e["entry"], 16), int(e["end_exclusive"], 16)) for e in entries["entries"])
starts = [s for s, _ in pdata]


def word(addr: int) -> int:
    return struct.unpack_from(">I", image, addr - layout.base)[0]


def letter(ins: int) -> str | None:
    """li rX,imm (addi rX,0,imm) or cmpwi rX,imm with an interesting letter."""
    op = ins >> 26
    if (op == 14 and (ins >> 16) & 31 == 0) or op == 11:
        return LETTERS.get(ins & 0xFFFF)
    return None


def main() -> None:
    found: dict[int, set[str]] = defaultdict(set)
    for addr in range(TEXT[0], TEXT[1], 4):
        if letter(word(addr)) != "T":
            continue
        window = {letter(word(addr + 4 * k)) for k in range(-16, 17)}
        if "U" in window:
            i = bisect.bisect_right(starts, addr) - 1
            func = pdata[i][0] if i >= 0 and addr < pdata[i][1] else addr
            found[func] |= {x for x in window if x}
    for func, seen in sorted(found.items()):
        print(f"{func:#x}\t{''.join(sorted(seen))}")


if __name__ == "__main__":
    main()

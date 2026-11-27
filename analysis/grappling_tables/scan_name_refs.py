"""Select candidate code/data references to the game_x.mpc `sys/*` names.

Static byte scan only (lis + addi/ori pairs within a short window, and raw
32-bit pointers in data). Results are selection hints for REA, not xrefs.
"""

import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, ".")
from tools.xex_image import parse_image  # noqa: E402

WINDOW = 12  # instructions after a lis to look for the low half
NAMES = {
    0x8215E804: "game_x.mpc",
    0x8215E900: "sys/IAdvTbl",
    0x8215E90C: "sys/posBackUp",
    0x8215E91C: "sys/posMv",
    0x8215E928: "sys/special_pos",
    0x8215E938: "sys/posTbl",
    0x8215E9A0: "sys/tg_sub",
    0x821607E4: "modecommon/SimulationSubmissionTable.bin",
}
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
base = layout.base


def word(rva: int) -> int:
    return struct.unpack_from(">I", image, rva)[0]


def code_refs(start: int, size: int) -> list[dict[str, str]]:
    found = []
    for rva in range(start, start + size - 4, 4):
        ins = word(rva)
        if ins >> 26 != 15 or (ins >> 16) & 31 != 0:  # lis rD,imm (addis rD,0,imm)
            continue
        reg, high = (ins >> 21) & 31, (ins & 0xFFFF) << 16
        for step in range(1, WINDOW + 1):
            nxt = word(rva + 4 * step)
            op, ra = nxt >> 26, (nxt >> 16) & 31
            low = nxt & 0xFFFF
            if op == 14 and ra == reg:  # addi
                target = (high + (low - 0x10000 if low & 0x8000 else low)) & 0xFFFFFFFF
            elif op == 24 and (nxt >> 21) & 31 == reg:  # ori rA,rS,imm
                target = high | low
            else:
                continue
            if target in NAMES:
                found.append(
                    {
                        "lis": hex(base + rva),
                        "use": hex(base + rva + 4 * step),
                        "name": NAMES[target],
                    }
                )
    return found


def data_refs(start: int, size: int) -> list[dict[str, str]]:
    return [
        {"at": hex(base + r), "name": NAMES[word(r)]}
        for r in range(start, start + size - 4, 4)
        if word(r) in NAMES
    ]


report: dict[str, list[dict[str, str]]] = {"code": [], "data": []}
for section in layout.sections:
    if section.name == ".text":
        report["code"] += code_refs(section.rva, section.size)
    elif section.name in (".rdata", ".data"):
        report["data"] += data_refs(section.rva, section.size)
out = Path("analysis/grappling_tables/name_refs.json")
out.write_text(
    json.dumps(
        {"authority": "static byte-pattern scan; not REA xrefs", **report}, indent=2
    )
    + "\n"
)
print(json.dumps(report, indent=1))

"""Prepare a Xenon probe of every .pdata function that calls the chunk reader
0x827a4b28 (direct `bl` scan; selection hint, not REA xrefs)."""

import bisect
import hashlib
import json
import struct
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

CHUNK_READER = 0x827A4B28
TEXT = (0x82220000, 0x8324CE00)
EXTRA = ((0x827A3E00, 0x827A5B00), (0x82EFC800, 0x82EFE800))

root = Path("analysis/motion_assets/callers_probe")
root.mkdir(exist_ok=False)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
entries = json.loads(
    Path("analysis/preparation_audit/pdata_candidates.json").read_text()
)
pdata = sorted(
    (int(e["entry"], 16), int(e["end_exclusive"], 16)) for e in entries["entries"]
)
starts = [s for s, _ in pdata]


def word(addr: int) -> int:
    return struct.unpack_from(">I", image, addr - layout.base)[0]


def branch_target(addr: int, ins: int) -> int:
    offset = ins & 0x3FFFFFC
    return addr + (offset - 0x4000000 if offset & 0x2000000 else offset)


callers = set()
for addr in range(*TEXT, 4):
    ins = word(addr)
    if ins >> 26 == 18 and ins & 3 == 1 and branch_target(addr, ins) == CHUNK_READER:
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0 and addr < pdata[i][1]:
            callers.add(pdata[i])
ranges = sorted(callers | set(EXTRA))
seeds = sorted(s for s, _ in callers)
shared = tuple(s for s in layout.sections if s.name in (".rdata", ".data"))
code = tuple(
    ImageSection(f"probe_{lo:x}", lo - layout.base, hi - lo, 0x60000020)
    for lo, hi in ranges
)
carrier, mapping = build_carrier(
    image, ImageLayout(layout.base, seeds[0], shared + code)
)
for segment in mapping:
    offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
    assert carrier[offset : offset + size] == image[rva : rva + size]
(root / "callers_probe.elf").write_bytes(carrier)
(root / "seeds.tsv").write_text("".join(f"{s:#x}\tfunction\n" for s in seeds))
(root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected static fixture; not original executable",
            "language_id": "PowerPC:BE:64:Xenon",
            "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
            "callers": [hex(s) for s in seeds],
            "segments": mapping,
        },
        indent=2,
    )
    + "\n"
)
print("carrier", hashlib.sha256(carrier).hexdigest(), "callers", len(seeds))

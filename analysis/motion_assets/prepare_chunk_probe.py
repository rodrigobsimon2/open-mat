"""Prepare a Xenon probe of the chunk-tag parser near 0x827a4860.

Selection: static lis/addi scan hits on the tag table at 0x83322428
(DATA, POF0, YOBJ, YANM, YATR, BPE, YMPC, POFF, DUMY). Selection hint only.
"""

import hashlib
import json
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

WINDOW = (0x827A3E00, 0x827A5B00)
MSVC_HELPERS = (0x82EFC800, 0x82EFE800)

root = Path("analysis/motion_assets/chunk_probe")
root.mkdir(exist_ok=False)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
pdata = json.loads(Path("analysis/preparation_audit/pdata_candidates.json").read_text())
starts = sorted(int(e["entry"], 16) for e in pdata["entries"])
seeds = [s for s in starts if WINDOW[0] <= s < WINDOW[1]]
shared = tuple(s for s in layout.sections if s.name in (".rdata", ".data"))
code = tuple(
    ImageSection(f"probe_{lo:x}", lo - layout.base, hi - lo, 0x60000020)
    for lo, hi in (WINDOW, MSVC_HELPERS)
)
carrier, mapping = build_carrier(
    image, ImageLayout(layout.base, seeds[0], shared + code)
)
for segment in mapping:
    offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
    assert carrier[offset : offset + size] == image[rva : rva + size]
(root / "chunk_probe.elf").write_bytes(carrier)
(root / "seeds.tsv").write_text("".join(f"{s:#x}\tfunction\n" for s in seeds))
(root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected static fixture; not original executable",
            "language_id": "PowerPC:BE:64:Xenon",
            "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
            "window": [hex(x) for x in WINDOW],
            "seed_count": len(seeds),
            "segments": mapping,
        },
        indent=2,
    )
    + "\n"
)
print("carrier", hashlib.sha256(carrier).hexdigest(), "seeds", len(seeds))

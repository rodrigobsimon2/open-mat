"""Prepare a Xenon-language probe of the position-table owner and its candidates.

Selection: global_refs.json (static scan for 0x8357498c), the owner class
window around the constructor/setters seen in loader_probe, and MSVC helpers.
Seeds are every .pdata entry inside the selected ranges plus the constructor
0x82c87610, which has no .pdata entry of its own.
"""

import hashlib
import json
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

OWNER = "0x8357498c"
CLASS_WINDOW = (
    0x82C87400,
    0x82C884D0,
)  # ctor 0x82c87610 + setters seen in loader_probe
CLUSTER = (0x82902F30, 0x829098AC)  # contiguous .pdata block with most candidate uses
MSVC_HELPERS = (0x82EFC800, 0x82EFE800)
EXTRA_SEEDS = (0x82C87610,)

root = Path("analysis/grappling_tables/consumers_probe")
root.mkdir(exist_ok=False)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
pdata = json.loads(
    Path("analysis/preparation_audit/pdata_candidates.json").read_text()
)["entries"]
pdata_ranges = {int(e["entry"], 16): int(e["end_exclusive"], 16) for e in pdata}
hits = json.loads(Path("analysis/grappling_tables/global_refs.json").read_text())[
    "hits"
]
candidates = {
    int(h["function"], 16)
    for h in hits
    if h["global"] == OWNER and h["function"] != "none"
}


def inside(addr: int, ranges: list[tuple[int, int]]) -> bool:
    return any(lo <= addr < hi for lo, hi in ranges)


ranges = [CLASS_WINDOW, CLUSTER, MSVC_HELPERS]
ranges += [(f, pdata_ranges[f]) for f in sorted(candidates) if not inside(f, ranges)]
ranges = sorted(ranges)
seeds = sorted(
    {
        s
        for s in pdata_ranges
        if inside(s, ranges) and not MSVC_HELPERS[0] <= s < MSVC_HELPERS[1]
    }
    | set(EXTRA_SEEDS)
)
code = tuple(
    ImageSection(f"probe_{lo:x}", lo - layout.base, hi - lo, 0x60000020)
    for lo, hi in ranges
)
shared = tuple(s for s in layout.sections if s.name in (".rdata", ".data"))
carrier, mapping = build_carrier(
    image, ImageLayout(layout.base, CLUSTER[0], shared + code)
)
for segment in mapping:
    offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
    assert carrier[offset : offset + size] == image[rva : rva + size]
(root / "consumers_probe.elf").write_bytes(carrier)
(root / "seeds.tsv").write_text("".join(f"{s:#x}\tfunction\n" for s in seeds))
(root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected static fixture; not original executable",
            "language_id": "PowerPC:BE:64:Xenon",
            "source_memory_sha256": hashlib.sha256(image).hexdigest(),
            "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
            "owner_global": OWNER,
            "candidate_functions": [hex(c) for c in sorted(candidates)],
            "ranges": [[hex(lo), hex(hi)] for lo, hi in ranges],
            "seed_count": len(seeds),
            "segments": mapping,
            "limitations": [
                "Candidates come from a byte-pattern scan, not REA xrefs.",
                "Callees outside the ranges stay unresolved.",
            ],
        },
        indent=2,
    )
    + "\n"
)
print(
    "carrier",
    hashlib.sha256(carrier).hexdigest(),
    "ranges",
    len(ranges),
    "seeds",
    len(seeds),
)

"""Prepare a focused Xenon-language probe of the sys/* table loaders.

Seeds come from analysis/grappling_tables/name_refs.json (static lis/addi scan)
mapped to .pdata ranges. Every carrier byte is checked against the image.
"""

import hashlib
import json
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

PDATA_RANGES = {
    0x82ED4F28: (
        0x82ED62C8,
        "references sys/tg_sub, posTbl, special_pos, posMv, posBackUp, IAdvTbl",
    ),
    0x82ECF540: (0x82ECF5A4, "references game_x.mpc"),
    0x82EEB758: (0x82EEB854, "references modecommon/SimulationSubmissionTable.bin"),
}
MSVC_HELPERS = (0x82EFC800, 0x82EFE800)  # same helper window as positions_with_runtime

root = Path("analysis/grappling_tables/loader_probe")
root.mkdir(exist_ok=False)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
shared = tuple(s for s in layout.sections if s.name in (".rdata", ".data"))
ranges = [(start, end) for start, (end, _) in PDATA_RANGES.items()] + [MSVC_HELPERS]
code = tuple(
    ImageSection(f"probe_{start:x}", start - layout.base, end - start, 0x60000020)
    for start, end in sorted(ranges)
)
carrier, mapping = build_carrier(
    image, ImageLayout(layout.base, 0x82ED4F28, shared + code)
)
for segment in mapping:
    offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
    assert carrier[offset : offset + size] == image[rva : rva + size]
(root / "loader_probe.elf").write_bytes(carrier)
(root / "seeds.tsv").write_text("".join(f"{e:#x}\tfunction\n" for e in PDATA_RANGES))
(root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected static fixture; not original executable",
            "language_id": "PowerPC:BE:64:Xenon",
            "source_memory_sha256": hashlib.sha256(image).hexdigest(),
            "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
            "seeds": {
                hex(s): {"end_exclusive": hex(e), "why": w}
                for s, (e, w) in PDATA_RANGES.items()
            },
            "segments": mapping,
            "limitations": [
                "Most callees are omitted; calls outside the ranges stay unresolved.",
                "Seeds derive from a byte-pattern scan, not REA xrefs.",
            ],
        },
        indent=2,
    )
    + "\n"
)
print("carrier", hashlib.sha256(carrier).hexdigest())

"""Prepare three focused static checks, preserving every selected source byte."""

import hashlib
import json
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

root = Path("analysis/preparation_audit/reference_probe")
root.mkdir(exist_ok=False)
image = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(image)
shared = tuple(s for s in layout.sections if s.name in (".rdata", ".data"))
ranges = ((0x82220C98, 0x82220CD8), (0x82DE5910, 0x82DE5C28), (0x82EFC800, 0x82EFE800))
code = tuple(
    ImageSection(f"probe_{start:x}", start - layout.base, end - start, 0x60000020)
    for start, end in ranges
)
carrier, mapping = build_carrier(
    image, ImageLayout(layout.base, 0x82220CA8, shared + code)
)
for segment in mapping:
    offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
    assert carrier[offset : offset + size] == image[rva : rva + size]
(root / "reference_probe.elf").write_bytes(carrier)
(root / "seeds.tsv").write_text(
    "0x82220ca8\tfunction\n0x82de5c18\tfunction\n0x82efd4c4\tfunction\n"
)
(root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected static fixture; not original executable",
            "source_memory_sha256": hashlib.sha256(image).hexdigest(),
            "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
            "segments": mapping,
            "seed_sources": [
                "Pinned UFC3ReX/config/functions.toml; data pointers checked locally",
                "VMX128 helper prefix corroborated by same-XEX MrJeff20 config",
            ],
            "limitations": [
                "Most callees are omitted.",
                "Seeded entries are assertions for validation, not automatic discoveries.",
                "Generic PowerPC language is intentionally used to measure VMX128 decode limits.",
            ],
        },
        indent=2,
    )
    + "\n"
)
print("Prepared two function candidates and one VMX128 capability check.")

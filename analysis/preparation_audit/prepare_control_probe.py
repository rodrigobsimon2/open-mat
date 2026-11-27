"""Prepare a byte-preserving, paired experiment for the truncated function.

Run from the repository root with PYTHONPATH=. python3 followed by this path.
This is an analyst-selected static fixture, not a reconstructed executable.
"""

import hashlib
import json
import struct
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

probe_root = Path("analysis/preparation_audit/control_probe")
probe_root.mkdir(exist_ok=False)
memory = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(memory)
pdata = next(section for section in layout.sections if section.name == ".pdata")
target = 0x82E0A610
matches = [
    (index, information)
    for index, (entry, information) in enumerate(
        struct.iter_unpack(">II", memory[pdata.rva : pdata.rva + pdata.size])
    )
    if entry == target
]
assert len(matches) == 1, matches
index, information = matches[0]
length = ((information >> 8) & 0x3FFFFF) * 4
assert length == 384, length
target_section = ImageSection("control", target - layout.base, length, 0x60000020)
runtime = ImageSection("frame_helpers", 0x82EFC800 - layout.base, 8192, 0x60000020)
shared = tuple(
    section for section in layout.sections if section.name in (".rdata", ".data")
)
records = []
for variant, additions in (("without_helpers", ()), ("with_helpers", (runtime,))):
    selected = ImageLayout(layout.base, target, shared + (target_section,) + additions)
    carrier, mapping = build_carrier(memory, selected)
    artifact = probe_root / f"{variant}.elf"
    artifact.write_bytes(carrier)
    for segment in mapping:
        offset, rva, size = segment["elf_offset"], segment["rva"], segment["size"]
        assert carrier[offset : offset + size] == memory[rva : rva + size]
    records.append(
        {
            "variant": variant,
            "path": str(artifact),
            "sha256": hashlib.sha256(carrier).hexdigest(),
            "segments": mapping,
        }
    )
(probe_root / "seeds.tsv").write_text(f"{target:#x}\tfunction\n")
(probe_root / "mapping.json").write_text(
    json.dumps(
        {
            "authority": "analyst-selected fixture; no original bytes modified",
            "source_memory_sha256": hashlib.sha256(memory).hexdigest(),
            "expected_entry": hex(target),
            "expected_end_exclusive": hex(target + length),
            "pdata_record_index": index,
            "pdata_record_rva": hex(pdata.rva + index * 8),
            "single_changed_factor": "presence of the existing MSVC frame-helper byte range",
            "limitations": [
                "Other callees and most game code are omitted.",
                "Function seed and selected ranges are analyst assertions.",
                "No runtime or visual validation.",
            ],
            "variants": records,
        },
        indent=2,
    )
    + "\n"
)
print(f"Prepared two byte-verified variants for {target:#x}, {length} bytes.")

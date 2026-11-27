"""Prepare the VMX128 control again, now for the PowerPC:BE:64:Xenon language.

Reuses the exact carrier from reference_probe (verified by SHA-256) so the
only intended difference from that run is the Ghidra language. Expected
bodies are derived from raw image bytes, independent of any decoder.
"""

import hashlib
import json
import shutil
from pathlib import Path

CARRIER_SHA256 = "12b85778ae5c3df1f9314303fb860de8128a900854a8730b08111ade6bdde59d"
BLR = bytes.fromhex("4e800020")
ENTRIES = {0x82EFD4C4: "savevmx_64 candidate", 0x82EFD75C: "restvmx_64 candidate"}

source = Path("analysis/preparation_audit/reference_probe/reference_probe.elf")
root = Path("analysis/preparation_audit/xenon_probe")
root.mkdir(exist_ok=False)
assert hashlib.sha256(source.read_bytes()).hexdigest() == CARRIER_SHA256
shutil.copyfile(source, root / "reference_probe.elf")
image = Path("extracted/default.memory.bin").read_bytes()


def expected_body(entry: int) -> dict[str, object]:
    """Raw-byte expectation: first blr after the entry ends the helper."""
    offset = entry - 0x82000000
    size = 0
    while image[offset + size : offset + size + 4] != BLR:
        size += 4
    return {"entry": hex(entry), "blr": hex(entry + size), "total_bytes": size + 4}


(root / "seeds.tsv").write_text("".join(f"{e:#x}\tfunction\n" for e in ENTRIES))
(root / "expected.json").write_text(
    json.dumps(
        {
            "authority": "raw bytes of extracted/default.memory.bin; no decoder",
            "source_memory_sha256": hashlib.sha256(image).hexdigest(),
            "carrier_sha256": CARRIER_SHA256,
            "language_id": "PowerPC:BE:64:Xenon",
            "cases": [dict(expected_body(e), role=r) for e, r in ENTRIES.items()],
        },
        indent=2,
    )
    + "\n"
)
print("Prepared VMX128 control for the Xenon language.")

"""Prepare a Xenon-language REA probe from explicit functions and globals.

Usage:
    PYTHONPATH=. python3 analysis/motion_assets/prepare_probe.py <name> \
        --functions 0x82ef17a8 0x82ef1738 --globals 0x83577768

Each function address is expanded to its .pdata range (or kept as a 4 KiB
window when no entry contains it). Each global adds every .pdata function
that builds it with lis + addi/lwz/stw (static scan; a selection hint, not
REA xrefs). MSVC save/restore helpers are always included. Refuses to reuse
an existing probe directory. Writes <name>/{probe.elf,seeds.tsv,mapping.json}
and run.sh for capture_process_scenario.
"""

import argparse
import bisect
import hashlib
import json
import struct
from pathlib import Path

from tools.xex_image import ImageLayout, ImageSection, build_carrier, parse_image

MSVC_HELPERS = (0x82EFC800, 0x82EFE800)
TEXT = (0x82220000, 0x8324CE00)
D_FORM_OPS = (14, 32, 36, 34, 40, 48, 52)  # addi lwz stw lbz lhz lfs stfs
RUN_TEMPLATE = """#!/bin/sh
set -eu
cd "$(dirname "$0")/../../.."
: "${{REA_CLI_ENTRY:?Set the existing REA CLI entry}}"
probe={probe}
node "$REA_CLI_ENTRY" decompile-all "$PWD/$probe/probe.elf" \\
    --output "$PWD/$probe/functions" --provider ghidra --format json \\
    > "$probe/decompile_all.json" 2> "$probe/decompile_all.stderr.log"
"""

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


def containing(addr: int) -> tuple[int, int] | None:
    i = bisect.bisect_right(starts, addr) - 1
    return pdata[i] if i >= 0 and addr < pdata[i][1] else None


def global_users(target: int) -> set[tuple[int, int]]:
    users = set()
    for addr in range(*TEXT, 4):
        ins = word(addr)
        if ins >> 26 != 15 or (ins >> 16) & 31:
            continue
        reg, high = (ins >> 21) & 31, (ins & 0xFFFF) << 16
        for step in range(1, 16):
            nxt = word(addr + 4 * step)
            if nxt >> 26 not in D_FORM_OPS or (nxt >> 16) & 31 != reg:
                continue
            low = nxt & 0xFFFF
            if (high + (low - 0x10000 if low & 0x8000 else low)) & 0xFFFFFFFF == target:
                found = containing(addr)
                if found:
                    users.add(found)
    return users


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("name")
    parser.add_argument("--functions", nargs="*", default=[])
    parser.add_argument("--globals", nargs="*", default=[])
    args = parser.parse_args()
    root = Path("analysis/motion_assets") / args.name
    root.mkdir(exist_ok=False)
    chosen: set[tuple[int, int]] = set()
    for text in args.functions:
        addr = int(text, 16)
        chosen.add(containing(addr) or (addr, addr + 0x1000))
    for text in args.globals:
        chosen |= global_users(int(text, 16))
    seeds = sorted(s for s, _ in chosen)
    ranges = merge(sorted(chosen | {MSVC_HELPERS}))
    write_probe(root, args, seeds, ranges)


def merge(ranges: list[tuple[int, int]]) -> list[tuple[int, int]]:
    merged: list[tuple[int, int]] = []
    for lo, hi in ranges:
        if merged and lo <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(hi, merged[-1][1]))
        else:
            merged.append((lo, hi))
    return merged


def write_probe(
    root: Path,
    args: argparse.Namespace,
    seeds: list[int],
    ranges: list[tuple[int, int]],
) -> None:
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
    (root / "probe.elf").write_bytes(carrier)
    (root / "seeds.tsv").write_text("".join(f"{s:#x}\tfunction\n" for s in seeds))
    (root / "run.sh").write_text(RUN_TEMPLATE.format(probe=root.as_posix()))
    summary = {
        "authority": "analyst-selected static fixture; not original executable",
        "language_id": "PowerPC:BE:64:Xenon",
        "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
        "requested_functions": args.functions,
        "requested_globals": args.globals,
        "seeds": [hex(s) for s in seeds],
        "segments": mapping,
    }
    (root / "mapping.json").write_text(json.dumps(summary, indent=2) + "\n")
    print("carrier", summary["carrier_sha256"], "seeds", len(seeds))


if __name__ == "__main__":
    main()

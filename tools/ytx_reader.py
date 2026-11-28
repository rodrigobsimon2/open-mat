"""Read Yuke's .ytx text banks (DAT/ytx/<LANG>/*.ytx) into {hash: text}.

Layout (data-derived; verified on EN caf.ytx and career.ytx, 28/11/2026):
- "DUMY" chunk (16 B) then "POF0": u32 size at 0x1c; offsets below are relative to 0x20.
- 0x20: u32 bank_count; 0x24: u32 entry size (8); 0x28: bank_count x 12 B
  {u32 bank_hash, u32 string_count, u32 table_offset}.
- table: string_count x {u32 string_hash, u32 text_offset}; texts are UTF-16BE, NUL-ended.
Game tables (e.g. sys/careermove) reference texts by string_hash.

Example:
    python3 -m tools.ytx_reader extracted/DAT/ytx/EN/caf.ytx out.json
"""

from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

BASE = 0x20


def read_ytx(blob: bytes) -> dict[int, str]:
    if blob[:4] != b"DUMY" or blob[0x18:0x1C] != b"POF0":
        raise ValueError("not a ytx text bank")
    banks = struct.unpack_from(">I", blob, BASE)[0]
    texts: dict[int, str] = {}
    for bank in range(banks):
        _, count, table = struct.unpack_from(">III", blob, BASE + 8 + 12 * bank)
        if BASE + table + 8 * count > len(blob):
            raise ValueError(f"bank {bank} table exceeds file")
        for index in range(count):
            key, offset = struct.unpack_from(">II", blob, BASE + table + 8 * index)
            start = end = BASE + offset
            while end + 1 < len(blob) and blob[end : end + 2] != b"\0\0":
                end += 2
            texts[key] = blob[start:end].decode("utf-16-be", "replace")
    return texts


def main(source: Path, output: Path) -> None:
    texts = read_ytx(source.read_bytes())
    output.write_text(json.dumps({f"{k:#010x}": v for k, v in texts.items()}, indent=1))
    print(output, len(texts))


if __name__ == "__main__":
    main(Path(sys.argv[1]), Path(sys.argv[2]))

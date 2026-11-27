"""Parse the game_x.mpc `sys/posTbl` and `sys/posMv` leaves.

Layouts come from the loader setters decompiled with REA/Ghidra (Xenon
language), see docs/grappling.md:
- posTbl  setter 0x82c87d50: u32 count at +0, 0x20-byte header, count x 8 B.
- posMv   setter 0x82c87fb0: 0x20-byte header with u32 counts at words 1..6;
  two sides of 16 B records, two sides of 8 B records, two sides of 4 B words.
Field meanings beyond what the query 0x82c87670 reads are not established.

Example:
    python3 -m tools.position_tables extracted/mpc_catalogs/game_x/root/sys out.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

HEADER_BYTES = 0x20
POS_TBL_RECORD = 8
MOVE_RECORD = struct.Struct(">i4sii")
CODE_COUNT_RECORD = struct.Struct(">4si")


class TableFormatError(ValueError):
    """Raised when a table does not match the layout read by the game."""


@dataclass(frozen=True)
class PositionState:
    """One posTbl record: 4 ASCII bytes plus 4 bytes of unknown meaning."""

    code: str
    tail_hex: str


@dataclass(frozen=True)
class MoveRecord:
    """One 16-byte posMv record as read by the query at 0x82c87670."""

    key: int
    code: str
    word_8: int
    word_c: int


@dataclass(frozen=True)
class PosMvSide:
    moves: list[MoveRecord]
    code_counts: dict[str, int]
    words: list[int]


def decode_code(raw: bytes) -> str:
    """Return the NUL-terminated ASCII code, e.g. b"A02\\0" -> "A02"."""
    return raw.split(b"\0", 1)[0].decode("ascii")


BASE36 = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
KEY_DIGIT_SHIFTS = (12, 16, 20, 24, 28)


def unpack_key(key: int) -> str:
    """Invert the packer at 0x8223a618: 0x14128A -> "AA141_00".

    Bits 0-5 and 6-11 hold base-36 characters; five 4-bit fields hold the
    digits at string positions 2, 3, 4, 6 and 7. Position 5 is not stored;
    "_" is the separator built by the caller at 0x82904738.
    """
    word = key & 0xFFFFFFFF
    letters = [(word >> shift) & 0x3F for shift in (0, 6)]
    if max(letters) >= len(BASE36):
        raise TableFormatError(f"key {word:#x}: letter field {max(letters)} > 35")
    digits = "".join(str((word >> shift) & 0xF) for shift in KEY_DIGIT_SHIFTS)
    return f"{BASE36[letters[0]]}{BASE36[letters[1]]}{digits[:3]}_{digits[3:]}"


def require_size(name: str, needed: int, actual: int) -> None:
    if needed > actual:
        raise TableFormatError(f"{name}: needs {needed} bytes, got {actual}")


def parse_pos_tbl(blob: bytes) -> list[PositionState]:
    """Parse posTbl; count is the first big-endian u32."""
    require_size("posTbl header", HEADER_BYTES, len(blob))
    count = struct.unpack_from(">I", blob)[0]
    require_size("posTbl records", HEADER_BYTES + count * POS_TBL_RECORD, len(blob))
    records = (
        blob[HEADER_BYTES + i * 8 : HEADER_BYTES + i * 8 + 8] for i in range(count)
    )
    return [PositionState(decode_code(r[:4]), r[4:].hex()) for r in records]


def read_section(blob: bytes, offset: int, count: int, size: int, name: str) -> bytes:
    require_size(name, offset + count * size, len(blob))
    return blob[offset : offset + count * size]


def parse_pos_mv(blob: bytes) -> tuple[PosMvSide, PosMvSide]:
    """Parse posMv into its two sides, in the order the setter copies them."""
    require_size("posMv header", HEADER_BYTES, len(blob))
    counts = struct.unpack_from(">7I", blob)[1:]
    offset, sections = HEADER_BYTES, []
    for index, size in ((0, 16), (1, 16), (2, 8), (3, 8), (4, 4), (5, 4)):
        sections.append(
            read_section(blob, offset, counts[index], size, f"posMv section {index}")
        )
        offset += counts[index] * size
    return tuple(
        build_side(sections[s], sections[s + 2], sections[s + 4]) for s in (0, 1)
    )


def build_side(moves: bytes, index: bytes, words: bytes) -> PosMvSide:
    parsed = [
        MoveRecord(k, decode_code(c), w8, wc)
        for k, c, w8, wc in MOVE_RECORD.iter_unpack(moves)
    ]
    counts = {decode_code(c): n for c, n in CODE_COUNT_RECORD.iter_unpack(index)}
    return PosMvSide(parsed, counts, [w for (w,) in struct.iter_unpack(">I", words)])


def index_matches_moves(side: PosMvSide) -> bool:
    """True when the 8-byte index counts every 16-byte record by code."""
    tally: dict[str, int] = {}
    for move in side.moves:
        tally[move.code] = tally.get(move.code, 0) + 1
    return tally == side.code_counts


def main(sys_dir: Path, output: Path) -> None:
    states = parse_pos_tbl((sys_dir / "posTbl").read_bytes())
    sides = parse_pos_mv((sys_dir / "posMv").read_bytes())
    summary = {
        "authority": "layout from REA/Ghidra setters; field semantics partly unknown",
        "pos_tbl": [asdict(s) for s in states],
        "pos_mv_sides": [
            {
                "moves": len(s.moves),
                "index_matches_moves": index_matches_moves(s),
                "code_counts": s.code_counts,
                "rows": [
                    [unpack_key(m.key), m.code, m.word_8, m.word_c] for m in s.moves
                ],
            }
            for s in sides
        ],
    }
    output.write_text(json.dumps(summary, indent=2) + "\n")
    print(f"{len(states)} position states; posMv sides {[len(s.moves) for s in sides]}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit(
            "usage: python3 -m tools.position_tables <sys_dir> <output.json>"
        )
    main(Path(sys.argv[1]), Path(sys.argv[2]))

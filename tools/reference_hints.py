"""Read third-party entry hints without importing hooks or changing game bytes."""

from __future__ import annotations

import re
import struct
import tomllib
from dataclasses import dataclass

from tools.xex_image import ImageLayout, require_slice

POINTER_NOTE = re.compile(
    r"^\s*(0x[0-9a-f]+)\s*=.*?#\s*data ref @([0-9a-f]+), owner ([0-9a-f]+)",
    re.IGNORECASE,
)


@dataclass(frozen=True)
class PointerAnnotation:
    target: int
    pointer: int
    owner: int
    source_line: int


@dataclass(frozen=True)
class PointerCheck:
    annotation: PointerAnnotation
    observed_target: int
    matches: bool


@dataclass(frozen=True)
class RuntimeSpan:
    entry: int
    end_exclusive: int


@dataclass(frozen=True)
class HintBoundary:
    entry: int
    pdata_exact: bool
    pdata_interior_owners: tuple[int, ...]


def read_function_hints(source: str) -> tuple[int, ...]:
    """Accept both ReXGlue table styles; e.g. read_function_hints(toml_text)."""
    table: object = tomllib.loads(source.lstrip("\ufeff")).get("functions", {})
    if not isinstance(table, dict):
        raise ValueError(f"functions {table!r}; expected a TOML table")
    addresses: list[int] = []
    for key in table:
        if not isinstance(key, str) or not re.fullmatch(r"0x[0-9a-fA-F]+", key):
            raise ValueError(f"function key {key!r}; expected 0x-prefixed address")
        address: int = int(key, 16)
        if address % 4 or not 0 <= address <= 0xFFFFFFFC:
            raise ValueError(f"function address {key}; expected aligned uint32 address")
        addresses.append(address)
    if len(addresses) != len(set(addresses)):
        raise ValueError(
            f"function addresses {addresses}; expected distinct numeric values"
        )
    return tuple(sorted(addresses))


def read_pointer_annotations(source: str) -> tuple[PointerAnnotation, ...]:
    """Read only explicitly annotated data pointers; e.g. read_pointer_annotations(toml_text)."""
    hints: tuple[int, ...] = read_function_hints(source)
    annotations: list[PointerAnnotation] = []
    for number, line in enumerate(source.splitlines(), 1):
        match: re.Match[str] | None = POINTER_NOTE.match(line)
        if match is None:
            continue
        annotation = PointerAnnotation(
            *(int(value, 16) for value in match.groups()), number
        )
        if annotation.target not in hints:
            raise ValueError(
                f"annotation target {annotation.target:#x}; expected functions entry"
            )
        annotations.append(annotation)
    return tuple(annotations)


def check_pointer_annotation(
    image: bytes, layout: ImageLayout, note: PointerAnnotation
) -> PointerCheck:
    """Compare one big-endian pointer; e.g. check_pointer_annotation(memory, layout, note)."""
    rva: int = note.pointer - layout.base
    present: bool = any(
        s.rva <= rva and rva + 4 <= s.rva + s.size for s in layout.sections
    )
    if not present or note.pointer % 4:
        raise ValueError(
            f"pointer {note.pointer:#x}; expected aligned word inside a mapped section"
        )
    observed: int = struct.unpack(">I", require_slice(image, rva, 4))[0]
    return PointerCheck(note, observed, observed == note.target)


def read_runtime_spans(image: bytes, layout: ImageLayout) -> tuple[RuntimeSpan, ...]:
    """Read bounded eight-byte .pdata records; e.g. read_runtime_spans(memory, layout)."""
    sections = tuple(s for s in layout.sections if s.name == ".pdata")
    if len(sections) != 1 or sections[0].size % 8:
        raise ValueError(
            f"pdata sections {sections}; expected one table of 8-byte records"
        )
    section = sections[0]
    payload: bytes = require_slice(image, section.rva, section.size)
    spans: list[RuntimeSpan] = []
    for entry, information in struct.iter_unpack(">II", payload):
        end: int = entry + ((information >> 8) & 0x3FFFFF) * 4
        fits: bool = any(
            s.flags & 0x20000000
            and layout.base + s.rva <= entry < end <= layout.base + s.rva + s.size
            for s in layout.sections
        )
        if entry % 4 or not fits:
            raise ValueError(
                f"pdata range {(hex(entry), hex(end))}; expected aligned nonempty executable interval"
            )
        spans.append(RuntimeSpan(entry, end))
    return tuple(spans)


def describe_hint_boundaries(
    hints: tuple[int, ...], spans: tuple[RuntimeSpan, ...]
) -> tuple[HintBoundary, ...]:
    """Distinguish exact entries from internal entries; e.g. describe_hint_boundaries(hints, spans)."""
    entries: set[int] = {span.entry for span in spans}
    return tuple(
        HintBoundary(
            entry,
            entry in entries,
            tuple(
                span.entry for span in spans if span.entry < entry < span.end_exclusive
            ),
        )
        for entry in hints
    )

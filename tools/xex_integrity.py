"""Check XEX2 page/import hash chains without executing or modifying the game.

Format provenance: emoose/idaxex formats/xex.cpp, basefile_verify/read_imports.
SHA-1 agreement checks consistency with embedded digests, not RSA authenticity.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.xex_image import optional_headers, read_u32, require_slice


@dataclass(frozen=True)
class DigestCheck:
    index: int
    expected_sha1: str
    computed_sha1: str
    matches: bool


@dataclass(frozen=True)
class PageChainLayout:
    page_size: int
    declared_size: int
    descriptors: bytes
    first_digest: bytes


@dataclass(frozen=True)
class PageChainReport:
    covered_bytes: int
    available_bytes: int
    zero_filled_tail: int
    checks: tuple[DigestCheck, ...]


@dataclass(frozen=True)
class IntegrityReport:
    source_sha256: str
    image_sha256: str
    pages: PageChainReport
    imports: tuple[DigestCheck, ...]
    rsa_signature_verified: bool = False
    authority: str = "local preparation; not REA Evidence"


def read_page_chain_layout(xex: bytes) -> PageChainLayout:
    """Read bounded XEX2 page metadata; e.g. read_page_chain_layout(xex_bytes)."""
    optional_headers(xex)  # Validate XEX2 magic and the directory's physical bounds.
    security: int = read_u32(xex, 16)
    count: int = read_u32(xex, security + 0x180)
    security_size: int = read_u32(xex, security)
    require_slice(xex, security, security_size)
    if not count or security_size != 0x184 + count * 24:
        raise ValueError(
            f"security size/count {(security_size, count)}; expected (0x184+24*n, n>0)"
        )
    base: int = read_u32(xex, security + 0x110)
    return PageChainLayout(
        65536 if base < 0x90000000 else 4096,
        read_u32(xex, security + 4),
        require_slice(xex, security + 0x184, count * 24),
        require_slice(xex, security + 0x114, 20),
    )


def check_digest(
    index: int, expected: bytes, content: bytes, suffix: bytes = b"", zero_tail: int = 0
) -> DigestCheck:
    """Hash content, explicit tail, then descriptor; e.g. check_digest(0, digest, page, desc)."""
    if not 0 <= zero_tail <= 65535:
        raise ValueError(f"zero tail {zero_tail}; expected 0..65535 bytes")
    digest = hashlib.sha1(content)
    digest.update(bytes(zero_tail))
    digest.update(suffix)
    computed: bytes = digest.digest()
    return DigestCheck(index, expected.hex(), computed.hex(), computed == expected)


def page_ranges(layout: PageChainLayout) -> tuple[tuple[int, int, bytes], ...]:
    """Bound descriptor coverage before hashing; e.g. page_ranges(page_layout)."""
    cursor: int = 0
    ranges: list[tuple[int, int, bytes]] = []
    for offset in range(0, len(layout.descriptors), 24):
        descriptor: bytes = layout.descriptors[offset : offset + 24]
        size: int = (read_u32(descriptor, 0) >> 4) * layout.page_size
        if size == 0 or cursor + size > layout.declared_size:
            raise ValueError(
                f"page range {(cursor, size)}; expected nonempty within {layout.declared_size}"
            )
        ranges.append((cursor, size, descriptor))
        cursor += size
    if cursor != layout.declared_size:
        raise ValueError(
            f"page coverage {cursor}; expected declared size {layout.declared_size}"
        )
    return tuple(ranges)


def verify_image_chain(xex: bytes, image: bytes) -> PageChainReport:
    """Verify embedded page digests with explicit final-page fill; e.g. verify_image_chain(xex, memory)."""
    layout: PageChainLayout = read_page_chain_layout(xex)
    ranges: tuple[tuple[int, int, bytes], ...] = page_ranges(layout)
    tail: int = layout.declared_size - len(image)
    if not 0 <= tail < layout.page_size:
        raise ValueError(
            f"missing image tail {tail}; expected 0..{layout.page_size - 1} bytes"
        )
    expected: bytes = layout.first_digest
    checks: list[DigestCheck] = []
    for index, (offset, size, descriptor) in enumerate(ranges):
        content: bytes = image[offset : offset + size]
        checks.append(
            check_digest(index, expected, content, descriptor, size - len(content))
        )
        expected = descriptor[4:24]
    return PageChainReport(layout.declared_size, len(image), tail, tuple(checks))


def import_table_ranges(xex: bytes) -> tuple[tuple[int, int], ...]:
    """Validate import table extents; e.g. import_table_ranges(xex_bytes)."""
    offset: int = optional_headers(xex)[0x103FF]
    total: int = read_u32(xex, offset)
    require_slice(xex, offset, total)
    cursor: int = offset + 12 + read_u32(xex, offset + 4)
    ranges: list[tuple[int, int]] = []
    for _ in range(read_u32(xex, offset + 8)):
        if cursor + 40 > offset + total:
            raise ValueError(
                f"import table offset {cursor}; expected 40-byte header within {offset + total}"
            )
        size: int = read_u32(xex, cursor)
        if size < 40 or cursor + size > offset + total:
            raise ValueError(
                f"import table size {size}; expected 40..{offset + total - cursor}"
            )
        ranges.append((cursor, size))
        cursor += size
    if cursor != offset + total:
        raise ValueError(
            f"import end {cursor}; expected descriptor end {offset + total}"
        )
    return tuple(ranges)


def verify_import_chain(xex: bytes) -> tuple[DigestCheck, ...]:
    """Verify the chain of raw XEX import tables; e.g. verify_import_chain(xex_bytes)."""
    security: int = read_u32(xex, 16)
    expected: bytes = require_slice(xex, security + 0x12C, 20)
    checks: list[DigestCheck] = []
    for index, (offset, size) in enumerate(import_table_ranges(xex)):
        checks.append(check_digest(index, expected, xex[offset + 4 : offset + size]))
        expected = xex[offset + 4 : offset + 24]
    return tuple(checks)


def collect_integrity_report(xex: bytes, image: bytes) -> IntegrityReport:
    """Bind chain checks to exact inputs; e.g. collect_integrity_report(xex, memory)."""
    return IntegrityReport(
        hashlib.sha256(xex).hexdigest(),
        hashlib.sha256(image).hexdigest(),
        verify_image_chain(xex, image),
        verify_import_chain(xex),
    )


def emit_integrity_report(report: IntegrityReport, path: Path) -> bool:
    """Save a new report and print check totals; e.g. emit_integrity_report(report, destination)."""
    with path.open("x") as output:
        output.write(json.dumps(asdict(report), indent=2) + "\n")
    pages: PageChainReport = report.pages
    imports: tuple[DigestCheck, ...] = report.imports
    print(
        f"Pages: {sum(c.matches for c in pages.checks)}/{len(pages.checks)}; imports: {sum(c.matches for c in imports)}/{len(imports)}; zero tail: {pages.zero_filled_tail} bytes"
    )
    return all(check.matches for check in pages.checks + imports)


def main() -> None:
    """Run offline checks; e.g. python3 -m tools.xex_integrity original.xex memory.bin report.json."""
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("xex", "image", "report"):
        parser.add_argument(name, type=Path)
    args: argparse.Namespace = parser.parse_args()
    report: IntegrityReport = collect_integrity_report(
        args.xex.read_bytes(), args.image.read_bytes()
    )
    raise SystemExit(0 if emit_integrity_report(report, args.report) else 1)


if __name__ == "__main__":
    main()

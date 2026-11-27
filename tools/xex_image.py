"""Prepare a validated XEX2 memory image and an ELF analysis carrier.

Format reference: xenia-project/xenia src/xenia/cpu/xex_module.cc.
This is container preparation; all native decompilation belongs to REA.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
import subprocess
from dataclasses import asdict, dataclass
from pathlib import Path
from typing import Protocol

RETAIL_KEY = bytes.fromhex("20b185a59d28fdc340583fbb0896bf91")


class AesDecryptor(Protocol):
    def decrypt(self, ciphertext: bytes, key: bytes) -> bytes:
        """Decode CBC blocks with a zero IV; e.g. decrypt(blocks, session_key)."""
        ...


class OpenSslDecryptor:
    def decrypt(self, ciphertext: bytes, key: bytes) -> bytes:
        """Use the installed OpenSSL; e.g. decrypt(encrypted_key, RETAIL_KEY)."""
        completed = subprocess.run(
            [
                "openssl",
                "enc",
                "-d",
                "-aes-128-cbc",
                "-K",
                key.hex(),
                "-iv",
                "00" * 16,
                "-nopad",
            ],
            input=ciphertext,
            capture_output=True,
            check=True,
        )
        return completed.stdout


@dataclass(frozen=True)
class ImageSection:
    name: str
    rva: int
    size: int
    flags: int


@dataclass(frozen=True)
class ImageLayout:
    base: int
    entry: int
    sections: tuple[ImageSection, ...]


def require_slice(payload: bytes, offset: int, size: int) -> bytes:
    """Reject truncated fields; e.g. require_slice(header, 0, 4)."""
    if offset < 0 or size < 0 or offset + size > len(payload):
        raise ValueError(
            f"range ({offset}, {size}); expected within {len(payload)} bytes"
        )
    return payload[offset : offset + size]


def read_u32(payload: bytes, offset: int, endian: str = ">") -> int:
    """Read a checked unsigned field; e.g. read_u32(xex, 20)."""
    return struct.unpack(endian + "I", require_slice(payload, offset, 4))[0]


def optional_headers(xex: bytes) -> dict[int, int]:
    """Index XEX optional fields; e.g. optional_headers(xex)[0x3FF]."""
    if require_slice(xex, 0, 4) != b"XEX2":
        raise ValueError(f"magic {xex[:4]!r}; expected XEX2")
    count = read_u32(xex, 20)
    return {read_u32(xex, 24 + i * 8): read_u32(xex, 28 + i * 8) for i in range(count)}


def expand_blocks(plaintext: bytes, blocks: tuple[tuple[int, int], ...]) -> bytes:
    """Restore zero runs without losing CBC order; e.g. expand_blocks(b'ab', ((2, 4),))."""
    expanded = bytearray()
    cursor = 0
    for stored_size, zero_size in blocks:
        expanded.extend(require_slice(plaintext, cursor, stored_size))
        expanded.extend(bytes(zero_size))
        cursor += stored_size
    if cursor != len(plaintext):
        raise ValueError(
            f"consumed {cursor}; expected ciphertext length {len(plaintext)}"
        )
    return bytes(expanded)


def decode_xex(xex: bytes, cipher: AesDecryptor) -> bytes:
    """Decode this target's retail basic-compressed XEX; e.g. decode_xex(xex, cipher)."""
    fields = optional_headers(xex)
    format_offset = fields[0x3FF]
    size, encryption, compression = struct.unpack(
        ">IHH", require_slice(xex, format_offset, 8)
    )
    if (encryption, compression) != (1, 1) or size < 8 or (size - 8) % 8:
        raise ValueError(
            f"format {(size, encryption, compression)}; expected (8+8*n, 1, 1)"
        )
    descriptors = require_slice(xex, format_offset + 8, size - 8)
    blocks = tuple(struct.iter_unpack(">II", descriptors))
    encrypted_key = require_slice(xex, read_u32(xex, 16) + 0x150, 16)
    session_key = cipher.decrypt(encrypted_key, RETAIL_KEY)
    payload_offset = read_u32(xex, 8)
    plaintext = cipher.decrypt(
        require_slice(xex, payload_offset, len(xex) - payload_offset), session_key
    )
    return expand_blocks(plaintext, blocks)


def parse_image(image: bytes) -> ImageLayout:
    """Read PE metadata from expanded memory; e.g. parse_image(memory_image)."""
    if require_slice(image, 0, 2) != b"MZ":
        raise ValueError(f"DOS magic {image[:2]!r}; expected MZ")
    pe = read_u32(image, 60, "<")
    if require_slice(image, pe, 4) != b"PE\0\0":
        raise ValueError(f"PE magic {image[pe:pe+4]!r}; expected PE\\0\\0")
    machine, count = struct.unpack("<HH", require_slice(image, pe + 4, 4))
    if machine != 0x1F2:
        raise ValueError(f"PE machine {machine:#x}; expected Xenon 0x1f2")
    optional_size = struct.unpack("<H", require_slice(image, pe + 20, 2))[0]
    optional = pe + 24
    base = read_u32(image, optional + 28, "<")
    sections = tuple(
        parse_section(image, optional + optional_size + 40 * i) for i in range(count)
    )
    return ImageLayout(base, base + read_u32(image, optional + 16, "<"), sections)


def parse_section(image: bytes, offset: int) -> ImageSection:
    """Preserve memory coordinates; e.g. parse_section(image, section_table)."""
    header = require_slice(image, offset, 40)
    size, rva = struct.unpack_from("<II", header, 8)
    return ImageSection(
        header[:8].rstrip(b"\0").decode("ascii"),
        rva,
        size,
        struct.unpack_from("<I", header, 36)[0],
    )


def build_carrier(
    image: bytes, layout: ImageLayout
) -> tuple[bytes, list[dict[str, int | str]]]:
    """Keep Xenon bytes/addresses in ELF segments; e.g. build_carrier(image, layout)."""
    payload = bytearray(4096)
    segments: list[bytes] = []
    mappings: list[dict[str, int | str]] = []
    for section in layout.sections:
        if section.flags & 0x02000000:
            continue  # Discardable PE metadata may describe bytes absent from the XEX image.
        offset = len(payload)
        payload.extend(require_slice(image, section.rva, section.size))
        address = layout.base + section.rva
        segments.append(encode_segment(section, offset, address))
        mappings.append({**asdict(section), "elf_offset": offset, "address": address})
    payload[:52] = elf_header(layout.entry, len(segments))
    payload[52 : 52 + 32 * len(segments)] = b"".join(segments)
    return bytes(payload), mappings


def encode_segment(section: ImageSection, offset: int, address: int) -> bytes:
    """Preserve section permissions; e.g. encode_segment(text, 4096, 0x82220000)."""
    permissions: int = (
        4 | bool(section.flags & 0x20000000) | (2 * bool(section.flags & 0x80000000))
    )
    fields: tuple[int, ...] = (
        1,
        offset,
        address,
        address,
        section.size,
        section.size,
        permissions,
        1,
    )
    return struct.pack(">8I", *fields)


def elf_header(entry: int, segment_count: int) -> bytes:
    """Identify the derived PPC container; e.g. elf_header(0x823c7e68, 11)."""
    if segment_count > (4096 - 52) // 32:
        raise ValueError(f"segment count {segment_count}; expected at most 126")
    identity = b"\x7fELF\x01\x02\x01" + bytes(9)
    return identity + struct.pack(
        ">HHIIIIIHHHHHH", 2, 20, 1, entry, 52, 0, 0, 52, 32, segment_count, 40, 0, 0
    )


def main() -> None:
    """Write reproducible derivatives; e.g. python3 tools/xex_image.py extracted/default.xex."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("xex", type=Path)
    args = parser.parse_args()
    original = args.xex.read_bytes()
    image = decode_xex(original, OpenSslDecryptor())
    layout = parse_image(image)
    carrier, mappings = build_carrier(image, layout)
    args.xex.with_suffix(".memory.bin").write_bytes(image)
    args.xex.with_suffix(".analysis.elf").write_bytes(carrier)
    write_manifest(args.xex, original, image, carrier, layout, mappings)


def write_manifest(
    xex: Path,
    original: bytes,
    image: bytes,
    carrier: bytes,
    layout: ImageLayout,
    mappings: list[dict[str, int | str]],
) -> None:
    """Record source-to-carrier provenance; e.g. write_manifest(path, xex, image, elf, layout, maps)."""
    manifest: dict[str, str | int | list[dict[str, int | str]]] = {
        "source_sha256": hashlib.sha256(original).hexdigest(),
        "carrier_sha256": hashlib.sha256(carrier).hexdigest(),
        "memory_sha256": hashlib.sha256(image).hexdigest(),
        "base": layout.base,
        "entry": layout.entry,
        "segments": mappings,
        "layout": "Expanded XEX memory; use RVA, never PE raw offsets",
        "excluded": "IMAGE_SCN_MEM_DISCARDABLE sections",
        "language": "PowerPC:BE:64:64-32addr; ELF32 is an address carrier",
    }
    xex.with_suffix(".mapping.json").write_text(json.dumps(manifest, indent=2) + "\n")


if __name__ == "__main__":
    main()

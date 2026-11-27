#!/usr/bin/env python3
"""Lê e extrai pacotes Wwise ``AKPK`` (File Package v1, big-endian, Xbox 360).

Layout confirmado em ``DAT/sound/sound.pck`` e ``events_structures.pck``:
cabeçalho de 28 bytes (``AKPK``, tamanho do cabeçalho, versão 1 e os tamanhos
do mapa de idiomas e das três tabelas), seguido do mapa de idiomas e das
tabelas de bancos (``.bnk``), streams (``.wem``) e externos. Cada entrada tem
``{id, tamanho do bloco, tamanho, bloco inicial, idioma}``; o deslocamento do
arquivo é ``bloco inicial × tamanho do bloco``.

Exemplo::

    python3 tools/wwise_pck.py extracted/DAT/sound/sound.pck --out extracted/sound
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path
from typing import BinaryIO

HEADER = struct.Struct(">4s6I")
ENTRY = struct.Struct(">5I")


@dataclass(frozen=True)
class PackedFile:
    """Uma entrada de tabela do pacote: banco ou stream."""

    file_id: int
    block_size: int
    size: int
    start_block: int
    language_id: int
    kind: str

    @property
    def offset(self) -> int:
        return self.block_size * self.start_block

    @property
    def file_name(self) -> str:
        suffix = "bnk" if self.kind == "bank" else "wem"
        return f"{self.file_id}.{suffix}"


@dataclass(frozen=True)
class PackageIndex:
    languages: dict[int, str]
    files: list[PackedFile]


def read_languages(blob: bytes) -> dict[int, str]:
    """Mapa ``id → nome``; deslocamentos das strings contam do início do mapa."""
    (count,) = struct.unpack_from(">I", blob, 0)
    languages: dict[int, str] = {}
    for index in range(count):
        name_offset, language_id = struct.unpack_from(">II", blob, 4 + 8 * index)
        end = blob.index(b"\0", name_offset)
        languages[language_id] = blob[name_offset:end].decode("ascii")
    return languages


def read_table(blob: bytes, kind: str) -> list[PackedFile]:
    if not blob:
        return []
    (count,) = struct.unpack_from(">I", blob, 0)
    expected = 4 + ENTRY.size * count
    if len(blob) < expected:
        raise ValueError(f"tabela {kind}: {len(blob)} bytes, esperado ≥ {expected}")
    rows = (ENTRY.unpack_from(blob, 4 + ENTRY.size * i) for i in range(count))
    return [PackedFile(*row, kind=kind) for row in rows]


def read_index(stream: BinaryIO) -> PackageIndex:
    """Lê o cabeçalho e as tabelas sem tocar nos dados dos arquivos."""
    magic, _, version, lang_size, bank_size, stream_size, ext_size = HEADER.unpack(
        stream.read(HEADER.size)
    )
    if magic != b"AKPK" or version != 1:
        raise ValueError(f"cabeçalho {magic!r} v{version}; esperado b'AKPK' v1")
    languages = read_languages(stream.read(lang_size))
    banks = read_table(stream.read(bank_size), "bank")
    streams = read_table(stream.read(stream_size), "stream")
    externals = read_table(stream.read(ext_size), "external")
    return PackageIndex(languages, banks + streams + externals)


def extract(package: Path, out_dir: Path, kinds: set[str]) -> PackageIndex:
    with package.open("rb") as stream:
        index = read_index(stream)
        for packed in index.files:
            if packed.kind not in kinds:
                continue
            target = out_dir / index.languages[packed.language_id] / packed.file_name
            target.parent.mkdir(parents=True, exist_ok=True)
            stream.seek(packed.offset)
            target.write_bytes(stream.read(packed.size))
    return index


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("package", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--kinds", default="bank,stream")
    args = parser.parse_args(argv)
    index = extract(args.package, args.out, set(args.kinds.split(",")))
    manifest = {
        "package": args.package.name,
        "languages": index.languages,
        "files": [asdict(f) for f in index.files],
    }
    manifest_path = args.out / f"{args.package.stem}.index.json"
    manifest_path.write_text(json.dumps(manifest, indent=1))
    print(f"{len(index.files)} entradas; índice em {manifest_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

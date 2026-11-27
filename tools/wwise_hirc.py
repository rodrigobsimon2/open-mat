#!/usr/bin/env python3
"""Resolve eventos Wwise (bancos v62, big-endian) até os arquivos ``.wem``.

Somente o necessário para ligar um evento a sons foi decodificado:

- Evento (tipo 4): ``u32 n`` + ``n`` ids de ação.
- Ação (tipo 3): ``u16 tipo`` + ``u32 alvo`` (``0x0403`` Play, ``0x0103`` Stop).
- Som (tipo 2): ``u32 plugin, u32 streamType, u32 sourceId, u32 fileId``;
  ``sourceId`` é o ``.wem`` (``streamType`` 0 = embutido no ``DIDX`` do banco).

A hierarquia (contêineres aleatórios, switch, camadas) não é decodificada
campo a campo: só o ``directParentID`` de ``NodeBaseParams``
(``u8 overrideFx, u8 numFx, [u8 bypass + numFx × 7 B], u32 bus, u32 pai``).
Sons têm antes 17 bytes (stream) ou 25 (embutido/prefetch, com
``offset``/``size``); plugins de fonte (gerador) acrescentam
``u32 tamanho + parâmetros``. Conferido contra o dump do wwiser
v20260808 (``analysis/audio/wwiser``): 20.390/20.390 ``sourceID`` iguais e
todos os pais de sons e contêineres iguais. Medido nos 46 mil objetos destes bancos: sem FX o pai
fica em ``+6`` (contêineres), ``+23`` ou ``+31`` (sons). Os filhos de ``X``
são os nós cujo pai é ``X``.

Exemplo::

    python3 tools/wwise_hirc.py extracted/sound --out analysis/audio/wwise_events.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

ACTION_NAMES = {0x0403: "play", 0x0103: "stop", 0x0102: "stop_all"}
OBJECT_NAMES = {
    2: "sound",
    5: "random_sequence",
    6: "switch",
    7: "actor_mixer",
    9: "layer",
}


@dataclass
class HircObject:
    kind: int
    object_id: int
    payload: bytes
    bank_id: int


@dataclass(frozen=True)
class EventSound:
    wem_id: int
    streamed: bool
    bank_id: int
    path: tuple[str, ...]


def read_chunks(blob: bytes) -> dict[bytes, bytes]:
    chunks: dict[bytes, bytes] = {}
    offset = 0
    while offset + 8 <= len(blob):
        tag = blob[offset : offset + 4]
        (size,) = struct.unpack_from(">I", blob, offset + 4)
        chunks[tag] = blob[offset + 8 : offset + 8 + size]
        offset += 8 + size
    return chunks


def bank_id(blob: bytes) -> int:
    return struct.unpack_from(">I", read_chunks(blob)[b"BKHD"], 4)[0]


def read_objects(blob: bytes) -> list[HircObject]:
    chunks = read_chunks(blob)
    hirc = chunks.get(b"HIRC")
    if hirc is None:
        return []
    owner = bank_id(blob)
    (count,) = struct.unpack_from(">I", hirc, 0)
    objects, offset = [], 4
    for _ in range(count):
        kind = hirc[offset]
        size, object_id = struct.unpack_from(">II", hirc, offset + 1)
        payload = hirc[offset + 9 : offset + 5 + size]
        objects.append(HircObject(kind, object_id, payload, owner))
        offset += 5 + size
    return objects


def parent_id(obj: HircObject, known: set[int]) -> int | None:
    """``directParentID`` de ``NodeBaseParams`` (ver docstring do módulo)."""
    offset = node_base_offset(obj)
    if offset is None:
        return None
    (fx_count,) = struct.unpack_from(">B", obj.payload, offset + 1)
    offset += 2 + (1 + 7 * fx_count if fx_count else 0) + 4  # fx, bypass, bus
    if offset + 4 > len(obj.payload):
        return None
    (value,) = struct.unpack_from(">I", obj.payload, offset)
    return value if value in known and value != obj.object_id else None


def node_base_offset(obj: HircObject) -> int | None:
    """Sons: ``plugin, streamType, source, file`` (+``offset, size`` se não for
    stream puro) e um byte de flags; contêineres começam direto no nó base."""
    if obj.kind in (3, 4):
        return None
    if obj.kind != 2:
        return 0
    plugin, stream_type = struct.unpack_from(">II", obj.payload, 0)
    offset = 17 if stream_type == 1 else 25
    if is_source_plugin(plugin):  # generator: u32 param size + params
        (param_size,) = struct.unpack_from(">I", obj.payload, offset)
        offset += 4 + param_size
    return offset


def is_source_plugin(plugin_id: int) -> bool:
    """Plugin type (low nibble) 2 = source generator, not a .wem codec.

    Cross-checked with wwiser v20260808: these sounds (plugins 0x770002,
    0x780002) were the only Sound parents that differed before this rule.
    """
    return plugin_id & 0xF == 2


def embedded_media(blob: bytes) -> dict[int, bytes]:
    """``DIDX`` = ``{u32 id, u32 offset, u32 size}`` sobre o bloco ``DATA``."""
    chunks = read_chunks(blob)
    index, data = chunks.get(b"DIDX", b""), chunks.get(b"DATA", b"")
    media: dict[int, bytes] = {}
    for entry in range(len(index) // 12):
        wem_id, offset, size = struct.unpack_from(">III", index, 12 * entry)
        media[wem_id] = data[offset : offset + size]
    return media


def switch_selection(payload: bytes, child_ids: list[int]) -> list[int]:
    """Filhos tocados por um switch container v62.

    Layout medido: ``u32 grupo, u32 switch padrão, u8, u32 n, n filhos,
    u32 pacotes, {u32 switch, u32 n, n ids}``. Usa o pacote do switch padrão;
    se ele não existir (padrão 0 = definido em tempo de execução), une todos.
    """
    wanted = set(child_ids)
    count = len(child_ids)
    for start in range(5, len(payload) - 4 * count - 3):
        (n,) = struct.unpack_from(">I", payload, start)
        if (
            n != count
            or set(struct.unpack_from(f">{n}I", payload, start + 4)) != wanted
        ):
            continue
        (default,) = struct.unpack_from(">I", payload, start - 5)
        packages = read_switch_packages(payload, start + 4 + 4 * n)
        chosen = packages.get(default) or [i for ids in packages.values() for i in ids]
        return list(dict.fromkeys(i for i in chosen if i in wanted))
    return child_ids


def read_switch_packages(payload: bytes, offset: int) -> dict[int, list[int]]:
    (count,) = struct.unpack_from(">I", payload, offset)
    packages: dict[int, list[int]] = {}
    offset += 4
    for _ in range(count):
        switch_id, n = struct.unpack_from(">II", payload, offset)
        packages[switch_id] = list(struct.unpack_from(f">{n}I", payload, offset + 8))
        offset += 8 + 4 * n
    return packages


class HircGraph:
    def __init__(self, objects: list[HircObject]) -> None:
        self.objects = {o.object_id: o for o in objects}
        known = set(self.objects)
        self.child_ids: dict[int, list[int]] = {}
        for obj in objects:
            if obj.kind in (3, 4):
                continue
            parent = parent_id(obj, known)
            if parent is not None:
                self.child_ids.setdefault(parent, []).append(obj.object_id)

    def children(self, parent: HircObject) -> list[HircObject]:
        ids = self.child_ids.get(parent.object_id, [])
        if parent.kind == 6:
            ids = switch_selection(parent.payload, ids)
        return [self.objects[i] for i in ids]

    def actions(self, event: HircObject) -> list[tuple[str, int]]:
        (count,) = struct.unpack_from(">I", event.payload, 0)
        ids = struct.unpack_from(f">{count}I", event.payload, 4)
        result = []
        for action_id in ids:
            action = self.objects.get(action_id)
            if action is None or action.kind != 3:
                continue
            action_type, target = struct.unpack_from(">HI", action.payload, 0)
            result.append((ACTION_NAMES.get(action_type, hex(action_type)), target))
        return result

    def sounds(self, root_id: int, path: tuple[str, ...] = ()) -> list[EventSound]:
        node = self.objects.get(root_id)
        if node is None or len(path) > 12:
            return []
        label = f"{OBJECT_NAMES.get(node.kind, node.kind)}:{node.object_id:#x}"
        here = path + (label,)
        if node.kind == 2:
            plugin, stream_type, wem_id, _ = struct.unpack_from(">4I", node.payload, 0)
            if is_source_plugin(plugin):
                return []  # generated in the engine; no .wem to export
            return [EventSound(wem_id, stream_type != 0, node.bank_id, here)]
        found: list[EventSound] = []
        for child in self.children(node):
            found += self.sounds(child.object_id, here)
        return found


def load_banks(root: Path) -> tuple[list[HircObject], dict[int, str]]:
    objects: list[HircObject] = []
    origin: dict[int, str] = {}
    for path in sorted(root.glob("*/*.bnk")):
        blob = path.read_bytes()
        origin[bank_id(blob)] = path.relative_to(root).as_posix()
        objects += read_objects(blob)
    return objects, origin


def describe_events(graph: HircGraph, origin: dict[int, str]) -> dict[str, dict]:
    report: dict[str, dict] = {}
    for obj in graph.objects.values():
        if obj.kind != 4:
            continue
        actions = graph.actions(obj)
        layers = [graph.sounds(t) for kind, t in actions if kind == "play"]
        sounds = [s for layer in layers for s in layer]
        report[f"{obj.object_id:#010x}"] = {
            "layers": [sorted({s.wem_id for s in layer}) for layer in layers if layer],
            "bank": origin.get(obj.bank_id, hex(obj.bank_id)),
            "actions": [{"type": k, "target": f"{t:#x}"} for k, t in actions],
            "wems": sorted({s.wem_id for s in sounds}),
            "streamed": sorted({s.wem_id for s in sounds if s.streamed}),
            "containers": sorted({p for s in sounds for p in s.path[:-1]}),
        }
    return report


def write_embedded(root: Path) -> int:
    """Extrai mídia embutida dos bancos para ``<idioma>/<id>.wem``."""
    written = 0
    for path in sorted(root.glob("*/*.bnk")):
        for wem_id, payload in embedded_media(path.read_bytes()).items():
            target = path.parent / f"{wem_id}.wem"
            if not target.exists():
                target.write_bytes(payload)
                written += 1
    return written


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("sound_root", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args(argv)
    objects, origin = load_banks(args.sound_root)
    report = describe_events(HircGraph(objects), origin)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1, sort_keys=True))
    written = write_embedded(args.sound_root)
    print(f"{len(report)} eventos; {written} wem embutidos extraídos; {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

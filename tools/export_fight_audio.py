#!/usr/bin/env python3
"""Exporta os SFX de luta originais para o Godot (WAV + catálogo JSON).

Proveniência (recorte REA ``analysis/motion_assets/sfx_referee_probe``):

- ``0x82c28058`` despacha os eventos YATR das animações. ``kind 0x33`` chama
  ``0x82cf25b0(a)``, que posta o evento Wwise ``FIGHT_SOUND_EVENTS[a]``
  (tabela local de 29 ids, ``a < 0x1d``). ``kind 0x32`` chama
  ``0x827d90d8/0x827d9140/0x827d91a8`` (``a = 0/1/2``), que postam
  ``0xf685ba38/39/3a``; esses eventos tocam só nós de feedback (HIRC tipos
  16/17, vibração do controle), sem áudio, e por isso não são exportados.
- ``0x82b7d290`` (contatos físicos) usa os mesmos ids 6/7/8 para tronco no chão
  por velocidade (1,5/1,7/2,0 m/s) e 3/4/5 para membros (1/2/3 m/s).

Cada evento vira ``layers``: uma camada por ação Play (tocadas juntas), cada
uma com as variações ``.wem`` (sorteadas). A resolução vem de
``tools/wwise_hirc.py`` (``analysis/audio/wwise_events.json``).

Exemplo::

    python3 tools/export_fight_audio.py --vgmstream ~/tools/_dl/vgmstream/bin/vgmstream-cli
"""
from __future__ import annotations

import argparse
import hashlib
import json
import subprocess
import sys
from pathlib import Path

FIGHT_SOUND_EVENTS: tuple[int, ...] = (
    0x010E6704,
    0x510A01DA,
    0x4559FA66,
    0x2B12B567,
    0x11104DEF,
    0x834C83A3,
    0x4BD70B03,
    0x21D48ADB,
    0x0B324057,
    0x3BC0D6D8,
    0xA8BDE4D3,
    0x6D072E94,
    0xB1DDCE10,
    0x7555F49F,
    0xF00246C7,
    0xD3B465F3,
    0x1CD60747,
    0xDB2D63CD,
    0x9A15AB29,
    0x1B25D834,
    0x0BD91357,
    0xABAECAD6,
    0x897C88F7,
    0x2BD06F50,
    0x500573A2,
    0xC5F9EC18,
    0xE5B52873,
    0x7B23DEB2,
    0x6CE7BD33,
)

ROUND_SOUND_EVENT: int = 0xDBC20DFE
ROUND_SOUND_SWITCHES: dict[str, tuple[int, int]] = {
    "round_start": (0x2A8CFD2E, 560117136),
    "round_end": (0x451E2EC1, 799891222),
}


def event_key(event_id: int) -> str:
    return f"{event_id:#010x}"


def wem_index(sound_root: Path) -> dict[int, Path]:
    return {int(p.stem): p for p in sound_root.glob("*/*.wem")}


def layers_for(
    event_id: int, events: dict[str, dict], wems: dict[int, Path]
) -> list[list[int]]:
    """Camadas com só as variações cujo ``.wem`` existe nos pacotes."""
    record = events.get(event_key(event_id))
    if record is None:
        raise ValueError(
            f"evento {event_key(event_id)} ausente; rode tools/wwise_hirc.py"
        )
    layers = [[w for w in layer if w in wems] for layer in record.get("layers", [])]
    return [layer for layer in layers if layer]


def decode(vgmstream: Path, source: Path, target: Path) -> None:
    if target.exists():
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [str(vgmstream), "-o", str(target), str(source)],
        check=True,
        stdout=subprocess.DEVNULL,
    )


def describe(event_id: int, layers: list[list[int]]) -> dict[str, object]:
    return {
        "event": event_key(event_id),
        "layers": [[f"sfx/{w}.wav" for w in layer] for layer in layers],
    }


def round_sounds_for(
    events: dict[str, dict], wems: dict[int, Path]
) -> dict[str, dict[str, object]]:
    """Corneta e gongo de round (0x82b86080 -> 0x82c35498 -> 0xdbc20dfe)."""
    if event_key(ROUND_SOUND_EVENT) not in events:
        return {}
    layers = layers_for(ROUND_SOUND_EVENT, events, wems)
    available = set(layers[0]) if layers else set()
    cues: dict[str, dict[str, object]] = {}
    for cue, (switch_id, wem_id) in ROUND_SOUND_SWITCHES.items():
        if wem_id in available:
            entry = describe(ROUND_SOUND_EVENT, [[wem_id]])
            entry["switch"] = event_key(switch_id)
            cues[cue] = entry
    return cues


def build_catalog(events: dict[str, dict], wems: dict[int, Path]) -> dict[str, object]:
    yatr = {
        str(i): describe(e, layers_for(e, events, wems))
        for i, e in enumerate(FIGHT_SOUND_EVENTS)
    }
    return {
        "source": "DAT/sound/*.pck (Wwise v62) via tools/wwise_pck.py + tools/wwise_hirc.py",
        "evidence": (
            "analysis/motion_assets/sfx_referee_probe (0x82c28058, 0x82cf25b0, 0x82b7d290); "
            "analysis/motion_assets/round_rest_probe (0x82b86080, 0x82c35498, 0xdbc20dfe)"
        ),
        "yatr_sound": yatr,
        "round_sound": round_sounds_for(events, wems),
        "visual_validation": "pending human operator (listening)",
    }


def used_wems(catalog: dict[str, object]) -> set[int]:
    found: set[int] = set()
    groups = [catalog["yatr_sound"], catalog.get("round_sound", {})]
    for group in groups:
        for record in group.values():
            for layer in record["layers"]:
                found |= {int(Path(f).stem) for f in layer}
    return found


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--vgmstream", type=Path, required=True)
    parser.add_argument("--sound-root", type=Path, default=Path("extracted/sound"))
    parser.add_argument(
        "--events", type=Path, default=Path("analysis/audio/wwise_events.json")
    )
    parser.add_argument("--out", type=Path, default=Path("godot/assets/audio"))
    args = parser.parse_args(argv)
    wems = wem_index(args.sound_root)
    catalog = build_catalog(json.loads(args.events.read_text()), wems)
    hashes: dict[str, str] = {}
    for wem_id in sorted(used_wems(catalog)):
        decode(args.vgmstream, wems[wem_id], args.out / "sfx" / f"{wem_id}.wav")
        hashes[f"{wem_id}.wem"] = hashlib.sha256(wems[wem_id].read_bytes()).hexdigest()
    catalog["wem_sha256"] = hashes
    (args.out / "fight_sfx.json").write_text(json.dumps(catalog, indent=1) + "\n")
    print(f"{len(hashes)} sons; catálogo em {args.out / 'fight_sfx.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

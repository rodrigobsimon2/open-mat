#!/usr/bin/env python3
"""Exporta os parâmetros do juiz (``sys/refd_ufc``, ``sys/refd_pride``) para o Godot.

Layout (dados): ``u16 n, u16 0`` e ``n`` registros de 36 bytes
``{char[4] código pptb, s16 campos[16]}``. O construtor do juiz
(``0x82cc0e80``, recorte ``analysis/motion_assets/sfx_referee_probe``) carrega
``refd_pride`` quando ``DAT_835748fc`` é 2 ou 3 e ``refd_ufc`` nos demais casos;
o registro da posição corrente é copiado para ``juiz+0x74f8`` (padrões
``250/50/300`` em ``+0x7504`` batem com os campos 6–8).

Semântica confirmada no código (recorte ``referee_brain_probe``):

- ``0x82e808c0`` gera 10 candidatos: 4 em volta do lutador 0 (±158°, ±100°)
  e 4 do lutador 1 (±22°, ±78°) com raio = campo 2 e folga = campo 3; 2 em
  ±90° com raio = campo 0 e folga = campo 1.
- ``0x82e80f68`` gera N candidatos num anel (``i·2π/N``), raio = campo 2.

Os campos 4–15 não têm leitor confirmado; seguem crus.

Exemplo::

    python3 tools/export_referee_assets.py --out godot/assets/referee/refd.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

SYS_DIR = Path("extracted/mpc_catalogs/game_x/root/sys")
RECORD = struct.Struct(">4s16h")
FIELD_NAMES = (
    "side_radius_cm",
    "side_clearance_cm",
    "orbit_radius_cm",
    "orbit_clearance_cm",
)


def read_refd(blob: bytes) -> dict[str, dict[str, object]]:
    (count,) = struct.unpack_from(">H", blob, 0)
    expected = 4 + RECORD.size * count
    if len(blob) < expected:
        raise ValueError(
            f"refd com {len(blob)} bytes; esperado ≥ {expected} para {count} registros"
        )
    records: dict[str, dict[str, object]] = {}
    for index in range(count):
        code, *fields = RECORD.unpack_from(blob, 4 + RECORD.size * index)
        name = code.rstrip(b"\0").decode("ascii")
        record: dict[str, object] = dict(zip(FIELD_NAMES, fields[:4]))
        record["raw"] = fields
        records.setdefault(name, record)  # S23/S24 aparecem duas vezes, iguais
    return records


def state_codes(
    state_names: dict[str, str], pptb_rows: list[list[object]]
) -> dict[str, str]:
    """Nome do estado (sem ``PROC_`` e ``_A/_B``) → código ``pptb``."""
    codes: dict[str, str] = {}
    for state_id, code in pptb_rows:
        name = state_names.get(str(state_id), "")
        if not code or not name:
            continue
        base = name.removeprefix("PROC_")
        if base.endswith(("_A", "_B")):
            base = base[:-2]
        codes.setdefault(base, str(code))
    return codes


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--out", type=Path, default=Path("godot/assets/referee/refd.json")
    )
    args = parser.parse_args(argv)
    motion = Path("analysis/motion_assets")
    report = {
        "source": "game_x.mpc:sys/refd_ufc, sys/refd_pride",
        "evidence": "analysis/motion_assets/{sfx_referee_probe,referee_brain_probe}",
        "units": "cm",
        "ufc": read_refd((SYS_DIR / "refd_ufc").read_bytes()),
        "pride": read_refd((SYS_DIR / "refd_pride").read_bytes()),
        "state_codes": state_codes(
            json.loads((motion / "state_names.json").read_text()),
            json.loads((motion / "pptb_entries.json").read_text())["rows"],
        ),
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1) + "\n")
    print(
        f"{len(report['ufc'])} registros UFC, {len(report['state_codes'])} estados; {args.out}"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

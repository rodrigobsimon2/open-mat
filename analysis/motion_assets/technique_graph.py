"""Build a static technique graph: start position -> technique -> motion -> end.

Usage: PYTHONPATH=. python3 analysis/motion_assets/technique_graph.py <out.json>
For each sys/wdat record:
- start: wdms[index] slot 0 (written as fighter position by 0x82c5f948),
  converted by sys/pptb; index at +0x54 (kind 1) or +0x34 (kind 2);
- motion: the record's 8-character motion name;
- end_0xdf: position reached through the motion's last 0xdf event (track A,
  field a) -> jatb -> acno -> acms -> pptb (0x82c644b0 chain);
- end_posmv: posMv side-0 code for the same motion variant.
Special 0xdf keys (200/201, 210/211, 3000/3001) are kept but flagged.
This is a static join of game data; it does not prove when a technique is
allowed, nor its execution order.
"""

import json
import struct
import sys
from collections import Counter
from pathlib import Path

from analysis_paths import load_end_positions_module

END = load_end_positions_module()
INDEX_OFFSET = {1: 0x54, 2: 0x34}
ROLE_SWAP_EVENT = 0x92


def has_role_swap(blob: bytes, leaf: dict) -> bool:
    """True when the leaf has a 0x92 event with a == 1.

    0x82b9a478 inverts the fighter's A/B role while such an event is present
    (all 250 shipped 0x92 events have a == 1).
    """
    data = blob[leaf["offset"] : leaf["offset"] + leaf["size"]]
    try:
        events = END.parse_yatr(END.split_chunks(data)["YATR"])
    except (END.ChunkFormatError, KeyError):
        return False
    return any(e.kind == ROLE_SWAP_EVENT and e.a == 1 for e in events)


def motion_ends(resolver) -> dict[str, tuple]:
    """Map 'XXddd_vv' to (key a, code a, number a, number b) for track A leaves."""
    ends: dict[str, tuple[int, str | None]] = {}
    leaves = json.loads(Path("analysis/motion_assets/motion_leaves.json").read_text())
    for container, entries in leaves.items():
        if not isinstance(entries, list):
            continue
        blob = Path("extracted/DAT/motion", container).read_bytes()
        for leaf in entries:
            parts = leaf["path"].split("/")
            if len(parts) != 3 or parts[2][2:] != "A":
                continue
            events = END.end_events(blob, leaf)
            if events:
                last = events[-1]
                ends[parts[0] + parts[1] + "_" + parts[2][:2]] = (
                    last.a,
                    resolver.code(last.a),
                    resolver.position_number(last.a),
                    resolver.position_number(last.b),
                    has_role_swap(blob, leaf),
                )
    return ends


def pick_variant(motion: str, table: dict) -> str | None:
    """Exact 8-char name, else the '_00' variant, else the first variant.

    wdat often stores 5 characters; the game picks the variant at run time.
    """
    if motion in table:
        return motion
    if motion + "_00" in table:
        return motion + "_00"
    return next((name for name in sorted(table) if name.startswith(motion + "_")), None)


def technique_rows(resolver, ends: dict, posmv: dict) -> list[dict]:
    rows = []
    table = json.loads(Path("analysis/motion_assets/wdat_records.json").read_text())
    for key, kind, _flag, motion, raw in table["rows"]:
        index = struct.unpack_from(">H", bytes.fromhex(raw), INDEX_OFFSET[kind])[0]
        position = resolver.acms_like_wdms[index][0]
        variant = pick_variant(motion, ends)
        end_key, end_code, end_number_a, end_number_b, swaps = ends.get(variant, (None,) * 5)
        posmv_variant = pick_variant(motion, {m: c for (s, m), c in posmv.items() if s == 0})
        rows.append(
            {
                "technique": key,
                "kind": kind,
                "motion": motion,
                "variant_used": variant,
                "start": END.code_for_number(resolver.numbers, position) if position >= 0 else None,
                "start_number": position if position >= 0 else None,
                "end_number_a": end_number_a,
                "end_number_b": end_number_b,
                "inverts_role": bool(swaps),
                "end_0xdf": end_code,
                "end_special_key": end_key in END.SPECIAL_KEYS,
                "end_posmv": posmv.get((0, posmv_variant)) if posmv_variant else None,
            }
        )
    return rows


def main(output: Path) -> None:
    resolver = END.EndPositionResolver()
    resolver.acms_like_wdms = END.read_records(
        (END.SYS / "game_x/root/sys/wdms").read_bytes()
    )
    rows = technique_rows(resolver, motion_ends(resolver), END.load_posmv())
    edges = Counter(
        (r["start"], r["end_0xdf"]) for r in rows if r["start"] and r["end_0xdf"]
    )
    summary = Counter()
    for r in rows:
        summary[f"kind{r['kind']}.start={'yes' if r['start'] else 'no'}"] += 1
        summary[f"kind{r['kind']}.end_0xdf={'yes' if r['end_0xdf'] else 'no'}"] += 1
        if r["end_0xdf"] and r["end_posmv"] and not r["end_special_key"]:
            same = r["end_0xdf"] == r["end_posmv"]
            summary[f"kind{r['kind']}.end_vs_posmv={'exact' if same else 'differs'}"] += 1
    output.write_text(
        json.dumps(
            {
                "summary": dict(sorted(summary.items())),
                "edges": [[s, e, n] for (s, e), n in edges.most_common()],
                "rows": rows,
            }
        )
        + "\n"
    )
    print(json.dumps(dict(sorted(summary.items())), indent=1), len(edges), "edges")


if __name__ == "__main__":
    main(Path(sys.argv[1]))

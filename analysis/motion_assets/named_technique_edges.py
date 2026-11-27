"""Name the technique-graph edges with the panel's position names.

Usage: python3 analysis/motion_assets/named_technique_edges.py > out.json
Input: technique_graph.json, pptb_entries.json and state_names.json.
Each 3-character code is named by the fighter-state enum (0x83334570) of
the first even position number sys/pptb gives it, without PROC_ and the
_A/_B role (e.g. G05 -> GROUND_HALFGUARD, S14 -> SUBMIT_LINEAR_...).
"""

import json
from collections import Counter
from pathlib import Path

from tools.state_names import base_state

HERE = Path("analysis/motion_assets")
SUFFIXES = ("_A", "_B", "_LR", "_L", "_R")


def base_name(label: str) -> str:
    changed = True
    while changed:
        changed = False
        for suffix in SUFFIXES:
            if label.endswith(suffix):
                label, changed = label[: -len(suffix)], True
    return label


def code_names() -> dict[str, str]:
    states = json.loads((HERE / "state_names.json").read_text())
    names: dict[str, str] = {}
    for number, code in json.loads((HERE / "pptb_entries.json").read_text())["rows"]:
        if code and str(number) in states and code not in names:
            names[code] = base_state(states[str(number)])
    return names


def main() -> None:
    names = code_names()
    graph = json.loads((HERE / "technique_graph.json").read_text())
    edges = Counter()
    for row in graph["rows"]:
        if row["kind"] != 2 or not row["start"] or not row["end_0xdf"] or row["end_special_key"]:
            continue
        start, end = (names.get(c, c) for c in (row["start"], row["end_0xdf"]))
        edges[(start, end, row["inverts_role"])] += 1
    named = [[s, e, inv, n] for (s, e, inv), n in edges.most_common() if s != e]
    print(json.dumps({"code_names": names, "edges_without_self_loops [start, end, inverts_role, count]": named}, indent=1))


if __name__ == "__main__":
    main()

"""Original command table: position + role + controller command -> technique motion.

Chain (data, 24/11/2026; see docs/comandos_originais.md):
- wazatbl000 row {key[8], field_b[8], field_c[6]}: key[:4] = posTbl code + role
  digit (0 = A/top, 1 = B/bottom), key[4:6] = action (T*/U* transitions,
  S* submissions, E* exit, V* clinch break); field_b[:6] = technique id
  ("????????" = filled per fighter from static_x:sys/tmlist, keyed by action);
- field_c = {condition, layer, code[2], extra[2]}; condition "0" = always.
  Conditional rows kept (docs/movimentos_faltantes_rea.md 2.1): "K" (0x14,
  side/symmetry *(fighter+0x3c7c) == 1, 0x82db0a28) and "N".."R" (0x17..0x1b,
  base/side 0x72f0/0x72f4 via 0x82dc8048 -> 0x82dc21c8). Skipped: cage
  "F".."I" (0x82db1918) and rocked "L", "M", "S" (0x82db0a28). A plain row
  wins over a conditional one on the same command; the prototype does not
  evaluate the condition yet, it only records it;
- technique id -> wdat key (base 36 digits as hex nibbles, 0x82ef1268) -> motion;
- controller table 0x821504e8: RS direction k -> cmd 1001,1005,1004,1006,1002,
  1008,1003,1007; layer adds +10 (L1) / +20 (L2); E = L3 (2000).

python3 -m tools.original_commands
"""

from __future__ import annotations

import json
import re
import struct
from collections import Counter, defaultdict
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.ms_table import read_records as read_wdms_records
from tools.wdat_table import WdatRecord, read_records as read_wdat_records

WAZA = Path("analysis/motion_assets/waza_tables.json")
TMLIST = Path("extracted/mpc_catalogs/static_x/root/sys/tmlist")
GAME_SYSTEM = Path("extracted/mpc_catalogs/game_x/root/sys")
CATALOG = Path("analysis/motion_assets/grappling_catalog.json")
OUTPUT = Path("godot/assets/original_commands.json")
ROUTES = Path("godot/arena/grappling_routes.gd")
LEAVES = Path("analysis/motion_assets/motion_leaves.json")
IDLE_PATTERN = re.compile(r'^\t"([A-Z_]+)": "([0-9A-Z]{5}_\d\d)",$', re.M)
CUT_TOKENS = ("ROCKED", "CAGE")  # operator 24/11/2026: no strikes, no cage
CUT_STATES = ("DOWN",)
DIRECTION_OF_CODE = {1: "up", 5: "up_right", 4: "right", 6: "down_right",
                     2: "down", 8: "down_left", 3: "left", 7: "up_left"}
GROUND_TRANSITION_CLASS = 606
GROUND_SUBMISSION_CLASS = 607
PLAIN_CONDITION = "0"
KEPT_CONDITIONS = PLAIN_CONDITION + "KNOPQR"


@dataclass(frozen=True)
class Command:
    state: str
    role: str
    action: str
    kind: str
    cmd: int
    motion: str
    next_state: str
    inverts_role: bool
    alternatives: tuple[str, ...]
    blue: str | None = None
    condition: str | None = None  # wazatbl field_c[0] when not "0"


def wdat_key(technique: str) -> str | None:
    """"J05400" -> "1305400" (each base-36 digit is one hex nibble)."""
    try:
        return format(sum(int(c, 36) * 16 ** (5 - i) for i, c in enumerate(technique)), "x")
    except ValueError:
        return None


def command_id(kind: str, field_c: str) -> int | None:
    """Controller cmd_id of a kept row (KEPT_CONDITIONS); None for cage/rocked rows."""
    if field_c[0] not in KEPT_CONDITIONS:
        return None
    layer = int(field_c[1]) * 10
    if kind == "E":
        return 2000
    if kind == "S":
        return 1000 + layer  # submission entry; prototype keeps L1+face buttons
    code = int(field_c[2:4])
    return 1000 + layer + code if code in DIRECTION_OF_CODE else None


def parse_tmlist(blob: bytes) -> dict[str, list[str]]:
    """Action -> technique ids, {u32 id, u32 level, char[8] tech, char[8] action}."""
    count = struct.unpack_from(">I", blob)[0]
    table: dict[str, list[str]] = defaultdict(list)
    for i in range(count):
        row = blob[4 + i * 24 : 28 + i * 24]
        if len(row) < 24:
            break
        tech = row[8:16].split(b"\0")[0].decode("latin1")
        table[row[16:24].split(b"\0")[0].decode("latin1")].append(tech)
    return table


def pick_technique(field_b: str, fighters: list[str]) -> tuple[str | None, tuple[str, ...]]:
    """Base table id, else the most frequent per-fighter id (first wins ties)."""
    if field_b != "????????":
        return field_b[:6], ()
    if not fighters:
        return None, ()
    ranked = [t for t, _ in Counter(fighters).most_common()]
    return ranked[0], tuple(ranked[1:])


def is_cut(state: str | None) -> bool:
    return state is None or state in CUT_STATES or any(t in state for t in CUT_TOKENS)


Edge = tuple[str, str, str, bool]  # variant, start, end, inverts_role


def wdat_action_classes(
    records: list[WdatRecord], action_metadata: list[tuple[int, ...]]
) -> dict[str, int]:
    """Map type-2 technique keys to `wdms+0xa` for the verified track classes."""
    classes: dict[str, int] = {}
    for record in records:
        if record.kind != 2:
            continue
        index = struct.unpack_from(">H", bytes.fromhex(record.raw_hex), 0x34)[0]
        if index < len(action_metadata):
            classes[format(record.key, "x")] = action_metadata[index][5]
    return classes


def ground_track(
    state: str, role: str, action_kind: str, action_class: int | None
) -> str | None:
    """Infer the commander's clip track for measured ground action classes.

    For example, a bottom transition in class 606 keeps track B.
    See docs/locomocao_papeis_xenon.md for coverage and limits.
    """
    if not state.startswith("GROUND_"):
        return None
    if action_kind == "S" and action_class == GROUND_SUBMISSION_CLASS:
        return "A"
    if action_kind in ("T", "U", "E") and action_class == GROUND_TRANSITION_CLASS:
        return role
    return None


def build(
    waza: list[list[str]],
    techniques: dict[str, Edge],
    tmlist: dict[str, list[str]],
    track_classes: dict[str, int] | None = None,
) -> list[Command]:
    """techniques: wdat key (hex) -> catalog edge; the catalog keeps the clip variant
    ("HA222_01"), which the 5-character wdat motion name does not."""
    commands: dict[tuple[str, str, str], Command] = {}
    motions: set[tuple[str, str, str, str]] = set()
    track_classes = track_classes or {}
    # Plain rows first: setdefault below keeps them over conditional variants.
    for key, field_b, field_c in sorted(waza, key=lambda row: row[2][:1] != PLAIN_CONDITION):
        if len(key) < 6 or key[4] not in "TUSEV" or key[3] not in "01":
            continue
        cmd = command_id(key[4], field_c)
        tech, alternatives = pick_technique(field_b, tmlist.get(key[:6], []))
        if cmd is None or tech is None:
            continue
        technique_key = wdat_key(tech) or ""
        edge = techniques.get(technique_key)
        if edge is None or is_cut(edge[1]) or is_cut(edge[2]):
            continue
        role = "A" if key[3] == "0" else "B"
        alt = tuple(e[0] for t in alternatives if (e := techniques.get(wdat_key(t) or "")))
        blue = ground_track(edge[1], role, key[4], track_classes.get(technique_key))
        condition = None if field_c[0] == PLAIN_CONDITION else field_c[0]
        command = Command(
            edge[1], role, key[4:6], key[4], cmd, edge[0], edge[2], edge[3], alt, blue, condition
        )
        if condition is not None and (edge[1], role, key[4], edge[0]) in motions:
            continue  # a conditional row repeating a plain row's motion adds no move
        slot = (edge[1], role, key[4:6] if key[4] == "S" else str(cmd))
        if slot not in commands:
            commands[slot] = command
            motions.add((edge[1], role, key[4], edge[0]))
    return sorted(commands.values(), key=lambda c: (c.state, c.role, c.kind, c.cmd, c.action))


def state_family(edges: list[Edge]) -> dict[str, str]:
    """Start state -> most frequent 2-char motion family of its outgoing edges."""
    counts: dict[str, Counter[str]] = defaultdict(Counter)
    for motion, start, _, _ in edges:
        if motion[0].isalpha():  # numeric families (13131…) are shared entries
            counts[start][motion[:2]] += 1
    return {state: c.most_common(1)[0][0] for state, c in counts.items()}


def state_table(commands: list[Command], family: dict[str, str], prototype: dict[str, str],
                leaf_paths: set[str]) -> dict[str, dict[str, str]]:
    """Every state a command touches: prototype alias (same idle family) or new idle.

    Submission holds use L?000 (hold) and L?020 (tapout); ground positions
    XY000_00/_02; clinch positions XY010 like the curated CB010/CD010.
    """
    by_family = {clip[:2]: name for name, clip in prototype.items()}
    table: dict[str, dict[str, str]] = {}
    for state in sorted({c.state for c in commands} | {c.next_state for c in commands}):
        fam = family.get(state, "")
        if state in prototype or fam in by_family:
            table[state] = {"alias": state if state in prototype else by_family[fam]}
            continue
        number = "010" if state.startswith("CLINCH_") else "000"
        idle = next((f"{fam}{number}_{v}" for v in ("00", "02") if f"{fam[0]}/{fam[1]}{number}/{v}A" in leaf_paths), "")
        entry = {"idle": idle}
        if state.startswith("SUBMIT_") and f"{fam[0]}/{fam[1]}020/00A" in leaf_paths:
            entry["finish"] = f"{fam}020_00"
        table[state] = entry
    return table


SUBMISSION_ESCAPES = ("031", "030", "032", "070", "072")  # defender wins, preference order
OUT_OF_SCOPE_STATES = ("CLINCH_SINGLELEG", "GROUND_CRUCIFIX")  # operator decisions, see docstring


def submission_exits(states: dict[str, dict[str, str]], edges: list[Edge]) -> list[Command]:
    """Exits of a hold (0x82e32af8): L?040 attacker release (L3, kind R, new holds
    only), L?060 chain (kind C) and the defender's winning escape L?030/031/032/
    070/072 (kind D, role B, often reversing; docs/movimentos_faltantes_rea.md 2.4)."""
    exits = []
    for motion, start, end, inverts in sorted(set(edges)):
        number = motion[2:5]
        if not start.startswith("SUBMIT_") or is_cut(end) or not motion.endswith("_00"):
            continue
        if number == "040" and "idle" in states.get(start, {}):
            exits.append(Command(start, "A", number, "R", 2000, motion, end, inverts, ()))
        elif number == "060":
            exits.append(Command(start, "A", number, "C", 1000, motion, end, inverts, ()))
        elif number in SUBMISSION_ESCAPES:
            rank = SUBMISSION_ESCAPES.index(number)
            exits.append(Command(start, "B", number, "D", 3000 + rank, motion, end, inverts, ()))
    return exits


def catalog_commands(rows: list[dict[str, object]], commands: list[Command]) -> list[Command]:
    """wdat edges no wazatbl row reaches (tmlist/counter clips such as 32600,
    13130, HR251): one command each, kind S into a hold, else T with a free
    synthetic cmd (1100+). Role: ground H families name it (H?20x/21x/25x top,
    H?22x/26x bottom); otherwise "?" and measure_original_routes.gd picks the
    role whose idle the clip's track A starts from (the executor plays A)."""
    used = {(c.state, c.motion) for c in commands}
    next_cmd: dict[str, int] = defaultdict(lambda: 1100)
    out: list[Command] = []
    for row in rows:
        motion, start, end = str(row["variant"]), str(row["start_state"]), str(row["end_state"])
        inverts = bool(row["inverts_role"])
        if not _importable(motion, start, end, inverts) or (start, motion) in used:
            continue
        if inverts and start.startswith("CLINCH_") and start != end:
            continue  # counter-throws answer the other's attack (0x82e61fa8), not a button
        used.add((start, motion))
        kind = "S" if end.startswith("SUBMIT_") else "T"
        cmd = 1000 if kind == "S" else next_cmd[start]
        next_cmd[start] += 0 if kind == "S" else 1
        role = catalog_role(motion)
        out.append(Command(start, role, kind + "C", kind, cmd, motion, end, bool(row["inverts_role"]), ()))
    return out


def _importable(motion: str, start: str, end: str, inverts: bool) -> bool:
    # NEUTRAL clips (MC10x, DB25x, stand-to-clinch) start engaged, not from AA000.
    if not motion.endswith("_00") or (start == end and not inverts) or start.startswith(("SUBMIT_", "NEUTRAL")):
        return False
    if is_cut(start) or is_cut(end) or "ISOLATION" in start + end:
        return False
    return start not in OUT_OF_SCOPE_STATES and end not in OUT_OF_SCOPE_STATES


def catalog_role(motion: str) -> str:
    """"HK225_00" -> "B" (bottom), "HG251_00" -> "A"; non-H families -> "?"."""
    if motion[0] != "H" or not motion[2:5].isdigit():
        return "?"
    return "A" if motion[3] in "015" else "B"


def main() -> None:
    waza = json.loads(WAZA.read_text())["wazatbl000"]
    techniques: dict[str, Edge] = {}
    catalog_rows = json.loads(CATALOG.read_text())["techniques"]
    for row in catalog_rows:
        if row["variant"] and row["start_state"] and row["end_state"]:
            techniques[format(row["technique_key"], "x")] = (row["variant"], row["start_state"], row["end_state"], bool(row["inverts_role"]))
    edges = list(techniques.values())
    track_classes = wdat_action_classes(
        read_wdat_records((GAME_SYSTEM / "wdat").read_bytes()),
        read_wdms_records((GAME_SYSTEM / "wdms").read_bytes()),
    )
    commands = build(waza, techniques, parse_tmlist(TMLIST.read_bytes()), track_classes)
    prototype = dict(IDLE_PATTERN.findall(ROUTES.read_text()))
    leaves = json.loads(LEAVES.read_text())
    leaf_paths = {r["path"] for rows in leaves.values() if isinstance(rows, list) for r in rows}
    family = state_family(edges)
    states = state_table(commands, family, prototype, leaf_paths)
    commands += catalog_commands(catalog_rows, commands)
    states = state_table(commands, family, prototype, leaf_paths)
    commands += submission_exits(states, edges)
    states = state_table(commands, family, prototype, leaf_paths)
    OUTPUT.write_text(json.dumps({
        "source": "wazatbl000 + sys/tmlist + sys/wdat + grappling_catalog (docs/comandos_originais.md)",
        "directions": {str(1000 + c): d for c, d in DIRECTION_OF_CODE.items()},
        "commands": [
            asdict(command, dict_factory=lambda fields: {k: v for k, v in fields if v is not None})
            for command in commands
        ],
        "states": states,
    }, indent=1) + "\n")
    print(json.dumps({"output": str(OUTPUT), "commands": len(commands)}))


if __name__ == "__main__":
    main()

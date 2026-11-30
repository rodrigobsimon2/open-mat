#!/usr/bin/env python3
"""Build the career roster data (godot/data/roster/athletes.json) from the
operator's roster document (docs/roster/roster_atletas.md).

The markdown stays the source of the facts (name, nickname, country, team,
style, signature techniques, background) and of the order inside each
division, which is the Nogipedia ranking. The JSON adds what the game needs
and the document does not say:

- stable ids ("gordon_ryan"), ISO country codes, the catalog gym when the
  team is one of the career academies, the CAF archetype read from the
  style;
- design fields the operator may tune by hand: overall, archetype,
  height_cm, weight_lbs, appearance (generic CAF face until a model
  exists) and per-rating overrides. A regeneration keeps any value already
  written in the JSON for these fields, so editing the markdown never
  throws tuning away.

Divisions: the seven Nogipedia men's divisions, with the game's limits in
lbs (CafProfile.WEIGHT_CLASSES uses the same names) and the IBJJF No-Gi
division each one sits in.

Usage: python3 tools/build_roster.py [roster.md] [athletes.json]
"""

from __future__ import annotations

import json
import re
import sys
import unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SOURCE = ROOT / "docs/roster/roster_atletas.md"
DEFAULT_TARGET = ROOT / "godot/data/roster/athletes.json"
VERSION = 1

# id, Nogipedia heading, game limit (lbs), CafProfile.WEIGHT_CLASSES indexes
# it covers, IBJJF No-Gi division, default height for the generic body.
DIVISIONS = [
    ("bantamweight", "Men's Bantamweight", 135, [0], "LIGHT FEATHER", 168),
    ("featherweight", "Men's Featherweight", 145, [1], "FEATHER", 171),
    ("lightweight", "Men's Lightweight", 155, [2], "LIGHT", 175),
    ("welterweight", "Men's Welterweight", 170, [3], "MIDDLE", 178),
    ("middleweight", "Men's Middleweight", 185, [4], "MEDIUM HEAVY", 181),
    ("light_heavyweight", "Men's Light Heavyweight", 205, [5], "SUPER HEAVY", 185),
    ("heavyweight", "Men's Heavyweight", 265, [6, 7, 8], "ULTRA HEAVY", 189),
]
# Nogipedia position = position in the document + offset (Lightweight skips
# its #1 and #2, already listed in Featherweight: the plan's dedup rule).
NOGIPEDIA_OFFSET = {"lightweight": 2}

COUNTRIES = {
    "Estados Unidos": "us",
    "Brasil": "br",
    "Escócia (Reino Unido)": "gb-sct",
    "Inglaterra (Reino Unido)": "gb-eng",
    "Costa Rica": "cr",
    "Canadá": "ca",
    "China": "cn",
    "Polônia": "pl",
    "Rússia": "ru",
    "Noruega": "no",
    "Austrália": "au",
    "África do Sul": "za",
    "Taiwan": "tw",
    "Equador": "ec",
    "Honduras": "hn",
    "Líbano": "lb",
}
# Team keyword -> CareerCatalog.GYMS id (first segment of the team that matches).
GYMS = [
    ("New Wave", "new_wave"),
    ("Kingsway", "new_wave"),
    ("B-Team", "b_team"),
    ("Atos", "atos_hq"),
    ("Art of Jiu-Jitsu", "aoj"),
    ("AOJ", "aoj"),
    ("Fight Sports", "fight_sports"),
    ("Six Blades", "six_blades"),
    ("Gracie Barra", "gracie_barra"),
    ("Checkmat", "checkmat"),
    ("10th Planet", "10th_planet"),
    ("Unity", "unity"),
]
# Style -> CafArchetype id. Generic styles (Submission Hunter, Back Taker,
# Scrambler, All-Rounder) say little about the base game, so the next style
# decides; with none left, the signature techniques do.
STYLE_ARCHETYPE = {
    "Wrestler": "wrestler",
    "Pressure Passer": "pressure_passer",
    "Explosive Passer": "pressure_passer",
    "Technical Passer": "pressure_passer",
    "Dynamic Passer": "pressure_passer",
    "Positional Controller": "pressure_passer",
    "Guard Player": "guard_player",
    "Berimbolo Specialist": "guard_player",
    "Leg Locker": "leg_locker",
}
TECHNIQUE_ARCHETYPE = [
    ("heel hook", "leg_locker"),
    ("chave de pé", "leg_locker"),
    ("chaves de perna", "leg_locker"),
    ("ankle lock", "leg_locker"),
    ("queda", "wrestler"),
    ("wrestling", "wrestler"),
    ("takedown", "wrestler"),
    ("single leg", "wrestler"),
    ("double leg", "wrestler"),
    ("passagem", "pressure_passer"),
    ("pass", "pressure_passer"),
    ("berimbolo", "guard_player"),
    ("guarda", "guard_player"),
    ("guard", "guard_player"),
    ("triângulo", "guard_player"),
]
FALLBACK_ARCHETYPE = "guard_player"
# Design defaults: the division's #1 rates 93 and each place below 2 less.
TOP_OVERALL = 93
OVERALL_STEP = 2
DESIGN_FIELDS = ("overall", "archetype", "height_cm", "weight_lbs", "appearance", "ratings")

HEADING_DIVISION = re.compile(r"^## \d+\. (Men's [A-Za-z ]+?) \(\d+ Atletas\)")
HEADING_ATHLETE = re.compile(r'^### (\d+)\. (.+?)(?: \("(.+)"\))?\s*$')
FIELD = re.compile(r"^\* \*\*(.+?):\*\* (.+)$")
FIELD_KEYS = {
    "País": "country_text",
    "Academia / Equipe": "team",
    "Estilo de Luta": "style_text",
    "Técnicas Assinatura": "signature_text",
    "Background": "background",
}


def slug(text: str) -> str:
    plain = unicodedata.normalize("NFKD", text).encode("ascii", "ignore").decode()
    return re.sub(r"[^a-z0-9]+", "_", plain.lower()).strip("_")


def countries(text: str) -> list[str]:
    out = []
    for part in [p.strip() for p in text.split(" / ")]:
        if part not in COUNTRIES:
            raise ValueError(f"unknown country {part!r}: add it to COUNTRIES")
        out.append(COUNTRIES[part])
    return out


def primary_team(team: str) -> str:
    """'Pedigo Submission Fighting (Daisy Fresh)' -> 'Pedigo Submission Fighting'."""
    return re.sub(r"\s*\(.*?\)", "", team).split(" / ")[0].strip()


def gym_id(team: str) -> str:
    plain = re.sub(r"\(ex-.*?\)", "", team)
    for segment in plain.split(" / "):
        for keyword, gym in GYMS:
            if keyword.lower() in segment.lower():
                return gym
    return ""


def archetype(styles: list[str], techniques: list[str]) -> str:
    for style in styles:
        if style in STYLE_ARCHETYPE:
            return STYLE_ARCHETYPE[style]
    # The first signature technique that says something about the base game.
    for technique in techniques:
        for keyword, value in TECHNIQUE_ARCHETYPE:
            if keyword in technique.lower():
                return value
    return FALLBACK_ARCHETYPE


def parse(markdown: str) -> list[dict]:
    by_heading = {d[1]: d for d in DIVISIONS}
    athletes: list[dict] = []
    division = None
    current: dict | None = None
    for line in markdown.splitlines():
        match = HEADING_DIVISION.match(line)
        if match:
            division = by_heading[match.group(1)]
            current = None
            continue
        match = HEADING_ATHLETE.match(line)
        if match and division is not None:
            rank = int(match.group(1))
            current = {
                "name": match.group(2).strip(),
                "nickname": match.group(3) or "",
                "division": division[0],
                "division_rank": rank,
                "nogipedia_rank": rank + NOGIPEDIA_OFFSET.get(division[0], 0),
            }
            athletes.append(current)
            continue
        match = FIELD.match(line)
        if match and current is not None and match.group(1) in FIELD_KEYS:
            current[FIELD_KEYS[match.group(1)]] = match.group(2).strip()
    return [finish(a) for a in athletes]


def finish(raw: dict) -> dict:
    missing = [k for k in FIELD_KEYS.values() if k not in raw]
    if missing:
        raise ValueError(f"{raw['name']}: missing {missing}")
    styles = [s.strip() for s in raw["style_text"].split(" / ")]
    techniques = [t.strip() for t in raw["signature_text"].split(",")]
    nations = countries(raw["country_text"])
    return {
        "id": slug(raw["name"]),
        "name": raw["name"],
        "nickname": raw["nickname"],
        "country": nations[0],
        "nationalities": nations,
        "team": raw["team"],
        "team_short": primary_team(raw["team"]),
        "gym_id": gym_id(raw["team"]),
        "styles": styles,
        "signature": techniques,
        "background": raw["background"],
        "division": raw["division"],
        "division_rank": raw["division_rank"],
        "nogipedia_rank": raw["nogipedia_rank"],
        # Design (kept across regenerations once edited in the JSON).
        "overall": max(60, TOP_OVERALL - OVERALL_STEP * (raw["division_rank"] - 1)),
        "archetype": archetype(styles, techniques),
        "height_cm": None,
        "weight_lbs": None,
        "appearance": None,
        "ratings": {},
    }


def merge_design(fresh: list[dict], previous: dict) -> None:
    old = {a["id"]: a for a in previous.get("athletes", [])}
    for athlete in fresh:
        if athlete["id"] not in old:
            continue
        for key in DESIGN_FIELDS:
            if key in old[athlete["id"]]:
                athlete[key] = old[athlete["id"]][key]


def build(source: Path, target: Path) -> dict:
    athletes = parse(source.read_text(encoding="utf-8"))
    ids = [a["id"] for a in athletes]
    duplicates = sorted({i for i in ids if ids.count(i) > 1})
    if duplicates:
        raise ValueError(f"duplicate athletes: {duplicates}")
    if target.exists():
        merge_design(athletes, json.loads(target.read_text(encoding="utf-8")))
    return {
        "version": VERSION,
        "source": "docs/roster/roster_atletas.md (Nogipedia top 10 por divisão, BJJ Heroes)",
        "divisions": [
            {
                "id": d[0],
                "name": d[1].replace("Men's ", "").upper(),
                "nogipedia": d[1],
                "limit_lbs": d[2],
                "caf_classes": d[3],
                "ibjjf": d[4],
                "default_height_cm": d[5],
            }
            for d in DIVISIONS
        ],
        "athletes": athletes,
    }


def main() -> None:
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_SOURCE
    target = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_TARGET
    data = build(source, target)
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(json.dumps(data, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
    counts = {d["id"]: 0 for d in data["divisions"]}
    for athlete in data["athletes"]:
        counts[athlete["division"]] += 1
    print(f"wrote {len(data['athletes'])} athletes to {target}: {counts}")


if __name__ == "__main__":
    main()

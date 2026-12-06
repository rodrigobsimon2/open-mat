"""Coverage of the original technique graph by the prototype's playable routes.

Reads analysis/motion_assets/grappling_catalog.json (original wazatbl/wdat edges)
and the clip ids quoted in godot/arena/grappling_routes.gd, then writes
analysis/grafo_tecnicas.md: per start state, which original transitions are playable.

python3 -m tools.technique_coverage
"""

from __future__ import annotations

import json
import re
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path

CATALOG = Path("analysis/motion_assets/grappling_catalog.json")
ROUTES = Path("godot/arena/grappling_routes.gd")
OUTPUT = Path("analysis/grafo_tecnicas.md")
ORIGINAL_ROUTES = Path("godot/assets/original_routes.json")
CUT_TOKENS = ("ROCKED", "CAGE")  # operator 24/11/2026: no strikes, no cage (yet)
CLIP_PATTERN = re.compile(r'"clip":\s*"([0-9A-Z]{5}_\d\d)"')


@dataclass(frozen=True)
class Edge:
    variant: str
    start: str
    end: str
    category: str
    inverts_role: bool


def unique_edges(techniques: list[dict[str, object]]) -> list[Edge]:
    """Deduplicate catalog rows (one per technique key) into motion edges."""
    edges: dict[tuple[str, str, str], Edge] = {}
    for row in techniques:
        if not row.get("variant") or not row.get("start_state") or not row.get("end_state"):
            continue
        edge = Edge(str(row["variant"]), str(row["start_state"]), str(row["end_state"]),
                    str(row["category"]), bool(row["inverts_role"]))
        edges.setdefault((edge.variant, edge.start, edge.end), edge)
    return sorted(edges.values(), key=lambda e: (e.start, e.category, e.variant))


def routed_clips(routes_source: str) -> set[str]:
    """Clip ids quoted as "clip": "XXXXX_NN" in the GDScript route tables."""
    return set(CLIP_PATTERN.findall(routes_source))


def out_of_scope(edge: Edge) -> bool:
    """Strike-only (ROCKED/DOWN) and cage edges are excluded from the goal."""
    ends = (edge.start, edge.end)
    return any(t in s for s in ends for t in CUT_TOKENS) or "DOWN" in ends


def original_route_clips(routes: dict[str, object]) -> set[str]:
    """Only routes the arena offers (measured end fits; see OriginalRoutes.playable)."""
    return {str(r["clip"]) for r in routes.get("routes", []) if r.get("playable", True)}


def coverage_by_state(edges: list[Edge], playable: set[str]) -> dict[str, tuple[int, int]]:
    """Map start state -> (playable edges, total edges)."""
    totals: dict[str, list[int]] = defaultdict(lambda: [0, 0])
    for edge in edges:
        totals[edge.start][1] += 1
        totals[edge.start][0] += edge.variant in playable
    return {state: (done, total) for state, (done, total) in totals.items()}


def render(edges: list[Edge], playable: set[str]) -> str:
    """Markdown report: summary table then every edge grouped by start state."""
    cut = [e for e in edges if out_of_scope(e)]
    edges = [e for e in edges if not out_of_scope(e)]
    coverage = coverage_by_state(edges, playable)
    done = sum(d for d, _ in coverage.values())
    lines = [
        "# Grafo de técnicas original — cobertura do protótipo",
        "",
        "Gerado por `python3 -m tools.technique_coverage` a partir de",
        f"`{CATALOG}` (arestas únicas variante/início/fim) e das rotas em `{ROUTES}`.",
        "Não edite à mão. ✅ = clipe usado em alguma rota jogável.",
        "",
        f"**{done} de {len(edges)} arestas jogáveis** em {len(coverage)} estados de origem.",
        f"Fora do escopo (grade, grogue/caído; decisão do operador 24/11/2026): {len(cut)} arestas.",
        "",
        "| Estado de origem | Jogáveis | Total |",
        "|---|---|---|",
    ]
    lines += [f"| `{s}` | {d} | {t} |" for s, (d, t) in sorted(coverage.items(), key=lambda i: -i[1][1])]
    current = ""
    for edge in edges:
        if edge.start != current:
            current = edge.start
            lines += ["", f"## `{current}`", "", "| | Variante | Destino | Categoria | Inverte papel |", "|---|---|---|---|---|"]
        mark = "✅" if edge.variant in playable else ""
        lines.append(f"| {mark} | `{edge.variant}` | `{edge.end}` | {edge.category} | {'sim' if edge.inverts_role else ''} |")
    return "\n".join(lines) + "\n"


def main() -> None:
    techniques = json.loads(CATALOG.read_text())["techniques"]
    edges = unique_edges(techniques)
    playable = routed_clips(ROUTES.read_text()) | original_route_clips(json.loads(ORIGINAL_ROUTES.read_text()))
    OUTPUT.write_text(render(edges, playable))
    print(json.dumps({"output": str(OUTPUT), "edges": len(edges)}))


if __name__ == "__main__":
    main()

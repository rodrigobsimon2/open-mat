"""Technique graph coverage report: edge dedup, route clip parsing, rendering."""

from __future__ import annotations

import unittest

from tools.technique_coverage import Edge, coverage_by_state, original_route_clips, out_of_scope, render, routed_clips, unique_edges


def row(variant: str | None, start: str | None, end: str | None, category: str = "submission_linear") -> dict[str, object]:
    return {"variant": variant, "start_state": start, "end_state": end, "category": category, "inverts_role": False}


class TechniqueCoverageTests(unittest.TestCase):
    def test_duplicate_technique_keys_collapse_and_null_rows_drop(self) -> None:
        rows = [row("CB800_00", "CLINCH_L_SCT", "SUBMIT_LINEAR_ARMBAR_FROM_B")] * 3 + [row(None, "X", None)]
        self.assertEqual(unique_edges(rows), [Edge("CB800_00", "CLINCH_L_SCT", "SUBMIT_LINEAR_ARMBAR_FROM_B", "submission_linear", False)])

    def test_routed_clips_reads_gdscript_tables(self) -> None:
        source = '"sub": {"clip": "CB800_00", "next": "X"},\n"pull": {"clip": "10600_00", "then": "B"}'
        self.assertEqual(routed_clips(source), {"CB800_00", "10600_00"})

    def test_coverage_counts_playable_per_start(self) -> None:
        edges = unique_edges([row("CB800_00", "CLINCH_L_SCT", "S"), row("CB810_00", "CLINCH_L_SCT", "S")])
        self.assertEqual(coverage_by_state(edges, {"CB800_00"}), {"CLINCH_L_SCT": (1, 2)})

    def test_render_marks_playable_edges(self) -> None:
        edges = unique_edges([row("CB800_00", "CLINCH_L_SCT", "SUBMIT_LINEAR_ARMBAR_FROM_B")])
        text = render(edges, {"CB800_00"})
        self.assertIn("**1 de 1 arestas jogáveis**", text)
        self.assertIn("| ✅ | `CB800_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` |", text)

    def test_cage_and_rocked_edges_leave_the_goal(self) -> None:
        self.assertTrue(out_of_scope(Edge("EC401_00", "CLINCH_DOUBLELEG_CAGE", "CLINCH_SINGLELEG_CAGE", "clinch_shift", False)))
        self.assertTrue(out_of_scope(Edge("X", "GROUND_MOUNTROCKED", "GROUND_MOUNT", "ground_transition", False)))
        self.assertFalse(out_of_scope(Edge("HG200_00", "GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL", "ground_transition", False)))
        text = render([Edge("EC401_00", "CLINCH_DOUBLELEG_CAGE", "CLINCH_SINGLELEG_CAGE", "clinch_shift", False)], set())
        self.assertIn("Fora do escopo", text)
        self.assertIn("**0 de 0 arestas", text)

    def test_original_routes_count_as_playable(self) -> None:
        routes = {"routes": [{"clip": "HG200_00", "playable": True}, {"clip": "HA222_00", "playable": False}]}
        self.assertEqual(original_route_clips(routes), {"HG200_00"})


if __name__ == "__main__":
    unittest.main()

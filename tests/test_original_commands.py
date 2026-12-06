"""Original command table: wdat keys, controller codes, tmlist fallback, cuts, states."""

from __future__ import annotations

import struct
import unittest

from tools.original_commands import (
    Command,
    build,
    catalog_commands,
    command_id,
    is_cut,
    parse_tmlist,
    pick_technique,
    state_family,
    state_table,
    submission_exits,
    wdat_action_classes,
    wdat_key,
)
from tools.wdat_table import WdatRecord


def tm_row(tech: str, action: str) -> bytes:
    return (1).to_bytes(4, "big") + (3).to_bytes(4, "big") + tech.encode().ljust(8, b"\0") + action.encode().ljust(8, b"\0")


class OriginalCommandTests(unittest.TestCase):
    def test_base36_digits_become_hex_nibbles(self) -> None:
        self.assertEqual(wdat_key("J05400"), "1305400")
        self.assertEqual(wdat_key("C05400"), "c05400")
        self.assertIsNone(wdat_key("A0?400"))

    def test_command_codes_follow_controller_table(self) -> None:
        self.assertEqual(command_id("T", "000100"), 1001)  # RS up
        self.assertEqual(command_id("U", "010500"), 1015)  # L1 + RS up-right
        self.assertEqual(command_id("E", "009000"), 2000)  # L3
        self.assertEqual(command_id("S", "010900"), 1010)
        self.assertEqual(command_id("T", "K00100"), 1001)  # side variant, no cage
        self.assertEqual(command_id("S", "N00900"), 1000)  # clinch base variant
        self.assertIsNone(command_id("T", "F00100"))  # cage
        self.assertIsNone(command_id("T", "L00100"))  # rocked
        self.assertIsNone(command_id("T", "000010"))  # not an RS direction code

    def test_tmlist_fills_wildcards_with_most_frequent(self) -> None:
        blob = (3).to_bytes(4, "big") + tm_row("C07c10", "C071T4") + tm_row("C07c12", "C071T4") + tm_row("C07c10", "C071T4")
        table = parse_tmlist(blob)
        self.assertEqual(pick_technique("????????", table["C071T4"]), ("C07c10", ("C07c12",)))
        self.assertEqual(pick_technique("J0540000", []), ("J05400", ()))

    def test_cut_states_follow_operator_scope(self) -> None:
        self.assertTrue(is_cut("GROUND_MOUNTROCKED"))
        self.assertTrue(is_cut("CLINCH_SINGLELEG_CAGE"))
        self.assertTrue(is_cut("DOWN"))
        self.assertFalse(is_cut("GROUND_MOUNT"))

    def test_build_resolves_motion_and_skips_cut_edges(self) -> None:
        waza = [["J050T0??", "J0540000", "000100"], ["J050U0??", "J0540100", "000500"], ["C050T2??", "C05c0500", "000800"]]
        techniques = {"1305400": ("HG200_00", "GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL", False),
                      "1305401": ("HG201_00", "GROUND_SIDECTRL", "GROUND_SIDECTRLROCKED", False),
                      "c05c05": ("HA222_01", "GROUND_OPENGUARD", "GROUND_OPENGUARD", False)}
        commands = build(waza, techniques, {})
        # The catalog variant survives (HA222_01 is the self-loop, not HA222_00).
        self.assertEqual([c.motion for c in commands], ["HA222_01", "HG200_00"])
        self.assertEqual((commands[1].role, commands[1].cmd), ("A", 1001))

    def test_plain_row_wins_and_conditional_rows_keep_their_condition(self) -> None:
        waza = [["J050T0??", "J0540100", "K00100"], ["J050T0??", "J0540000", "000100"],
                ["J050T1??", "J0540100", "K00200"]]
        techniques = {"1305400": ("HG200_00", "GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL", False),
                      "1305401": ("HG201_00", "GROUND_SIDECTRL", "GROUND_MOUNT", False)}
        commands = {c.cmd: c for c in build(waza, techniques, {})}
        self.assertEqual((commands[1001].motion, commands[1001].condition), ("HG200_00", None))
        self.assertEqual((commands[1002].motion, commands[1002].condition), ("HG201_00", "K"))

    def test_conditional_row_repeating_a_plain_motion_is_dropped(self) -> None:
        waza = [["J050S0??", "J0540000", "000900"], ["J050S1??", "J0540000", "K10900"]]
        techniques = {"1305400": ("HG251_00", "GROUND_SIDECTRL", "SUBMIT_KIMURA_SIDE", False)}
        self.assertEqual([c.action for c in build(waza, techniques, {})], ["S0"])

    def test_ground_tracks_follow_selected_technique_metadata(self) -> None:
        records: list[WdatRecord] = []
        for key, index, motion in ((0xC07C12, 0, "HB226"), (0xC07D00, 1, "HB260")):
            raw = bytearray(104)
            struct.pack_into(">H", raw, 0x34, index)
            records.append(WdatRecord(0, key, 2, 1, motion, raw.hex()))
        action_classes = wdat_action_classes(records, [(0,) * 5 + (606,), (0,) * 5 + (607,)])
        state = "GROUND_OPENGUARDCLINCH"
        waza = [["C071T4T0", "????????", "010100"], ["C071S0??", "C07d0000", "000900"]]
        techniques = {
            "c07c12": ("HB226_00", state, "GROUND_SIDECTRL", True),
            "c07d00": ("HB260_00", state, "SUBMIT_LINEAR_KIMURA", False),
        }
        commands = build(waza, techniques, {"C071T4": ["C07c12"]}, action_classes)
        self.assertEqual({c.motion: c.blue for c in commands}, {"HB226_00": "B", "HB260_00": "A"})

    def test_ground_track_metadata_does_not_claim_unknown_classes_or_clinch(self) -> None:
        waza = [["B041T0??", "C07c1200", "000100"], ["C071T0??", "C07c1300", "000100"]]
        techniques = {
            "c07c12": ("CD500_00", "CLINCH_D_UNDER", "GROUND_SIDECTRL", False),
            "c07c13": ("HB227_00", "GROUND_OPENGUARDCLINCH", "GROUND_SIDECTRL", True),
        }
        commands = build(waza, techniques, {}, {"c07c12": 606, "c07c13": -1})
        self.assertEqual([c.blue for c in commands], [None, None])

    def test_states_alias_prototype_or_get_new_idle(self) -> None:
        commands = [Command("GROUND_MOUNT", "A", "T0", "T", 1001, "HJ200_00", "GROUND_MOUNTCLINCH", False, ())]
        family = state_family([("HJ200_00", "GROUND_MOUNT", "X", False), ("HK200_00", "GROUND_MOUNTCLINCH", "X", False), ("13131_00", "GROUND_MOUNTCLINCH", "X", False), ("CH501_00", "CLINCH_BACK", "X", False)])
        commands.append(Command("CLINCH_D_UNDER", "A", "T2", "T", 1008, "CD502_00", "CLINCH_BACK", False, ()))
        table = state_table(commands, family, {"GROUND_MOUNT": "HJ000_00", "CLINCH_D_UNDER": "CD010_00"}, {"H/K000/00A", "C/H000/00A", "C/H010/00A"})
        self.assertEqual(table["GROUND_MOUNT"], {"alias": "GROUND_MOUNT"})
        self.assertEqual(table["GROUND_MOUNTCLINCH"], {"idle": "HK000_00"})
        self.assertEqual(table["CLINCH_BACK"], {"idle": "CH010_00"})  # clinch idles are XX010

    def test_new_holds_get_original_release(self) -> None:
        states = {"SUBMIT_LINEAR_GUILLOTINECHOKE": {"idle": "LJ000_00"}}
        edges = [("LJ040_00", "SUBMIT_LINEAR_GUILLOTINECHOKE", "GROUND_OPENGUARD", True), ("LJ031_00", "SUBMIT_LINEAR_GUILLOTINECHOKE", "GROUND_OPENGUARD", True)]
        exits = submission_exits(states, edges)
        # L?031 is the defender's winning escape (kind D, role B), not a button.
        self.assertEqual([(e.kind, e.role, e.cmd, e.motion) for e in exits],
                         [("D", "B", 3000, "LJ031_00"), ("R", "A", 2000, "LJ040_00")])

    def test_catalog_edges_fill_what_no_command_reaches(self) -> None:
        rows = [
            {"variant": "32600_00", "start_state": "GROUND_MOUNTCLINCH", "end_state": "SUBMIT_LINEAR_ARMBAR_FROM_B", "inverts_role": False},
            {"variant": "HK225_00", "start_state": "GROUND_MOUNTCLINCH", "end_state": "GROUND_OPENGUARDCLINCH", "inverts_role": True},
            {"variant": "HK200_00", "start_state": "GROUND_MOUNTCLINCH", "end_state": "GROUND_MOUNT", "inverts_role": False},
            {"variant": "10631_00", "start_state": "CLINCH_L_SCT", "end_state": "GROUND_BACKSIDECTRL", "inverts_role": True},
            {"variant": "MC102_00", "start_state": "NEUTRAL", "end_state": "SUBMIT_LINEAR_GUILLOTINECHOKE", "inverts_role": False},
            {"variant": "HA200_01", "start_state": "GROUND_OPENGUARD", "end_state": "GROUND_HALFGUARD", "inverts_role": False},
        ]
        existing = [Command("GROUND_MOUNTCLINCH", "A", "T0", "T", 1001, "HK200_00", "GROUND_MOUNT", False, ())]
        added = catalog_commands(rows, existing)
        self.assertEqual([(c.motion, c.kind, c.role, c.cmd) for c in added],
                         [("32600_00", "S", "?", 1000), ("HK225_00", "T", "B", 1100)])

    def test_same_position_sweep_is_a_new_role(self) -> None:
        state = "GROUND_HALFGUARDCLINCH"
        rows = [
            {"variant": "HE224_00", "start_state": state, "end_state": state, "inverts_role": True},
            {"variant": "HE500_00", "start_state": state, "end_state": state, "inverts_role": False},
        ]
        added = catalog_commands(rows, [])
        self.assertEqual([(c.motion, c.role, c.inverts_role) for c in added], [("HE224_00", "B", True)])


if __name__ == "__main__":
    unittest.main()

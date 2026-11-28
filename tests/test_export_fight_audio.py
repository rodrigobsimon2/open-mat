"""Unit tests for tools.export_fight_audio (no audio decoding)."""

from __future__ import annotations

import unittest
from pathlib import Path

from tools.export_fight_audio import (
    FIGHT_SOUND_EVENTS,
    ROUND_SOUND_EVENT,
    build_catalog,
    layers_for,
    used_wems,
)


class TestFightAudio(unittest.TestCase):
    def test_table_matches_0x82cf25b0(self) -> None:
        self.assertEqual(len(FIGHT_SOUND_EVENTS), 29)
        self.assertEqual(FIGHT_SOUND_EVENTS[6:9], (0x4BD70B03, 0x21D48ADB, 0x0B324057))

    def test_layers_drop_missing_wems(self) -> None:
        events = {"0x0000000a": {"layers": [[1, 2], [3]]}}
        self.assertEqual(layers_for(10, events, {1: Path("1.wem")}), [[1]])

    def test_missing_event_names_the_tool(self) -> None:
        with self.assertRaisesRegex(ValueError, "wwise_hirc"):
            layers_for(10, {}, {})

    def test_catalog_lists_every_index(self) -> None:
        events = {
            f"{e:#010x}": {"layers": [[i]]} for i, e in enumerate(FIGHT_SOUND_EVENTS)
        }
        wems = {i: Path(f"{i}.wem") for i in range(29)}
        catalog = build_catalog(events, wems)
        self.assertEqual(catalog["yatr_sound"]["7"]["layers"], [["sfx/7.wav"]])
        self.assertEqual(used_wems(catalog), set(range(29)))

    def test_catalog_includes_round_horn_and_bell(self) -> None:
        events = {
            f"{e:#010x}": {"layers": [[i]]} for i, e in enumerate(FIGHT_SOUND_EVENTS)
        }
        events[f"{ROUND_SOUND_EVENT:#010x}"] = {
            "layers": [[560117136, 799891222], [4432648]]
        }
        wems = {i: Path(f"{i}.wem") for i in [*range(29), 560117136, 799891222]}
        catalog = build_catalog(events, wems)
        round_sound = catalog["round_sound"]
        self.assertEqual(round_sound["round_start"]["layers"], [["sfx/560117136.wav"]])
        self.assertEqual(round_sound["round_end"]["layers"], [["sfx/799891222.wav"]])
        self.assertIn(560117136, used_wems(catalog))
        self.assertIn(799891222, used_wems(catalog))


if __name__ == "__main__":
    unittest.main()

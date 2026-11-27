"""Unit tests for tools.wwise_hirc (synthetic v62 objects)."""

from __future__ import annotations

import struct
import unittest

from tools.wwise_hirc import (
    HircGraph,
    HircObject,
    describe_events,
    parent_id,
    switch_selection,
)


def node_base(parent: int, fx: int = 0) -> bytes:
    fx_block = (bytes([1]) + bytes(7 * fx)) if fx else b""
    return bytes([0, fx]) + fx_block + struct.pack(">II", 0, parent)


def sound(
    object_id: int, wem: int, parent: int, streamed: bool, fx: int = 0
) -> HircObject:
    source = struct.pack(">4I", 0x40001, 1 if streamed else 0, wem, 0)
    source += b"" if streamed else struct.pack(">II", 0, 0)
    return HircObject(2, object_id, source + b"\0" + node_base(parent, fx), 1)


def container(kind: int, object_id: int, parent: int = 0) -> HircObject:
    return HircObject(kind, object_id, node_base(parent) + bytes(16), 1)


def event(object_id: int, actions: list[int]) -> HircObject:
    return HircObject(
        4, object_id, struct.pack(f">I{len(actions)}I", len(actions), *actions), 1
    )


def action(object_id: int, target: int, kind: int = 0x0403) -> HircObject:
    return HircObject(3, object_id, struct.pack(">HI", kind, target), 1)


class TestWwiseHirc(unittest.TestCase):
    def test_parent_offsets_for_sounds_and_fx(self) -> None:
        known = {0x10, 0x20}
        self.assertEqual(parent_id(sound(0x20, 5, 0x10, True), known), 0x10)
        self.assertEqual(parent_id(sound(0x20, 5, 0x10, False), known), 0x10)
        self.assertEqual(parent_id(sound(0x20, 5, 0x10, False, fx=1), known), 0x10)
        self.assertEqual(parent_id(container(5, 0x20, 0x10), known), 0x10)

    def test_source_plugin_has_params_and_no_wem(self) -> None:
        # Plugin type 2 (generator, e.g. 0x780002): u32 param size + params.
        source = (
            struct.pack(">4I", 0x780002, 0, 7, 0) + struct.pack(">II", 0, 0) + b"\0"
        )
        plugin = HircObject(
            2, 0x20, source + struct.pack(">I", 2) + b"\1\2" + node_base(0x10), 1
        )
        self.assertEqual(parent_id(plugin, {0x10, 0x20}), 0x10)
        graph = HircGraph([container(5, 0x10), plugin])
        self.assertEqual(graph.sounds(0x10), [])

    def test_event_layers_follow_random_container(self) -> None:
        objects = [
            event(1, [2, 3]),
            action(2, 0x10),
            action(3, 0x30),
            container(5, 0x10),
            sound(0x11, 101, 0x10, True),
            sound(0x12, 102, 0x10, False),
            sound(0x30, 300, 0, True),
            action(4, 0x10, 0x0103),
        ]
        report = describe_events(HircGraph(objects), {1: "bank.bnk"})
        self.assertEqual(report["0x00000001"]["layers"], [[101, 102], [300]])
        self.assertEqual(report["0x00000001"]["streamed"], [101, 300])

    def test_switch_uses_default_package(self) -> None:
        payload = node_base(0) + struct.pack(">II", 0x77, 0xD1) + b"\0"
        payload += struct.pack(">III", 2, 0xA, 0xB)
        payload += (
            struct.pack(">I", 2)
            + struct.pack(">III", 0xD1, 1, 0xB)
            + struct.pack(">III", 0xD2, 1, 0xA)
        )
        self.assertEqual(switch_selection(payload, [0xA, 0xB]), [0xB])

    def test_switch_without_default_unites_packages(self) -> None:
        payload = node_base(0) + struct.pack(">II", 0x77, 0) + b"\0"
        payload += struct.pack(">III", 2, 0xA, 0xB)
        payload += (
            struct.pack(">I", 2)
            + struct.pack(">III", 0xD1, 1, 0xB)
            + struct.pack(">III", 0xD2, 1, 0xA)
        )
        self.assertEqual(switch_selection(payload, [0xA, 0xB]), [0xB, 0xA])


if __name__ == "__main__":
    unittest.main()

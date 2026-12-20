import struct
import unittest

from tools.export_belt_scene import NODE_BYTES, NODE_TABLE, WORN_BONE_BYTES, WORN_BONES_AT, belt_of, read_scene, vector_rows, with_positions, worn_shape, worn_shapes, SceneNode
from tools.yanm_decoder import RotationKey, TranslationKey, YanmClip, YanmTrack
from tools.ycx_reader import bone_hash


def node_bytes(name: str, parent: int) -> bytes:
    return name.encode().ljust(16, b"\0") + struct.pack(">8I", 0, 0, parent << 16, 0, 0, 0, 0, 0)


def track(name: str, vectors: tuple[TranslationKey, ...], rotations: tuple[RotationKey, ...] = ()) -> YanmTrack:
    return YanmTrack(bone_hash(name), name, 0x0104, (), rotations, vectors)


class BeltSceneTest(unittest.TestCase):
    def test_reads_the_node_table(self) -> None:
        blob = bytearray(NODE_TABLE)
        struct.pack_into(">H", blob, 0x24, 2)
        blob += node_bytes("SCENE(0)", 0xFFFF) + node_bytes("cast(12)", 0)
        nodes = read_scene(bytes(blob))
        self.assertEqual([n.name for n in nodes], ["SCENE(0)", "cast(12)"])
        self.assertEqual(nodes[1].parent, 0)
        self.assertIsNone(nodes[1].body)
        self.assertEqual(len(blob), NODE_TABLE + 2 * NODE_BYTES)

    def test_only_a_moving_bone_gets_position_keys(self) -> None:
        still = track("Bip Pelvis", (TranslationKey(0, (0.0, 0.01, 0.0)),))
        moving = track("Bip", (TranslationKey(0, (100.0, -8.0, 20.0)),))
        clip = with_positions(YanmClip(0x0400, 0, (still, moving)))
        self.assertEqual(clip.tracks[0].translations, ())
        self.assertEqual(clip.tracks[1].translations, moving.vectors)

    def test_rows_are_in_godot_metres(self) -> None:
        rows = vector_rows(track("root", (TranslationKey(3, (100.0, -50.0, 25.0)),)))
        self.assertEqual(rows, [[3, 1.0, 0.5, -0.25]])

    def test_the_belt_names_the_hand_that_holds_it(self) -> None:
        placement = YanmClip(0x0400, 0, (track("x", (TranslationKey(0, (5.0, -30.0, 15.0)),), (RotationKey(0, (0.0, 0.0, 0.0, 1.0)),)),))
        nodes = [
            SceneNode("cast(12)", 0, "", None, None),
            SceneNode("OBJ(1020)", 0, "Bip R Hand", YanmClip(0x0400, 0, (track("l_belt_00", (), (RotationKey(0, (0.0, 0.0, 0.0, 1.0)),)),)), placement),
        ]
        belt = belt_of(nodes[1], nodes)
        self.assertEqual((belt["holder"], belt["bone"]), ("PRESENTER", "Bip R Hand"))
        self.assertEqual(belt["position"], [[0, 0.05, 0.3, -0.15]])
        self.assertEqual([b["bone"] for b in belt["bones"]], ["l_belt_00"])


    def test_a_worn_shape_is_one_transform_per_bone(self) -> None:
        shape = bytearray(WORN_BONES_AT + WORN_BONE_BYTES)
        struct.pack_into(">I", shape, 0x24, 1)
        struct.pack_into(">32s6f", shape, WORN_BONES_AT, b"l_belt_01", 13.444, 2.0, -3.0, 0.0, 0.0, 0.0)
        self.assertEqual(worn_shape(bytes(shape)), {"l_belt_01": [0.13444, -0.02, 0.03, 0.0, -0.0, -0.0, 1.0]})
        pack = struct.pack(">I12x16s4sII4x", 1, b"body00", b"dat", len(shape), 0x30) + bytes(shape)
        self.assertEqual(list(worn_shapes(pack)), ["body00"])


if __name__ == "__main__":
    unittest.main()

"""Unit tests for tools.jboy_to_glb (triangle strip unpacking and glTF 2.0 GLB export)."""

from __future__ import annotations

import json
import struct
import unittest

from tools.jboy_to_glb import (
    GLB_MAGIC,
    JboyBone,
    JboyFormatError,
    JboyMesh,
    JboyModel,
    _read_skin_vertex,
    build_glb,
    merge_rigged_models,
    parse_jboy,
    unpack_triangle_strip,
)
from tools.yanm_decoder import TranslationKey, YanmClip, YanmTrack


class TestJboyToGlb(unittest.TestCase):
    def test_unpack_triangle_strip_skips_degenerates_and_alternates_winding(self) -> None:
        strip = [0, 1, 2, 3, 3, 4, 4, 5, 6]
        tris = unpack_triangle_strip(strip)
        self.assertEqual(tris[:6], [0, 2, 1, 1, 2, 3])
        self.assertEqual(len(tris) % 3, 0)

    def test_build_glb_produces_valid_gltf2_binary(self) -> None:
        bone = JboyBone(0, "Bip", -1, (0.0, -90.0, 0.0), (0.0, 0.0, 0.0))
        mesh = JboyMesh(
            index=0,
            shader="yVFighterSkin",
            diffuse_tex_index=0,
            positions_cm=((0.0, 0.0, 0.0), (100.0, 0.0, 0.0), (0.0, -100.0, 0.0)),
            normals=((0.0, 0.0, 1.0), (0.0, 0.0, 1.0), (0.0, 0.0, 1.0)),
            uvs=((0.0, 0.0), (1.0, 0.0), (0.0, 1.0)),
            joints=((0, 0, 0, 0), (0, 0, 0, 0), (0, 0, 0, 0)),
            weights=((1.0, 0.0, 0.0, 0.0), (1.0, 0.0, 0.0, 0.0), (1.0, 0.0, 0.0, 0.0)),
            triangles=(0, 1, 2),
        )
        glb = build_glb(JboyModel((bone,), (mesh,), ("001_skin",)))
        magic, version, total = struct.unpack_from("<3I", glb, 0)
        self.assertEqual(magic, GLB_MAGIC)
        self.assertEqual(version, 2)
        self.assertEqual(total, len(glb))
        json_len, chunk_type = struct.unpack_from("<2I", glb, 12)
        self.assertEqual(chunk_type, 0x4E4F534A)
        doc = json.loads(glb[20 : 20 + json_len].decode("utf-8"))
        self.assertEqual(doc["asset"]["version"], "2.0")
        self.assertEqual(len(doc["skins"]), 1)
        self.assertEqual(len(doc["meshes"]), 1)

    def test_parse_jboy_rejects_bad_magic(self) -> None:
        with self.assertRaises(JboyFormatError):
            parse_jboy(b"NOPE" + b"\x00" * 64)

    def test_read_skin_vertex_keeps_top4_of_5_influences_and_normalizes(self) -> None:
        palette = (10, 11, 12, 13, 14)
        raw = b"".join(
            bytes([idx, 0, 0, 0]) + struct.pack(">f", w)
            for idx, w in ((0, 0.05), (1, 0.40), (2, 0.25), (3, 0.20), (4, 0.10))
        )
        joints, weights = _read_skin_vertex(raw, 0, 5, palette, nbones=20)
        self.assertEqual(joints, (11, 12, 13, 14))
        self.assertAlmostEqual(sum(weights), 1.0, places=5)
        self.assertGreater(weights[0], weights[1])

    def test_build_glb_applies_additive_translation_and_maps_root_b_to_null(self) -> None:
        bones = (
            JboyBone(0, "null", -1, (0.0, 0.0, 0.0), (0.0, 0.0, 0.0)),
            JboyBone(1, "Bip", 0, (0.0, -90.0, 0.0), (0.0, 0.0, 0.0)),
        )
        mesh = JboyMesh(0, "s", None, ((0.0, 0.0, 0.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)), ((0.0, 0.0, 1.0),) * 3, ((0.0, 0.0),) * 3, ((1, 0, 0, 0),) * 3, ((1.0, 0.0, 0.0, 0.0),) * 3, (0, 1, 2))
        clip = YanmClip(0x0400, 10, (
            YanmTrack(0x3E8B97A6, "root_B", 0x8000, (TranslationKey(0, (0.0, 0.0, -100.0)),), ()),
            YanmTrack(0x0010B4F0, "Bip", 0x8000, (TranslationKey(0, (0.0, 10.0, 0.0)),), ()),
        ))
        glb = build_glb(JboyModel(bones, (mesh,), ()), clips={"TEST_B": clip})
        json_len = struct.unpack_from("<I", glb, 12)[0]
        doc = json.loads(glb[20 : 20 + json_len].decode("utf-8"))
        targets = [c["target"]["node"] for c in doc["animations"][0]["channels"]]
        self.assertEqual(targets, [0, 1])

    def test_merge_rigged_models_keeps_skeleton_and_prefixes_parts(self) -> None:
        bone = JboyBone(0, "Bip", -1, (0.0, -90.0, 0.0), (0.0, 0.0, 0.0))
        m_body = JboyMesh(0, "skin", 0, ((0.0, 0.0, 0.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)), ((0.0, 0.0, 1.0),) * 3, ((0.0, 0.0),) * 3, ((0, 0, 0, 0),) * 3, ((1.0, 0.0, 0.0, 0.0),) * 3, (0, 1, 2))
        m_shorts = JboyMesh(0, "cloth", 0, ((0.0, 0.0, 0.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)), ((0.0, 0.0, 1.0),) * 3, ((0.0, 0.0),) * 3, ((0, 0, 0, 0),) * 3, ((1.0, 0.0, 0.0, 0.0),) * 3, (0, 1, 2))
        merged = merge_rigged_models([("body", JboyModel((bone,), (m_body,), ("skin",))), ("shorts", JboyModel((bone,), (m_shorts,), ("trunks",)))])
        self.assertEqual(len(merged.bones), 1)
        self.assertEqual(len(merged.meshes), 2)
        self.assertTrue(merged.meshes[1].shader.startswith("shorts_"))


if __name__ == "__main__":
    unittest.main()

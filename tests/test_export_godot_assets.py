"""Unit tests for tools.export_godot_assets and JBOY static model merging."""

from __future__ import annotations

import json
import struct
import tempfile
import unittest
import zlib
from pathlib import Path

from tools.export_godot_assets import (
    _make_inplace_walk,
    _make_standing_idle_b,
    export_tex_archive,
    normalize_dds_for_godot,
    select_diverse_variants,
)
from tools.jboy_to_glb import JboyMesh, JboyModel, build_glb, merge_static_models
from tools.yanm_decoder import TranslationKey, YanmClip, YanmTrack


def _make_dxt_dds(width: int, height: int, fourcc: bytes, mips: int, payload_len: int, caps2: int = 0) -> bytes:
    header = bytearray(128)
    header[0:4] = b"DDS "
    struct.pack_into("<I", header, 4, 124)
    flags = 0xA1007 if mips > 1 else 0x81007
    struct.pack_into("<6I", header, 8, flags, height, width, payload_len, 0, mips)
    struct.pack_into("<I", header, 76, 32)
    struct.pack_into("<I", header, 80, 0x4)
    header[84:88] = fourcc
    struct.pack_into("<2I", header, 108, 0x401000 if mips > 1 else 0x1000, caps2)
    return bytes(header) + b"\xAB" * payload_len


class TestExportGodotAssets(unittest.TestCase):
    def test_merge_static_models_preserves_meshes_and_offsets_texture_indices(self) -> None:
        m1 = JboyMesh(0, "s1", 0, ((0.0, 0.0, 0.0), (1.0, 0.0, 0.0), (0.0, 1.0, 0.0)), ((0.0, 0.0, 1.0),) * 3, ((0.0, 0.0),) * 3, ((0, 0, 0, 0),) * 3, ((1.0, 0.0, 0.0, 0.0),) * 3, (0, 1, 2))
        m2 = JboyMesh(0, "s2", 0, ((2.0, 0.0, 0.0), (3.0, 0.0, 0.0), (2.0, 1.0, 0.0)), ((0.0, 0.0, 1.0),) * 3, ((0.0, 0.0),) * 3, ((0, 0, 0, 0),) * 3, ((1.0, 0.0, 0.0, 0.0),) * 3, (0, 1, 2))
        merged = merge_static_models([("oct_a", JboyModel((), (m1,), ("t0",))), ("oct_b", JboyModel((), (m2,), ("t1",)))])
        self.assertEqual(len(merged.meshes), 2)
        self.assertEqual(merged.meshes[0].diffuse_tex_index, 0)
        self.assertEqual(merged.meshes[1].diffuse_tex_index, 1)
        glb = build_glb(merged)
        self.assertEqual(glb[:4], b"glTF")

    def test_normalize_dds_strips_truncated_mip_chain_to_mip0(self) -> None:
        truncated = _make_dxt_dds(128, 128, b"DXT5", mips=4, payload_len=21760)
        fixed = normalize_dds_for_godot(truncated)
        self.assertIsNotNone(fixed)
        assert fixed is not None
        self.assertEqual(len(fixed), 128 + 16384)
        self.assertEqual(struct.unpack_from("<I", fixed, 8)[0] & 0x20000, 0)
        self.assertEqual(struct.unpack_from("<I", fixed, 28)[0], 1)

    def test_normalize_dds_preserves_cubemap_and_skips_mct2(self) -> None:
        cubemap = _make_dxt_dds(32, 32, b"DXT1", mips=6, payload_len=4176, caps2=0xFE00)
        self.assertEqual(normalize_dds_for_godot(cubemap), cubemap)
        self.assertIsNone(normalize_dds_for_godot(b"MCT2\x00\x18\x7f\x1c" + b"\x00" * 200))

    def test_export_tex_archive_decompresses_yzli_dds_and_skips_mct2(self) -> None:
        raw_dds = _make_dxt_dds(128, 128, b"DXT5", mips=4, payload_len=21760)
        yzli_dds = b"YZLI" + struct.pack("<I", len(raw_dds)) + b"cage_00\x00" + zlib.compress(raw_dds)
        mct2 = b"MCT2" + b"\x00" * 64
        off0 = 16 + 64
        off1 = off0 + len(yzli_dds)
        header = struct.pack(">4I", 2, 0x10000, 0, 16)
        e0 = b"cage_00".ljust(16, b"\x00") + b"dds\x00" + struct.pack(">3I", len(yzli_dds), off0, 0)
        e1 = b"001_skin".ljust(16, b"\x00") + b"dds\x00" + struct.pack(">3I", len(mct2), off1, 0)
        with tempfile.TemporaryDirectory() as tmp:
            written = export_tex_archive(header + e0 + e1 + yzli_dds + mct2, Path(tmp))
            self.assertEqual(written, ["cage_00.dds"])
            self.assertEqual(len((Path(tmp) / "cage_00.dds").read_bytes()), 128 + 16384)

    def test_select_diverse_variants_picks_across_categories(self) -> None:
        sample = {
            "techniques": [
                {"category": "takedown", "variant": "D1000_00"},
                {"category": "takedown", "variant": "D1001_00"},
                {"category": "submission_linear", "variant": "S2000_00"},
                {"category": "posture_change", "variant": None},
            ]
        }
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "cat.json"
            p.write_text(json.dumps(sample))
            picked = select_diverse_variants(p, per_category=1)
            self.assertEqual(picked, ["D1000_00", "S2000_00"])

    def test_make_standing_idle_b_replaces_root_with_mirrored_root_b(self) -> None:
        clip_a = YanmClip(0x0400, 60, (
            YanmTrack(0x3E8B9726, "root_A", 0x8000, (TranslationKey(0, (0.0, 0.0, 0.0)),), ()),
            YanmTrack(0x0010B4F0, "Bip", 0x8000, (TranslationKey(0, (0.0, 10.0, 0.0)),), ()),
        ))
        clip_b = _make_standing_idle_b(clip_a)
        self.assertEqual(clip_b.tracks[0].bone_name, "root_B")
        self.assertEqual(clip_b.tracks[0].translations[0].pos_cm, (0.0, 0.0, -100.0))
        self.assertEqual(len(clip_b.tracks), 2)

    def test_make_inplace_walk_locks_bip_xz_and_preserves_y_bounce(self) -> None:
        clip_a = YanmClip(0x0400, 60, (
            YanmTrack(0x0010B4F0, "Bip", 0x8000, (
                TranslationKey(0, (1.5, 95.0, -4.0)),
                TranslationKey(30, (8.0, 98.5, -62.0)),
                TranslationKey(60, (12.0, 94.0, -117.6)),
            ), ()),
        ))
        inplace = _make_inplace_walk(clip_a)
        bip = inplace.tracks[0]
        self.assertEqual(bip.translations[0].pos_cm, (1.5, 95.0, -4.0))
        self.assertEqual(bip.translations[1].pos_cm, (1.5, 98.5, -4.0))
        self.assertEqual(bip.translations[2].pos_cm, (1.5, 94.0, -4.0))


if __name__ == "__main__":
    unittest.main()

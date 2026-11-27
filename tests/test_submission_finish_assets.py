"""Native submission finish export preserves coordinate conventions and paired sources."""

from __future__ import annotations

import unittest
from unittest.mock import patch
from tools.export_submission_finish_assets import FAMILIES, export_motion, native_tracks
from tools.jboy_to_glb import JboyBone, JboyModel
from tools.yanm_decoder import RotationKey, TranslationKey, YanmClip, YanmTrack


class FakeMotionLeaf:
    def __init__(self, path: str) -> None:
        self.path = path
        self.offset = 0
        self.size = 4


class SubmissionFinishAssetsTests(unittest.TestCase):
    def test_native_tracks_match_fighter_glb_axes_bind_and_root_alias(self) -> None:
        model = JboyModel(
            bones=(JboyBone(0, "null", -1, (10.0, 20.0, 30.0), (0.0, 0.0, 0.0)),),
            meshes=(),
            textures=(),
        )
        track = YanmTrack(
            0,
            "root_B",
            0,
            (TranslationKey(60, (100.0, 200.0, 300.0)),),
            (RotationKey(60, (0.0, 0.0, 0.0, 1.0)),),
        )
        unknown = YanmTrack(0, "missing", 0, (), ())
        clip = YanmClip(0, 60, (track, unknown))
        tracks = native_tracks(model, clip)
        self.assertEqual(len(tracks), 2)
        self.assertEqual(tracks[0]["bone"], "null")
        self.assertEqual(tracks[0]["times"], [1.0])
        self.assertEqual(tracks[0]["values"], [[1.1, -2.2, -3.3]])
        self.assertEqual(tracks[1]["values"], [(0.0, -0.0, -0.0, 1.0)])

    def test_export_all_completion_roles_and_provenance(self) -> None:
        model = JboyModel(bones=(), meshes=(), textures=())
        leaves = [
            FakeMotionLeaf(f"L/{family}020/00{role}")
            for family in FAMILIES
            for role in ("A", "B")
        ]
        clip = YanmClip(0, 120, ())
        with patch(
            "tools.export_submission_finish_assets.list_leaves", return_value=leaves
        ), patch(
            "tools.export_submission_finish_assets.split_chunks",
            return_value={"YANM": b"demo"},
        ), patch(
            "tools.export_submission_finish_assets.decode_yanm", return_value=clip
        ):
            result = export_motion(b"demo", model, ("020",))
        self.assertEqual(len(result["clips"]), 14)
        self.assertEqual(result["clips"][0]["name"], "LB020_00_A")
        self.assertEqual(result["clips"][-1]["name"], "LT020_00_B")
        self.assertEqual(result["clips"][0]["length"], 2.0)
        self.assertEqual(len(result["sha256"]), 64)
        with patch(
            "tools.export_submission_finish_assets.list_leaves", return_value=[]
        ):
            with self.assertRaisesRegex(
                ValueError, "expected paired completion source"
            ):
                export_motion(b"demo", model, ("020",))

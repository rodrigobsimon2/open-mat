"""Self-checks of the generic-body rigging modules, run inside Blender."""

import subprocess
import unittest
from pathlib import Path

BLENDER = Path.home() / "tools/blender/blender"
MODULES = Path(__file__).resolve().parents[1] / "tools/blender"


@unittest.skipUnless(BLENDER.exists(), f"Blender ausente em {BLENDER} (AGENTS.md)")
class BlenderRigModulesTest(unittest.TestCase):
    def check(self, module: str) -> None:
        run = subprocess.run(
            [str(BLENDER), "--background", "--python", str(MODULES / f"{module}.py")],
            capture_output=True, text=True, timeout=120, check=False,
        )
        self.assertIn(f"{module}: ok", run.stdout, run.stdout[-2000:] + run.stderr[-2000:])

    def test_skin_weights_inpaint_and_limit(self) -> None:
        self.check("skin_weights")

    def test_pose_match_finds_peaks_and_orders_fingers(self) -> None:
        self.check("pose_match")

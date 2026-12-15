"""Self-checks of the base-human modules, run inside Blender."""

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

    def test_human_fit_maps_segments_and_softens_seams(self) -> None:
        self.check("human_fit")

    def test_human_shapes_are_unique_and_complete(self) -> None:
        self.check("human_shapes")

    def test_the_brown_iris_is_not_red(self) -> None:
        self.check("human_textures")

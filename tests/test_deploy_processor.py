"""tools/deploy_processor.sh: the build context of the always-on processor."""

import json
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NEEDED = ("processor/models/mesh/anchors.npz", "processor/models/mesh/eyes.png", "processor/models/eos/sfm_shape_3448.bin",
          "processor/models/front/0020.png", "web/ui/vendor/face_landmarker.task",
          "godot/assets/humans/textures/skin_young_caucasian_male.png", "native/openmat_face/src/lib.rs",
          "native/openmat_face/Cargo.toml", "native/openmat_face/Cargo.lock", "native/openmat_face/pyproject.toml",
          "processor/worker.py", "processor/requirements.txt", "processor/tests/test_worker.py", "web/.env")


class DeployProcessorTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root, self.out = Path(folder.name) / "repo", Path(folder.name) / "context"
        self.out.mkdir()
        for name in NEEDED:
            self.write(name, "x")
        for name in ("tools/deploy_processor.sh", "processor/Dockerfile"):
            self.write(name, "")
            shutil.copy(ROOT / name, self.root / name)
        self.write(".venv-face/bin/python", "#!/bin/sh\nexit 0\n").chmod(0o755)

    def write(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        return path

    def assemble(self):
        return subprocess.run(["sh", str(self.root / "tools/deploy_processor.sh"), "context", str(self.out)],
                              capture_output=True, text=True)

    def test_the_service_never_stops_and_carries_no_key(self):
        result = self.assemble()
        self.assertEqual(result.returncode, 0, result.stderr)
        deploy = json.loads((self.out / "railway.json").read_text())["deploy"]
        self.assertEqual((deploy["restartPolicyType"], deploy["sleepApplication"]), ("ALWAYS", False))
        names = {str(path.relative_to(self.out)) for path in self.out.rglob("*") if path.is_file()}
        self.assertIn("processor/worker.py", names)
        self.assertIn("processor/models/mesh/eyes.png", names)
        self.assertFalse([name for name in names if ".env" in name or "tests/" in name])

    def test_a_missing_input_is_named(self):
        (self.root / NEEDED[0]).unlink()
        result = self.assemble()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("anchors.npz is missing", result.stderr)

    def test_a_used_folder_is_refused(self):
        (self.out / "old").write_text("x")
        result = self.assemble()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("is not empty", result.stderr)


if __name__ == "__main__":
    unittest.main()

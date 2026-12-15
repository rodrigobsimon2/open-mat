"""tools/services.sh against local repositories standing in for the private ones."""

import os
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class ServicesTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.remote, self.game = Path(folder.name) / "remote", Path(folder.name) / "game"
        self.game.mkdir()
        for name, file in (("open-mat-web", "go.mod"), ("open-mat-processor", "worker.py")):
            source = Path(folder.name) / name
            source.mkdir()
            (source / file).write_text("v1\n")
            (source / ".gitignore").write_text("/models/\n")
            self.git(source, "init", "-q", "-b", "main")
            self.commit(source)
            self.git(source, "clone", "-q", "--bare", ".", str(self.remote / f"{name}.git"))

    def git(self, where, *args):
        subprocess.run(["git", "-C", str(where), *args], check=True, capture_output=True)

    def commit(self, where):
        self.git(where, "add", "-A")
        self.git(where, "-c", "user.name=t", "-c", "user.email=t@example.invalid", "commit", "-qm", "x")

    def run_script(self):
        env = dict(os.environ, SERVICES_REMOTE=str(self.remote), SERVICES_ROOT=str(self.game))
        return subprocess.run(["sh", str(ROOT / "tools/services.sh")], env=env, capture_output=True, text=True)

    def test_both_services_are_cloned_and_then_updated(self):
        self.assertEqual(self.run_script().returncode, 0)
        self.assertEqual((self.game / "web/go.mod").read_text(), "v1\n")
        self.assertEqual((self.game / "processor/worker.py").read_text(), "v1\n")
        self.assertEqual(self.run_script().returncode, 0)

    def test_a_folder_of_the_old_layout_keeps_its_models(self):
        (self.game / "processor/models").mkdir(parents=True)
        (self.game / "processor/models/big.bin").write_text("kept")
        (self.game / "processor/worker.py").write_text("old\n")
        self.assertEqual(self.run_script().returncode, 0)
        self.assertEqual((self.game / "processor/models/big.bin").read_text(), "kept")
        self.assertEqual((self.game / "processor/worker.py").read_text(), "v1\n")

    def test_without_access_the_reason_is_said(self):
        (self.remote / "open-mat-web.git").rename(self.remote / "gone.git")
        result = self.run_script()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("gh auth login", result.stderr)
        self.assertFalse((self.game / "web/.git").exists())


if __name__ == "__main__":
    unittest.main()

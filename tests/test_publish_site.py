"""tools/publish_site.sh against a local bare repository standing in for the public one."""

import os
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/publish_site.sh"
NOREPLY = "161972380+rodrigobsimon2@users.noreply.github.com"


class PublishSiteTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.remote = Path(self.tmp.name) / "site.git"
        subprocess.run(["git", "init", "--quiet", "--bare", "-b", "main", str(self.remote)], check=True)

    def tearDown(self):
        self.tmp.cleanup()

    def publish(self) -> subprocess.CompletedProcess:
        env = dict(os.environ, OPEN_MAT_SITE_REMOTE=str(self.remote))
        return subprocess.run(["sh", str(SCRIPT)], cwd=ROOT, env=env, capture_output=True, text=True)

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-C", str(self.remote), *args], check=True, capture_output=True, text=True).stdout

    def test_only_the_page_is_published(self):
        result = self.publish()
        self.assertEqual(result.returncode, 0, result.stderr)
        files = set(self.git("ls-tree", "-r", "--name-only", "main").split())
        tops = {name.split("/")[0] for name in files}
        self.assertEqual(tops, {"index.html", "style.css", "tokens.css", "base.css", "fonts", ".nojekyll", "README.md"})
        self.assertIn("SEM FINS LUCRATIVOS", self.git("show", "main:README.md").upper())

    def test_commits_never_carry_the_local_email(self):
        self.assertEqual(self.publish().returncode, 0)
        emails = set(self.git("log", "--format=%ae%n%ce", "main").split())
        self.assertEqual(emails, {NOREPLY})

    def test_an_unchanged_page_makes_no_commit(self):
        self.assertEqual(self.publish().returncode, 0)
        second = self.publish()
        self.assertEqual(second.returncode, 0, second.stderr)
        self.assertIn("already current", second.stdout)
        self.assertEqual(self.git("rev-list", "--count", "main").strip(), "1")

    def test_a_missing_remote_is_refused(self):
        env = dict(os.environ, OPEN_MAT_SITE_REMOTE=str(Path(self.tmp.name) / "missing.git"))
        result = subprocess.run(["sh", str(SCRIPT)], cwd=ROOT, env=env, capture_output=True, text=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("create the public repository first", result.stderr)


if __name__ == "__main__":
    unittest.main()

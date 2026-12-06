"""tools.export_skill: the .agents link and the package layout."""

from __future__ import annotations

import tempfile
import unittest
import zipfile
from pathlib import Path

from tools.export_skill import ROOT, write_package


class TestExportSkill(unittest.TestCase):
    def test_agents_folder_points_to_the_skill(self) -> None:
        link: Path = ROOT / ".agents" / "skills" / "kit-adaptation"
        self.assertTrue((link / "SKILL.md").is_file())
        self.assertEqual(link.resolve(), (ROOT / ".claude" / "skills" / "kit-adaptation").resolve())

    def test_package_layout(self) -> None:
        with tempfile.TemporaryDirectory() as out:
            package: Path = write_package("kit-adaptation", Path(out))
            names: list[str] = zipfile.ZipFile(package).namelist()
        self.assertIn("kit-adaptation/SKILL.md", names)
        self.assertIn("kit-adaptation/scripts/paint_sleeve.py", names)


if __name__ == "__main__":
    unittest.main()

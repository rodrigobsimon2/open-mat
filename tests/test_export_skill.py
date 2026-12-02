"""tools.export_skill: the skill doc stays in step with SKILL.md and the package layout."""

from __future__ import annotations

import tempfile
import unittest
import zipfile
from pathlib import Path

from tools.export_skill import ROOT, doc_path, doc_text, strip_front_matter, write_package


class TestExportSkill(unittest.TestCase):
    def test_front_matter_split(self) -> None:
        description, body = strip_front_matter("---\nname: x\ndescription: Do x.\n---\n\n# X\n")
        self.assertEqual(description, "Do x.")
        self.assertEqual(body, "# X\n")

    def test_kit_adaptation_doc_is_current(self) -> None:
        # Regenerate with: python3 -m tools.export_skill kit-adaptation
        self.assertEqual(doc_path("kit-adaptation").read_text(encoding="utf-8"), doc_text("kit-adaptation"))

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

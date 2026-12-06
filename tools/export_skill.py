"""Export a project skill so any agent can use it (operator, 02/12/2026).

The source is `.claude/skills/<name>/` (Claude Code). This tool builds
`<out>/<name>.skill`, a zip of the skill folder (SKILL.md at
`<name>/SKILL.md`, the agentskills.io layout) to import elsewhere.
`.agents/skills/<name>` is a symlink to the same folder, so Codex and other
agents that read `.agents/skills/` load the same skill; AGENTS.md points to it.

Example:
    python3 -m tools.export_skill kit-adaptation --out /mnt/c/Users/me/Downloads
"""

from __future__ import annotations

import argparse
import zipfile
from pathlib import Path

ROOT: Path = Path(__file__).resolve().parent.parent
SKILLS: Path = ROOT / ".claude" / "skills"


def skill_dir(name: str) -> Path:
    """The skill's folder; raises if it has no SKILL.md."""
    folder: Path = SKILLS / name
    if not (folder / "SKILL.md").is_file():
        raise FileNotFoundError(f"skill {name!r}: no SKILL.md in {folder} (expected .claude/skills/<name>/SKILL.md)")
    return folder


def write_package(name: str, out_dir: Path) -> Path:
    """Zip the skill folder as `<out_dir>/<name>.skill` (files under `<name>/`)."""
    folder: Path = skill_dir(name)
    package: Path = out_dir / f"{name}.skill"
    with zipfile.ZipFile(package, "w", zipfile.ZIP_DEFLATED) as archive:
        for file in sorted(folder.rglob("*")):
            if file.is_file() and "__pycache__" not in file.parts:
                archive.write(file, Path(name) / file.relative_to(folder))
    return package


def main() -> None:
    parser = argparse.ArgumentParser(description="Export a project skill as a .skill package.")
    parser.add_argument("name", help="skill folder name under .claude/skills, e.g. kit-adaptation")
    parser.add_argument("--out", type=Path, required=True, help="folder for the .skill package")
    args = parser.parse_args()
    print(f"package: {write_package(args.name, args.out)}")


if __name__ == "__main__":
    main()

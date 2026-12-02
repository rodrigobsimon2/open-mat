"""Export a project skill so any agent can use it (operator, 02/12/2026).

The source is `.claude/skills/<name>/` (Claude Code). This tool:
- writes `docs/skill_<name>.md`, the skill as a doc (SKILL.md without its
  front matter, under a header naming the source);
- builds `<out>/<name>.skill`, a zip of the skill folder (SKILL.md at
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
DOCS: Path = ROOT / "docs"


def skill_dir(name: str) -> Path:
    """The skill's folder; raises if it has no SKILL.md."""
    folder: Path = SKILLS / name
    if not (folder / "SKILL.md").is_file():
        raise FileNotFoundError(f"skill {name!r}: no SKILL.md in {folder} (expected .claude/skills/<name>/SKILL.md)")
    return folder


def strip_front_matter(text: str) -> tuple[str, str]:
    """(description, body) of a SKILL.md: the `description:` line and the text after the `---` block."""
    if not text.startswith("---\n"):
        raise ValueError("SKILL.md must start with a '---' front matter block")
    head, body = text[4:].split("\n---\n", 1)
    description: str = ""
    for line in head.splitlines():
        if line.startswith("description:"):
            description = line.removeprefix("description:").strip()
    return description, body.lstrip("\n")


def doc_text(name: str) -> str:
    """The doc version of a skill: header with source and purpose, then the body."""
    description, body = strip_front_matter((skill_dir(name) / "SKILL.md").read_text(encoding="utf-8"))
    header: str = (
        f"<!-- Gerado por `python3 -m tools.export_skill {name}` a partir de "
        f"`.claude/skills/{name}/SKILL.md`; edite a skill, não este arquivo. -->\n\n"
        f"> Skill `{name}` (também em `.agents/skills/{name}/`, para qualquer agente). "
        f"Quando usar: {description}\n\n"
    )
    return header + body


def doc_path(name: str) -> Path:
    return DOCS / f"skill_{name.replace('-', '_')}.md"


def write_doc(name: str) -> Path:
    path: Path = doc_path(name)
    path.write_text(doc_text(name), encoding="utf-8")
    return path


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
    parser = argparse.ArgumentParser(description="Export a project skill as a doc and a .skill package.")
    parser.add_argument("name", help="skill folder name under .claude/skills, e.g. kit-adaptation")
    parser.add_argument("--out", type=Path, help="folder for the .skill package (omit to skip it)")
    args = parser.parse_args()
    print(f"doc: {write_doc(args.name).relative_to(ROOT)}")
    if args.out is not None:
        print(f"package: {write_package(args.name, args.out)}")


if __name__ == "__main__":
    main()

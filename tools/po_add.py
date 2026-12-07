"""Add or update pt_BR translations of the Godot game from a JSON map.

The redesign rewrites many interface strings in sentence case, so each batch
of new msgids arrives as {"msgid": "msgstr"}. Existing msgids get the new
msgstr; new ones are appended. Usage:
    python3 -m tools.po_add strings.json [godot/assets/localization/pt_BR.po]
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

DEFAULT_PO = Path("godot/assets/localization/pt_BR.po")


def po_escape(text: str) -> str:
    return text.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")


def apply(po_text: str, pairs: dict[str, str]) -> tuple[str, int, int]:
    """Return the new file text, the number updated and the number added."""
    updated = 0
    added: list[str] = []
    for msgid, msgstr in pairs.items():
        pattern = re.compile(r'(?m)^msgid "%s"\nmsgstr ".*"$' % re.escape(po_escape(msgid)))
        entry = 'msgid "%s"\nmsgstr "%s"' % (po_escape(msgid), po_escape(msgstr))
        if pattern.search(po_text):
            po_text = pattern.sub(lambda _match: entry, po_text, count=1)
            updated += 1
        else:
            added.append(entry + "\n")
    if added:
        po_text = po_text.rstrip("\n") + "\n\n" + "\n".join(added)
    return po_text, updated, len(added)


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: python3 -m tools.po_add strings.json [file.po]", file=sys.stderr)
        return 2
    pairs = json.loads(Path(argv[1]).read_text(encoding="utf-8"))
    po_path = Path(argv[2]) if len(argv) > 2 else DEFAULT_PO
    text, updated, added = apply(po_path.read_text(encoding="utf-8"), pairs)
    po_path.write_text(text, encoding="utf-8")
    print(f"{po_path}: {updated} updated, {added} added")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))

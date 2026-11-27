"""Copy DAT/motion/* out of the verified ISO using the existing XDVDFS inventory.

Read-only on the ISO; byte ranges come from analysis/xdvdfs_inventory.json.
Refuses to overwrite. Writes a manifest with SHA-256 for every file.
"""

import hashlib
import json
from pathlib import Path

PREFIX = "DAT/motion/"
inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
iso = Path(inventory["source"])
assert iso.stat().st_size == inventory["source_bytes"]
out_root = Path("extracted")
manifest = []
with iso.open("rb") as handle:
    for entry in inventory["entries"]:
        if entry["directory"] or not entry["path"].startswith(PREFIX):
            continue
        target = out_root / entry["path"]
        target.parent.mkdir(parents=True, exist_ok=True)
        if target.exists():
            raise SystemExit(f"refusing to overwrite {target}")
        handle.seek(entry["iso_offset"])
        blob = handle.read(entry["size"])
        assert len(blob) == entry["size"], entry["path"]
        digest = hashlib.sha256(blob).hexdigest()
        if "sha256" in entry:
            assert entry["sha256"] == digest, entry["path"]
        target.write_bytes(blob)
        manifest.append(
            {
                "path": entry["path"],
                "iso_offset": entry["iso_offset"],
                "size": entry["size"],
                "sha256": digest,
                "magic": blob[:4].hex(),
            }
        )
Path("analysis/motion_assets/motion_manifest.json").write_text(
    json.dumps(
        {
            "authority": "byte copy from ISO via xdvdfs_inventory.json; ISO SHA-256 in analysis/evidence/iso_identity.json",
            "files": manifest,
        },
        indent=2,
    )
    + "\n"
)
print(len(manifest), "files", sum(m["size"] for m in manifest), "bytes")

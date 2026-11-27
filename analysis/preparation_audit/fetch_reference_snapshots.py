"""Fetch fixed public source snapshots for comparison; never execute their code."""

import datetime
import hashlib
import json
import urllib.request
from pathlib import Path

destination = Path("analysis/references/ufc_projects")
destination.mkdir(parents=True, exist_ok=True)
projects = {
    "360recomper/UFC3ReX": ["ufc3_manifest.toml", "config/functions.toml", "BUILDING.md", "launcher/Setup.cs", "tools/native/shader_extract/xex_image.cpp"],
    "automoto/Unchallenged3": ["u3_manifest.toml", "config/u3_rexglue_overrides.toml", ".gitmodules", "docs/development.md"],
    "MrJeff20/ufc_undisputed_recomp": ["README.md", "docs/STATUS.md", "config/ufc_undisputed_3.toml", "config/ufc_switch_tables.toml"],
}
manifest_path = destination / "manifest.json"
records = json.loads(manifest_path.read_text())["files"] if manifest_path.exists() else []
omissions = []
for repository, paths in projects.items():
    known = [record["commit"] for record in records if record["repository"] == repository]
    if known:
        commit = known[0]
    else:
        request = urllib.request.Request(f"https://api.github.com/repos/{repository}/commits/main", headers={"User-Agent": "bjj-decomp-source-audit"})
        with urllib.request.urlopen(request, timeout=30) as response:
            metadata = json.loads(response.read(2_000_001))
        commit = metadata["sha"]
    assert len(commit) == 40 and all(c in "0123456789abcdef" for c in commit)
    project_root = destination / repository.replace("/", "__")
    project_root.mkdir(exist_ok=True)
    with urllib.request.urlopen(urllib.request.Request(f"https://api.github.com/repos/{repository}/git/trees/{commit}?recursive=1", headers={"User-Agent": "bjj-decomp-source-audit"}), timeout=30) as response:
        tree = response.read(5_000_001)
    assert len(tree) <= 5_000_000
    (project_root / "tree.json").write_bytes(tree)
    available = {item["path"] for item in json.loads(tree)["tree"] if item["type"] == "blob"}
    for relative in paths:
        if relative not in available:
            omissions.append({"repository": repository, "commit": commit, "path": relative, "reason": "absent from pinned tree"})
            continue
        existing = [record for record in records if record["repository"] == repository and record["path"] == str(project_root / relative)]
        if existing:
            assert hashlib.sha256(Path(existing[0]["path"]).read_bytes()).hexdigest() == existing[0]["sha256"]
            continue
        url = f"https://raw.githubusercontent.com/{repository}/{commit}/{relative}"
        with urllib.request.urlopen(url, timeout=30) as response:
            payload = response.read(2_000_001)
        assert len(payload) <= 2_000_000
        path = project_root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(payload)
        records.append({"repository": repository, "commit": commit, "source": url, "path": str(path), "bytes": len(payload), "sha256": hashlib.sha256(payload).hexdigest()})
        manifest_path.write_text(json.dumps({"retrieved_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(), "files": records, "omissions": omissions, "scope": "public reference sources only; not executed"}, indent=2) + "\n")
print(json.dumps({"downloaded_files": len(records), "repositories": len(projects)}))

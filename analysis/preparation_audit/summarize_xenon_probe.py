"""Compare xenon_probe REA evidence with the raw-byte expectation (expected.json)."""

import hashlib
import json
from pathlib import Path

root = Path("analysis/preparation_audit/xenon_probe")
expected = json.loads((root / "expected.json").read_text())


def find_key(node: object, key: str) -> object:
    """Depth-first search for the first value stored under `key`."""
    if isinstance(node, dict):
        if key in node:
            return node[key]
        children = list(node.values())
    elif isinstance(node, list):
        children = node
    else:
        return None
    for child in children:
        found = find_key(child, key)
        if found is not None:
            return found
    return None


def summarize(case: dict[str, object]) -> dict[str, object]:
    path = root / f"{case['entry']}.evidence.json"
    raw = path.read_bytes()
    evidence = json.loads(raw)
    body = find_key(evidence, "body") or {}
    text = json.dumps(evidence)
    return {
        "entry": case["entry"],
        "evidence_id": evidence.get("evidence_id"),
        "evidence_path": str(path),
        "evidence_sha256": hashlib.sha256(raw).hexdigest(),
        "language_id": find_key(evidence, "language_id"),
        "body": body,
        "has_halt_baddata": "halt_baddata" in text,
        "expected_total_bytes": case["total_bytes"],
        "body_matches_expected": isinstance(body, dict)
        and body.get("total_bytes") == case["total_bytes"],
    }


report = {"expected": expected, "cases": [summarize(c) for c in expected["cases"]]}
(root / "results.json").write_text(json.dumps(report, indent=2) + "\n")
print(json.dumps(report["cases"], indent=1)[:4000])

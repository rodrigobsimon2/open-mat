"""Compare pinned public hints to local bytes; run with PYTHONPATH=. from root."""

import argparse
import hashlib
import json
import re
import tomllib
from dataclasses import asdict
from pathlib import Path

from tools.reference_hints import (
    check_pointer_annotation,
    describe_hint_boundaries,
    read_function_hints,
    read_pointer_annotations,
    read_runtime_spans,
)
from tools.xex_image import parse_image

references = Path("analysis/references/ufc_projects")
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument(
    "--output",
    type=Path,
    default=Path("analysis/preparation_audit/reference_comparison"),
)
args = parser.parse_args()
destination = args.output
destination.mkdir(parents=True, exist_ok=False)
manifest = json.loads((references / "manifest.json").read_text())
for record in manifest["files"]:
    assert (
        hashlib.sha256(Path(record["path"]).read_bytes()).hexdigest()
        == record["sha256"]
    )
memory = Path("extracted/default.memory.bin").read_bytes()
layout = parse_image(memory)
spans = read_runtime_spans(memory, layout)
cases = {
    "UFC3ReX": references / "360recomper__UFC3ReX/config/functions.toml",
    "Unchallenged3": references
    / "automoto__Unchallenged3/config/u3_rexglue_overrides.toml",
}
reports = []
all_hints = set()
verified_pointer_hints = set()
for name, path in cases.items():
    source = path.read_text(encoding="utf-8-sig")
    hints = read_function_hints(source)
    notes = read_pointer_annotations(source)
    pointers = tuple(check_pointer_annotation(memory, layout, note) for note in notes)
    boundaries = describe_hint_boundaries(hints, spans)
    provenance = next(
        record for record in manifest["files"] if record["path"] == str(path)
    )
    reports.append(
        {
            "project": name,
            "provenance": provenance,
            "function_hints": len(hints),
            "hook_count_excluded": len(tomllib.loads(source).get("midasm_hook", [])),
            "pdata_exact": sum(item.pdata_exact for item in boundaries),
            "pdata_interiors": sum(
                bool(item.pdata_interior_owners) for item in boundaries
            ),
            "pointer_notes": len(pointers),
            "pointer_matches": sum(item.matches for item in pointers),
            "boundaries": [asdict(item) for item in boundaries],
            "pointers": [asdict(item) for item in pointers],
        }
    )
    all_hints.update(hints)
    verified_pointer_hints.update(
        item.annotation.target for item in pointers if item.matches
    )
status_path = references / "MrJeff20__ufc_undisputed_recomp/docs/STATUS.md"
status = status_path.read_text()
match = re.search(r"SHA256:\s*`([0-9a-fA-F]{64})`", status)
assert match is not None
local_sha256 = hashlib.sha256(Path("extracted/default.xex").read_bytes()).hexdigest()
main = tomllib.loads(
    (
        references / "MrJeff20__ufc_undisputed_recomp/config/ufc_undisputed_3.toml"
    ).read_text()
)["main"]
patterns = json.loads(
    Path("analysis/preparation_audit/xenonrecomp_candidates.json").read_text()
)["candidates"]
helpers = [
    {
        "name": item["name"],
        "external_address": hex(main[item["name"] + "_address"]),
        "local_pattern_matches": item["aligned_executable_matches"],
        "matches": item["aligned_executable_matches"]
        == [hex(main[item["name"] + "_address"])],
    }
    for item in patterns
]
switches = tomllib.loads(
    (
        references / "MrJeff20__ufc_undisputed_recomp/config/ufc_switch_tables.toml"
    ).read_text()
).get("switch", [])
summary = {
    "authority": "local metadata and byte comparison; not REA Evidence",
    "local_xex_sha256": local_sha256,
    "local_memory_sha256": hashlib.sha256(memory).hexdigest(),
    "external_documented_xex_sha256": match[1].lower(),
    "documented_identity_matches": match[1].lower() == local_sha256,
    "identity_source": next(
        r for r in manifest["files"] if r["path"] == str(status_path)
    ),
    "projects": reports,
    "union_function_hints": len(all_hints),
    "verified_pointer_targets": len(verified_pointer_hints),
    "helpers": helpers,
    "external_switch_records": len(switches),
    "limitations": [
        "Matching documented hashes do not reproduce the author's runtime results.",
        "Pointer agreement is not proof of function boundaries.",
        "Switch semantics and game behavior have not been validated.",
        "No third-party hooks or runtime patches were imported.",
    ],
}
(destination / "comparison.json").write_text(json.dumps(summary, indent=2) + "\n")
(destination / "all_hints.review.tsv").write_text(
    "".join(f"{address:#x}\tfunction\n" for address in sorted(all_hints))
)
(destination / "pointer_hints.review.tsv").write_text(
    "".join(f"{address:#x}\tfunction\n" for address in sorted(verified_pointer_hints))
)
print(
    json.dumps(
        {
            "documented_identity_matches": summary["documented_identity_matches"],
            "projects": [
                {
                    k: v
                    for k, v in item.items()
                    if k not in ("provenance", "boundaries", "pointers")
                }
                for item in reports
            ],
            "union_function_hints": len(all_hints),
            "helpers_matching": sum(item["matches"] for item in helpers),
            "external_switch_records": len(switches),
        },
        indent=2,
    )
)

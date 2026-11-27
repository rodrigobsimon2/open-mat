#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/preparation_audit/reference_probe
for entry in 0x82220ca8 0x82de5c18 0x82efd4c4
do
    node "$REA_CLI_ENTRY" function "$PWD/$probe/reference_probe.elf" "$entry" \
        --provider ghidra --format json \
        > "$probe/$entry.evidence.json" 2> "$probe/$entry.stderr.log"
done

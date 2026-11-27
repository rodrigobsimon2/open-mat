#!/bin/sh
# Run through REA capture_process_scenario with REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon.
set -eu
cd "$(dirname "$0")/../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/preparation_audit/xenon_probe
for entry in 0x82efd4c4 0x82efd75c
do
    node "$REA_CLI_ENTRY" function "$PWD/$probe/reference_probe.elf" "$entry" \
        --provider ghidra --format json \
        > "$probe/$entry.evidence.json" 2> "$probe/$entry.stderr.log"
done

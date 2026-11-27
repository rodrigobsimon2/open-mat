#!/bin/sh
# Run via REA capture_process_scenario with REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon
# and REA_GHIDRA_SEED_FILE pointing at loader_probe/seeds.tsv.
set -eu
cd "$(dirname "$0")/../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/grappling_tables/loader_probe
for entry in 0x82ed4f28 0x82ecf540 0x82eeb758
do
    node "$REA_CLI_ENTRY" function "$PWD/$probe/loader_probe.elf" "$entry" \
        --provider ghidra --format json \
        > "$probe/$entry.evidence.json" 2> "$probe/$entry.stderr.log"
done

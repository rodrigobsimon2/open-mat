#!/bin/sh
# Run via REA capture_process_scenario with REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon
# and REA_GHIDRA_SEED_FILE pointing at chunk_probe/seeds.tsv.
set -eu
cd "$(dirname "$0")/../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/motion_assets/chunk_probe
node "$REA_CLI_ENTRY" decompile-all "$PWD/$probe/chunk_probe.elf" \
    --output "$PWD/$probe/functions" --provider ghidra --format json \
    > "$probe/decompile_all.json" 2> "$probe/decompile_all.stderr.log"

#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/preparation_audit/control_probe
for variant in without_helpers with_helpers
do
    node "$REA_CLI_ENTRY" function "$PWD/$probe/$variant.elf" 0x82e0a610 \
        --provider ghidra --format json \
        > "$probe/$variant.evidence.json" 2> "$probe/$variant.stderr.log"
done

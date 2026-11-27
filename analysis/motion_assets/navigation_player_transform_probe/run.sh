#!/bin/sh
set -eu
cd "$(dirname "$0")/../../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/motion_assets/navigation_player_transform_probe
node "$REA_CLI_ENTRY" decompile-all "$PWD/$probe/probe.elf" \
    --output "$PWD/$probe/functions" --provider ghidra --format json \
    > "$probe/decompile_all.json" 2> "$probe/decompile_all.stderr.log"

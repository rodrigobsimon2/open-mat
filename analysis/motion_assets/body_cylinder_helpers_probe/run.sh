#!/bin/sh
set -eu
export _ZO_DOCTOR=0
export REA_CLI_ENTRY=/home/rodrigosimon/.npm/_npx/da7caeae9db9c589/node_modules/rea-agents/scripts/rea.mjs
export GHIDRA_INSTALL_DIR=/home/rodrigosimon/tools/ghidra_12.1.3_PUBLIC
export JAVA_HOME=/home/rodrigosimon/tools/jdk-21.0.13+9
export REA_ANALYSIS_PROVIDER=ghidra
export REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon
export REA_GHIDRA_DISABLED_ANALYZERS="Stack,PowerPC Constant Reference Analyzer,Function ID,Apply Data Archives,Decompiler Switch Analysis,Call Convention ID"
export REA_GHIDRA_SEED_FILE=/home/rodrigosimon/open-mat/analysis/motion_assets/body_cylinder_helpers_probe/seeds.tsv
export REA_GHIDRA_STARTUP_TIMEOUT_MS=300000
cd "$(dirname "$0")/../../.."
: "${REA_CLI_ENTRY:?Set the existing REA CLI entry}"
probe=analysis/motion_assets/body_cylinder_helpers_probe
node "$REA_CLI_ENTRY" decompile-all "$PWD/$probe/probe.elf" \
    --output "$PWD/$probe/functions" --provider ghidra --format json \
    > "$probe/decompile_all.json" 2> "$probe/decompile_all.stderr.log"

#!/bin/sh
# Every share of sim_build_space.gd at once, one process each, best build first.
# Usage: godot/tools/sim_build_space.sh [bouts] [random builds] [plans] [processes] [words...]
cd "$(dirname "$0")/../.." || exit 1
jobs="${4:-5}"
bouts="${1:-4}"
random="${2:-40}"
plans="${3:-closest}"
[ "$#" -ge 4 ] && shift 4 || shift "$#"
seq 0 $((jobs - 1)) | xargs -P "$jobs" -I{} godot --headless --path godot -s tools/sim_build_space.gd -- "$bouts" "$random" "$plans" "{}/$jobs" "$@" 2>&1 | grep '%  ' | sort -rn

#!/bin/sh
# Drive the original game and look at it.
#   tools/xenia/act.sh "<pad steps>" [seconds before the screenshot] [png path]
# Steps are those of pad.ps1 (e.g. "DOWN:150,wait:400,A:200"); "" only takes the screenshot.
# Needs: pad.ps1 running, the game window focused (this script focuses it), no other controller on.
V=/mnt/c/Users/rodrigosimon/vigem
OUT=${3:-/tmp/claude-1000/s/207067807538/scratchpad/shot.png}
cd $V || exit 1
powershell.exe -NoProfile -ExecutionPolicy Bypass -File focus.ps1 >/dev/null 2>&1
[ -n "$1" ] && printf '%s\n' "$1" > $V/pad_cmd.txt
python3 -c "import time; time.sleep(${2:-3})"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File shot.ps1 -Out 'C:\Users\rodrigosimon\vigem\shot.png' 2>&1 | head -2
cp $V/shot.png "$OUT"

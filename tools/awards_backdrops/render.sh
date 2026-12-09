#!/usr/bin/env bash
# Renders the four awards backdrops (HTML in this folder) to
# godot/assets/venues/tripo/podiums/backdrops/<family>.png with the Windows
# Chrome headless (WSL). CHROME overrides the browser path.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
out="$here/../../godot/assets/venues/tripo/podiums/backdrops"
chrome="${CHROME:-/mnt/c/Program Files/Google/Chrome/Application/chrome.exe}"
mkdir -p "$out"
for family in ibjjf ufc-opens adcc adcc-worlds; do
  "$chrome" --headless=new --disable-gpu --hide-scrollbars --force-device-scale-factor=1 \
    --window-size=2240,1320 --allow-file-access-from-files \
    --screenshot="$(wslpath -w "$out/$family.png")" "file:$(wslpath -w "$here/$family.html" | tr '\\' '/')" >/dev/null 2>&1
  echo "$family -> $out/$family.png"
done

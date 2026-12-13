#!/usr/bin/env bash
# Renders the four standard uniform fabrics (HTML in this folder) to
# godot/assets/caf/uniform/<id>.png with the Windows Chrome headless (WSL).
# CHROME overrides the browser path.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
out="$here/../../godot/assets/caf/uniform"
chrome="${CHROME:-/mnt/c/Program Files/Google/Chrome/Application/chrome.exe}"
mkdir -p "$out"
for id in classic checker leopard zebra; do
  "$chrome" --headless=new --disable-gpu --hide-scrollbars --force-device-scale-factor=1 \
    --window-size=2048,2048 --allow-file-access-from-files \
    --screenshot="$(wslpath -w "$out/$id.png")" "file:$(wslpath -w "$here/$id.html" | tr '\\' '/')" >/dev/null 2>&1
  echo "$id -> $out/$id.png"
done

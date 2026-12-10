#!/usr/bin/env bash
# Renders the media frames (HTML in this folder) to
# godot/assets/career/media/layouts/<outlet>.png with the Windows Chrome
# headless (WSL), keeping the photo windows transparent. CHROME overrides the
# browser path. Run tools/blender/product_png.py first: the advertisements use
# godot/assets/career/products/<niche>.png.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
out="$here/../../godot/assets/career/media/layouts"
chrome="${CHROME:-/mnt/c/Program Files/Google/Chrome/Application/chrome.exe}"
mkdir -p "$out"
shoot() { # <outlet> <width,height>
  "$chrome" --headless=new --disable-gpu --hide-scrollbars --force-device-scale-factor=1 \
    --default-background-color=00000000 --window-size="$2" --allow-file-access-from-files \
    --screenshot="$(wslpath -w "$out/$1.png")" "file:$(wslpath -w "$here/$1.html" | tr '\\' '/')" >/dev/null 2>&1
  echo "$1 -> $out/$1.png"
}
for cover in graciemag jj_magazine jitsmagazine; do shoot "$cover" 900,1200; done
for page in flo_news bjj_heroes vf_comunica; do shoot "$page" 1800,800; done

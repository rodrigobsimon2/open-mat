#!/usr/bin/env bash
# Grid over an artwork to read landmark pixels (SKILL.md, step 3).
#   grid.sh ART.png OUT.png [STEP=25] [CROP_Y=0] [CROP_H=height]
# Lines every STEP pixels; with a crop, add CROP_Y to the y you read.
set -euo pipefail
art=$1 out=$2 step=${3:-25} y=${4:-0}
h=${5:-$(ffprobe -v error -show_entries stream=height -of csv=p=0 "$art")}
ffmpeg -v error -y -i "$art" -vf "crop=iw:$h:0:$y,drawgrid=w=$step:h=$step:t=1:c=red@0.35" "$out"
echo "$out (grid $step px, y offset $y)"

#!/bin/sh
# Write what the Face Scan processor needs from the game into its own repository
# (operator, 15/12/2026: "crie repos para eles também com suas próprias ci/cd"):
# the head mesh, the table of face points, the base skin and the synthetic photos
# the image is tested with, all in processor/head/.
#
#   tools/export_processor_head.sh
#
# processor/ is a clone of rodrigobsimon2/open-mat-processor (tools/services.sh).
# Run it when the head mesh changes, then commit and push there: its CI tests and
# deploys. The web service's MESH_VERSION (Railway) must be the version printed here.
# Needs godot, uv (Python 3.12) and, on Linux, xvfb-run.
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd -P)
PYTHON=${OPEN_MAT_FACE_PYTHON:-$ROOT/.venv-face/bin/python}
PROCESSOR="$ROOT/processor"
HEAD="$PROCESSOR/head"
RENDERS="$PROCESSOR/models/front"
SKIN="$ROOT/godot/assets/humans/textures/skin_young_caucasian_male.png"

fail() {
    echo "export_processor_head: $*" >&2
    exit 1
}

render() {
    # A real renderer, off screen on Linux.
    if [ "$(uname -s)" = "Linux" ]; then
        xvfb-run -a godot --path "$ROOT/godot" --rendering-driver opengl3 "$@"
    else
        godot --path "$ROOT/godot" "$@"
    fi
}

[ -f "$PROCESSOR/worker.py" ] || fail "processor/ is not there; run tools/services.sh first."
[ -x "$PYTHON" ] || uv venv --python 3.12 "$ROOT/.venv-face"
VIRTUAL_ENV="$ROOT/.venv-face" uv pip install --quiet -r "$PROCESSOR/requirements.txt"
"$PYTHON" "$PROCESSOR/fetch_models.py"
godot --headless --path "$ROOT/godot" -s tools/export_face_mesh.gd -- "$HEAD/mesh"
render -s tools/render_scan_views.gd -- "$RENDERS" targets
"$PYTHON" "$PROCESSOR/anchors.py" "$HEAD/mesh" "$RENDERS/0000.png"
mkdir -p "$HEAD/sample"
# Renders of the neutral head, never a person's photos.
"$PYTHON" -c '
import pathlib, sys
from PIL import Image
for path in pathlib.Path(sys.argv[1]).glob("*.png"):
    Image.open(path).convert("RGB").resize((1080, 1440)).save(f"{sys.argv[2]}/{int(path.stem):02d}.jpg", quality=92)
' "$RENDERS" "$HEAD/sample"
cp "$SKIN" "$HEAD/skin.png"
echo "Head written to processor/head. Commit and push it there; MESH_VERSION is now:"
sed -n 's/.*"mesh_version": *"\([^"]*\)".*/  \1/p' "$HEAD/mesh/mesh.json"

#!/bin/sh
# Publish the Face Scan processor as an always-on Railway service (operator,
# 15/12/2026: "tem que ficar processando direto, quem vai baixar o game não vai
# querer esperar ou colocar chaves de ambiente").
#
#   tools/deploy_processor.sh            assemble the context and deploy it
#   tools/deploy_processor.sh context D  only assemble it in the empty folder D
#
# Needs godot, uv (Python 3.12), xvfb-run on Linux and a logged-in `railway`
# whose web/ folder is linked to the project. The service reads SUPABASE_URL and
# SUPABASE_SECRET_KEY, set once on Railway; no key is in the image or the game.
# Run it again when processor/, native/openmat_face or the head mesh changes.
# First time only (done 15/12/2026; railway.json does not set the region):
#   railway add --service openmat-processor --variables 'SUPABASE_URL=${{openmat-web.SUPABASE_URL}}' \
#     --variables 'SUPABASE_SECRET_KEY=${{openmat-web.SUPABASE_SECRET_KEY}}'
#   railway scale --service openmat-processor us-east=1 ams=0
# `railway logs --service openmat-processor` then shows the rehearsal and "queue reached".
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd -P)
SERVICE=${OPENMAT_PROCESSOR_SERVICE:-openmat-processor}
PYTHON="$ROOT/.venv-face/bin/python"
MODELS="$ROOT/processor/models"
SKIN="$ROOT/godot/assets/humans/textures/skin_young_caucasian_male.png"

fail() {
    echo "deploy_processor: $*" >&2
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

prepare_inputs() {
    [ -x "$PYTHON" ] || uv venv --python 3.12 "$ROOT/.venv-face"
    VIRTUAL_ENV="$ROOT/.venv-face" uv pip install --quiet -r "$ROOT/processor/requirements.txt"
    "$PYTHON" "$ROOT/processor/fetch_models.py"
    godot --headless --path "$ROOT/godot" -s tools/export_face_mesh.gd -- "$MODELS/mesh"
    render -s tools/render_scan_views.gd -- "$MODELS/front" targets
    "$PYTHON" "$ROOT/processor/anchors.py" "$MODELS/mesh" "$MODELS/front/0000.png"
}

assemble() {
    # assemble <empty folder>: the Docker build context. The sample photos are
    # renders of the neutral head, never a person's.
    [ -z "$(ls -A "$1")" ] || fail "'$1' is not empty; expected an empty folder for the build context."
    for needed in "$MODELS/mesh/anchors.npz" "$MODELS/mesh/eyes.png" "$MODELS/eos/sfm_shape_3448.bin" \
        "$MODELS/front/0020.png" "$ROOT/web/ui/vendor/face_landmarker.task"; do
        [ -s "$needed" ] || fail "$needed is missing; run tools/deploy_processor.sh without arguments, which prepares it."
    done
    mkdir -p "$1/processor/models" "$1/web/ui/vendor" "$1/native/openmat_face" "$1/sample"
    cp "$ROOT"/processor/*.py "$ROOT/processor/requirements.txt" "$1/processor/"
    cp -R "$MODELS/eos" "$MODELS/mesh" "$1/processor/models/"
    cp "$ROOT/web/ui/vendor/face_landmarker.task" "$1/web/ui/vendor/"
    (cd "$ROOT/native/openmat_face" && cp -R Cargo.toml Cargo.lock pyproject.toml src "$1/native/openmat_face/")
    cp "$SKIN" "$1/skin.png"
    cp "$ROOT/processor/Dockerfile" "$1/Dockerfile"
    "$PYTHON" -c '
import pathlib, sys
from PIL import Image
for path in pathlib.Path(sys.argv[1]).glob("*.png"):
    Image.open(path).convert("RGB").resize((1080, 1440)).save(f"{sys.argv[2]}/{int(path.stem):02d}.jpg", quality=92)
' "$MODELS/front" "$1/sample"
    cat >"$1/railway.json" <<'JSON'
{
  "$schema": "https://railway.com/railway.schema.json",
  "build": {"builder": "DOCKERFILE", "dockerfilePath": "Dockerfile"},
  "deploy": {"restartPolicyType": "ALWAYS", "sleepApplication": false}
}
JSON
}

project_id() {
    (cd "$ROOT/web" && railway status --json) | python3 -c 'import json, sys; print(json.load(sys.stdin)["id"])'
}

main() {
    if [ "${1:-}" = "context" ]; then
        [ -d "${2:-}" ] || fail "usage: tools/deploy_processor.sh context <empty folder>, got '${2:-}'."
        assemble "$(cd "$2" && pwd -P)"
        return
    fi
    project=$(project_id) || fail "web/ is not linked to a Railway project; run 'railway link' there."
    prepare_inputs
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT
    assemble "$work"
    (cd "$work" && railway up --ci --project "$project" --environment production --service "$SERVICE")
    echo "Processor deployed to $SERVICE; its mesh must be the web service's MESH_VERSION:"
    sed -n 's/.*"mesh_version": *"\([^"]*\)".*/  \1/p' "$MODELS/mesh/mesh.json"
}

main "$@"

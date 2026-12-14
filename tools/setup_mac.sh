#!/bin/sh
# Prepare a Mac (Apple Silicon, M4 or later) to run and test Open Mat.
#
# 1. Clones the repository, or brings an existing clone up to date
#    (git pull --ff-only).
# 2. Uses a Godot of the version pinned in godot/ENGINE_VERSION already on
#    the Mac (the `godot` command, ~/Applications, /Applications, Homebrew);
#    downloads it into ~/Applications only when none is found, checking the
#    official SHA-512.
# 3. Puts a `godot` command in ~/.local/bin (./tools/test expects it).
# 4. Fetches the official soundtrack with spotDL when local tracks are absent
#    (once: tracks spotDL cannot find are reported, not retried).
# 5. Imports the project once (builds godot/.godot/).
# 6. Face Scan (macOS 15 or later): installs go, node and uv with Homebrew when
#    missing, prepares Python 3.12, the processor (EOS), the capture page and
#    the head mesh, starts a local server in the background, writes its address
#    to godot/account_server.cfg and opens the editor. Accounts and database are
#    in memory: nothing is published, and they are gone when it stops
#    (`setup_mac.sh stop`, or a restart of the Mac). In the game: My Fighter ->
#    Physical appearance -> Face scan.
#
# Example, on a fresh Mac (the repository is private: `gh auth login` first):
#   gh repo clone rodrigobsimon2/open-mat ~/open-mat && ~/open-mat/tools/setup_mac.sh
# Later updates: run it again; it pulls, reimports and opens (no download).
# Published service: with ~/.openmat.env (chmod 600) holding
#   OPENMAT_SERVER=https://<the Railway domain>
#   SUPABASE_URL=https://<project>.supabase.co
#   SUPABASE_SECRET_KEY=<the processor's secret key>
# step 6 runs the processor (processor/worker.py) on this Mac instead of the
# local test server, and the game talks to the published address.
# Options (environment): OPEN_MAT_REPO (owner/name), OPEN_MAT_DIR (clone
# folder, default ~/open-mat), NO_EDITOR=1 (do not open the editor),
# PLAY=1 (start the game instead of the editor), NO_PULL=1 (keep the clone as is),
# NO_FACE_SCAN=1 (skip step 6).
set -eu

OPEN_MAT_REPO="${OPEN_MAT_REPO:-rodrigobsimon2/open-mat}"
OPEN_MAT_DIR="${OPEN_MAT_DIR:-$HOME/open-mat}"
GODOT_VERSION="4.7.2"
GODOT_ZIP="Godot_v${GODOT_VERSION}-stable_macos.universal.zip"
GODOT_URL="https://github.com/godotengine/godot/releases/download/${GODOT_VERSION}-stable/${GODOT_ZIP}"
# From the release's SHA512-SUMS.txt (checked 06/12/2026).
GODOT_SHA512="38aa16e5bba2083941fc5b3e54be0089bd4cc35e32415f5b9fd9a8a6a7b9818255d44532ea8ef94b5aef56c4b407c2d634fa4f657e4ebe681ebbf59b7bac69ca"
GODOT_APP="$HOME/Applications/Godot_${GODOT_VERSION}.app"
GODOT_BIN="$GODOT_APP/Contents/MacOS/Godot"
BIN_DIR="$HOME/.local/bin"
# Plain HTTP for the game on this Mac: Godot refuses the self-signed certificate
# the phone accepts.
GAME_SERVER="127.0.0.1:8765"
PUBLISHED_ENV="${OPENMAT_ENV_FILE:-$HOME/.openmat.env}"
BASE_SKIN="godot/assets/humans/textures/skin_young_caucasian_male.png"

fail() {
    echo "setup_mac: $1" >&2
    exit 1
}

check_platform() {
    [ "$(uname -s)" = "Darwin" ] || fail "this script is for macOS; got $(uname -s)."
    command -v git >/dev/null 2>&1 || fail "git not found; run 'xcode-select --install' first."
}

repo_root() {
    # The clone this script lives in, or a fresh clone at OPEN_MAT_DIR.
    here=$(cd "$(dirname "$0")" 2>/dev/null && git rev-parse --show-toplevel 2>/dev/null || true)
    if [ -n "$here" ] && [ -f "$here/godot/ENGINE_VERSION" ]; then
        update_clone "$here"
        echo "$here"
        return
    fi
    if [ -d "$OPEN_MAT_DIR/.git" ]; then
        update_clone "$OPEN_MAT_DIR"
    fi
    if [ ! -d "$OPEN_MAT_DIR/.git" ]; then
        echo "Cloning $OPEN_MAT_REPO into $OPEN_MAT_DIR" >&2
        if command -v gh >/dev/null 2>&1; then
            gh repo clone "$OPEN_MAT_REPO" "$OPEN_MAT_DIR" >&2
        else
            git clone "https://github.com/$OPEN_MAT_REPO.git" "$OPEN_MAT_DIR" >&2
        fi
    fi
    echo "$OPEN_MAT_DIR"
}

update_clone() {
    [ "${NO_PULL:-0}" = "1" ] && return
    echo "Updating $1" >&2
    git -C "$1" pull --ff-only >&2 || echo "setup_mac: git pull failed; keeping the clone as it is." >&2
}

check_pinned_version() {
    pinned=$(cat "$1/godot/ENGINE_VERSION")
    case "$pinned" in
        "$GODOT_VERSION".*) ;;
        *) fail "godot/ENGINE_VERSION is '$pinned' but this script installs $GODOT_VERSION; update GODOT_VERSION and GODOT_SHA512." ;;
    esac
}

is_pinned_godot() {
    # True when $1 runs and reports the pinned version (4.7.2.stable...).
    [ -x "$1" ] || return 1
    case "$("$1" --version 2>/dev/null)" in
        "$GODOT_VERSION".stable*) return 0 ;;
    esac
    return 1
}

find_godot() {
    # A Godot of the pinned version already on this Mac, or nothing.
    for candidate in \
        "$GODOT_BIN" \
        "$(command -v godot 2>/dev/null || true)" \
        "$HOME"/Applications/Godot*.app/Contents/MacOS/Godot \
        /Applications/Godot*.app/Contents/MacOS/Godot \
        /opt/homebrew/bin/godot; do
        if [ -n "$candidate" ] && is_pinned_godot "$candidate"; then
            echo "$candidate"
            return
        fi
    done
}

install_godot() {
    found=$(find_godot)
    if [ -n "$found" ]; then
        GODOT_BIN=$(cd "$(dirname "$found")" && pwd -P)/$(basename "$found")
        echo "Godot $GODOT_VERSION already installed: $GODOT_BIN"
        return
    fi
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT HUP INT TERM
    echo "Downloading $GODOT_ZIP"
    curl -fL --progress-bar -o "$work/$GODOT_ZIP" "$GODOT_URL"
    actual=$(shasum -a 512 "$work/$GODOT_ZIP" | cut -d' ' -f1)
    [ "$actual" = "$GODOT_SHA512" ] || fail "SHA-512 mismatch for $GODOT_ZIP: got $actual, expected $GODOT_SHA512."
    ditto -x -k "$work/$GODOT_ZIP" "$work/unzipped"
    mkdir -p "$HOME/Applications"
    mv "$work/unzipped/Godot.app" "$GODOT_APP"
    echo "Installed $GODOT_APP"
}

link_command() {
    mkdir -p "$BIN_DIR"
    # Keep a `godot` that already resolves to this binary (e.g. Homebrew's).
    if [ "$(command -v godot 2>/dev/null || true)" != "$GODOT_BIN" ]; then
        ln -sf "$GODOT_BIN" "$BIN_DIR/godot"
    fi
    case ":$PATH:" in
        *":$BIN_DIR:"*) ;;
        *) echo "Add $BIN_DIR to PATH (e.g. echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.zshrc)." ;;
    esac
}

has_tracks() {
    for track in "$1"/*.[mM][pP]3 "$1"/*.[oO][gG][gG] "$1"/*.[wW][aA][vV]; do
        [ -f "$track" ] && [ -s "$track" ] && return 0
    done
    return 1
}

install_spotdl() (
    mkdir -p "$BIN_DIR"
    binary=$(mktemp "$BIN_DIR/.spotdl.XXXXXX")
    trap 'rm -f "$binary"' EXIT
    curl -fL --retry 3 -o "$binary" \
        https://github.com/spotDL/spotify-downloader/releases/download/v4.6.0/spotdl-4.6.0-darwin
    digest=$(shasum -a 256 "$binary" | cut -d' ' -f1)
    [ "$digest" = "957bb335e773ab67fc7a65574b0465ad828849944025a84cdfc9466a4336e3bb" ] \
        || fail "SHA-256 mismatch for spotDL 4.6.0."
    chmod 755 "$binary"
    mv "$binary" "$BIN_DIR/spotdl"
)

setup_soundtrack() (
    cd "$1/godot/assets/music/tracks"
    if [ ! -f .spotdl-pending ] && has_tracks .; then
        echo "Using local soundtrack."
        return
    fi
    PATH="$BIN_DIR:/opt/homebrew/bin:$PATH"
    export PATH
    command -v spotdl >/dev/null 2>&1 || install_spotdl
    command -v ffmpeg >/dev/null 2>&1 || spotdl --download-ffmpeg
    : > .spotdl-pending
    : > .spotdl-errors
    spotdl download 'https://open.spotify.com/playlist/5AjcuSRKzGv6MCJuztRXSw' \
        --format mp3 --output '{artists} - {title}.{output-ext}' --overwrite skip --save-errors .spotdl-errors
    # A track spotDL cannot find stays missing on every retry: report it once
    # and keep what came down, so later runs neither download again nor stop
    # before the import (operator 07/12/2026: "está rebaixando as músicas sempre").
    if [ -s .spotdl-errors ]; then
        echo "setup_mac: $(wc -l < .spotdl-errors | tr -d ' ') track(s) not found; listed in godot/assets/music/tracks/.spotdl-errors." >&2
    fi
    has_tracks . || fail "no soundtrack track downloaded; rerun setup to retry."
    rm -f .spotdl-pending
)

import_project() {
    echo "Importing the project (only new or changed files after the first run)"
    "$GODOT_BIN" --headless --path "$1/godot" --editor --import >/dev/null 2>&1 \
        || fail "import failed; run '$GODOT_BIN --headless --path $1/godot --editor --import' to see why."
    echo "Ready: $("$GODOT_BIN" --version). Run the game with: godot --path $1/godot"
}

open_project() {
    if [ "${PLAY:-0}" = "1" ]; then
        "$GODOT_BIN" --path "$1/godot" >/dev/null 2>&1 &
    elif [ "${NO_EDITOR:-0}" != "1" ]; then
        "$GODOT_BIN" --path "$1/godot" --editor >/dev/null 2>&1 &
    fi
}

install_tools() {
    missing=""
    for tool in go node uv; do
        command -v "$tool" >/dev/null 2>&1 || missing="$missing $tool"
    done
    [ -z "$missing" ] && return 0
    command -v brew >/dev/null 2>&1 || { echo "setup_mac: instale o Homebrew (https://brew.sh) para o Face Scan; faltam:$missing." >&2; return 1; }
    # shellcheck disable=SC2086
    brew install $missing
}

prepare_face_scan() (
    # A subshell: any failure here leaves the game setup untouched.
    set -e
    root="$1"
    venv="$root/.venv-face"
    work="$root/processor/models"
    install_tools
    cd "$root"
    [ -x "$venv/bin/python" ] || uv venv --python 3.12 "$venv"
    VIRTUAL_ENV="$venv" uv pip install -r processor/requirements.txt
    "$venv/bin/python" processor/fetch_models.py
    is_published || (cd web/ui && npm ci && npm run build)
    "$GODOT_BIN" --headless --path godot -s tools/export_face_mesh.gd -- "$work/mesh"
    # The front view of the neutral head needs a real renderer: a window opens for a few seconds.
    "$GODOT_BIN" --path godot -s tools/render_scan_views.gd -- "$work/front" targets
    "$venv/bin/python" processor/anchors.py "$work/mesh" "$work/front/0000.png"
)

stop_face_scan() {
    # Only the server this script started (its pid file).
    pid_file="$1/processor/models/demo.pid"
    [ -f "$pid_file" ] || return 0
    pid=$(cat "$pid_file")
    case "$(ps -p "$pid" -o command= 2>/dev/null)" in
        *openmat*demo* | *worker.py*) kill "$pid" ;;
    esac
    rm -f "$pid_file"
}

serve_face_scan() {
    # In the background, so this terminal is free again.
    work="$1/processor/models"
    (cd "$1/web" && go build -o "$work/openmat" ./cmd/openmat) || return 1
    stop_face_scan "$1"
    (cd "$1/web" && { nohup "$work/openmat" demo -game "$GAME_SERVER" -certs "$work/certs" \
        -mesh "$work/mesh" -python "$1/.venv-face/bin/python" >"$work/demo.log" 2>&1 &
        echo $! >"$work/demo.pid"; })
    write_server "$1" "http://$GAME_SERVER"
    printf '%s\n' "" \
        "Face Scan pronto. O servidor de teste ficou rodando em segundo plano." \
        "  1. No jogo: MY FIGHTER -> APARÊNCIA FÍSICA -> FACE SCAN -> VINCULAR O CELULAR." \
        "  2. Aponte a câmera do celular (mesma rede Wi-Fi) para o QR na tela do jogo." \
        "     No aviso do certificado: Mostrar detalhes -> visitar este site." \
        "  3. A página mostra o código. Depois, ESCANEAR COM O CELULAR." \
        "Parar o servidor: $1/tools/setup_mac.sh stop" \
        "Registro:         $work/demo.log"
}

published_setting() {
    # The value of NAME= in the file, without quotes; the file is never executed.
    sed -n "s/^$1=//p" "$PUBLISHED_ENV" 2>/dev/null | tail -n 1 | tr -d "\"'\r"
}

is_published() {
    [ -n "$(published_setting OPENMAT_SERVER)" ]
}

write_server() {
    printf '[account]\nserver="%s"\n' "$2" >"$1/godot/account_server.cfg"
}

run_worker() {
    # The published service: only the processor runs here.
    work="$1/processor/models"
    server=$(published_setting OPENMAT_SERVER)
    url=$(published_setting SUPABASE_URL)
    key=$(published_setting SUPABASE_SECRET_KEY)
    case "$server" in
        https://*) ;;
        *) echo "setup_mac: OPENMAT_SERVER in $PUBLISHED_ENV is '$server', expected https://..." >&2; return 1 ;;
    esac
    [ -n "$url" ] && [ -n "$key" ] || { echo "setup_mac: $PUBLISHED_ENV needs SUPABASE_URL and SUPABASE_SECRET_KEY." >&2; return 1; }
    stop_face_scan "$1"
    (cd "$1/processor" && {
        SUPABASE_URL="$url" SUPABASE_SECRET_KEY="$key" nohup "$1/.venv-face/bin/python" worker.py \
            "$work/mesh" "$1/$BASE_SKIN" >"$work/demo.log" 2>&1 &
        echo $! >"$work/demo.pid"
    })
    write_server "$1" "$server"
    printf '%s\n' "" \
        "Face Scan pronto, usando $server. O processador ficou rodando neste Mac." \
        "Versão da malha (MESH_VERSION no Railway): $(sed -n 's/.*"mesh_version": *"\([^"]*\)".*/\1/p' "$work/mesh/mesh.json")" \
        "No jogo: MY FIGHTER -> APARÊNCIA FÍSICA -> FACE SCAN." \
        "Parar o processador: $1/tools/setup_mac.sh stop" \
        "Registro:            $work/demo.log"
}

main() {
    check_platform
    if [ "${1:-}" = "stop" ]; then
        stop_face_scan "$(cd "$(dirname "$0")/.." && pwd -P)"
        return
    fi
    root=$(repo_root)
    check_pinned_version "$root"
    install_godot
    link_command
    # The import registers new classes (class_name); music never blocks it.
    setup_soundtrack "$root" || echo "setup_mac: continuing without the soundtrack." >&2
    import_project "$root"
    face_scan=0
    if [ "${NO_FACE_SCAN:-0}" != "1" ]; then
        if prepare_face_scan "$root"; then
            face_scan=1
            start=serve_face_scan
            if is_published; then start=run_worker; fi
            "$start" "$root" || { face_scan=0; echo "setup_mac: Face Scan did not start." >&2; }
        else
            echo "setup_mac: continuing without Face Scan." >&2
        fi
    fi
    # Without the server, the game must not offer a scan that cannot work.
    [ "$face_scan" = "1" ] || rm -f "$root/godot/account_server.cfg"
    open_project "$root"
}

main "$@"

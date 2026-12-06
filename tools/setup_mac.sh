#!/bin/sh
# Prepare a Mac (Apple Silicon, M4 or later) to run and test Open Mat.
#
# 1. Clones the repository (skipped when run from inside a clone).
# 2. Installs the Godot version pinned in godot/ENGINE_VERSION into
#    ~/Applications, checking the official SHA-512.
# 3. Puts a `godot` command in ~/.local/bin (./tools/test expects it).
# 4. Imports the project once (builds godot/.godot/) and opens the editor.
#
# Example, on a fresh Mac (the repository is private: `gh auth login` first):
#   gh repo clone rodrigobsimon2/open-mat ~/open-mat && ~/open-mat/tools/setup_mac.sh
# Later updates: `git -C ~/open-mat pull`, then reopen the editor.
# Options (environment): OPEN_MAT_REPO (owner/name), OPEN_MAT_DIR (clone
# folder, default ~/open-mat), NO_EDITOR=1 (do not open the editor).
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
        echo "$here"
        return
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

check_pinned_version() {
    pinned=$(cat "$1/godot/ENGINE_VERSION")
    case "$pinned" in
        "$GODOT_VERSION".*) ;;
        *) fail "godot/ENGINE_VERSION is '$pinned' but this script installs $GODOT_VERSION; update GODOT_VERSION and GODOT_SHA512." ;;
    esac
}

install_godot() {
    if [ -x "$GODOT_BIN" ]; then
        echo "Godot $GODOT_VERSION already in $GODOT_APP"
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
    ln -sf "$GODOT_BIN" "$BIN_DIR/godot"
    case ":$PATH:" in
        *":$BIN_DIR:"*) ;;
        *) echo "Add $BIN_DIR to PATH (e.g. echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.zshrc)." ;;
    esac
}

import_and_open() {
    root="$1"
    echo "Importing the project (first run takes a while)"
    "$GODOT_BIN" --headless --path "$root/godot" --editor --import >/dev/null 2>&1 \
        || fail "import failed; run '$GODOT_BIN --headless --path $root/godot --editor --import' to see why."
    echo "Ready: $("$GODOT_BIN" --version). Run the game with: godot --path $root/godot"
    if [ "${NO_EDITOR:-0}" != "1" ]; then
        open -a "$GODOT_APP" --args --path "$root/godot" --editor
    fi
}

main() {
    check_platform
    root=$(repo_root)
    check_pinned_version "$root"
    install_godot
    link_command
    import_and_open "$root"
}

main "$@"

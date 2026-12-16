#!/bin/sh
# Export Open Mat for macOS (Apple Silicon) and Windows from Linux, with the
# published Face Scan address built in (operator, 14/12/2026: "publicar um
# executável do game que já tenha isso embutido nele"; "gere um pra windows
# também"). .github/workflows/release.yml runs it; it also runs on any Linux
# x86_64 machine.
#
#   tools/export_game.sh <project copy> <output dir> [server url]
#
# The project copy is changed: ETC2/ASTC import is switched on in its
# project.godot (the macOS export refuses to run without it, and the editor
# ignores override.cfg), the version goes into export_presets.cfg and
# account_server.cfg is written. Pass a
# throwaway checkout or a copy, never the clone you work in.
# Output: <output dir>/OpenMat-macos.zip (an ad-hoc signed universal .app, not
# notarized), <output dir>/OpenMat-windows.zip (OpenMat.exe + OpenMat.pck) and
# <output dir>/VERSION. For the game's updater (godot/updates), also the two packs on
# their own, OpenMat-macos.pck and OpenMat-windows.pck, and update.json with their size
# and SHA-256. SHA256SUMS.txt lists every published file and what is inside the
# Windows zip, for `sha256sum -c` and for the page. OPENMAT_UPDATE_KEY is what the game shows the server to ask for them;
# without it the build never updates itself. The version is config/version in project.godot; the
# build number is OPEN_MAT_BUILD (the workflow's run number; 0 by default).
# Downloads (official GitHub release, SHA-512 pinned below) go to
# ${OPEN_MAT_EXPORT_CACHE:-~/.cache/open-mat-export}. GODOT selects the editor
# binary; without a 4.7.2 one it is downloaded there.
set -eu

GODOT_VERSION="4.7.2"
RELEASE_URL="https://github.com/godotengine/godot/releases/download/${GODOT_VERSION}-stable"
EDITOR_ZIP="Godot_v${GODOT_VERSION}-stable_linux.x86_64.zip"
TEMPLATES_TPZ="Godot_v${GODOT_VERSION}-stable_export_templates.tpz"
# From the release's SHA512-SUMS.txt (checked 14/12/2026).
EDITOR_SHA512="9aa00f7a605200940bce3027a567b782f49bd8e940dd06ae9e987bd65aee1b1467edd56ed84fcdcbdd44354bf613bdbb4e5d2913e925850368e150c59ed54c65"
TEMPLATES_SHA512="ca4d71c4d7b81dfc15d1a98baa07534aa95b03fdda78a0075b06672e1648d2e5f40980c9adc28d23e1b92e732ee7bf3461997aa804af74ec2fcd7a93ccb84079"
TEMPLATE_DIR="$HOME/.local/share/godot/export_templates/${GODOT_VERSION}.stable"
# Only what the two presets use: the whole set is 1.3 GB.
TEMPLATE_FILES="macos.zip windows_release_x86_64.exe version.txt"
TOOLS=$(cd "$(dirname "$0")" && pwd -P)
CACHE="${OPEN_MAT_EXPORT_CACHE:-$HOME/.cache/open-mat-export}"
# Room for the pack the editor writes in /tmp before moving it out.
TEMP_NEEDED_KB=$((2 * 1024 * 1024))

fail() {
    echo "export_game: $1" >&2
    exit 1
}

download() {
    # download <file name> <sha512>: into $CACHE, checked.
    [ -f "$CACHE/$1" ] || curl -fL --retry 3 --progress-bar -o "$CACHE/$1.part" "$RELEASE_URL/$1"
    [ -f "$CACHE/$1.part" ] && mv "$CACHE/$1.part" "$CACHE/$1"
    actual=$(sha512sum "$CACHE/$1" | cut -d' ' -f1)
    [ "$actual" = "$2" ] || { rm -f "$CACHE/$1"; fail "SHA-512 mismatch for $1: got $actual, expected $2."; }
}

is_pinned_godot() {
    case "$("$1" --version 2>/dev/null)" in
        "$GODOT_VERSION".stable*) return 0 ;;
    esac
    return 1
}

find_godot() {
    # Prints the editor binary to use, downloading the pinned one if needed.
    for candidate in "${GODOT:-}" "$(command -v godot 2>/dev/null || true)" "$CACHE/godot/Godot_v${GODOT_VERSION}-stable_linux.x86_64"; do
        if [ -n "$candidate" ] && is_pinned_godot "$candidate"; then
            echo "$candidate"
            return
        fi
    done
    download "$EDITOR_ZIP" "$EDITOR_SHA512" >&2
    unzip -o -q "$CACHE/$EDITOR_ZIP" -d "$CACHE/godot"
    echo "$CACHE/godot/Godot_v${GODOT_VERSION}-stable_linux.x86_64"
}

install_templates() {
    missing=""
    for file in $TEMPLATE_FILES; do
        [ -f "$TEMPLATE_DIR/$file" ] || missing="$missing templates/$file"
    done
    [ -z "$missing" ] && return
    download "$TEMPLATES_TPZ" "$TEMPLATES_SHA512"
    mkdir -p "$TEMPLATE_DIR"
    # shellcheck disable=SC2086
    unzip -o -j -q "$CACHE/$TEMPLATES_TPZ" $missing -d "$TEMPLATE_DIR"
}

enable_etc2_astc() {
    # The [rendering] section holds the switch; a second run changes nothing.
    settings="$1/project.godot"
    grep -q '^textures/vram_compression/import_etc2_astc=true$' "$settings" && return
    grep -q '^\[rendering\]$' "$settings" || fail "$settings has no [rendering] section."
    sed -i '/^\[rendering\]$/a textures/vram_compression/import_etc2_astc=true' "$settings"
}

drop_diagnostics() {
    # The Debug Drawer is a diagnosis library no scene of the game uses. Left in,
    # it ships an unsigned third-party DLL beside the game, one more file for an
    # antivirus to doubt (operator, 15/12/2026: "o mais clean possivel"). The
    # extension list is written again by the import.
    rm -rf "$1/addons/debug_drawer"
    rm -f "$1/.godot/extension_list.cfg"
}

write_server() {
    # Same file and format as tools/setup_mac.sh (AccountConfig.LOCAL_PATH).
    case "$2" in
        https://*) printf '[account]\nserver="%s"\n' "$2" >"$1/account_server.cfg" ;;
        "") rm -f "$1/account_server.cfg" ;;
        *) fail "server must start with https://; got '$2'." ;;
    esac
    # write_server <project> <url> [update key] (Updater.SETTINGS)
    [ -z "$2" ] || [ -z "${3:-}" ] || printf '\n[updates]\nkey="%s"\n' "$3" >>"$1/account_server.cfg"
}

check_temp_space() {
    # The editor packs into /tmp, a path fixed in Godot (OS_Unix::get_temp_path
    # ignores TMPDIR); a small tmpfs fails mid-pack with ERR_FILE_CANT_WRITE. A
    # self-contained editor (._sc_ beside it) packs into editor_data/temp instead.
    [ -f "$(dirname "$1")/._sc_" ] && return
    free_kb=$(df -Pk /tmp | awk 'NR == 2 { print $4 }')
    [ "$free_kb" -ge "$TEMP_NEEDED_KB" ] \
        || fail "/tmp has $((free_kb / 1024)) MB free; the export needs $((TEMP_NEEDED_KB / 1024)) MB there."
}

export_preset() {
    # export_preset <godot> <project> <preset> <file>; the log is kept next to the build.
    log="$(dirname "$4").log"
    "$1" --headless --path "$2" --export-release "$3" "$4" >"$log" 2>&1 \
        || { tail -n 40 "$log" >&2; fail "export of '$3' failed; full log in $log."; }
    [ -s "$4" ] || fail "export of '$3' wrote no $4; log in $log."
}

project_version() {
    # The game's version, config/version in project.godot: three numbers ("0.1.0").
    version=$(sed -n 's/^config\/version="\(.*\)"$/\1/p' "$1/project.godot")
    echo "$version" | grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+$' \
        || fail "config/version in $1/project.godot is '$version'; expected three numbers like 0.1.0."
    echo "$version"
}

stamp_version() {
    # stamp_version <project> <version> <build>: the Mac's Info.plist takes the
    # version and the build; the Windows file properties take both as 0.1.0.42.
    echo "$3" | grep -Eq '^[0-9]+$' || fail "build number must be a whole number; got '$3'."
    sed -i -e "s/^application\/short_version=.*/application\/short_version=\"$2\"/" \
        -e "s/^application\/version=.*/application\/version=\"$3\"/" \
        -e "s/^application\/file_version=.*/application\/file_version=\"$2.$3\"/" \
        -e "s/^application\/product_version=.*/application\/product_version=\"$2.$3\"/" \
        "$1/export_presets.cfg"
    # The main menu reads open_mat/build, so two builds of 0.1.0 tell apart.
    if grep -q '^\[open_mat\]$' "$1/project.godot"; then
        sed -i "s/^build=.*/build=$3/" "$1/project.godot"
    else
        printf '\n[open_mat]\n\nbuild=%s\n' "$3" >>"$1/project.godot"
    fi
}

pack_entry() {
    # pack_entry <file>: {"file", "size", "sha256"} of update.json.
    printf '{"file": "%s", "size": %s, "sha256": "%s"}' "$(basename "$1")" \
        "$(wc -c <"$1" | tr -d ' ')" "$(sha256sum "$1" | cut -d' ' -f1)"
}

write_update() {
    # write_update <output dir> <version> <build>: the packs on their own and update.json.
    inside=$(unzip -Z1 "$1/OpenMat-macos.zip" | grep '/Contents/Resources/[^/]*\.pck$' || true)
    [ -n "$inside" ] || fail "OpenMat-macos.zip has no pack in Contents/Resources."
    unzip -p "$1/OpenMat-macos.zip" "$inside" >"$1/OpenMat-macos.pck"
    cp "$1/windows/OpenMat.pck" "$1/OpenMat-windows.pck"
    printf '{"version": "%s", "build": %s, "engine": "%s", "platforms": {"macos": %s, "windows": %s}}\n' \
        "$2" "$3" "$GODOT_VERSION" "$(pack_entry "$1/OpenMat-macos.pck")" "$(pack_entry "$1/OpenMat-windows.pck")" >"$1/update.json"
}

check_windows_files() {
    # check_windows_files <folder>: the game is its executable and its pack. A
    # third file is a library or a wrapper nobody asked for.
    extra=$(find "$1" -mindepth 1 ! -name OpenMat.exe ! -name OpenMat.pck)
    [ -z "$extra" ] || fail "the Windows build has unexpected files: $extra."
}

write_checksums() {
    # write_checksums <output dir>: SHA-256 of what is published, in the format
    # sha256sum -c reads. OpenMat.exe is inside the zip, where people run it.
    (
        cd "$1"
        sha256sum OpenMat-macos.zip OpenMat-windows.zip OpenMat-macos.pck OpenMat-windows.pck update.json
        cd windows
        sha256sum OpenMat.exe
    ) >"$1/SHA256SUMS.txt"
}

smoke_test() {
    # smoke_test <godot> <pck>: runs the exported pack headless for 600 frames
    # with its own user folder. No error is expected.
    home="$(dirname "$2")/../smoke"
    log="$(dirname "$2")/../smoke.log"
    rm -rf "$home"
    mkdir -p "$home"
    XDG_DATA_HOME="$home" XDG_CONFIG_HOME="$home" timeout 600 "$1" --headless --main-pack "$2" --quit-after 600 >"$log" 2>&1 \
        || fail "the exported pack did not run; log in $log."
    rm -rf "$home"
    if grep -E "SCRIPT ERROR|^ERROR" "$log" >&2; then
        fail "the exported pack reported errors; log in $log."
    fi
}

check_raw_files() {
    # check_raw_files <godot> <project> <pck>: the SVG icons and the songs are in the pack
    # and open. Up to 0.4.0 they were silently left out (addons/raw_files).
    list="$(dirname "$3")/../raw_files.txt"
    "$1" --headless --path "$2" -s res://tools/check_exported_pack.gd -- --list 2>/dev/null | sed -n 's/^raw //p' >"$list"
    "$1" --headless --main-pack "$3" -s "$2/tools/check_exported_pack.gd" -- "$list" >"$list.log" 2>&1 \
        || { tail -n 20 "$list.log" >&2; fail "files the game reads are missing from the pack; log in $list.log."; }
    echo "$(wc -l <"$list" | tr -d ' ') raw files are in the pack"
}

main() {
    [ $# -ge 2 ] || fail "usage: tools/export_game.sh <project copy> <output dir> [server url]"
    project=$(cd "$1" && pwd -P)
    [ -f "$project/export_presets.cfg" ] || fail "$project/export_presets.cfg not found; expected the godot/ folder."
    mkdir -p "$2" "$CACHE"
    out=$(cd "$2" && pwd -P)
    godot=$(find_godot)
    install_templates
    enable_etc2_astc "$project"
    drop_diagnostics "$project"
    write_server "$project" "${3:-${OPENMAT_SERVER:-}}" "${OPENMAT_UPDATE_KEY:-}"
    version=$(project_version "$project")
    stamp_version "$project" "$version" "${OPEN_MAT_BUILD:-0}"
    echo "$version" >"$out/VERSION"
    echo "Open Mat $version, build ${OPEN_MAT_BUILD:-0}"
    echo "Importing $project (ETC2/ASTC for the Mac; only new or changed files when .godot is cached)"
    "$godot" --headless --path "$project" --editor --import >"$out/import.log" 2>&1 \
        || { tail -n 40 "$out/import.log" >&2; fail "import failed; log in $out/import.log."; }
    rm -rf "$out/macos" "$out/windows" "$out/OpenMat-macos.zip" "$out/OpenMat-windows.zip"
    mkdir -p "$out/macos" "$out/windows"
    check_temp_space "$godot"
    echo "Exporting macOS"
    export_preset "$godot" "$project" "macOS" "$out/macos/OpenMat-macos.zip"
    mv "$out/macos/OpenMat-macos.zip" "$out/OpenMat-macos.zip"
    echo "Exporting Windows"
    export_preset "$godot" "$project" "Windows Desktop" "$out/windows/OpenMat.exe"
    check_windows_files "$out/windows"
    python3 "$TOOLS/pe_checksum.py" "$out/windows/OpenMat.exe" || fail "could not write the checksum of OpenMat.exe."
    echo "Running the exported pack headless"
    smoke_test "$godot" "$out/windows/OpenMat.pck"
    check_raw_files "$godot" "$project" "$(cd "$out/windows" && pwd -P)/OpenMat.pck"
    (cd "$out/windows" && zip -q -r "$out/OpenMat-windows.zip" .)
    write_update "$out" "$version" "${OPEN_MAT_BUILD:-0}"
    write_checksums "$out"
    ls -l "$out"/OpenMat-*
}

main "$@"

#!/bin/sh
# Publish the download page (site/) to the public repository that serves it on
# GitHub Pages (operator, 14/12/2026: "repo público só da página"). Only the
# page's own files go there, never the game, its assets or this repository's
# history; the commits carry GitHub's noreply address, never the local email.
#
#   tools/publish_site.sh
#
# OPEN_MAT_SITE_REMOTE replaces the public repository (tests use a local one).
# The page is served at https://rodrigobsimon2.github.io/open-mat-site/.
set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd -P)
REMOTE=${OPEN_MAT_SITE_REMOTE:-https://github.com/rodrigobsimon2/open-mat-site.git}
AUTHOR_NAME="Open Mat"
AUTHOR_EMAIL="161972380+rodrigobsimon2@users.noreply.github.com"
SITE_FILES="index.html style.css tokens.css base.css fonts"

fail() {
    echo "publish_site: $*" >&2
    exit 1
}

check_version() {
    # The page must show the game's version (config/version in project.godot).
    version=$(sed -n 's/^config\/version="\(.*\)"$/\1/p' "$ROOT/godot/project.godot")
    grep -q "Versão $version" "$ROOT/site/index.html" \
        || fail "site/index.html does not show 'Versão $version' (config/version in godot/project.godot)."
}

copy_page() {
    # copy_page <clone>: the clone ends with exactly the page, a .nojekyll and a README.
    find "$1" -mindepth 1 -maxdepth 1 ! -name .git -exec rm -rf {} +
    for name in $SITE_FILES; do
        [ -e "$ROOT/site/$name" ] || fail "site/$name not found; expected the page's files in site/."
        cp -R "$ROOT/site/$name" "$1/"
    done
    : >"$1/.nojekyll"
    cat >"$1/README.md" <<'EOF'
# Open Mat: página de download

**Projeto pessoal, educacional e sem fins lucrativos.** O Open Mat não é
vendido nem monetizado e não tem relação com nenhuma organização, evento ou
marca citada no jogo.

Este repositório guarda só a página de download servida pelo GitHub Pages. Os
arquivos do jogo ficam num repositório privado, e só baixa quem tem acesso a
ele. Fontes Barlow Condensed e Inter sob a licença SIL OFL (`fonts/`).
EOF
}

main() {
    check_version
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT
    git clone --quiet --depth 1 "$REMOTE" "$work/site" 2>/dev/null \
        || fail "could not clone $REMOTE; create the public repository first."
    copy_page "$work/site"
    git -C "$work/site" add -A
    if git -C "$work/site" diff --cached --quiet; then
        echo "The published page is already current."
        return
    fi
    source_commit=$(git -C "$ROOT" rev-parse --short HEAD)
    git -C "$work/site" -c user.name="$AUTHOR_NAME" -c user.email="$AUTHOR_EMAIL" \
        commit --quiet -m "Página de download (open-mat $source_commit)"
    git -C "$work/site" push --quiet origin HEAD:main
    echo "Published site/ to $REMOTE"
}

main "$@"

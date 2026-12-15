#!/bin/sh
# Bring the two Face Scan services next to the game, each from its own private
# repository (operator, 15/12/2026): web/ (open-mat-web, the pages, the API and the
# database) and processor/ (open-mat-processor). Git ignores both folders here.
# Only someone with access to those repositories needs them: the game runs without.
#
#   tools/services.sh            clones or updates both
#
# SERVICES_REMOTE replaces https://github.com/rodrigobsimon2 (the tests use a local one).
set -eu

ROOT=${SERVICES_ROOT:-$(cd "$(dirname "$0")/.." && pwd -P)}
REMOTE=${SERVICES_REMOTE:-https://github.com/rodrigobsimon2}

bring() {
    # bring <folder> <repository>: a folder left by an older version of this
    # repository (models, node_modules) becomes the clone, keeping what git ignores.
    if [ ! -d "$ROOT/$1/.git" ]; then
        echo "Cloning $2 into $1/"
        mkdir -p "$ROOT/$1"
        git -C "$ROOT/$1" init --quiet -b main
        git -C "$ROOT/$1" remote add origin "$REMOTE/$2.git"
        git -C "$ROOT/$1" fetch --quiet origin main || {
            rm -rf "$ROOT/$1/.git"
            echo "services: could not read $REMOTE/$2.git; log in with 'gh auth login' and an account that has access." >&2
            exit 1
        }
        git -C "$ROOT/$1" checkout --quiet --force -B main --track origin/main
        return
    fi
    git -C "$ROOT/$1" pull --quiet --ff-only || echo "services: $1/ was not updated; it has changes of its own." >&2
}

bring web open-mat-web
bring processor open-mat-processor

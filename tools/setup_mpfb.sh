#!/bin/sh
# Install MPFB (MakeHuman Plugin For Blender) and the CC0 MakeHuman assets in
# an isolated Blender profile, for tools/blender/build_human_base.py.
#
# Operator 09/12/2026: every human of the game starts from one MakeHuman/MPFB
# base mesh with morphs. MPFB's code is GPL-3 and stays outside the
# repository; its assets and what it exports are CC0. Nothing touches the
# user's normal Blender profile: run Blender with
#   BLENDER_USER_RESOURCES="$MPFB_HOME/user" ~/tools/blender/blender ...
#
# 1. Downloads the MPFB 2.0.18 source (GitHub release) and the asset packs,
#    checking each SHA-256 (taken 09/12/2026).
# 2. Packs the extension and installs it into $MPFB_HOME/user.
# 3. Unpacks the assets and the strand grooms into the extension's user data folder.
# Run again: finished steps are skipped. Options: MPFB_HOME (default ~/tools/mpfb).
set -eu

MPFB_HOME="${MPFB_HOME:-$HOME/tools/mpfb}"
BLENDER="${BLENDER:-$HOME/tools/blender/blender}"
MPFB_TAG="v2.0.18"
MPFB_SHA256="7f4c8e6c2b923df8a60d199bacfdb6b852e64a8a1cfa36bca5ec383167c73f45"
ASSETS="https://files.makehumancommunity.org/asset_packs"
# name, SHA-256: system assets (body parts, hair, clothes, skins); skins01
# (natural female skins); skins02 (natural male skins).
PACKS="makehuman_system_assets:b542127a8e25547c7c29c19f2d1d2adb9a664c80396ecd694095dbc8028a0107
skins01:7495ab99287053bd19ff1636114e64b608994d9f7437fea6cc75ea387f96dba9
skins02:1613f1ef3afca53094511d26620ed7cf1d2dedc29ed3d384d60bdebe250698ae"
# The strand grooms of the hair editor (Tomas Klecer, MakeHuman core asset, CC0), for
# tools/blender/human_strands.py; SHA-256 taken 15/12/2026.
HAIR_PACK="https://files.makehumancommunity.org/functional/haireditor.zip"
HAIR_SHA256="e47ade8e58e31c12c1331fe96801059cb1bf0178f064b9bd4a63f343bcecbe72"

fetch() {  # url, file, sha256
    if [ ! -f "$2" ]; then
        curl -fL --retry 3 -o "$2.part" "$1"
        mv "$2.part" "$2"
    fi
    echo "$3  $2" | sha256sum -c - >/dev/null || {
        echo "SHA-256 inválido em $2; esperado $3" >&2
        exit 1
    }
}

mkdir -p "$MPFB_HOME/assets" "$MPFB_HOME/src" "$MPFB_HOME/user"
tarball="$MPFB_HOME/mpfb2-${MPFB_TAG#v}.tar.gz"
fetch "https://github.com/makehumancommunity/mpfb2/archive/refs/tags/$MPFB_TAG.tar.gz" "$tarball" "$MPFB_SHA256"
source_dir="$MPFB_HOME/src/mpfb2-${MPFB_TAG#v}"
[ -d "$source_dir" ] || tar xzf "$tarball" -C "$MPFB_HOME/src"
zip_file="$MPFB_HOME/mpfb-${MPFB_TAG#v}.zip"
if [ ! -f "$zip_file" ]; then
    (cd "$source_dir/src" && zip -qr "$zip_file" mpfb -x '*/__pycache__/*')
fi
export BLENDER_USER_RESOURCES="$MPFB_HOME/user"
data="$MPFB_HOME/user/extensions/.user/user_default/mpfb/data"
if [ ! -d "$MPFB_HOME/user/extensions/user_default/mpfb" ]; then
    "$BLENDER" --background --command extension install-file -r user_default -e "$zip_file"
fi
mkdir -p "$data"
echo "$PACKS" | while IFS=: read -r pack sha; do
    archive="$MPFB_HOME/assets/${pack}_cc0.zip"
    fetch "$ASSETS/$pack/${pack}_cc0.zip" "$archive" "$sha"
    marker="$data/.${pack}_installed"
    [ -f "$marker" ] || { unzip -qo "$archive" -d "$data" && touch "$marker"; }
done
grooms="$MPFB_HOME/assets/haireditor.zip"
fetch "$HAIR_PACK" "$grooms" "$HAIR_SHA256"
[ -f "$data/hair/haireditor/hair.blend" ] || unzip -qo "$grooms" -d "$data"
echo "MPFB pronto em $MPFB_HOME (BLENDER_USER_RESOURCES=$MPFB_HOME/user)"

#!/bin/sh

set -e

TOOLS=/opt/blocksds/external/nitro-engine/tools
MD5_TO_DSMA=$TOOLS/md5_to_dsma/md5_to_dsma.py
OBJ2DL=$TOOLS/obj2dl/obj2dl.py
GRIT=/opt/blocksds/core/tools/grit/grit

# rm -rf nitrofiles
# mkdir -p nitrofiles

ASSETS=$PWD/assets
NITROFILES=$PWD/nitrofiles

mkdir -p $NITROFILES/meshes

OBJTMP=asset.obj

convert_mesh() {
    blender -b -P blender_nif2obj.py -- -in "$1" -out "$OBJTMP"

    OUT="$NITROFILES/meshes/$(basename $1 .nif)"

    python3 $OBJ2DL \
        --input "$OBJTMP" \
        --output "$OUT" \
        --texture 256 128
}

old() {
    python3 $OBJ2DL \
        --input assets/redguard.obj \
        --output nitrofiles/redguard.bin \
        --texture 256 128

    python3 $OBJ2DL \
        --input assets/hlaalu_corner.obj \
        --output nitrofiles/hlaalu_corner.bin \
        --texture 256 128

    $GRIT \
        assets/redguard.png \
        -ftb -fh! -W1 \
        -onitrofiles/redguard
}

for f in $@; do
    # convert_mesh "$f"
    blender -b -P blender_nif2obj.py -- -in "$1" -out "$NITROFILES/meshes"
done

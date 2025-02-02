#!/bin/sh

TOOLS=/opt/blocksds/external/nitro-engine/tools
MD5_TO_DSMA=$TOOLS/md5_to_dsma/md5_to_dsma.py
OBJ2DL=$TOOLS/obj2dl/obj2dl.py
GRIT=/opt/blocksds/core/tools/grit/grit

# rm -rf nitrofiles
# mkdir -p nitrofiles

python3 $OBJ2DL \
    --input assets/redguard.obj \
    --output nitrofiles/redguard.bin \
    --texture 256 128

$GRIT \
    assets/redguard.png \
    -ftb -fh! -W1 \
    -onitrofiles/redguard

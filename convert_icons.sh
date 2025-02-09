#!/bin/sh

set -e

PNG=nitrofiles/icon.png
GRIT=/opt/blocksds/core/tools/grit/grit
IN="$1"
OUT=nitrofiles/icons/"$(basename $1 .dds).img.bin"

convert $1 $PNG 
$GRIT $PNG -ftb -fh! -W1 -onitrofiles/icon
mv nitrofiles/icon.img.bin $OUT

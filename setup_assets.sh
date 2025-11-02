#!/bin/sh

set -e

if [ $# -eq 0 ]; then
  echo "usage: $0 <path to Morrowind Data Files directory>"
  exit 1
fi

MW_DATA_FILES=$1
MW_ESM="$MW_DATA_FILES/Morrowind.esm"
MW_BSA="$MW_DATA_FILES/Morrowind.bsa"

if [ ! -f "$MW_ESM" ]; then
  echo "Morrowind.esm not found in $MW_DATA_FILES. Aborting."
  exit 1
fi

if [ ! -f "$MW_BSA" ]; then
  echo "Morrowind.bsa not found in $MW_DATA_FILES. Aborting."
  exit 1
fi

cp "$MW_ESM" assets

make -C tools
./tools/bsa_extractor "$MW_BSA" assets

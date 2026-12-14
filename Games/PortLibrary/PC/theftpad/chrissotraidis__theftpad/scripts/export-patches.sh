#!/bin/sh
# Writes the commits of build/upstream/reG2's theftpad branch on top of the pinned revision to patches/reG2.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/pins.sh"
SRC="$ROOT/build/upstream/reG2"
mkdir -p "$ROOT/patches/reG2"
find "$ROOT/patches/reG2" -name '*.patch' -delete
git -C "$SRC" format-patch -q --no-signature --zero-commit -o "$ROOT/patches/reG2" "$REG2_COMMIT..theftpad"
ls "$ROOT/patches/reG2"

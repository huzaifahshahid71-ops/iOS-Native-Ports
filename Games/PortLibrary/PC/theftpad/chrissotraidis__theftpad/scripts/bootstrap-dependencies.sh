#!/bin/sh
# Clones reG2 at the pinned revision into build/upstream/reG2, applies TheftPad's patches on a local
# "theftpad" branch, and downloads the pinned library sources. It never downloads game data.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/pins.sh"
SRC="$ROOT/build/upstream/reG2"

if [ ! -d "$SRC/.git" ]; then
    mkdir -p "$ROOT/build/upstream"
    git clone "$REG2_URL" "$SRC"
fi
if [ -n "$(git -C "$SRC" status --porcelain)" ]; then
    echo "bootstrap: $SRC has uncommitted changes; commit them or export them to patches/reG2 first" >&2
    exit 1
fi
git -C "$SRC" cat-file -e "$REG2_COMMIT^{commit}" 2>/dev/null || git -C "$SRC" fetch origin
git -C "$SRC" checkout -q -B theftpad "$REG2_COMMIT"
for patch in "$ROOT"/patches/reG2/*.patch; do
    git -C "$SRC" -c user.name=TheftPad -c user.email=theftpad@localhost am -q --committer-date-is-author-date "$patch"
done
echo "reG2 $REG2_COMMIT with $(ls "$ROOT"/patches/reG2/*.patch | wc -l | tr -d ' ') TheftPad patches in $SRC"

# shellcheck disable=SC2086
sh "$SRC/port/packaging/fetch.sh" "$ROOT/build/downloads" $TP_LIBRARY_SOURCES

#!/usr/bin/env bash
# package-ios.sh [app] [output]: an unsigned TheftPad IPA from an unsigned device Release build
# (scripts/ios-build-app.sh device Release), for re-signing with the owner's Apple identity. The IPA holds
# the app, SDL3.framework, reg2.framework and libopenal.1.dylib, and no game data; scripts/audit-ios-package.sh
# checks it.
set -euo pipefail

ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
. "$ROOT/scripts/pins.sh"
APP="${1:-$ROOT/build/ios-app/device/DerivedData/Build/Products/Release-iphoneos/TheftPad.app}"
OUTPUT="${2:-$ROOT/dist/TheftPad-$TP_VERSION-unsigned.ipa}"
[[ -d "$APP" ]] || { echo "package-ios: app not found: $APP (run scripts/ios-build-app.sh device Release)" >&2; exit 1; }

STAGE="$ROOT/build/package/$(date +%Y%m%d-%H%M%S)"
staged_app="$STAGE/Payload/TheftPad.app"
mkdir -p "$(dirname "$staged_app")" "$(dirname "$OUTPUT")"
ditto "$APP" "$staged_app"

# Unsigned and without the development build's leftovers: the owner signs it.
find "$staged_app" -name _CodeSignature -type d -prune -exec rm -r {} +
find "$staged_app" -name embedded.mobileprovision -delete
find "$staged_app" \( -name '*.debug.dylib' -o -name '__preview.dylib' \) -delete
for binary in "$staged_app/TheftPad" "$staged_app/Frameworks/SDL3.framework/SDL3" \
              "$staged_app/Frameworks/reg2.framework/reg2" "$staged_app/Frameworks/libopenal.1.dylib"; do
    codesign --remove-signature "$binary" 2>/dev/null || true
    # Local symbols and the debug map name the build machine's folders.
    xcrun strip -S -x "$binary"
done
find "$staged_app/Frameworks" -name Headers -type d -prune -exec rm -r {} +

find "$STAGE" -exec touch -h -t 200001010000 {} +
(
    cd "$STAGE"
    find Payload \( -type f -o -type l \) -print | LC_ALL=C sort | zip -X -q -y "$STAGE/TheftPad.ipa" -@
)
mv -f "$STAGE/TheftPad.ipa" "$OUTPUT"

"$ROOT/scripts/audit-ios-package.sh" "$OUTPUT"
echo "IPA: $OUTPUT"
shasum -a 256 "$OUTPUT"
echo "This unsigned IPA must be re-signed, with everything in Frameworks, before installation."

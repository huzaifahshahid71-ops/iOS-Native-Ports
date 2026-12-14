#!/bin/sh
# make_ipa.sh <App.app> <out.ipa> [build-number] [icon.png]
# An unsigned IPA (Payload/<App>.app) for ESign or another signer to sign.
# A build number, if given, goes into CFBundleVersion so each install is told
# apart in the logs ([ios] lines print it).
set -e
app="$1"; out="$2"; build="$3"; icon="$4"
[ -d "$app" ] && [ -n "$out" ] || { echo "usage: $0 <App.app> <out.ipa> [build-number]" >&2; exit 1; }
work=$(mktemp -d "${TMPDIR:-/tmp}/ipa.XXXXXX")
trap 'rm -rf "$work"' EXIT
mkdir "$work/Payload"
cp -R "$app" "$work/Payload/"
name=$(basename "$app")
if [ -n "$build" ]; then
    /usr/libexec/PlistBuddy -c "Set :CFBundleVersion $build" "$work/Payload/$name/Info.plist"
fi
rm -f "$work/Payload/$name/_CodeSignature" 2>/dev/null || true
# An icon from a picture (the game's ICON0.PNG): letterboxed to a square on
# black, in the sizes Info.plist's CFBundleIconFiles names.
if [ -n "$icon" ] && [ -f "$icon" ]; then
    for spec in AppIcon60x60@2x.png:120 AppIcon60x60@3x.png:180 AppIcon76x76@2x~ipad.png:152 AppIcon76x76~ipad.png:76; do
        f=${spec%%:*}; n=${spec##*:}
        sips -s format png --resampleWidth "$n" "$icon" --out "$work/$f" >/dev/null 2>&1 &&
        sips --padToHeightWidth "$n" "$n" --padColor 000000 "$work/$f" >/dev/null 2>&1 &&
        mv "$work/$f" "$work/Payload/$name/$f"
    done
fi
( cd "$work" && /usr/bin/zip -qry -X "ipa.zip" Payload )
mkdir -p "$(dirname "$out")"
mv "$work/ipa.zip" "$out"
echo "$out ($(du -h "$out" | cut -f1)), $(/usr/libexec/PlistBuddy -c 'Print :CFBundleIdentifier' "$work/Payload/$name/Info.plist") build $(/usr/libexec/PlistBuddy -c 'Print :CFBundleVersion' "$work/Payload/$name/Info.plist")"

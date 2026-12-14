#!/usr/bin/env bash
# Builds Halo 3 for iPhone / iPad and packs an IPA to sideload (ESign,
# AltStore, SideStore, Sideloadly...), which signs it again with its own
# certificate and the entitlements in ios/Halo3.entitlements.
#
# First, on the Mac, recompile your own default.xex (README: put it in
# private/, then tools/build_ffmpeg.sh and tools/recompile.sh). Then:
#
#   ios/build.sh
#
#   OUT    work folder for the iOS build and the IPA (default ~/Halo3-iOS)
#   DEPS   iOS libraries (default $OUT/deps-ios): SDL3/ (include/SDL3,
#          lib/libSDL3.a), glslang/ and spirv-cross/ (include/, lib/)
#   SPIRV_CROSS_NAMESPACE  namespace of DEPS' SPIRV-Cross build
#          (default MVK_spirv_cross, MoltenVK's, as the rexglue SDK builds it)
#   PPC    the recompiled code (default H3RecompLib/ppc)
#   BUILD  the IPA's build number (default: date and time); bump it for every
#          install so the sideloading app sees a new version
#   ICON   a square image for the home screen icon (kept outside the repo)
#   STUB=1 no game code: an app that only asks for the game files (PPC is
#          then a stand-in directory, see tools/make_stub_ppc.py)
#
# The IPA holds the game's code, recompiled from YOUR files: it is for your
# own device. Don't share it. The game data isn't in it: copy default.xex
# and game/ into the app's folder with the Files app or Finder.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(cd "$HERE/.." && pwd)"
OUT="${OUT:-$HOME/Halo3-iOS}"
DEPS="${DEPS:-$OUT/deps-ios}"
PPC="${PPC:-$REPO/H3RecompLib/ppc}"
BUILD="${BUILD:-$(date +%Y%m%d%H%M)}"
NAMESPACE="${SPIRV_CROSS_NAMESPACE:-MVK_spirv_cross}"
B="$OUT/build-ios${STUB:+-stub}"

for lib in SDL3/lib/libSDL3.a glslang/lib/libglslang.a spirv-cross/lib/libspirv-cross-msl.a; do
    [ -f "$DEPS/$lib" ] || { echo "Missing $DEPS/$lib (see the DEPS note above)" >&2; exit 1; }
done
[ -f "$PPC/ppc_config.h" ] || { echo "No recompiled code in $PPC: run tools/recompile.sh first" >&2; exit 1; }
[ -f "$REPO/build/ffmpeg-ios/lib/libavcodec.a" ] || "$REPO/tools/build_ffmpeg.sh" ios

# 1. configure and build (2 jobs: the Mac stays usable)
cmake -S "$REPO" -B "$B" -G Ninja -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 -DCMAKE_BUILD_TYPE=Release \
    -DH3_PPC_DIR="$PPC" -DH3_SDL3_DIR="$DEPS/SDL3" -DH3_GLSLANG_DIR="$DEPS/glslang" \
    -DH3_SPIRV_CROSS_DIR="$DEPS/spirv-cross" -DH3_SPIRV_CROSS_NAMESPACE="$NAMESPACE" \
    -DH3_FFMPEG_DIR="$REPO/build/ffmpeg-ios" -DH3_IOS_BUILD="$BUILD" -DH3_IOS_ICON="${ICON:-}" >/dev/null
nice -n 19 ninja -C "$B" -j"${H3_BUILD_JOBS:-2}" H3Recomp

APP="$B/H3Recomp/Halo3.app"
VERSION="$(plutil -extract CFBundleShortVersionString raw "$APP/Info.plist")"
strip -x "$APP/Halo3" 2>/dev/null || true
printf 'APPL????' > "$APP/PkgInfo"

# 2. checks: no game data, no signing material in the bundle
found="$(find "$APP" -type f \( -iname '*.xex' -o -iname '*.xexp' -o -iname '*.map' -o -iname '*.iso' \
           -o -iname '*.mobileprovision' -o -iname '*.p12' -o -iname '*.cer' \) | head -5)"
[ -z "$found" ] || { echo "Refusing to package: $found" >&2; exit 1; }
if strings -a "$APP/Halo3" | grep -qE '/Users/|/Volumes/'; then
    echo "Warning: build paths in the binary:" >&2
    strings -a "$APP/Halo3" | grep -E '/Users/|/Volumes/' | sort -u | head -5 >&2
fi

# 3. an ad hoc signature (no certificate, no team); the sideloading app
# signs it again
codesign -f -s - --entitlements "$HERE/Halo3.entitlements" "$APP"

# 4. the IPA
STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
mkdir -p "$STAGE/Payload"
cp -R "$APP" "$STAGE/Payload/"
IPA="$OUT/Halo3-iOS-$VERSION-$BUILD${STUB:+-nogame}.ipa"
rm -f "$IPA"
(cd "$STAGE" && zip -qry "$IPA" Payload)
echo "Wrote $IPA ($(du -h "$IPA" | cut -f1))"

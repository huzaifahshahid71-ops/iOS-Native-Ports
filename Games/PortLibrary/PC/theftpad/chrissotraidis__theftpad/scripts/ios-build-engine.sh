#!/bin/sh
# ios-build-engine.sh [device|simulator]: reG2 (build/upstream/reG2 with TheftPad's patches) as reg2.framework for
# arm64 iOS devices or the arm64 Simulator, linked against the SDL3.framework of ios-build-deps.sh.
# Output: build/ios-engine/<platform>/reg2.framework.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/pins.sh"
PLATFORM=${1:-simulator}
case $PLATFORM in
    device) SYSROOT=iphoneos; PLATFORM_NAME=iPhoneOS ;;
    simulator) SYSROOT=iphonesimulator; PLATFORM_NAME=iPhoneSimulator ;;
    *) echo "usage: ios-build-engine.sh [device|simulator]" >&2; exit 1 ;;
esac
P="$ROOT/build/ios-deps/$PLATFORM"
B="$ROOT/build/ios-engine/$PLATFORM"
"$ROOT/scripts/ios-build-deps.sh" "$PLATFORM"
VERSION=$(sed -n 's/^TP_VERSION=//p' "$ROOT/scripts/pins.sh")

# Source paths in the binary (the game's error messages, debug information) relative to the checkout.
PREFIX_MAP="-ffile-prefix-map=$ROOT/build/upstream/reG2=reG2 -ffile-prefix-map=$ROOT=theftpad"
cmake -S "$ROOT/build/upstream/reG2/port" -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DCMAKE_C_FLAGS="$PREFIX_MAP" -DCMAKE_CXX_FLAGS="$PREFIX_MAP" \
    -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=$SYSROOT -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=$TP_IOS_DEPLOYMENT_TARGET \
    -DSDL3_DIR="$ROOT/cmake/ios-sdl3" -DTP_IOS_PLATFORM="$PLATFORM" \
    -DGTA2_SETUP_DEPS_DIR="$P" -DGTA2_OPENAL_DIR="$P" -DGTA2_IOS_FRAMEWORK_ID=com.theftpad.TheftPad.reg2 \
    -DGTA2_VERSION="$VERSION" -DGTA2_COMMIT="$REG2_COMMIT"
ninja -C "$B" gta2
# The keys the iOS installer expects of an embedded framework, which CMake's framework Info.plist lacks.
plutil -replace MinimumOSVersion -string "$TP_IOS_DEPLOYMENT_TARGET" "$B/reg2.framework/Info.plist"
plutil -replace CFBundleSupportedPlatforms -json "[\"$PLATFORM_NAME\"]" "$B/reg2.framework/Info.plist"
echo "ios-build-engine: $B/reg2.framework"

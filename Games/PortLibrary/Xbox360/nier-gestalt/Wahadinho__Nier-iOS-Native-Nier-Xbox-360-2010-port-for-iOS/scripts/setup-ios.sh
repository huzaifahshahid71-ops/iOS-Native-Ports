#!/usr/bin/env bash
set -euo pipefail

PORT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK_DIR="${1:-$HOME/nier-gestalt-port}"
UPSTREAM_URL="https://github.com"
UPSTREAM_COMMIT="8158334687403e8aa65dcebadb593f8bad73d966"

echo "==> [1/4] Cloning upstream repository into $WORK_DIR..."
if [ ! -d "$WORK_DIR/.git" ]; then
  gh repo clone KijenP/nier-gestalt-port "$WORK_DIR" -- --recursive || git clone --recursive "$UPSTREAM_URL" "$WORK_DIR"
fi
cd "$WORK_DIR"
git fetch --all --tags
git checkout --force "$UPSTREAM_COMMIT"
git submodule update --init --recursive

echo "==> [2/4] Applying iOS / iPadOS port patch..."
git apply "$PORT_DIR/patches/nier-ios-port.patch"
[ -f "$PORT_DIR/icon.png" ] && cp -f "$PORT_DIR/icon.png" "$WORK_DIR/icon.png"

echo "==> [3/4] Checking MoltenVK iOS framework..."
if [ ! -d "$WORK_DIR/thirdparty/moltenvk-ios/MoltenVK.xcframework" ]; then
  echo "Downloading MoltenVK for iOS..."
  mkdir -p "$WORK_DIR/thirdparty/moltenvk-ios" /tmp/mvk_dl
  curl -L "https://github.com" -o /tmp/mvk_dl/MoltenVK-all.tar
  tar -xf /tmp/mvk_dl/MoltenVK-all.tar -C /tmp/mvk_dl
  cp -R /tmp/mvk_dl/Package/Release/MoltenVK/MoltenVK.xcframework "$WORK_DIR/thirdparty/moltenvk-ios/"
  rm -rf /tmp/mvk_dl
fi

echo "==> [4/4] Configuring CMake and building iOS .ipa..."
if [ ! -f "$WORK_DIR/game/default.xex" ] && [ ! -d "$WORK_DIR/generated" ]; then
  echo "ERROR: Place your legally dumped Xbox 360 'default.xex' in $WORK_DIR/game/default.xex first, then re-run."
  exit 1
fi

cmake -B "$WORK_DIR/out/build/ios-arm64" \
  -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$WORK_DIR/cmake/ios.toolchain.cmake" \
  -DCMAKE_BUILD_TYPE=Release

"$WORK_DIR/scripts/build-ios.sh"

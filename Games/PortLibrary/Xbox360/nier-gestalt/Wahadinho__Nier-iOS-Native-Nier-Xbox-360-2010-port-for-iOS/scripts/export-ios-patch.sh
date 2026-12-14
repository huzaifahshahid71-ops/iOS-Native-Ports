#!/usr/bin/env bash
set -euo pipefail
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

mkdir -p patches
UNTRACKED_IOS=(
  cmake/ios.toolchain.cmake
  scripts/build-ios.sh
  scripts/export-ios-patch.sh
  src/ios_boot_log.cpp
  src/renut_stubs.cpp
  src/renut_engine/gpu/render/ios_live_shader_compiler.cpp
  src/renut_engine/gpu/render/ios_live_shader_compiler.h
  src/renut_engine/gpu/render/ios_shader_common_embed.h
)

EXISTING_UNTRACKED=()
for f in "${UNTRACKED_IOS[@]}"; do
  [ -f "$f" ] && EXISTING_UNTRACKED+=("$f")
done

git add -N "${EXISTING_UNTRACKED[@]}" 2>/dev/null || true
git diff > patches/nier-ios-port.patch
git reset -- "${EXISTING_UNTRACKED[@]}" >/dev/null 2>&1 || true

echo "Patch sacuvan: patches/nier-ios-port.patch ($(wc -l < patches/nier-ios-port.patch) linija)"

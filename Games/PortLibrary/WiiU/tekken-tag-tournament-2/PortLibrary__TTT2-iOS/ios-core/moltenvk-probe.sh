#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
platform=${1:-iphoneos}
case "$platform" in
 iphoneos) root=deps/moltenvk/MoltenVK/MoltenVK; slice=ios-arm64; ui=UIKit; target=arm64-apple-ios17.0;;
 macosx) root=deps/moltenvk/mac/MoltenVK/MoltenVK; slice=macos-arm64_x86_64; ui=AppKit; target=arm64-apple-macos14.0;;
 *) exit 2;;
esac
xcrun --sdk "$platform" clang++ -std=c++20 -target "$target" -isysroot "$(xcrun --sdk "$platform" --show-sdk-path)" -I"$root/include" ios-core/Tests/moltenvk_probe.cpp "$root/static/MoltenVK.xcframework/$slice/libMoltenVK.a" -framework Metal -framework QuartzCore -framework Foundation -framework CoreGraphics -framework IOSurface -framework IOKit -framework "$ui" -o "build/runtime-probe/moltenvk-$platform"

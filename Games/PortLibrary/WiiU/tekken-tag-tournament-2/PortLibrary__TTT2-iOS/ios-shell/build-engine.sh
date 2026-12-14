#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
sdk=$(xcrun --sdk iphoneos --show-sdk-path)
root=$PWD; nx=upstream-nx; mvk=deps/moltenvk/MoltenVK/MoltenVK
build=build/engine-iphoneos; app=$build/TTT2Shell.app
mkdir -p "$app"
cp ios-shell/Info.plist "$app/Info.plist"
for src in ios-core/Native/EngineBridge.cpp ios-core/Native/MobileHost.cpp ios-core/Native/MetalSurface.mm ios-core/Native/AppleAudio.mm; do
 name=$(basename "$src"); extra=(); [[ "$src" == *.mm ]] && extra=(-fobjc-arc)
 xcrun --sdk iphoneos clang++ -target arm64-apple-ios17.0 -isysroot "$sdk" -std=c++20 -O2 ${extra[@]+"${extra[@]}"} -I"$nx/runtime/include" -I"$nx/runtime/src" -I"$mvk/include" -c "$src" -o "$build/${name%.*}.o"
done
shader=$(find build/ios-shaderc -name libshaderc_combined.a -print -quit); test -n "$shader"
# Force-load guest and runtime archives to retain HLE registrations and strong overrides.
flags=(); for lib in build/ios-core/*.a build/ios-cpu/libttt2_cpu.a build/renderer-probe/libttt2_vulkan_renderer.a; do flags+=(-Xlinker -force_load -Xlinker "$root/$lib"); done
xcrun --sdk iphoneos swiftc -parse-as-library -swift-version 5 -D TTT2_ENGINE -target arm64-apple-ios17.0 -sdk "$sdk" -O -import-objc-header ios-shell/Native/EngineHeaders.h ios-shell/Sources/*.swift "$build/EngineBridge.o" "$build/MobileHost.o" "$build/MetalSurface.o" "$build/AppleAudio.o" build/shell-iphoneos/WuaValidation.o build/shell-iphoneos/zarchivereader.o build/shell-iphoneos/zstd/lib/libzstd.a "$shader" "$mvk/static/MoltenVK.xcframework/ios-arm64/libMoltenVK.a" "${flags[@]}" -lc++ -lz -framework Metal -framework QuartzCore -framework Foundation -framework CoreGraphics -framework IOSurface -framework IOKit -framework UIKit -framework AudioToolbox -framework AVFoundation -o "$app/TTT2Shell"
ios-shell/install-icon.sh "$app" iphoneos
echo "Built $app (experimental visual test; not device-verified)"

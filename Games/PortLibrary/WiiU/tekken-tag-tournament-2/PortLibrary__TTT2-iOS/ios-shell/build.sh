#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
platform="${1:-iphonesimulator}"
case "$platform" in
  iphonesimulator) target=arm64-apple-ios17.0-simulator;;
  iphoneos) target=arm64-apple-ios17.0;;
  *) echo "unsupported SDK"; exit 1;;
esac
sdk="$(xcrun --sdk "$platform" --show-sdk-path)"
root="$(cd .. && pwd)"
build="$root/build/shell-$platform"
app="$build/TTT2Shell.app"
mkdir -p "$app"
cp Info.plist "$app/Info.plist"
cmake -S "$root/deps/zstd/build/cmake" -B "$build/zstd" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT="$sdk" -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 -DZSTD_BUILD_PROGRAMS=OFF -DZSTD_BUILD_SHARED=OFF -DZSTD_BUILD_STATIC=ON -DZSTD_BUILD_TESTS=OFF -DZSTD_MULTITHREAD_SUPPORT=OFF
cmake --build "$build/zstd" --target libzstd_static -j 4
zlib="$build/zstd/lib/libzstd.a"
nx="$root/upstream-nx/third_party/ZArchive"
golden="$root/upstream-golden/runtime/src"
for src in Native/WuaValidation.cpp "$golden/wua.cpp" "$nx/src/zarchivereader.cpp"; do
    xcrun --sdk "$platform" clang++ -target "$target" -isysroot "$sdk" -std=c++20 -O2 -DNDEBUG -Wno-deprecated-declarations -I"$nx/include" -I"$golden" -I"$root/deps/zstd/lib" -c "$src" -o "$build/$(basename "$src" .cpp).o"
done
xcrun --sdk "$platform" swiftc -parse-as-library -swift-version 5 -target "$target" -sdk "$sdk" -O -import-objc-header Native/WuaValidation.h Sources/*.swift "$build/WuaValidation.o" "$build/wua.o" "$build/zarchivereader.o" "$zlib" -lc++ -o "$app/TTT2Shell"
"$root/ios-shell/install-icon.sh" "$app" "$platform"
if [[ "$platform" == iphonesimulator ]]; then codesign --force --sign - "$app"; fi
echo "Built $app (UI and WUA validation prototype)"

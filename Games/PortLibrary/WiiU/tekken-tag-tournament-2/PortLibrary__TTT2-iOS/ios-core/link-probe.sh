#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
sdk=$(xcrun --sdk iphoneos --show-sdk-path)
nx=upstream-nx
mkdir -p build/runtime-probe
xcrun --sdk iphoneos clang++ -target arm64-apple-ios17.0 -isysroot "$sdk" -std=c++20 -I"$nx/runtime/src" -I"$nx/runtime/include" -I"$nx/third_party/Vulkan-Headers/include" ios-core/Tests/link_probe.cpp ios-core/Native/HeadlessHost.cpp -Wl,-all_load build/ios-core/*.a build/ios-cpu/libttt2_cpu.a build/shell-iphoneos/zarchivereader.o build/shell-iphoneos/zstd/lib/libzstd.a -lz -o build/runtime-probe/ios-link-probe

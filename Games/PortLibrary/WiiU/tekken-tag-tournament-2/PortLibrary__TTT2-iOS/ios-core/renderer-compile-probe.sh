#!/bin/bash
set -u
cd "$(dirname "$0")/.."
nx=upstream-nx/runtime; gold=upstream-golden/runtime/src; vk=deps/moltenvk/MoltenVK/MoltenVK/include
sdk=$(xcrun --sdk iphoneos --show-sdk-path)
mkdir -p build/renderer-probe
failed=0
for src in ios-core/Renderer/gpu/vulkan/*.cpp; do
 name=$(basename "$src" .cpp)
 if xcrun --sdk iphoneos clang++ -target arm64-apple-ios17.0 -isysroot "$sdk" -std=c++20 -O1 -Wno-deprecated-declarations -Iios-core/Renderer -I"$nx/include" -I"$nx/src" -I"$gold" -I"$vk" -Ideps/shaderc-headers -Iupstream-nx/third_party/addrlib/include -c "$src" -o "build/renderer-probe/$name.o" > "build/renderer-probe/$name.log" 2>&1; then echo "PASS $name"; else echo "FAIL $name"; grep -m 4 'error:' "build/renderer-probe/$name.log"; failed=$((failed+1)); fi
done
exit "$failed"

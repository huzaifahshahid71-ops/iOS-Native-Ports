#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
nx=upstream-nx; mvk=deps/moltenvk/mac/MoltenVK/MoltenVK; build=build/mac-visual; mkdir -p "$build/objects"
flags=(-arch arm64 -mmacosx-version-min=14.0 -std=c++20 -O1 -Wno-deprecated-declarations -Iios-core/Renderer -I"$nx/runtime/include" -I"$nx/runtime/src" -Iupstream-golden/runtime/src -I"$mvk/include" -Ideps/shaderc-headers -I"$nx/third_party/addrlib/include" -I"$nx/third_party/ZArchive/include" -Ideps/zstd/lib)
for src in ios-core/Renderer/gpu/vulkan/*.cpp; do name=$(basename "$src" .cpp); clang++ "${flags[@]}" -c "$src" -o "$build/objects/$name.o"; echo "PASS $name"; done
clang++ "${flags[@]}" -fobjc-arc -c ios-core/Native/MacVisual.mm -o "$build/objects/MacVisual.o"
clang++ "${flags[@]}" -fobjc-arc -c ios-core/Native/MetalSurface.mm -o "$build/objects/MetalSurface.o"
clang++ "${flags[@]}" -c ios-core/Native/EngineBridge.cpp -o "$build/objects/EngineBridge.o"
clang++ "${flags[@]}" -c ios-core/Native/MobileHost.cpp -o "$build/objects/MobileHost.o"
clang++ "${flags[@]}" -c "$nx/third_party/ZArchive/src/zarchivereader.cpp" -o "$build/objects/zarchive.o"
shader=build/mac-shaderc/libshaderc/libshaderc_combined.a
if [[ ! -f "$shader" ]]; then echo 'Shaderc not ready'; exit 3; fi
force=(); for lib in build/mac-core/*.a build/mac-cpu/libttt2_cpu.a; do force+=(-Xlinker -force_load -Xlinker "$lib"); done
clang++ -arch arm64 -mmacosx-version-min=14.0 "$build"/objects/*.o "${force[@]}" "$shader" "$mvk/static/MoltenVK.xcframework/macos-arm64_x86_64/libMoltenVK.a" /opt/homebrew/lib/libzstd.a -lz -framework AppKit -framework Metal -framework QuartzCore -framework Foundation -framework CoreGraphics -framework IOSurface -framework IOKit -o "$build/TTT2MacVisual"

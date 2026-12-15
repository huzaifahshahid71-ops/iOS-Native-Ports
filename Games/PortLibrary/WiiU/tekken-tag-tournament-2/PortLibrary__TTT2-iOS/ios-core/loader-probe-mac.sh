#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
nx=upstream-nx
mkdir -p build/runtime-probe
{ echo '#include "cafe/generated.h"'; sed -n '/^extern "C" const cafe::ProgramInfo cafe_program_info = {$/,+1p' local/gen/imports.cpp; } > build/runtime-probe/loader_metadata.cpp
clang++ -std=c++20 -O1 -Wno-deprecated-declarations -I"$nx/runtime/include" -I"$nx/runtime/src" -I"$nx/recomp/src" -I"$nx/third_party/ZArchive/include" -Ideps/zstd/lib ios-core/Tests/loader_probe.cpp build/runtime-probe/loader_metadata.cpp "$nx/runtime/src/loader.cpp" "$nx/runtime/src/memory.cpp" "$nx/runtime/src/sysmem.cpp" "$nx/runtime/src/wua.cpp" "$nx/recomp/src/rpx.cpp" "$nx/third_party/ZArchive/src/zarchivereader.cpp" /opt/homebrew/lib/libzstd.a -lz -o build/runtime-probe/mac-loader-probe
build/runtime-probe/mac-loader-probe "$1"

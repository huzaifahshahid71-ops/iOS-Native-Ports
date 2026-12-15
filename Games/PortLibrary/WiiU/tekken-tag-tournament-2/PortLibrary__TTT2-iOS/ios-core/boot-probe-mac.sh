#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
nx=upstream-nx
root="$PWD"
mkdir -p build/runtime-probe local/probe-sandbox/{config,data,save}
clang++ -arch arm64 -mmacosx-version-min=13.0 -std=c++20 -Wno-deprecated-declarations -I"$nx/runtime/src" -I"$nx/runtime/include" -I"$nx/third_party/Vulkan-Headers/include" -I"$nx/third_party/ZArchive/include" -Ideps/zstd/lib ios-core/Tests/boot_probe.cpp ios-core/Native/HeadlessHost.cpp "$nx/third_party/ZArchive/src/zarchivereader.cpp" -Wl,-all_load build/mac-core/*.a build/mac-cpu/libttt2_cpu.a /opt/homebrew/lib/libzstd.a -lz -o build/runtime-probe/mac-boot-probe
export XDG_CONFIG_HOME="$root/local/probe-sandbox/config" XDG_DATA_HOME="$root/local/probe-sandbox/data"
mode="${1:---load-only}"
if [[ "$mode" != --load-only && "$mode" != --run ]]; then exit 2; fi
timeout 30s build/runtime-probe/mac-boot-probe "$mode" "$2" "$root/local/probe-sandbox/save"

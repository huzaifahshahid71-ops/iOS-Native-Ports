#!/bin/bash
# Rebuilds tools/ios/shaders.pack with structured control flow
# (patches/xenosrecomp-structured-else.patch).
#
# XenosRecomp turns a shader with an unconditional jump into a pc switch in
# an endless loop. Nearly every Free Riders vertex shader has one (the else
# of an if), and Apple's shader compiler spills most registers of such a
# shader to memory: races were vertex bound, 40-70 ms of GPU a frame on an
# iPhone 16 Pro Max. The patch emits those jumps as if/else instead.
#
# Needs a macOS desktop build directory with sfr_shader_cache_rebuild
# (default out/build/macos) and the release pack scripts/fetch_ios_dependencies.py
# downloaded; the upstream pack is kept as tools/ios/shaders.upstream.pack.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=${1:-$ROOT/out/build/macos}
IOS=$ROOT/tools/ios
WORK=$ROOT/out/shaders/structured
XENOS=$ROOT/tools/XenosRecomp
PATCH=$ROOT/patches/xenosrecomp-structured-else.patch

if ! git -C "$XENOS" apply --reverse --check "$PATCH" 2>/dev/null; then
    git -C "$XENOS" apply "$PATCH"
fi
[ -f "$IOS/shaders.upstream.pack" ] || cp "$IOS/shaders.pack" "$IOS/shaders.upstream.pack"
nice -n 19 ninja -C "$BUILD" -j2 sfr_shader_cache_rebuild

rm -rf "$WORK"; mkdir -p "$WORK"
python3 - "$XENOS/XenosRecomp/pch.h" "$WORK/translator_pch.h" <<'EOF'
import sys
source = open(sys.argv[1]).read()
headers = ''.join(f'#include <{h}>\n' for h in
                  ('algorithm', 'bit', 'cassert', 'cstdint', 'cstring', 'map', 'string', 'unordered_map', 'vector', 'fmt/core.h'))
open(sys.argv[2], 'w').write('#pragma once\n' + headers + '\n' + source[source.index('template<typename T>'):])
EOF
nice -n 19 clang++ -O2 -std=c++20 -fms-extensions -DFMT_HEADER_ONLY -Wno-null-arithmetic -Wno-switch \
    -Wno-unused-variable -include "$WORK/translator_pch.h" -I "$XENOS/XenosRecomp" \
    -I "$ROOT/tools/XenonRecomp/thirdparty/fmt/include" "$XENOS/XenosRecomp/shader_recompiler.cpp" \
    "$ROOT/src/shader_translate_main.cpp" -o "$WORK/shader_translate"

# The rebuild tool takes sources of an older ABI; the entry layout is the same
# since ABI 8, so the upstream pack is relabelled as ABI 11.
python3 - "$IOS/shaders.upstream.pack" "$WORK/source.pack" <<'EOF'
import struct, sys
data = bytearray(open(sys.argv[1], 'rb').read())
struct.pack_into('<I', data, 8, 11)
open(sys.argv[2], 'wb').write(data)
EOF
cd "$ROOT"
SFR_GRAPHICS=vulkan SFR_SHADER_TRANSLATOR="$WORK/shader_translate" \
    nice -n 19 "$BUILD/sfr_shader_cache_rebuild" "$WORK/source.pack" "$WORK/cache" > "$WORK/rebuild.log"
if grep -l 'switch (pc)' "$WORK"/cache/*/shader.hlsl >/dev/null 2>&1; then
    echo "warning: some shaders still use the pc switch" >&2
fi
python3 scripts/pack_shaders.py --cache "$WORK/cache" --output "$IOS/shaders.pack"

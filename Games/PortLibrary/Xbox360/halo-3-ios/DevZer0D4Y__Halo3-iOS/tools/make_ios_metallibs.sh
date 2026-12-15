#!/bin/zsh
# Compiles the shader cache's MSL into Metal libraries for iPhone, on the
# Mac, so the phone doesn't compile MSL itself. iOS drops an app's Metal
# shader cache (seen after an update): the game then compiled ~2400 shaders
# on the phone, minutes behind "Preparing shaders". With the libraries it
# only loads them (msl.cpp, CreateFromMetallib).
#
#   tools/make_ios_metallibs.sh <out folder> [extra shadercache folder ...]
#
# Uses private/shadercache (manifest pipelines.txt + SPIR-V) plus any extra
# folders (e.g. one copied from the phone), runs the Mac build in a
# translate-only mode for iPhone MSL (H3_MSL_IOS=1 H3_MSL_ONLY=1), and
# compiles each source with the iOS Metal compiler (Xcode's Metal Toolchain
# component: xcodebuild -downloadComponent MetalToolchain). Copy the
# results into the phone's Documents/shadercache/metallib/.
set -e
setopt nullglob
ROOT="${0:A:h:h}"
OUT="${1:?usage: make_ios_metallibs.sh <out folder> [extra shadercache folder ...]}"
shift
OUT="${OUT:A}"
STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
METAL="$(xcrun -sdk iphoneos -f metal)"
METALLIB="$(xcrun -sdk iphoneos -f metallib)"
SDK="$(xcrun -sdk iphoneos --show-sdk-path)"

echo "== Staging the shader manifest"
mkdir -p "$STAGE/cache" "$OUT"
for dir in "$ROOT/private/shadercache" "$@"; do
    for spv in "$dir"/*.spv; do
        [[ -e "$STAGE/cache/${spv:t}" ]] || ln "$spv" "$STAGE/cache/${spv:t}" 2>/dev/null || cp "$spv" "$STAGE/cache/"
    done
done
{
    echo "V 4"
    for dir in "$ROOT/private/shadercache" "$@"; do
        [[ -f "$dir/pipelines.txt" ]] && grep -v '^V ' "$dir/pipelines.txt"
    done | awk '!seen[$0]++'
} > "$STAGE/cache/pipelines.txt"
echo "$(grep -c '^S ' "$STAGE/cache/pipelines.txt") shaders, $(grep -c '^P ' "$STAGE/cache/pipelines.txt") pipelines"

echo "== Translating to iPhone MSL"
LOG="$STAGE/translate.log"
( cd "$ROOT" && env SDL_AUDIO_DRIVER=dummy H3_MSL_IOS=1 H3_MSL_ONLY=1 H3_SHADER_CACHE_DIR="$STAGE/cache" \
    ./build/release/H3Recomp/H3Recomp private/default.xex > "$LOG" 2>&1 ) &
GAME=$!
for i in {1..600}; do
    grep -q "warm-up done" "$LOG" && break
    kill -0 $GAME 2>/dev/null || break
    sleep 1
done
pkill -9 -x H3Recomp || true
grep "warm-up done" "$LOG" || { echo "translation did not finish:"; tail -5 "$LOG"; exit 1; }

echo "== Compiling $(ls "$STAGE/cache"/*.msl | wc -l | tr -d ' ') sources"
mkdir -p "$STAGE/src"
for msl in "$STAGE/cache"/*.msl; do
    key="${msl:t:r}"
    [[ -f "$OUT/$key.metallib" ]] && continue
    tail -n +2 "$msl" > "$STAGE/src/$key.metal"
done
# Batches of 40 per compiler run, two at a time (low priority).
compile_batch() {
    local dir="$(mktemp -d "$STAGE/batch.XXXX")"
    ( cd "$dir" && nice -n 19 "$METAL" -isysroot "$SDK" -target air64-apple-ios17.0 -w -c "$@" )
    for air in "$dir"/*.air; do
        "$METALLIB" "$air" -o "$OUT/${air:t:r}.metallib"
    done
    rm -rf "$dir"
}
ls "$STAGE/src"/*.metal 2>/dev/null | xargs -n 40 -P 2 zsh -c "$(typeset -f compile_batch); METAL='$METAL'; METALLIB='$METALLIB'; SDK='$SDK'; OUT='$OUT'; STAGE='$STAGE'; compile_batch \"\$@\"" _
echo "== $(ls "$OUT"/*.metallib | wc -l | tr -d ' ') libraries in $OUT ($(du -sh "$OUT" | cut -f1))"

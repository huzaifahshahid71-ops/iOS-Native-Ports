#!/usr/bin/env bash
# Builds the FFmpeg the XMA decoder needs: FFmpeg 7.1 with Xenia's
# "xmaframes" decoder (single XMA frames; stock FFmpeg only decodes whole
# packets and buffers samples, which doesn't map onto the XMA hardware's
# contexts). Static libavcodec + libavutil with only that decoder, installed
# to build/ffmpeg/. Run once before configuring; CMake picks it up.
#
# Usage: tools/build_ffmpeg.sh [ios]
#   ios: cross-compile for iPhone (arm64) into build/ffmpeg-ios/ instead.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET="${1:-host}"
VERSION="7.1"
SHA256="40973d44970dbc83ef302b0609f2e74982be2d85916dd2ee7472d30678a7abe6"
WORK="$ROOT/build/ffmpeg-src"
PREFIX="$ROOT/build/ffmpeg"
CROSS=()
if [[ "$TARGET" == ios ]]; then
    PREFIX="$ROOT/build/ffmpeg-ios"
    SYSROOT="$(xcrun --sdk iphoneos --show-sdk-path)"
    IOS_FLAGS="-arch arm64 -miphoneos-version-min=16.0 -isysroot $SYSROOT"
    CROSS=(--enable-cross-compile --target-os=darwin --arch=aarch64
        --cc="$(xcrun --sdk iphoneos -f clang)" --sysroot="$SYSROOT"
        --extra-cflags="$IOS_FLAGS" --extra-ldflags="$IOS_FLAGS")
fi
# Two jobs at most: builds share the machine.
JOBS="${H3_BUILD_JOBS:-2}"
TARBALL="$WORK/ffmpeg-$VERSION.tar.xz"

mkdir -p "$WORK"
if [[ ! -f "$TARBALL" ]]; then
    echo "== Downloading FFmpeg $VERSION"
    curl -fL -o "$TARBALL.part" "https://ffmpeg.org/releases/ffmpeg-$VERSION.tar.xz"
    mv "$TARBALL.part" "$TARBALL"
fi
ACTUAL="$(shasum -a 256 "$TARBALL" 2>/dev/null || sha256sum "$TARBALL")"
if [[ "${ACTUAL%% *}" != "$SHA256" ]]; then
    echo "Checksum mismatch for $TARBALL" >&2
    exit 1
fi

SRC="$WORK/ffmpeg-$VERSION-$TARGET"
rm -rf "$SRC"
rm -rf "$WORK/ffmpeg-$VERSION"
tar -xf "$TARBALL" -C "$WORK"
mv "$WORK/ffmpeg-$VERSION" "$SRC"
patch -d "$SRC" -p1 --quiet < "$ROOT/tools/patches/ffmpeg-$VERSION-xmaframes.patch"

echo "== Configuring"
ASM=()
command -v nasm >/dev/null || ASM=(--disable-x86asm)
(cd "$SRC" && ./configure --prefix="$PREFIX" \
    --disable-everything --enable-decoder=xmaframes \
    --disable-programs --disable-doc --disable-network --disable-autodetect \
    --disable-avdevice --disable-avformat --disable-avfilter --disable-swscale --disable-swresample \
    --enable-static --disable-shared --enable-pic ${ASM[@]+"${ASM[@]}"} ${CROSS[@]+"${CROSS[@]}"} >/dev/null)

echo "== Building"
nice -n 19 make -C "$SRC" -j"$JOBS" >/dev/null
make -C "$SRC" install >/dev/null
echo "Done: $PREFIX"

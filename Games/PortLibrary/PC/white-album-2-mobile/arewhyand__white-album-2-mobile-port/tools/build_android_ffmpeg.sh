#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# Use MSYS2 Bash and GNU make on Windows, or Bash and GNU make on Linux.
set -euo pipefail
if [[ $# -ne 4 ]]; then
    echo 'Usage: build_android_ffmpeg.sh FFMPEG_SOURCE NDK_ROOT OUTPUT_ROOT {x86_64|arm64-v8a|armeabi-v7a}' >&2
    exit 2
fi
source_dir=$(cd "$1" && pwd)
ndk=$(cd "$2" && pwd)
mkdir -p "$3"
root=$(cd "$3" && pwd)
abi=$4
case "$abi" in
    x86_64) arch=x86_64; triple=x86_64-linux-android; asm=(--disable-x86asm) ;;
    arm64-v8a) arch=aarch64; triple=aarch64-linux-android; asm=() ;;
    armeabi-v7a) arch=arm; triple=armv7a-linux-androideabi; asm=(--cpu=armv7-a --enable-neon) ;;
    *) echo "Unsupported Android ABI: $abi" >&2; exit 2 ;;
esac
case "$(uname -s)" in
    MSYS*|MINGW*) host=windows-x86_64; suffix=.exe ;;
    Linux*) host=linux-x86_64; suffix= ;;
    *) echo 'Use the Windows or Linux NDK toolchain.' >&2; exit 2 ;;
esac
bin=$ndk/toolchains/llvm/prebuilt/$host/bin
export PATH="$bin:$PATH"
out=$root/$abi
build=$root/build-$abi
mkdir -p "$build"
cd "$build"

# Android only packages lib*.so. FFmpeg's Android target links and installs
# every component with an unversioned SONAME, including its dependencies.
# Keep diagnostic filenames and FFmpeg's embedded configuration portable.
CFLAGS="${CFLAGS:+$CFLAGS }-ffile-prefix-map=$source_dir=ffmpeg" \
    "$source_dir/configure" --prefix=/wa2-ffmpeg --target-os=android --arch="$arch" \
    --enable-cross-compile --cc="clang$suffix --target=${triple}24" \
    --ar="llvm-ar$suffix" --nm="llvm-nm$suffix" \
    --ranlib="llvm-ranlib$suffix" --strip="llvm-strip$suffix" \
    --extra-ldflags=-Wl,-z,max-page-size=16384 \
    --disable-everything --disable-autodetect --disable-programs --disable-doc \
    --disable-debug --disable-network --disable-avdevice --disable-avfilter \
    --disable-postproc --enable-shared --disable-static --enable-pic \
    --enable-avcodec --enable-avformat --enable-avutil --enable-swresample --enable-swscale \
    --enable-protocol=file --enable-demuxer=asf --enable-parser=vc1 \
    --enable-decoder=wmv1,wmv2,wmv3,vc1,wmav1,wmav2,wmapro,wmalossless,wmavoice \
    "${asm[@]}"
make -j"${WA2_NATIVE_JOBS:-8}"
make install prefix="$out"

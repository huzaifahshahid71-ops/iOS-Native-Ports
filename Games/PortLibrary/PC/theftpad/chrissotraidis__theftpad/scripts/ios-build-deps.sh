#!/bin/sh
# ios-build-deps.sh [device|simulator|all]: SDL3 as a shared framework (the app and reg2.framework share it), OpenAL
# Soft as a shared library (reG2's 3D sound, loaded at run time), and zlib, xz, unshield and libarchive as static
# libraries (the app's game-data import), for arm64 iOS devices and the arm64 Simulator.
# Sources: build/downloads (bootstrap-dependencies.sh). Output: build/ios-deps/<platform>.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/pins.sh"
DL="$ROOT/build/downloads"
WHICH=${1:-all}
J=$(sysctl -n hw.ncpu)

build_platform() {
    PLATFORM=$1
    case $PLATFORM in
        device) SYSROOT=iphoneos; PLATFORM_NAME=iPhoneOS ;;
        simulator) SYSROOT=iphonesimulator; PLATFORM_NAME=iPhoneSimulator ;;
    esac
    P="$ROOT/build/ios-deps/$PLATFORM"
    B="$ROOT/build/ios-deps-work/$PLATFORM"
    C="-G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=$SYSROOT
       -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=$TP_IOS_DEPLOYMENT_TARGET
       -DCMAKE_INSTALL_PREFIX=$P -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH=$P"
    unpack() { tar -xf "$DL/$1" -C "$B"; }
    mkdir -p "$P" "$B"
    if [ ! -f "$P/lib/libopenal.1.dylib" ]; then
        build_openal
    fi
    SDL_PATCH="$ROOT/patches/SDL3/uikit-scene-bounds.patch"
    if [ -f "$P/.complete" ] && cmp -s "$SDL_PATCH" "$P/.sdl-patch"; then
        echo "ios-build-deps: $PLATFORM already built in $P"
        return
    fi

    unpack SDL3-3.4.18.tar.gz
    patch -s -d "$B/SDL3-3.4.18" -p1 < "$SDL_PATCH"
    # shellcheck disable=SC2086
    cmake -S "$B/SDL3-3.4.18" -B "$B/b_sdl3" $C -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_FRAMEWORK=ON \
          -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_INSTALL_DOCS=OFF
    ninja -C "$B/b_sdl3" -j"$J" install
    # A flat iOS framework, as an app embeds and signs it: without the macOS-style Versions and Resources folders
    # (CMake files) SDL's install leaves in it.
    mkdir -p "$P/Frameworks"
    rsync -a --delete --delete-excluded --exclude Versions --exclude Resources "$P/SDL3.framework/" \
        "$P/Frameworks/SDL3.framework/"
    # SDL's CMake leaves the versions empty and names no platform; the iOS installer refuses such a framework.
    PLIST="$P/Frameworks/SDL3.framework/Info.plist"
    plutil -replace CFBundleShortVersionString -string 3.4.18 "$PLIST"
    plutil -replace CFBundleVersion -string 3.4.18 "$PLIST"
    plutil -replace MinimumOSVersion -string "$TP_IOS_DEPLOYMENT_TARGET" "$PLIST"
    plutil -replace CFBundleSupportedPlatforms -json "[\"$PLATFORM_NAME\"]" "$PLIST"

    cp "$SDL_PATCH" "$P/.sdl-patch"
    if [ -f "$P/.complete" ]; then
        return
    fi

    unpack zlib-1.3.2.tar.gz
    # shellcheck disable=SC2086
    cmake -S "$B/zlib-1.3.2" -B "$B/b_zlib" $C -DZLIB_BUILD_SHARED=OFF -DZLIB_BUILD_TESTING=OFF
    ninja -C "$B/b_zlib" -j"$J" install

    unpack xz-5.8.4.tar.gz
    # shellcheck disable=SC2086
    cmake -S "$B/xz-5.8.4" -B "$B/b_xz" $C -DBUILD_SHARED_LIBS=OFF -DXZ_TOOL_XZ=OFF -DXZ_TOOL_XZDEC=OFF \
          -DXZ_TOOL_LZMADEC=OFF -DXZ_TOOL_LZMAINFO=OFF -DXZ_TOOL_SCRIPTS=OFF -DXZ_TOOL_SYMLINKS=OFF \
          -DXZ_TOOL_SYMLINKS_LZMA=OFF -DXZ_DOC=OFF -DXZ_NLS=OFF -DXZ_THREADS=no -DBUILD_TESTING=OFF
    ninja -C "$B/b_xz" -j"$J" install

    # Plain executables for the libraries' tools, which iOS would otherwise make app bundles.
    Z="-DZLIB_LIBRARY=$P/lib/libz.a -DZLIB_INCLUDE_DIR=$P/include -DLIBLZMA_LIBRARY=$P/lib/liblzma.a
       -DLIBLZMA_INCLUDE_DIR=$P/include -DCMAKE_C_FLAGS=-DLZMA_API_STATIC -DCMAKE_MACOSX_BUNDLE=OFF"

    unpack unshield-1.6.2.tar.gz
    # shellcheck disable=SC2086
    cmake -S "$B/unshield-1.6.2" -B "$B/b_unshield" $C $Z -DBUILD_STATIC=ON -DCMAKE_DISABLE_FIND_PACKAGE_OpenSSL=ON
    ninja -C "$B/b_unshield" -j"$J" unshield
    # The library and its MD5 objects, which unshield's static library leaves out; its tools are not needed.
    libtool -static -o "$P/lib/libunshield.a" "$B/b_unshield/lib/libunshield.a" \
        "$B"/b_unshield/lib/md5/CMakeFiles/md5.dir/md5c.c.o
    cp "$B/unshield-1.6.2/lib/libunshield.h" "$P/include/"

    unpack libarchive-3.8.11.tar.xz
    # shellcheck disable=SC2086
    cmake -S "$B/libarchive-3.8.11" -B "$B/b_libarchive" $C $Z -DBUILD_SHARED_LIBS=OFF -DENABLE_OPENSSL=OFF \
          -DENABLE_MBEDTLS=OFF -DENABLE_NETTLE=OFF -DENABLE_MD=OFF -DENABLE_LIBB2=OFF -DENABLE_LZ4=OFF -DENABLE_ZSTD=OFF \
          -DENABLE_BZip2=OFF -DENABLE_LIBXML2=OFF -DENABLE_BSDXML=OFF -DENABLE_EXPAT=OFF -DENABLE_PCREPOSIX=OFF \
          -DENABLE_PCRE2POSIX=OFF -DENABLE_LIBGCC=OFF -DENABLE_CNG=OFF -DENABLE_TAR=OFF -DENABLE_CPIO=OFF \
          -DENABLE_CAT=OFF -DENABLE_UNZIP=OFF -DENABLE_XATTR=OFF -DENABLE_ACL=OFF -DENABLE_ICONV=OFF -DENABLE_TEST=OFF \
          -DPOSIX_REGEX_LIB=NONE
    ninja -C "$B/b_libarchive" -j"$J" install

    mkdir -p "$P/licenses"
    cp "$B/SDL3-3.4.18/LICENSE.txt" "$P/licenses/SDL3.txt"
    cp "$B/unshield-1.6.2/LICENSE" "$P/licenses/unshield.txt"
    cp "$B/libarchive-3.8.11/COPYING" "$P/licenses/libarchive.txt"
    cp "$B/zlib-1.3.2/LICENSE" "$P/licenses/zlib.txt"
    cat "$B/xz-5.8.4/COPYING" "$B/xz-5.8.4/COPYING.0BSD" > "$P/licenses/xz.txt"
    touch "$P/.complete"
}

# OpenAL Soft as reG2's packages build it (port/packaging/deps.sh): no audio backend, it renders into SDL's mix
# through its loopback device.
build_openal() {
    unpack openal-soft-1.25.2.tar.gz
    # shellcheck disable=SC2086
    cmake -S "$B/openal-soft-1.25.2" -B "$B/b_openal" $C -DCMAKE_MACOSX_BUNDLE=OFF -DALSOFT_OSX_FRAMEWORK=OFF \
          -DALSOFT_UTILS=OFF -DALSOFT_EXAMPLES=OFF -DALSOFT_TESTS=OFF -DALSOFT_NO_CONFIG_UTIL=ON \
          -DALSOFT_UPDATE_BUILD_VERSION=OFF -DALSOFT_INSTALL=ON -DALSOFT_INSTALL_CONFIG=OFF \
          -DALSOFT_INSTALL_HRTF_DATA=OFF -DALSOFT_INSTALL_AMBDEC_PRESETS=OFF -DALSOFT_INSTALL_EXAMPLES=OFF \
          -DALSOFT_INSTALL_UTILS=OFF -DALSOFT_BACKEND_COREAUDIO=OFF -DALSOFT_BACKEND_PIPEWIRE=OFF \
          -DALSOFT_BACKEND_PULSEAUDIO=OFF -DALSOFT_BACKEND_ALSA=OFF -DALSOFT_BACKEND_OSS=OFF \
          -DALSOFT_BACKEND_SNDIO=OFF -DALSOFT_BACKEND_JACK=OFF -DALSOFT_BACKEND_PORTAUDIO=OFF \
          -DALSOFT_BACKEND_SDL2=OFF -DALSOFT_BACKEND_SDL3=OFF -DALSOFT_BACKEND_WAVE=OFF -DALSOFT_ENABLE_MODULES=OFF \
          -DHAVE_WFUNCTION_EFFECTS=OFF "-DCMAKE_SHARED_LINKER_FLAGS=-framework CoreFoundation"
    ninja -C "$B/b_openal" -j"$J" install
    mkdir -p "$P/licenses"
    cp "$B/openal-soft-1.25.2/COPYING" "$P/licenses/OpenAL-Soft.txt"
}

case $WHICH in
    device | simulator) build_platform "$WHICH" ;;
    all) build_platform device; build_platform simulator ;;
    *) echo "usage: ios-build-deps.sh [device|simulator|all]" >&2; exit 1 ;;
esac

#!/bin/bash
# From a Sonic Free Riders (USA, Europe) disc image to an iOS IPA, on an Apple
# Silicon Mac with Xcode, CMake, Ninja and Python 3 (docs/ios.md).
#
# Usage: ios/build_ios.sh "path/to/Sonic Free Riders (USA, Europe) (En,Ja,Fr,De,Es,It).iso"
#    or: ios/build_ios.sh "path/to/a folder with the disc's files (default.xex, ...)"
# Environment: JOBS (default 2), VERSION (default 0.9.0), BUILD (default 1),
#   SKIP_HOST=1 to reuse out/build/macos, IPA (output path).
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
iso="${1:?usage: ios/build_ios.sh <disc image or folder>}"
jobs="${JOBS:-2}"
cd "$root"

python3 scripts/bootstrap.py
python3 scripts/fetch_ios_dependencies.py

if [ "${SKIP_HOST:-0}" != 1 ]; then
    echo "== host tools"
    cmake -S . -B out/build/macos -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
    nice -n 19 ninja -C out/build/macos -j "$jobs" XenonRecomp sfr_image_dump
fi

if [ ! -f out/recomp/diagnostic/report.json ]; then
    echo "== game code"
    if [ ! -f private/game/default.xex ]; then
        if [ -d "$iso" ]; then
            mkdir -p private/game && cp "$iso/default.xex" private/game/
        else
            python3 scripts/rom_tool.py extract --iso "$iso" --output private/game --path default.xex
        fi
    fi
    python3 scripts/prepare_recomp.py --host out/build/macos
fi

echo "== iOS build"
cmake -S . -B out/build/ios -G Ninja -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
    -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DBUILD_TESTING=OFF \
    -DCMAKE_C_FLAGS="-ffile-prefix-map=$root/=" -DCMAKE_CXX_FLAGS="-ffile-prefix-map=$root/=" \
    -DSFR_BUILD_DIAGNOSTIC=ON -DSFR_DIAGNOSTIC_DIR="$root/out/recomp/diagnostic"
nice -n 19 ninja -C out/build/ios -j "$jobs" sfr_launcher sfr_cpu_diagnostic SDL2

echo "== package"
python3 ios/package_ios.py --build out/build/ios --version "${VERSION:-1.0.0}" --build-number "${BUILD:-1}" \
    --output "${IPA:-out/ios/SonicFreeRiders-iOS-${VERSION:-1.0.0}.ipa}"

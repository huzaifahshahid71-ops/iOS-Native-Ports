#!/usr/bin/env bash
set -euo pipefail
PORT_DIR="$(cd "$(dirname "${BASH_SOURCE}")/.." && pwd)"
WORK_DIR="${WORK_DIR:-$PORT_DIR/.work}"
DEPS_DIR="${DEPS_DIR:-$WORK_DIR/deps-ios}"
REPO_DIR="$WORK_DIR/DefJamFFNY-recomp"
IPA_OUT="${IPA_OUT:-$HOME/Desktop/DefJamFFNY-iOS-Lite.ipa}"
mkdir -p "$WORK_DIR" "$DEPS_DIR"
if [ ! -d "$REPO_DIR/.git" ]; then
  gh repo clone vyanhursky/DefJamFFNY-recomp "$REPO_DIR" -- --recursive
fi
if [ ! -f "$DEPS_DIR/SDL3-ios-vk/lib/libSDL3.a" ]; then
  gh repo clone libsdl-org/SDL "$DEPS_DIR/SDL3-src" -- --depth 1 --branch release-3.2.8
  cmake -S "$DEPS_DIR/SDL3-src" -B "$DEPS_DIR/SDL3-build" -G Ninja -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCMAKE_BUILD_TYPE=Release -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_VULKAN=ON -DSDL_METAL=ON -DSDL_OPENGLES=OFF -DSDL_TESTS=OFF -DCMAKE_INSTALL_PREFIX="$DEPS_DIR/SDL3-ios-vk"
  cmake --build "$DEPS_DIR/SDL3-build" --target install -j"$(sysctl -n hw.ncpu)"
fi

if [ ! -d "$DEPS_DIR/MoltenVK" ]; then
  gh release download -R KhronosGroup/MoltenVK -p "MoltenVK-all.tar" -D "$DEPS_DIR"
  tar -xf "$DEPS_DIR/MoltenVK-all.tar" -C "$DEPS_DIR"
fi
python3 "$PORT_DIR/patches/apply_ios_port.py" "$REPO_DIR" "$DEPS_DIR"
rm -rf "$REPO_DIR/build-ios" && cmake -S "$REPO_DIR" -B "$REPO_DIR/build-ios" -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCMAKE_C_FLAGS_RELEASE="-O3 -DNDEBUG -ffast-math" -DCMAKE_CXX_FLAGS_RELEASE="-O3 -DNDEBUG -ffast-math" -DCMAKE_PREFIX_PATH="$DEPS_DIR/SDL3-ios-vk" -DSDL3_DIR="$DEPS_DIR/SDL3-ios-vk/lib/cmake/SDL3"
xcodebuild -project "$REPO_DIR/build-ios/defjam_recomp.xcodeproj" -scheme defjam_recomp -configuration Release -sdk iphoneos -arch arm64 CODE_SIGN_IDENTITY="" CODE_SIGNING_REQUIRED=NO CODE_SIGNING_ALLOWED=NO -jobs "$(sysctl -n hw.ncpu)"
rm -rf "$REPO_DIR/build-ios/ipa_stage" "$IPA_OUT" && mkdir -p "$REPO_DIR/build-ios/ipa_stage/Payload" && cp -R "$REPO_DIR/build-ios/Release-iphoneos/defjam_recomp.app" "$REPO_DIR/build-ios/ipa_stage/Payload/"
"$PORT_DIR/scripts/make_ios_icon.sh" "$PORT_DIR/ios/AppIcon.png" "$REPO_DIR/build-ios/ipa_stage/Payload/defjam_recomp.app"
plutil -convert xml1 "$REPO_DIR/build-ios/ipa_stage/Payload/defjam_recomp.app/Info.plist" && (cd "$REPO_DIR/build-ios/ipa_stage" && zip -qry "$IPA_OUT" Payload) && ls -lh "$IPA_OUT"

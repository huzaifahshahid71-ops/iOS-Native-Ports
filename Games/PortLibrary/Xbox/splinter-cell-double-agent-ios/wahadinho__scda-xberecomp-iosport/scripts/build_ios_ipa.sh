#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

if [ ! -d "build-ios/scda.xcodeproj" ]; then
  echo "==> Generating Xcode project in build-ios/..."
  CMAKE_EXTRA=()
  [ -d "$PWD/ios/glslang" ] && CMAKE_EXTRA+=("-DFETCHCONTENT_SOURCE_DIR_GLSLANG=$PWD/ios/glslang")
  [ -d "$PWD/build-macos/_deps/imgui-src" ] && CMAKE_EXTRA+=("-DFETCHCONTENT_SOURCE_DIR_IMGUI=$PWD/build-macos/_deps/imgui-src")
  [ -d "$PWD/build-macos/_deps/opus-src" ] && CMAKE_EXTRA+=("-DFETCHCONTENT_SOURCE_DIR_OPUS=$PWD/build-macos/_deps/opus-src")
  [ -d "$PWD/build-macos/_deps/sdl3-src" ] && CMAKE_EXTRA+=("-DFETCHCONTENT_SOURCE_DIR_SDL3=$PWD/build-macos/_deps/sdl3-src")
  [ -d "$PWD/build-macos/_deps/tomlplusplus-src" ] && CMAKE_EXTRA+=("-DFETCHCONTENT_SOURCE_DIR_TOMLPLUSPLUS=$PWD/build-macos/_deps/tomlplusplus-src")
  cmake -S . -B build-ios -G Xcode \
    -DCMAKE_SYSTEM_NAME=iOS \
    -DCMAKE_OSX_SYSROOT=iphoneos \
    -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 \
    "${CMAKE_EXTRA[@]}"
fi

echo "==> Building SCDA for iOS (arm64 Release)..."
xcodebuild -project build-ios/scda.xcodeproj -scheme SCDA -configuration Release \
  -sdk iphoneos -arch arm64 -jobs 8 \
  CODE_SIGN_IDENTITY="" CODE_SIGNING_REQUIRED=NO CODE_SIGNING_ALLOWED=NO build

rm -rf /tmp/SCDA_Payload "$HOME/Desktop/SCDA_iOS_Lite.ipa" "$HOME/Desktop/SCDA_iOS_Full.ipa"
mkdir -p /tmp/SCDA_Payload/Payload
cp -R build-ios/Release-iphoneos/SCDA.app /tmp/SCDA_Payload/Payload/

if [ -f "icon.png" ]; then
  echo "==> Generating iOS & iPadOS Home Screen icons..."
  mkdir -p ios/Icons
  sips -z 120 120 icon.png --out "ios/Icons/AppIcon60x60@2x.png" >/dev/null
  sips -z 180 180 icon.png --out "ios/Icons/AppIcon60x60@3x.png" >/dev/null
  sips -z 152 152 icon.png --out "ios/Icons/AppIcon76x76@2x~ipad.png" >/dev/null
  sips -z 167 167 icon.png --out "ios/Icons/AppIcon83.5x83.5@2x~ipad.png" >/dev/null
  sips -z 1024 1024 icon.png --out "ios/Icons/AppIcon1024x1024.png" >/dev/null
  cp -f ios/Icons/*.png /tmp/SCDA_Payload/Payload/SCDA.app/
fi

PLIST="/tmp/SCDA_Payload/Payload/SCDA.app/Info.plist"
/usr/libexec/PlistBuddy -c "Delete :LSApplicationCategoryType" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Add :LSApplicationCategoryType string public.app-category.games" "$PLIST"
/usr/libexec/PlistBuddy -c "Delete :LSSupportsGameMode" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Add :LSSupportsGameMode bool true" "$PLIST"
/usr/libexec/PlistBuddy -c "Delete :UIFileSharingEnabled" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Add :UIFileSharingEnabled bool true" "$PLIST"
/usr/libexec/PlistBuddy -c "Delete :LSSupportsOpeningDocumentsInPlace" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Add :LSSupportsOpeningDocumentsInPlace bool true" "$PLIST"
/usr/libexec/PlistBuddy -c "Delete :CFBundleIcons" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Delete :CFBundleIcons~ipad" "$PLIST" 2>/dev/null || true
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons dict" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons:CFBundlePrimaryIcon dict" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons:CFBundlePrimaryIcon:CFBundleIconFiles array" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons:CFBundlePrimaryIcon:CFBundleIconFiles:0 string AppIcon60x60" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad dict" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad:CFBundlePrimaryIcon dict" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad:CFBundlePrimaryIcon:CFBundleIconFiles array" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad:CFBundlePrimaryIcon:CFBundleIconFiles:0 string AppIcon60x60" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad:CFBundlePrimaryIcon:CFBundleIconFiles:1 string AppIcon76x76" "$PLIST"
/usr/libexec/PlistBuddy -c "Add :CFBundleIcons~ipad:CFBundlePrimaryIcon:CFBundleIconFiles:2 string AppIcon83.5x83.5" "$PLIST"

echo "==> Packaging SCDA_iOS_Lite.ipa..."
(cd /tmp/SCDA_Payload && zip -qry "$HOME/Desktop/SCDA_iOS_Lite.ipa" Payload)

if [ -d "assets" ]; then
  echo "==> Packaging SCDA_iOS_Full.ipa (with assets)..."
  ln -s "$PWD/assets" /tmp/SCDA_Payload/Payload/SCDA.app/assets
  (cd /tmp/SCDA_Payload && zip -qr0 "$HOME/Desktop/SCDA_iOS_Full.ipa" Payload)
fi

rm -rf /tmp/SCDA_Payload
ls -lh "$HOME/Desktop"/SCDA_iOS_*.ipa

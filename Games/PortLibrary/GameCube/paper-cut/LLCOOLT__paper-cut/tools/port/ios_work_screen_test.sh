#!/bin/bash
# Builds tools/port/ios_work_screen_test.mm for the iOS simulator, runs it on a booted simulator, takes
# screenshots while the screen is up. Usage: tools/port/ios_work_screen_test.sh <out dir>  (from the repo root)
set -e
OUT=${1:-/tmp/iws}
rm -rf "$OUT"; mkdir -p "$OUT/WorkScreen.app"
SDK=$(xcrun --sdk iphonesimulator --show-sdk-path)
T="-target arm64-apple-ios16.0-simulator -isysroot $SDK -Iport/include"
xcrun clang -fobjc-arc $T -c port/ios/ios_work_screen.m -o "$OUT/ws.o"
xcrun clang++ -std=c++20 -fobjc-arc $T tools/port/ios_work_screen_test.mm port/settings/features/app_data_core.cpp \
  "$OUT/ws.o" -framework UIKit -framework Foundation -framework CoreText -lz -o "$OUT/WorkScreen.app/WorkScreen"
rm -f "$OUT/ws.o"
cat > "$OUT/WorkScreen.app/Info.plist" <<PL
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>io.github.ttyd-port.workscreen</string>
<key>CFBundleExecutable</key><string>WorkScreen</string>
<key>CFBundleName</key><string>WorkScreen</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>1</string>
<key>CFBundleShortVersionString</key><string>1.0</string>
<key>LSRequiresIPhoneOS</key><true/>
<key>UILaunchScreen</key><dict/>
<key>UISupportedInterfaceOrientations</key><array><string>UIInterfaceOrientationLandscapeLeft</string><string>UIInterfaceOrientationLandscapeRight</string></array>
</dict></plist>
PL
cp port/assets/icon/papercut-256.png "$OUT/WorkScreen.app/start_screen_logo.png"
cp port/assets/fonts/Fredoka-Bold.ttf port/assets/fonts/Fredoka-Medium.ttf "$OUT/WorkScreen.app/"
codesign -f -s - "$OUT/WorkScreen.app"
echo built

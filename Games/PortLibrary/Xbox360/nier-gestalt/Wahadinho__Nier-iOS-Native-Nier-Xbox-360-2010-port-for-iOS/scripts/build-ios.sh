#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/out/build/ios-arm64"
APP_DIR="$BUILD_DIR/NieR Gestalt.app"
OUT_IPA="$ROOT_DIR/out/Nier_Gestalt_Lite.ipa"
ICON_SRC="$ROOT_DIR/icon.png"
TMP_STAGE="/tmp/nier_ios_stage"

echo "==> [1/4] Force re-linking SDK dylibs and building iOS target..."
rm -f "$BUILD_DIR/sdk-out/librexruntime.dylib" "$BUILD_DIR/sdk-out/librexgpu-xenos.dylib" \
      "$APP_DIR/librexruntime.dylib" "$APP_DIR/librexgpu-xenos.dylib" "$APP_DIR/NieR Gestalt"
cmake --build "$BUILD_DIR" --target rexruntime nier_renut_gpu nier -j"$(sysctl -n hw.ncpu)"

echo "==> [2/4] Staging NieR.app and configuring Info.plist..."
rm -rf "$TMP_STAGE"
mkdir -p "$TMP_STAGE/Payload" "$ROOT_DIR/out"
cp -R "$APP_DIR" "$TMP_STAGE/Payload/NieR.app"
STAGED_APP="$TMP_STAGE/Payload/NieR.app"
PLIST="$STAGED_APP/Info.plist"

mkdir -p "$STAGED_APP/Frameworks"
cp -f "$STAGED_APP/librexruntime.dylib" "$STAGED_APP/Frameworks/"
cp -f "$STAGED_APP/librexgpu-xenos.dylib" "$STAGED_APP/Frameworks/"
cp -f "$STAGED_APP/vulkan/lib/libvulkan.1.dylib" "$STAGED_APP/Frameworks/"
cp -f "$STAGED_APP/vulkan/lib/libMoltenVK.dylib" "$STAGED_APP/Frameworks/"
install_name_tool -add_rpath "@executable_path/Frameworks" "$STAGED_APP/NieR Gestalt" 2>/dev/null || true

python3 - "$PLIST" << 'PY'
import plistlib, sys
p = sys.argv[1]
with open(p, "rb") as f:
    d = plistlib.load(f)

d["CFBundleDisplayName"] = "NieR"
d["CFBundleName"] = "NieR"
d["CFBundleIdentifier"] = "www." + "vrkutak." + "com.nier"
d["MinimumOSVersion"] = "16.0"
d["UIFileSharingEnabled"] = True
d["LSSupportsOpeningDocumentsInPlace"] = True
d["UIRequiresFullScreen"] = True
d["UIStatusBarHidden"] = True
d["UIViewControllerBasedStatusBarAppearance"] = False
d["LSSupportsGameMode"] = True
d["GCSupportsControllerUserInteraction"] = True
d["GCSupportedGameControllers"] = [{"ProfileName": "ExtendedGamepad"}]
d["UIDeviceFamily"] = [1, 2]
d["UISupportedInterfaceOrientations"] = [
    "UIInterfaceOrientationLandscapeLeft",
    "UIInterfaceOrientationLandscapeRight",
]
d["UISupportedInterfaceOrientations~ipad"] = [
    "UIInterfaceOrientationLandscapeLeft",
    "UIInterfaceOrientationLandscapeRight",
]
with open(p, "wb") as f:
    plistlib.dump(d, f)
PY

echo "==> [3/4] Embedding opaque AppIcon..."
if [ -f "$ICON_SRC" ]; then
    swift - "$ICON_SRC" "$STAGED_APP" << 'SWIFT'
import AppKit
import Foundation

let srcPath = CommandLine.arguments[1]
let outDir = CommandLine.arguments[2]
guard let img = NSImage(contentsOfFile: srcPath) else { exit(1) }

let sizes: [(String, Int)] = [
    ("AppIcon60x60@2x.png", 120),
    ("AppIcon60x60@3x.png", 180),
    ("AppIcon76x76@2x~ipad.png", 152),
    ("AppIcon83.5x83.5@2x~ipad.png", 167),
]

for (name, px) in sizes {
    let rep = NSBitmapImageRep(
        bitmapDataPlanes: nil, pixelsWide: px, pixelsHigh: px,
        bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false,
        colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0
    )!
    NSGraphicsContext.saveGraphicsState()
    NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: rep)
    NSColor.black.setFill()
    NSRect(x: 0, y: 0, width: px, height: px).fill()
    img.draw(in: NSRect(x: 0, y: 0, width: px, height: px),
             from: .zero, operation: .sourceOver, fraction: 1.0)
    NSGraphicsContext.restoreGraphicsState()
    let data = rep.representation(using: .png, properties: [:])!
    try! data.write(to: URL(fileURLWithPath: "\(outDir)/\(name)"))
}
SWIFT

    python3 - "$PLIST" << 'PY'
import plistlib, sys
p = sys.argv[1]
with open(p, "rb") as f:
    d = plistlib.load(f)
d["CFBundleIcons"] = {
    "CFBundlePrimaryIcon": {
        "CFBundleIconFiles": ["AppIcon60x60"]
    }
}
d["CFBundleIcons~ipad"] = {
    "CFBundlePrimaryIcon": {
        "CFBundleIconFiles": ["AppIcon60x60", "AppIcon76x76", "AppIcon83.5x83.5"]
    }
}
with open(p, "wb") as f:
    plistlib.dump(d, f)
PY
    echo "    Opaque AppIcon embedded from $ICON_SRC"
fi

echo "==> [4/4] Signing dylibs and packaging $OUT_IPA..."
install_name_tool -id "@rpath/libMoltenVK.dylib" "$STAGED_APP/Frameworks/libMoltenVK.dylib" 2>/dev/null || true
install_name_tool -id "@rpath/libMoltenVK.dylib" "$STAGED_APP/vulkan/lib/libMoltenVK.dylib" 2>/dev/null || true
find "$STAGED_APP" -name "*.dylib" -exec codesign --force --sign - {} \;
codesign --force --sign - "$STAGED_APP"

rm -f "$OUT_IPA"
(cd "$TMP_STAGE" && zip -qr "$OUT_IPA" Payload)
rm -rf "$TMP_STAGE"

echo "DONE! Built: $OUT_IPA ($(du -h "$OUT_IPA" | cut -f1))"

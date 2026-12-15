#!/usr/bin/env bash
set -euo pipefail
SRC_PNG="$1"
APP_DIR="$2"
TMP_DIR="$(mktemp -d)"
ICONSET="$TMP_DIR/Assets.xcassets/AppIcon.appiconset"
mkdir -p "$ICONSET"
sips -z 120 120 "$SRC_PNG" --out "$ICONSET/icon_60@2x.png" >/dev/null
sips -z 180 180 "$SRC_PNG" --out "$ICONSET/icon_60@3x.png" >/dev/null
sips -z 152 152 "$SRC_PNG" --out "$ICONSET/icon_76@2x.png" >/dev/null
sips -z 167 167 "$SRC_PNG" --out "$ICONSET/icon_83.5@2x.png" >/dev/null
sips -z 1024 1024 "$SRC_PNG" --out "$ICONSET/icon_1024.png" >/dev/null
cp "$ICONSET/icon_60@2x.png" "$APP_DIR/AppIcon60x60@2x.png"
cp "$ICONSET/icon_76@2x.png" "$APP_DIR/AppIcon76x76@2x~ipad.png"
cp "$ICONSET/icon_83.5@2x.png" "$APP_DIR/AppIcon83.5x83.5@2x~ipad.png"
cat << 'EOF' > "$ICONSET/Contents.json"
{"images": [{"size": "60x60", "idiom": "iphone", "filename": "icon_60@2x.png", "scale": "2x"}, {"size": "60x60", "idiom": "iphone", "filename": "icon_60@3x.png", "scale": "3x"}, {"size": "76x76", "idiom": "ipad", "filename": "icon_76@2x.png", "scale": "2x"}, {"size": "83.5x83.5", "idiom": "ipad", "filename": "icon_83.5@2x.png", "scale": "2x"}, {"size": "1024x1024", "idiom": "ios-marketing", "filename": "icon_1024.png", "scale": "1x"}], "info": {"version": 1, "author": "xcode"}}
EOF
xcrun actool "$TMP_DIR/Assets.xcassets" --compile "$APP_DIR" --platform iphoneos --minimum-deployment-target 15.0 --app-icon AppIcon --output-partial-info-plist "$TMP_DIR/assetcatalog.plist" >/dev/null
/usr/libexec/PlistBuddy -c "Merge $TMP_DIR/assetcatalog.plist" "$APP_DIR/Info.plist"
rm -rf "$TMP_DIR"

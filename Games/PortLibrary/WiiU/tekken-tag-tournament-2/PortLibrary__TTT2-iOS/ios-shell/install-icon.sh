#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
app="$1"; platform="${2:-iphoneos}"
partial="$(mktemp /tmp/ttt2-icon.XXXXXX)"
trap 'rm -f "$partial"' EXIT
xcrun actool ios-shell/Assets.xcassets --compile "$app" --platform "$platform" --minimum-deployment-target 17.0 --target-device iphone --target-device ipad --app-icon AppIcon --output-partial-info-plist "$partial" --output-format human-readable-text --notices --warnings
python3 - "$app/Info.plist" "$partial" <<'PY'
import plistlib,sys
with open(sys.argv[1],'rb') as f: p=plistlib.load(f)
with open(sys.argv[2],'rb') as f: p.update(plistlib.load(f))
with open(sys.argv[1],'wb') as f: plistlib.dump(p,f)
PY

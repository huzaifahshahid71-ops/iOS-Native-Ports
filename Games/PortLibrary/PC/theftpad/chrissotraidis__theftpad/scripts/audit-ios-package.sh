#!/usr/bin/env bash
# audit-ios-package.sh <TheftPad.ipa>: rejects an IPA that holds GTA2 game data, saves, logs, signing material, a
# personal path or a credential, or that is not an arm64 iOS 16 app with TheftPad's frameworks and notices.
set -euo pipefail

ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
. "$ROOT/scripts/pins.sh"
IPA="${1:?usage: scripts/audit-ios-package.sh <TheftPad.ipa>}"

fail() {
    echo "iOS package audit failed: $*" >&2
    exit 1
}

[[ -f "$IPA" ]] || fail "IPA not found: $IPA"
unzip -tq "$IPA" >/dev/null || fail "ZIP integrity check failed"
entries="$(unzip -Z1 "$IPA")"
for required in TheftPad Info.plist Frameworks/SDL3.framework/SDL3 Frameworks/reg2.framework/reg2 Frameworks/libopenal.1.dylib \
                Notices/TheftPad-LICENSE.txt Notices/THIRD_PARTY_NOTICES.md Notices/reG2-LICENSE.txt \
                Notices/reG2-NOTICE.txt Notices/libbink-LICENSE.txt Notices/SDL3.txt Notices/OpenAL-Soft.txt; do
    grep -Fxq "Payload/TheftPad.app/$required" <<<"$entries" || fail "missing $required"
done
if grep -Eq '(^|/)\.\.(/|$)|^/|(^|/)__MACOSX(/|$)' <<<"$entries"; then
    fail "archive contains an unsafe path"
fi
# GTA2's file types: maps, styles, scripts, text, sound banks, music, movies, the game's executables and saves.
if grep -Eiq '\.(gmp|sty|scr|mmp|gxt|gci|raw|sdt|wav|bik|tga|seq|exe|dll|m3d|svg|log|mobileprovision|p12|p8|pem|key|cer)$|(^|/)(GTAudio|player|data)/|gta2_registry\.ini|(^|/)_CodeSignature(/|$)' <<<"$entries"; then
    fail "archive contains game data, a save, a log or signing material"
fi

STAGE="$ROOT/build/package-audit/$(date +%Y%m%d-%H%M%S)-$$"
mkdir -p "$STAGE"
unzip -q "$IPA" -d "$STAGE"
app="$STAGE/Payload/TheftPad.app"
[[ "$(find "$STAGE/Payload" -mindepth 1 -maxdepth 1 -type d -name '*.app' | wc -l | tr -d ' ')" = 1 ]] ||
    fail "IPA must contain exactly one app"
for binary in "$app/TheftPad" "$app/Frameworks/SDL3.framework/SDL3" "$app/Frameworks/reg2.framework/reg2" \
              "$app/Frameworks/libopenal.1.dylib"; do
    [[ "$(lipo -archs "$binary")" = arm64 ]] || fail "not arm64-only: $binary"
    vtool -show-build "$binary" | grep -Eq 'platform +IOS$' || fail "not an iPhoneOS product: $binary"
    vtool -show-build "$binary" | grep -Eq "minos +$TP_IOS_DEPLOYMENT_TARGET\$" ||
        fail "minimum OS is not iOS $TP_IOS_DEPLOYMENT_TARGET: $binary"
    codesign --verify --strict "$binary" >/dev/null 2>&1 && fail "still signed: $binary"
    if LC_ALL=C strings -a "$binary" | grep -E '/Users/|/Volumes/|github_pat_|gh[pousr]_[A-Za-z0-9]{20}|AKIA[0-9A-Z]{16}' >/dev/null; then
        fail "personal path or likely credential in $binary"
    fi
done
plist() { /usr/libexec/PlistBuddy -c "Print :$1" "$app/Info.plist"; }
[[ "$(plist CFBundleIdentifier)" = com.theftpad.TheftPad ]] || fail "unexpected bundle identifier"
[[ "$(plist CFBundleShortVersionString)" = "$TP_VERSION" ]] || fail "unexpected app version"
[[ "$(plist MinimumOSVersion)" = "$TP_IOS_DEPLOYMENT_TARGET" ]] || fail "Info.plist minimum OS"
[[ "$(plist TPReG2Revision)" = "$REG2_COMMIT" ]] || fail "reG2 revision does not match scripts/pins.sh"
[[ "$(plist UIFileSharingEnabled)" = true ]] || fail "Files-visible Documents sharing is not enabled"
[[ ! -f "$app/embedded.mobileprovision" ]] || fail "unsigned package contains a provisioning profile"

echo "iOS package audit passed: $IPA"

#!/bin/sh
# ios-build-app.sh [device|simulator] [Debug|Release]: the TheftPad app around reg2.framework (ios-build-engine.sh),
# from apple/ios/project.yml with XcodeGen. Simulator builds are unsigned for the Simulator; device builds sign with
# automatic signing when TP_DEVELOPMENT_TEAM is set, else stay unsigned for package-ios.sh.
# Output: build/ios-app/<platform>/DerivedData/Build/Products/<configuration>-<sdk>/TheftPad.app.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
. "$ROOT/scripts/pins.sh"
PLATFORM=${1:-simulator}
CONFIGURATION=${2:-Release}
case $PLATFORM in
    device) SDK=iphoneos; DESTINATION="generic/platform=iOS" ;;
    simulator) SDK=iphonesimulator; DESTINATION="generic/platform=iOS Simulator" ;;
    *) echo "usage: ios-build-app.sh [device|simulator] [Debug|Release]" >&2; exit 1 ;;
esac
"$ROOT/scripts/ios-build-engine.sh" "$PLATFORM"

OUT="$ROOT/build/ios-app/$PLATFORM"
mkdir -p "$OUT" "$ROOT/build/ios-app/Notices"
# The licences the app carries: TheftPad's, reG2's and its notice, and the bundled libraries'.
cp "$ROOT/LICENSE" "$ROOT/build/ios-app/Notices/TheftPad-LICENSE.txt"
cp "$ROOT/THIRD_PARTY_NOTICES.md" "$ROOT/build/ios-app/Notices/THIRD_PARTY_NOTICES.md"
cp "$ROOT/build/upstream/reG2/port/LICENSE" "$ROOT/build/ios-app/Notices/reG2-LICENSE.txt"
cp "$ROOT/build/upstream/reG2/port/NOTICE" "$ROOT/build/ios-app/Notices/reG2-NOTICE.txt"
cp "$ROOT/build/upstream/reG2/port/3rdParty/libbink/LICENSE" "$ROOT/build/ios-app/Notices/libbink-LICENSE.txt"
cp "$ROOT/build/ios-deps/$PLATFORM/licenses/"*.txt "$ROOT/build/ios-app/Notices/"

export TP_ROOT="$ROOT" TP_DEPS="$ROOT/build/ios-deps/$PLATFORM" TP_ENGINE="$ROOT/build/ios-engine/$PLATFORM"
export TP_VERSION TP_REG2_REVISION="$REG2_COMMIT"
TP_BUILD_NUMBER=$(git -C "$ROOT" rev-list --count HEAD 2>/dev/null || echo 1)
export TP_BUILD_NUMBER
xcodegen generate --quiet --spec "$ROOT/apple/ios/project.yml" --project "$OUT" --project-root "$OUT"

if [ "$PLATFORM" = device ] && [ -n "${TP_DEVELOPMENT_TEAM:-}" ]; then
    set -- DEVELOPMENT_TEAM="$TP_DEVELOPMENT_TEAM" -allowProvisioningUpdates
else
    set -- CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO CODE_SIGN_IDENTITY=
fi
xcodebuild -project "$OUT/TheftPad.xcodeproj" -scheme TheftPad -configuration "$CONFIGURATION" -sdk "$SDK" \
    -destination "$DESTINATION" -derivedDataPath "$OUT/DerivedData" "$@" build
echo "ios-build-app: $OUT/DerivedData/Build/Products/$CONFIGURATION-$SDK/TheftPad.app"

#!/bin/sh
# ios-uitest.sh [test name] [simulator name]: builds TheftPad and its UI tests for the Simulator, runs them on the
# named Simulator (default "TheftPad iPad Pro 13"), and exports the screenshots to build/uitest/<test>/.
# Variables named TEST_RUNNER_GTA2_* reach the app as GTA2_* (reG2's unattended-run options).
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TEST=${1:-}
SIMULATOR=${2:-TheftPad iPad Pro 13}
"$ROOT/scripts/ios-build-app.sh" simulator Debug > "$ROOT/build/ios-app-sim.log"
RUN="${TEST:-all}-$(date +%Y%m%d-%H%M%S)"
RESULT="$ROOT/build/uitest/$RUN.xcresult"
mkdir -p "$ROOT/build/uitest"
set -- -project "$ROOT/build/ios-app/simulator/TheftPad.xcodeproj" -scheme TheftPad -configuration Debug \
    -destination "platform=iOS Simulator,name=$SIMULATOR" -derivedDataPath "$ROOT/build/ios-app/simulator/DerivedData" \
    -resultBundlePath "$RESULT" CODE_SIGNING_ALLOWED=NO
[ -n "$TEST" ] && set -- "$@" "-only-testing:TheftPadUITests/TheftPadUITests/$TEST"
STATUS=0
xcodebuild test "$@" > "$ROOT/build/uitest/$RUN.log" 2>&1 || STATUS=$?
cat "$ROOT/build/uitest/$RUN.log"
# xcodebuild sometimes runs a stale test bundle that holds no test of that name, and reports success.
if [ $STATUS -eq 0 ] && grep -q 'Executed 0 tests' "$ROOT/build/uitest/$RUN.log"; then
    echo "ios-uitest: no test ran" >&2
    STATUS=66
fi
OUT="$ROOT/build/uitest/$RUN"
mkdir -p "$OUT"
xcrun xcresulttool export attachments --path "$RESULT" --output-path "$OUT" > /dev/null
echo "ios-uitest: result $RESULT, screenshots in $OUT"
exit $STATUS

#!/bin/sh
# ios-uitest-suite.sh [simulator name] [GTA2 folder]: every TheftPad UI test, each in the start state it needs, on one
# Simulator; a summary in build/uitest/suite-<time>.txt. The first-launch and import tests reinstall the app empty.
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SIMULATOR=${1:-TheftPad iPhone 17 Pro}
GAME=${2:-$ROOT/ref/Grand Theft Auto 2}
APP="$ROOT/build/ios-app/simulator/DerivedData/Build/Products/Debug-iphonesimulator/TheftPad.app"
SUMMARY="$ROOT/build/uitest/suite-$(date +%Y%m%d-%H%M%S).txt"
mkdir -p "$ROOT/build/uitest"
FAILED=0

run() {
    if "$ROOT/scripts/ios-uitest.sh" "$1" "$SIMULATOR" > "$ROOT/build/uitest/suite-$1.log" 2>&1; then
        echo "pass $1" | tee -a "$SUMMARY"
    else
        echo "FAIL $1" | tee -a "$SUMMARY"
        FAILED=1
    fi
}

"$ROOT/scripts/ios-build-app.sh" simulator Debug > "$ROOT/build/ios-app-sim.log" 2>&1 || { echo "build failed" >&2; exit 1; }
echo "TheftPad UI suite on $SIMULATOR, $(git -C "$ROOT" rev-parse --short HEAD)" > "$SUMMARY"

# An empty app: the first-launch screen, then the import from Files › TheftPad › Import.
xcrun simctl uninstall "$SIMULATOR" com.theftpad.TheftPad 2>/dev/null
xcrun simctl install "$SIMULATOR" "$APP"
run testFirstLaunchScreen
CONTAINER=$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)
mkdir -p "$CONTAINER/Documents/Import/GTA2"
rsync -a "$GAME/data" "$CONTAINER/Documents/Import/GTA2/"
run testImportFromTheftPadFolder

# The imported game, with the Simulator's settings (sim-seed-game-data.sh): start menu tests.
"$ROOT/scripts/sim-seed-game-data.sh" "$GAME" "$SIMULATOR" > /dev/null
REGISTRY="$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)/Library/Application Support/TheftPad/GTA2/gta2_registry.ini"
grep -q port_style_chosen "$REGISTRY" || printf '\n[HKLM\\SOFTWARE\\DMA Design Ltd\\GTA2\\Screen]\nport_style_chosen = dword:00000001\ngl_ambient_occlusion = dword:00000000\nport_autosave = dword:00000001\n' >> "$REGISTRY"
for test in testMenusAndSettings testMenuActions testThreeDotMenuStructure testTouchControlsPlayTheGame \
            testAllControlsLayout testLayoutEditorAndLeftHanded testSaveAndQuitByTouch testLoadSavedGameByTouch; do
    run $test
done

# Straight into Residential, beside parked cars.
"$ROOT/scripts/sim-play-city.sh" ste "$SIMULATOR" > /dev/null
run testInterfaceLayout
run testDrivingByTouch
# reG2's TWIN STICK controls show the aim stick.
REGISTRY="$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)/Library/Application Support/TheftPad/GTA2/gta2_registry.ini"
sed -i '' '/^port_controls = /d' "$REGISTRY"
sed -i '' 's/^\[HKLM\\SOFTWARE\\DMA Design Ltd\\GTA2\\Screen\]$/&\
port_controls = dword:00000001/' "$REGISTRY"
run testTwinStickShowsAimStick
REGISTRY="$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)/Library/Application Support/TheftPad/GTA2/gta2_registry.ini"
sed -i '' 's/^port_controls = dword:00000001/port_controls = dword:00000000/' "$REGISTRY"
"$ROOT/scripts/sim-play-city.sh" off "$SIMULATOR" > /dev/null

cat "$SUMMARY"
exit $FAILED

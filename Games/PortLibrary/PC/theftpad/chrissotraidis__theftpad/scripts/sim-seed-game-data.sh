#!/bin/sh
# sim-seed-game-data.sh <GTA2 folder> [simulator name]: copies the owner's GTA2 data/ folder into TheftPad's game
# folder in an installed Simulator app, for automated tests that skip the first-launch import screen.
# The Simulator draws OpenGL ES on the CPU, where reG2's ambient occlusion pass takes minutes at a city's start: unless
# the game has settings already, the style screen counts as answered and ambient occlusion is off.
set -eu
SOURCE=$1
SIMULATOR=${2:-TheftPad iPad Pro 13}
CONTAINER=$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)
GAME="$CONTAINER/Library/Application Support/TheftPad/GTA2"
mkdir -p "$GAME"
rsync -a "$SOURCE/data" "$GAME/"
if [ ! -f "$GAME/gta2_registry.ini" ]; then
    printf '[HKLM\\SOFTWARE\\DMA Design Ltd\\GTA2\\Screen]\ngl_ambient_occlusion = dword:00000000\nport_style_chosen = dword:00000001\n' \
        > "$GAME/gta2_registry.ini"
fi
echo "sim-seed-game-data: $GAME"

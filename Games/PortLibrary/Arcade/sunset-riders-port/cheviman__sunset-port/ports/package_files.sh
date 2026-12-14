#!/bin/sh
# Name:        package_files.sh
# Description: what every computer's package carries beside its games: the README, the project's license and the
#              licenses of what is in it or what it follows (the Windows package has the same by CMakeLists.txt's
#              ssriders_package). Used by the CI (.github/workflows/build.yml) and the Raspberry Pi's build.sh
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Usage: sh ports/package_files.sh FOLDER SDL_SOURCE
#   FOLDER      the package's folder, made if it is not there
#   SDL_SOURCE  the SDL the games were built with (BUILD/_deps/sdl3-src)
set -e

if [ $# -ne 2 ]; then
	echo "Usage: sh ports/package_files.sh FOLDER SDL_SOURCE" >&2
	exit 1
fi
SOURCE=$(cd "$(dirname "$0")/.." && pwd)
FOLDER=$1
SDL=$2

mkdir -p "$FOLDER/licenses"
cp "$SOURCE/docs/package/README.txt" "$FOLDER/README.txt"
cp "$SOURCE/LICENSE" "$FOLDER/LICENSE.txt"
cp "$SOURCE/docs/package/licenses/MAME.txt" "$FOLDER/licenses/MAME.txt"
cp "$SOURCE/tools/core/konami/reference/ymfm/LICENSE" "$FOLDER/licenses/ymfm.txt"
if [ -f "$SOURCE/lan/LICENSE" ]; then
	cp "$SOURCE/lan/LICENSE" "$FOLDER/licenses/arcade-lan.txt"
fi
cp "$SDL/LICENSE.txt" "$FOLDER/licenses/SDL3.txt"
cp "$SOURCE/ports/sdl/controllerdb/LICENSE" "$FOLDER/licenses/SDL_GameControllerDB.txt"
cp "$SOURCE/ports/sdl/font/License.txt" "$FOLDER/licenses/Kenney-Mini.txt"
cp "$SOURCE/ports/sdl/prompts/License.txt" "$FOLDER/licenses/Kenney-Input-Prompts.txt"
chmod 644 "$FOLDER"/*.txt "$FOLDER"/licenses/*

#!/bin/sh
# Build a Paper Cut native mod and package it (docs/MOD_SDK.md): macOS and Linux.
#
#   build.sh [MOD_FOLDER] [--debug]    build MOD_FOLDER (default: this folder's template)
#                                      into MOD_FOLDER/build/<name>.zip
#   build.sh --new MOD_FOLDER [ID]     start a mod: a copy of the template, its id set to ID
#
# Needs CMake 3.20 or newer and a C compiler (Xcode's command line tools on a
# Mac; gcc or clang on Linux). An Android library: see docs/MOD_SDK.md.
set -e
SDK=$(cd "$(dirname "$0")" && pwd)

if [ "$1" = "--new" ]; then
    [ -n "$2" ] || { echo "build.sh --new MOD_FOLDER [ID]"; exit 2; }
    [ -e "$2" ] && { echo "$2 is already there"; exit 1; }
    mkdir -p "$2"
    cp -R "$SDK/template/." "$2/"
    rm -rf "$2/build"
    if [ -n "$3" ]; then
        sed "s/com\.example\.my-mod/$3/" "$SDK/template/mod.json" > "$2/mod.json"
    fi
    # the copy finds the SDK where it is now
    sed "s|\${CMAKE_CURRENT_LIST_DIR}/..\"|$SDK\"|" "$SDK/template/CMakeLists.txt" > "$2/CMakeLists.txt"
    echo "A new mod in $2: edit src/main.c and mod.json, then: $0 $2"
    exit 0
fi

MOD="$SDK/template"
CONFIG=Release
for a in "$@"; do
    case "$a" in
    --debug) CONFIG=Debug ;;
    -*) echo "build.sh: unknown option $a"; exit 2 ;;
    *) MOD="$a" ;;
    esac
done
[ -f "$MOD/mod.json" ] && [ -f "$MOD/CMakeLists.txt" ] || { echo "$MOD has no mod.json and CMakeLists.txt"; exit 1; }

cmake -S "$MOD" -B "$MOD/build" -DCMAKE_BUILD_TYPE=$CONFIG -DPAPERCUT_SDK="$SDK"
cmake --build "$MOD/build" --config $CONFIG --target mod_package
echo "Done: the zip in $MOD/build goes in Paper Cut's mods folder (or drop it on the window)."

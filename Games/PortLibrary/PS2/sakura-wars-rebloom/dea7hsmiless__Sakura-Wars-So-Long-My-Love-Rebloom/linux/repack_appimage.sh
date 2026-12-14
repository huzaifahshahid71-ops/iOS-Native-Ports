#!/bin/bash
# Rebuilds the AppImage without FUSE (not available in this WSL), by repacking the AppDir directly.
set -euo pipefail
cd /root/rebloom
R="/mnt/c/Users/Donte/Desktop/ReDUB-archive/Rebloom-0.1-release"
A="appimage/Rebloom.AppDir"

echo "--- game binary in AppDir ---"
ls -la "$A/game/SakuraWarsV"

echo "--- launcher in AppDir ---"
ls -la "$A/Rebloom Launcher" 2>/dev/null || echo "  (no launcher)"

echo "--- pack the AppImage (no FUSE needed) ---"
# appimagetool falls back to its own mksquashfs when it cannot use FUSE to self-extract.
export APPIMAGE_EXTRACT_AND_RUN=1
ARCH=x86_64 /root/appimagetool --no-appstream "$A" "$R/Rebloom-0.3-x86_64.AppImage"
ls -la "$R/Rebloom-0.3-x86_64.AppImage"
echo "--- done ---"

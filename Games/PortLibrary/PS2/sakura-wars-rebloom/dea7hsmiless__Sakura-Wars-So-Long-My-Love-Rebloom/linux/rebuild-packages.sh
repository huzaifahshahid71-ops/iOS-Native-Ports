#!/bin/bash
# Rebuilds the Linux packages from the 0.1 build tree in WSL.
#
#   bash linux/rebuild-packages.sh
#
# Expects /root/rebloom to hold dist/Rebloom Launcher (PyInstaller output), tar-stage/ and
# appimage/Rebloom.AppDir, and /root/appimagetool, which is how 0.1 was built. Everything it copies
# from this repository is listed below, so a version bump touches this file and nothing hidden.
set -euo pipefail
cd /root/rebloom
R=/mnt/c/Users/Donte/Desktop/Rebloom-0.1-release
S=tar-stage/Rebloom-0.1-Linux-x86_64
A=appimage/Rebloom.AppDir

echo "--- launcher and its docs ---"
./venv/bin/pyinstaller --noconfirm --clean "pyi/Rebloom Launcher.spec" > /dev/null
for tree in "$S" "$A"; do
    cp "dist/Rebloom Launcher" "$tree/Rebloom Launcher"
    cp "$R/linux/README.md" "$tree/README.md"
    cp "$R/linux/RELEASE_NOTES.md" "$tree/RELEASE_NOTES.md"
    cp "$R/recomplauncher.json" "$tree/recomplauncher.json"
done
mkdir -p "$S/textures"
cp "$R/Rebloom-0.1-Windows-x86_64/textures/README.txt" "$S/textures/README.txt"

# --sort=name and the fixed owner keep two builds of the same tree byte-identical.
echo "--- tar ---"
tar --sort=name --owner=0 --group=0 --numeric-owner \
    -czf "$R/Rebloom-0.1-Linux-x86_64.tar.gz" -C tar-stage Rebloom-0.1-Linux-x86_64
ls -la "$R/Rebloom-0.1-Linux-x86_64.tar.gz"

echo "--- appimage ---"
ARCH=x86_64 /root/appimagetool --no-appstream "$A" "$R/Rebloom-0.1-x86_64.AppImage"
ls -la "$R/Rebloom-0.1-x86_64.AppImage"

echo
echo "Now update SHA256SUMS.txt and LABEL.txt with:"
sha256sum "$R/Rebloom-0.1-Linux-x86_64.tar.gz" "$R/Rebloom-0.1-x86_64.AppImage"

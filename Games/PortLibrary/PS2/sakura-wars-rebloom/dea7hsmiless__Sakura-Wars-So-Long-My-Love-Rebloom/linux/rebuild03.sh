#!/bin/bash
# Puts the freshly built Linux game binary into both 0.3 staging trees, then rebuilds the packages.
set -euo pipefail
cd /root/rebloom
R="/mnt/c/Users/Donte/Desktop/ReDUB-archive/Rebloom-0.1-release"
S="tar-stage/Rebloom-0.3-Linux-x86_64"
A="appimage/Rebloom.AppDir"

echo "--- game binary ---"
cp linux-build/ps2run "$S/game/SakuraWarsV"
cp linux-build/ps2run "$A/game/SakuraWarsV"
ls -la "$S/game/SakuraWarsV" "$A/game/SakuraWarsV"

echo "--- verify the fix is in the binary ---"
n=$(grep -a -c "texture packs need" "$S/game/SakuraWarsV" || true)
echo "  matches for the clamp message: $n"
if [ "$n" -eq 0 ]; then echo "  ERROR: crash fix missing"; exit 1; fi

echo "--- launcher ---"
./venv/bin/pyinstaller --noconfirm --clean "pyi/Rebloom Launcher.spec" > /dev/null 2>&1
for t in "$S" "$A"; do
    cp "dist/Rebloom Launcher" "$t/Rebloom Launcher"
done

echo "--- tar ---"
tar --sort=name --owner=0 --group=0 --numeric-owner \
    -czf "$R/Rebloom-0.3-Linux-x86_64.tar.gz" -C tar-stage Rebloom-0.3-Linux-x86_64

echo "--- appimage ---"
ARCH=x86_64 /root/appimagetool --no-appstream "$A" "$R/Rebloom-0.3-x86_64.AppImage"

echo "--- verify the package ---"
rm -rf /tmp/vfy && mkdir -p /tmp/vfy
tar -xzf "$R/Rebloom-0.3-Linux-x86_64.tar.gz" -C /tmp/vfy
m=$(grep -a -c "texture packs need" /tmp/vfy/Rebloom-0.3-Linux-x86_64/game/SakuraWarsV || true)
echo "  tar binary matches for the clamp message: $m"
[ "$m" -gt 0 ] && echo "  tar binary has the fix"
echo "--- done ---"

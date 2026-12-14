# Pinned upstream revisions, read by the build scripts.
# reG2 (https://github.com/reG2-project/reG2), main as of 2026-12-01: the game code from gta2_re and the SDL3 port.
REG2_URL=https://github.com/reG2-project/reG2
REG2_COMMIT=049db766aeafe257fe32656629dbeb3da4c54a9e
# The library sources come from reG2's own pins (port/packaging/versions.sh).
TP_LIBRARY_SOURCES="SDL3-3.4.18.tar.gz openal-soft-1.25.2.tar.gz unshield-1.6.2.tar.gz libarchive-3.8.11.tar.xz zlib-1.3.2.tar.gz xz-5.8.4.tar.gz"
TP_IOS_DEPLOYMENT_TARGET=16.0
# TheftPad's version: the app's CFBundleShortVersionString and reG2's GTA2_VERSION in the engine.
TP_VERSION=0.1.0

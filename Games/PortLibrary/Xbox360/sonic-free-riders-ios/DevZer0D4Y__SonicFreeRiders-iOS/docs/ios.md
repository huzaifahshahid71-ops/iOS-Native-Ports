# iOS (iPhone and iPad)

The iOS app is the Android runtime on Apple's phones: the same generated game
code, drawn with the Vulkan backend through MoltenVK, with SDL 2.32.8 for the
window, input and sound. It targets iOS 15 and the A15 Bionic or newer
(iPhone 13, iPad mini 6th generation and later).

## What is different on iOS

- **One app, two parts.** The launcher (the same pages as on desktop and
  Android, `src/launcher_main.cpp`) is the app's executable. The game is a
  library, `Frameworks/FreeRidersGame.dylib`, which the launcher loads when the
  player presses Start (`src/launcher_platform_ios.mm`). The runtime reads its
  settings while that library loads, so every start gets the player's latest
  choices, as Android's game process does. When the game ends, the app ends.
- **16 KiB pages.** Apple's kernels use 16 KiB pages and the console 4 KiB
  ones. `GuestMemory` keeps its layout in guest pages; a host page shared by
  several guest pages stays mapped while any of them is committed, and guest
  ranges leaving a shared page are zeroed (`discard_guest_range`). Apple raises
  SIGBUS for a store to a write-watched page, so the watch handler takes it
  too.
- **MoltenVK.** `patches/plume-ios.patch` sizes the swap chain from the UIKit
  window's CAMetalLayer, loads `Frameworks/MoltenVK.framework`, and makes
  buffer device addresses optional: MoltenVK has them only with Metal 3
  (iOS 16). Shader constants come from bound uniform buffers (since shader ABI 11),
  so nothing the game draws needs them, and iOS 15 devices can draw too.
- **Background.** iOS refuses GPU work from a backgrounded app, and MoltenVK
  then loses the device. Submissions, presents and acquisitions wait while the
  app is in the background, and the game carries on when it returns.
- **Shaders.** An app cannot run the shader translator, so the app carries the
  pack from the upstream release with the same shader ABI (11, v0.6.10) and
  its pipeline list (`scripts/fetch_ios_dependencies.py`).
- **Scenes.** Newer iOS releases only launch apps that adopt the UIScene life
  cycle; `src/ios_scene.mm` declares one and attaches SDL's windows to it.
- **Handheld defaults.** As on Android: a full-screen window, touch controls
  and tilt steering while no controller is connected, real-time races.

## Building

On an Apple Silicon Mac with Xcode, CMake 3.25+, Ninja and Python 3:

```bash
python3 scripts/bootstrap.py
python3 scripts/fetch_ios_dependencies.py

# Host tools and the game code, from your own disc's default.xex (or copy
# default.xex from a folder with the disc's files into private/game).
cmake -S . -B out/build/macos -G Ninja -DCMAKE_BUILD_TYPE=Release
nice -n 19 ninja -C out/build/macos -j2 XenonRecomp XenonAnalyse sfr_image_dump
python3 scripts/rom_tool.py extract --iso "your disc.iso" --output private/game --path default.xex
python3 scripts/prepare_recomp.py --host out/build/macos

# The iOS app.
cmake -S . -B out/build/ios -G Ninja -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
    -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=OFF -DSFR_BUILD_DIAGNOSTIC=ON -DSFR_DIAGNOSTIC_DIR="$PWD/out/recomp/diagnostic"
nice -n 19 ninja -C out/build/ios -j2 sfr_launcher sfr_cpu_diagnostic SDL2
python3 ios/package_ios.py --build out/build/ios --output out/ios/SonicFreeRiders-iOS.ipa
```

`ios/build_ios.sh <disc image or folder>` runs all of the above. On a Mac the
game code is written with forwarding functions instead of symbol aliases,
which Mach-O does not have (`prepare_recomp.py --forwarders`, the default
there).

`ios/package_ios.py` assembles the app (launcher, game library, SDL,
MoltenVK, shader pack, fonts, licences, the app icon `ios/AppIcon.png`) and signs
it ad hoc with `ios/FreeRidersRecompiled.entitlements`, which is what
sideloading tools expect of an unsigned IPA. `--identity` and `--profile` sign
it for a device instead. `--launcher-only` packages the launcher without the
game library, to try the launcher on its own.

## Installing and playing

1. Install the IPA with AltStore, SideStore, ESign or another sideloading app.
2. Copy your *Sonic Free Riders (USA, Europe)* disc image, or a folder with
   the disc's files (default.xex and the rest), to the phone: for example
   into the app's folder in the Files app ("On My iPhone → Free Riders"), or
   anywhere the Files app reaches.
3. Open the app, choose **Install from a disc image or folder**, and pick it.
   The launcher copies the game's files (about 2 GB) into the app; the image
   or folder can be deleted afterwards. Keep about 4 GB free until then.
4. Press **Start game**.

Without a controller, translucent touch buttons cover the game's actions and
tilting the device steers in a race (both can be turned off in the launcher's
Controls page). MFi, Xbox and PlayStation controllers work too; the touch
buttons hide while one is connected. Saves, settings and `game.log` are in the
app's Documents folder, visible in the Files app.

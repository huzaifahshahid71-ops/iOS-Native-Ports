<div align="center">

# ironManiOS

**Iron Man for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-60%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Iron Man (SEGA, 2008), built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the first 11 minutes of play averaged 59.6 FPS against the game's 60 FPS cap.

This repository holds only the build recipe, the iOS app shell, the Metal driver glue and the runtime patches. It contains no game code or assets. You need your own disc image and your own iOS signing.

## Contents

- [Status](#status)
- [How it works](#how-it-works)
- [What you need](#what-you-need)
- [Build](#build)
- [Install and run](#install-and-run)
- [Controls, HUD and settings](#controls-hud-and-settings)
- [Performance](#performance)
- [Technical notes](#technical-notes)
- [Repository layout](#repository-layout)
- [License](#license)

## Status

| Area | State |
| --- | --- |
| Boot, title screen, menus | Working on macOS and on an iPhone Duo |
| Story | 19 minutes played on the iPhone Duo, through the desert mission and beyond, with no crash. On macOS all 13 missions were opened with a test command and most were played for about three minutes by a script; no mission was played from start to finish |
| Saves | The game saves by itself, and the save loads after a relaunch on macOS |
| Leaving the app | The game pauses when the app leaves the foreground, see [Leaving and returning to the app](#leaving-and-returning-to-the-app) |
| Frame rate | Mean 59.6 FPS over the first 11 minutes on the iPhone Duo, against a 60 FPS cap; see [Performance](#performance). A 30 FPS mode is in the settings |
| Shaders | Compiled before first use by default, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- A shader the bundled store does not hold is compiled the first time it is drawn, which pauses that frame. Each one pauses only once on a device. The first iPhone session met 10 shaders and 36 pipelines that a store recorded on macOS did not hold.
- On macOS the game crashed once in the first stage of the Iron Monger fight, right after a test command had destroyed every enemy. The cause is not diagnosed.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[106 C++ files]
    B -->|clang, ARM64| C[Native game code]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Xenos GPU emulation]
    E -->|direct Metal driver| F[iPhone GPU]
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Emulated. Xbox 360 graphics commands and shaders are translated straight to Metal by the bundled driver. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, audio and input. |

### Direct Metal driver

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS), with three additions: it can build every stored pipeline before the game starts, it can stop all GPU work while the app is away, and it logs its memory use. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `IRONMAN_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Iron Man disc image in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | Iron Man, region-free |
| Title ID | `534507F2` |
| Media ID | `3A8D6F4B` |
| Executable version | `0.0.0.1` |
| Executable | `default.xex` |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Iron Man.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen ironman_manifest.toml && cd ..
python3 fix_generated.py
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 106 C++ files. [fix_generated.py](fix_generated.py) then corrects one instruction in them, see [Recompilation](#recompilation).

### 2. Build the iOS runtime

The released ReXGlue 0.13.1 libraries target macOS, so the runtime is built from source with the [runtime patches](runtime-patches) applied. Set `moltenvk_ios` to the full path of `static/MoltenVK.xcframework/ios-arm64/libMoltenVK.a` in the MoltenVK package.

```sh
git clone --branch v0.13.1 --recurse-submodules \
  https://github.com/rexglue/rexglue-sdk.git local/rexglue-source
for patch in runtime-patches/*.patch; do
  git -C local/rexglue-source apply "$PWD/$patch" || break
done
moltenvk_ios='/path/to/ios-arm64/libMoltenVK.a'
ios_sdk=$(xcrun --sdk iphoneos --show-sdk-path)
cmake -S local/rexglue-source -B local/rexglue-source/out/build/ios-arm64 -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY -DCMAKE_MACOSX_BUNDLE=OFF \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_BUILD_TESTS=OFF -DREXGLUE_ENABLE_TRACY=OFF \
  -DIconv_IS_BUILT_IN=OFF -DIconv_LIBRARY="$ios_sdk/usr/lib/libiconv.tbd" \
  -DREXGLUE_IOS_MOLTENVK_LIBRARY="$moltenvk_ios"
cmake --build local/rexglue-source/out/build/ios-arm64 --parallel 8 --target \
  rexapp rexxam rexxbdm rexfilesystem rexapu rexhid rexui rexgpu-xenos-vulkan \
  rexapu-sdl3 rexhid-sdl3 rexui-sdl3
```

The app expects the finished `.dylib` files in `local/rexglue-source/out/ios-arm64`.

### 3. Build the Metal driver

The driver compiles the XeniOS graphics sources against the stand-in headers in [metal-driver/shim](metal-driver/shim), three of them from copies changed by the [renderer patches](metal-driver/patches), and links XeniOS's own static libraries. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`.

```sh
XENIOS_SOURCE='/path/to/XeniOS' \
XENIOS_BUILD='/path/to/XeniOS/ios-release-build' \
REXGLUE_SDK="$rexglue_sdk" \
  metal-driver/build-ios.sh
```

The result is `local/xenios-gpu/ios/librexgpu-xenos-metal.dylib`.

### 4. Build the app

```sh
cmake -S ios-app -B local/build-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source" \
  -DIRONMAN_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app), [game_fixes.cpp](game_fixes.cpp) and [renderer_options.h](renderer_options.h) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/ironman --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Iron Man.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true
```

**Scripted gamepad.** With `IRONMAN_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-up+a 0.2`, `hold lt` and `release lt` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). It drives the game without keyboard focus. `shot /path/to/picture.png` saves the game's current picture, and `pause 5` stops the renderer for five seconds, as the iOS app does when it leaves the foreground. `console lua <code>` and `console file /path/to/script.lua` run a script with the game's own Lua, which can open any mission ([mac-app/test_commands.cpp](mac-app/test_commands.cpp)). The gamepad and these commands exist in the macOS build only.

## Install and run

1. Sign `local/build-ios/ironman.app` with your development identity, or sideload it. The bundle ID is `org.ironmanrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Iron Man.iso` inside the app's container.
3. Launch **Iron Man** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen.

Xbox Live features are not available.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DIRONMAN_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Frame rate.** **Frame Rate (Next Launch)** in the settings panel chooses between 60 FPS, the default, and 30 FPS, a mode the game itself contains, see [The game's own 30 FPS mode](#the-games-own-30-fps-mode). It takes effect after the game is fully closed and opened again.

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver, on 2026-12-12. The driver writes one line to `Documents/logs` for every 300 frames the game presents, a 5-second window at 60 FPS, with the frame rate, the longest frame, the share of time the GPU was busy and the phone's thermal state. The figures below come from those lines, for the first launch after installing, menus and loading included.

| | First 11 minutes |
| --- | --- |
| Windows | 132 |
| Mean frame rate | 59.6 FPS |
| Windows at 59.5 FPS or above | 112 |
| Slowest window | 48.4 FPS |
| Longest frame | 171 ms |
| Frames over 50 ms | 25 of 39,600 |
| GPU busy | 36–90% |
| Whole app | 0.6 to 2.4 cores |
| Memory | 1.7 GB at most |
| Thermal state | 1 (fair), then 2 (serious) from the third minute |

The session lasted 19 minutes. For four minutes after the part above, other apps were being installed on the phone one after another, and the mean was 47.9 FPS with a longest frame of 1.2 s. In the last four minutes, with the installs over and the thermal state still 2, it was 58.8 FPS.

That session came before the [thread priorities](#threads-of-a-frame) and the 30 FPS mode were added. On a Mac the 30 FPS mode took the GPU from 28% to 17% busy in the same mission.

**Launch.** The first launch copied the 605 shaders and 981 pipelines recorded on a Mac into the cache in 4 ms and built them in 7.5 s.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 106 C++ files holding 28,892 functions from the verified `default.xex`. The [manifest](ironman_manifest.toml) names the C runtime's `setjmp` and `longjmp`, found by the registers they save and restore. No function had to be added by hand.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

ReXGlue 0.13.1 translates the vector instruction `vexptefp` (two to the power x) without limits, so a result too small for a float wraps around to an enormous one. [fix_generated.py](fix_generated.py) limits its 15 uses to the console's range.

### Waiting for the GPU

The wait check of the Xbox Direct3D library (`sub_82321138`) asks again and again until the GPU is ready. The pause between the questions translates to nothing, so the waiting thread would spin a whole core. [game_fixes.cpp](game_fixes.cpp) yields during the first millisecond of a wait and sleeps 0.1 ms per check after that. It also asks for an absent controller only twice a second.

### Speech that ran too slowly

The sound library, FMOD, mixes into a ring of four short blocks and looks at the play position to see which blocks are free. An audio device that takes many samples at once moves the position a whole turn between two looks, and every sound then runs too slowly. A hook on the render callback (`sub_82335470`) spaces the requests 5 ms apart, as in [Spiderman3iOS](https://github.com/ibuhs/Spiderman3iOS). On macOS two spoken lines that took 44 and 30 seconds without the hook take 4 seconds with it. `IRONMAN_AUDIO_PACING=0` in the environment turns it off.

### Crashes in scenes with many objects

The shadow pass works with two fixed stores and checks the size of neither. Scripted play on macOS crashed in both places:

- **The list of groups** has room for 256, and its length is stored right behind the last one. Group 257 overwrote the length, and the sort that follows ran off into other memory. A hook in the [manifest](ironman_manifest.toml) now leaves an object out when the list is full, as the game itself does when it has no group record left.
- **The pool of list nodes** holds 1,024, and an empty pool hands out a null node. It is made with 8,192 now (`sub_82271DD8`). The mission that had crashed used close to 1,000 nodes when it was played again.

A third crash came while a save was being written and another mission was opened: the game sent "saved" to a script object that was gone. Such a message is now dropped (`sub_8227B998`). The crash could not be repeated on purpose, so this guard has not been seen at work.

### The game's own 30 FPS mode

The game advances by a fixed step for every picture, so holding the frame rate at 30 from outside makes it play in slow motion. Its start-up code (`sub_822EFDB8`) still looks for an option named `30fps`, which doubles the step and keeps each picture up for two refreshes. The **Frame Rate** setting answers for that option. On macOS 20 seconds on the game's clock took 20 seconds in both modes.

### Threads of a frame

The runtime starts its threads without a scheduling class. The main, render, graphics command and sound threads now ask for the user-interactive class, as in [GTAViOS](https://github.com/ibuhs/GTAViOS). `IRONMAN_THREAD_QOS=0` in the environment leaves them as they were.

### Leaving and returning to the app

iOS refuses GPU work from an app that is not in the foreground, and a game then waits without end for what was lost. The [driver](metal-driver/metal_driver.mm) has a call, `RexMetalSetPaused`, that finishes the submitted work, holds the thread that executes the game's graphics commands and stops presenting. [guest_hooks.mm](ios-app/guest_hooks.mm) makes it when the app leaves the foreground and lets the renderer go on when the app is active again. On macOS, where a test command makes the same call, the game went on at its usual rate after every pause, the longest 45 seconds.

### Processor use in the log

[cpu_report.h](ios-app/cpu_report.h) adds a `CPU:` line to the log every 10 seconds: how many cores were busy, the share of that time on fast cores, the clocks, and how long threads that were ready to run waited for a core.

### Shader compilation

XeniOS compiles new shaders on background threads by default and meanwhile skips the draw or draws without the pixel shader, which shows as black flashes or wrong colours the first time something appears. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw instead.

The app also sets `--metal_prebuild_stored_pipelines=true`, an option of this project's [driver](metal-driver/metal_driver.mm). At launch the driver builds every pipeline in the stored cache on its compile threads before the game starts, and the app shows a **Preparing shaders** screen with a progress bar. Compilation then returns to the chosen mode for anything new. The [renderer patches](metal-driver/patches) build a large store in batches and release each one, which keeps the first launch within the phone's memory.

The stored cache grows as the game is played. [shader_store_seed.h](ios-app/shader_store_seed.h) adds the shaders and pipelines bundled in the app to the cache on each launch, keeping what the device recorded itself, and [tools/merge_shader_store.py](tools/merge_shader_store.py) merges recordings from several devices into one store. It takes folders or the files players send from **Recorded Shaders**, recognising each file by its header and the title ID its name starts with. Imports in the app are staged and added at the next launch, because the driver appends to the store files while the game runs. The driver records pipelines per graphics API, so recordings from Vulkan or Direct3D emulators cannot be used.

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a ring buffer kept about 32 ms full. A mixer thread at the user-interactive scheduling class asks ReXGlue for one 256-sample period every 5.33 ms, matching the Xbox audio frame interval, and makes up periods it missed after a late wake-up. The device callback only copies what is there.

### Runtime patches

| Patch | Purpose |
| --- | --- |
| [0001](runtime-patches/0001-darwin-vm-region.patch) | Memory region queries on Darwin |
| [0002](runtime-patches/0002-ios-runtime-build.patch) | Build the runtime libraries for iPhoneOS |
| [0003](runtime-patches/0003-ios-metal-presentation.patch) | Present through the UIKit window's Metal layer |
| [0004](runtime-patches/0004-ios-guest-memory.patch) | Guest memory backing on iOS |
| [0005](runtime-patches/0005-stream-large-disc-images.patch) | Read large disc images in chunks when a whole-file mapping fails |
| [0006](runtime-patches/0006-ios-gpu-timing.patch) | GPU timing for the HUD |
| [0007](runtime-patches/0007-sdl-display-pixel-density.patch) | Selectable output pixel density |
| [0008](runtime-patches/0008-integer-resolve-destinations.patch) | Correct integer-format render-target copies |
| [0009](runtime-patches/0009-readback-size-limit.patch) | `gpu.xenos.readback_resolve_max_kb` |
| [0010](runtime-patches/0010-idle-yield-sleep.patch) | Idle workers sleep instead of spinning |
| [0011](runtime-patches/0011-guest-memory-uploads-at-submission-start.patch) | `gpu.vulkan.upload_guest_memory_at_submission_start` |
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop the Vulkan driver's GPU work while the app is not active |
| [0013](runtime-patches/0013-resolve-to-texture.patch) | `gpu.xenos.resolve_to_texture` |
| [0014](runtime-patches/0014-no-placeholder-pipelines.patch) | No render-thread stalls for shader compilation |
| [0015](runtime-patches/0015-reset-gpu-ring-on-initialization.patch) | Reset both GPU ring positions when a ring is initialized again |
| [0016](runtime-patches/0016-memexport-readback-changed-words.patch) | Copy back only the words a shader export changed |
| [0017](runtime-patches/0017-stream-large-packages.patch) | Read large STFS packages in chunks when a whole-file mapping fails |

The patches are shared with the other ports they were written for. 0008, 0009 and 0011 to 0016 affect the Vulkan fallback driver only. 0017 is for games with large add-on packages, which this one does not use.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [fix_generated.py](fix_generated.py), [tools/](tools) | Disc verification and staging, the generated-code correction, shader store merging |
| [ironman_manifest.toml](ironman_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp) | The wait, sound, shadow, frame rate and thread fixes, shared by both hosts |
| [renderer_options.h](renderer_options.h) | Renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, pause while the app is away, processor use report, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing, with the scripted gamepad and test commands |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer, and the renderer patches |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Iron Man and all related names and characters are the property of their respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

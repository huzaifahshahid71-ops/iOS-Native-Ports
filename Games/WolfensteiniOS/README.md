<div align="center">

# WolfensteiniOS

**Wolfenstein (2009) for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Wolfenstein (Raven Software, 2009, id Tech 4), built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the opening mission, the train station, plays at the game's 30 FPS cap from start to finish.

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
| Boot, films, title screen, menus | Working on macOS and on an iPhone Duo |
| Campaign | The opening mission played from start to finish on the iPhone Duo, 15 minutes in one session with no crash. On macOS all 23 campaign maps were loaded and looked around in, with no crash |
| Veil powers | Veil sight, Mire, Shield and Empower work on macOS |
| Saves | The game saves on the iPhone Duo. **Continue Game** resumes a save after a relaunch, and **Quit to Menu** returns to the title screen, on macOS |
| Frame rate | 30 FPS, the game's cap, in 91 of 92 windows of the opening mission on the iPhone Duo; see [Performance](#performance) |
| Multiplayer | Not available. It is a separate executable, `wolfmp.xex`, which this project does not translate |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- A shader the bundled store does not hold is compiled the first time it is drawn, which pauses that frame. Each one pauses only once on a device.
- On the phone the game hands its pictures over less evenly than on a Mac, although the frame rate is the same, see [Performance](#performance). The cause is not diagnosed.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[177 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS), with one addition: it can build every stored pipeline before the game starts. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `WOLFENSTEIN_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Wolfenstein disc image in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | Wolfenstein, World (English, French, German, Spanish, Italian, Russian) |
| Title ID | `415607DE` |
| Media ID | `614BF7F6` |
| Executable version | `0.0.0.1` |
| Executables | `default.xex`, the campaign. `wolfmp.xex`, the multiplayer, is not used |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Wolfenstein.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen wolfenstein_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 177 C++ files.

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

The driver compiles the XeniOS graphics sources unmodified against the stand-in headers in [metal-driver/shim](metal-driver/shim) and links XeniOS's own static libraries. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`.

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
  -DWOLFENSTEIN_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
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
local/build-mac/wolfenstein --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Wolfenstein.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true
```

**Scripted gamepad.** With `WOLFENSTEIN_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-up+a 0.2`, `hold lt` and `release lt` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). It drives the game without keyboard focus. A `cmd` line runs one of the engine's own console commands ([mac-app/test_commands.cpp](mac-app/test_commands.cpp), macOS only), for example `cmd map game/trainyard/trainyard` to load a map.

## Install and run

1. Sign `local/build-ios/wolfenstein.app` with your development identity, or sideload it. The bundle ID is `org.wolfensteinrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Wolfenstein.iso` inside the app's container.
3. Launch **Wolfenstein** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen.

Stay out of **Multiplayer** in the main menu: its executable is not part of this project. Xbox Live features are not available.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DWOLFENSTEIN_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines, for one session of 16.5 minutes: the opening films, the whole train station mission and the start of Midtown West.

| Train station mission | |
| --- | --- |
| Windows | 92 (15 minutes) |
| Mean frame rate | 30.0 FPS |
| Windows at 29.9 FPS or above | 91 |
| Slowest window | 29.8 FPS |
| Longest frame | 112 ms |
| GPU busy | 29–65% |
| Main thread | 16–44% of a core |
| Whole app | 0.7 to 1.3 cores, 0.9 on average |
| Thermal state | 0 throughout |

Films run at 60 FPS. The window that held the load of Midtown West had the session's longest frame, 315 ms.

**Pacing.** The app also logs how far apart the game hands over its pictures. In the mission 72% came 31 to 36 ms after the one before, 15% sooner and 12% later. On a quiet Mac the same count is 297 to 300 of every 300. The average rate is 30 FPS on both.

**Launch.** The first launch copied the 298 shaders and 464 pipelines recorded on a Mac into the cache in 3 ms and built them in 1.7 s. The second launch took 30 ms. The session met 7 shaders and 9 pipelines that the store did not hold.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 177 C++ files holding 42,768 functions from the verified `default.xex`. The [manifest](wolfenstein_manifest.toml) names the C runtime's `setjmp` and `longjmp`, found by the registers they save and restore. No function had to be added by hand.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Waiting for the GPU

The Xbox Direct3D library waits for the GPU in a loop that pauses with `db16cyc` instructions before testing again. That pause translates to nothing, so a waiting thread would spin on a whole core. [game_fixes.cpp](game_fixes.cpp) wraps the start of the wait (`sub_824D6438`) and the check (`sub_824D6548`): the thread yields during the first millisecond of a wait and sleeps 0.1 ms per check after that. The hook was in place before the first run, so there is no figure without it.

### Frame pacing

The game limits itself to 30 FPS with a timer. [game_fixes.cpp](game_fixes.cpp) times each picture as the game hands it over (`sub_824E3F00`, Direct3D's swap) and logs the spread once per 300 pictures. It only measures. Holding early pictures back to an even 1/30 s was tried on a Mac and made the pacing worse, so the game keeps its own timing.

### Loading any campaign map on macOS

The retail executable still holds id Tech 4's command system, with 467 commands, but no console to type into. [mac-app/test_commands.cpp](mac-app/test_commands.cpp) passes lines from the scripted gamepad's file to it on the game's main thread. That is how every campaign map was loaded, checked and had its shaders recorded without playing the story. The iOS app does not contain it.

### Processor use in the log

[cpu_report.h](ios-app/cpu_report.h) adds a `CPU:` line to the log every 10 seconds: how many cores were busy, the share of that time on fast cores, the clocks, and how long threads that were ready to run waited for a core.

### Shader compilation

XeniOS compiles new shaders on background threads by default and meanwhile skips the draw or draws without the pixel shader, which shows as black flashes or wrong colours the first time something appears. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw instead.

The app also sets `--metal_prebuild_stored_pipelines=true`, an option of this project's [driver](metal-driver/metal_driver.mm). At launch the driver builds every pipeline in the stored cache on its compile threads before the game starts, and the app shows a **Preparing shaders** screen with a progress bar. Compilation then returns to the synchronous mode for anything new.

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
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop GPU work while the app is not active |
| [0013](runtime-patches/0013-resolve-to-texture.patch) | `gpu.xenos.resolve_to_texture` |
| [0014](runtime-patches/0014-no-placeholder-pipelines.patch) | No render-thread stalls for shader compilation |
| [0015](runtime-patches/0015-reset-gpu-ring-on-initialization.patch) | Reset both GPU ring positions when a ring is initialized again |
| [0016](runtime-patches/0016-memexport-readback-changed-words.patch) | Copy back only the words a shader export changed |
| [0017](runtime-patches/0017-stream-large-packages.patch) | Read large STFS packages in chunks when a whole-file mapping fails |

The patches are shared with the other ports they were written for. 0008, 0009 and 0011 to 0016 affect the Vulkan fallback driver only. 0017 is for games with large add-on packages, which this one does not use.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, shader store merging |
| [wolfenstein_manifest.toml](wolfenstein_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp) | The GPU wait hook and the pacing log, shared by both hosts |
| [renderer_options.h](renderer_options.h) | Renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, processor use report, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing, with the scripted gamepad and console commands |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Wolfenstein and all related names and characters are the property of their respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

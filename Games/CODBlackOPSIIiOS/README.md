<div align="center">

# CODBlackOPSIIiOS

**Call of Duty: Black Ops II for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-44--60%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the campaign of the Xbox 360 release of Call of Duty: Black Ops II, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the first mission averaged 54.9 FPS over its first 6 minutes, against the game's 60 FPS cap.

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
| Boot, title screen, menus, first-run settings | Working on macOS and on an iPhone Duo |
| Campaign | The first mission, "Pyrrhic Victory", played for 6 minutes on the iPhone Duo, and up to the mortar crews on macOS |
| Saves | **Save and Quit** and **Resume Story** work on macOS, also after quitting the app. On the iPhone Duo the game wrote its save file; see [Saving](#saving) |
| Multiplayer and Zombies | Not supported, see [Known issues](#known-issues) |
| Frame rate | Mean 54.9 FPS in the first mission on the iPhone Duo, between 44.1 and 60.0; see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- Multiplayer and Zombies are a separate executable on the disc (`default_mp.xex`), which this project does not translate. The game asks the system to start it in place of the campaign, and the runtime cannot do that.
- Closing the app without **Save and Quit** loses the progress made since the last save, see [Saving](#saving).
- In the battle of the first mission most windows on the iPhone Duo ran at 44–55 FPS, the majority of them without a frame over 50 ms. The GPU was mostly 65–87% busy and no thread used more than 67% of a core. The cause is not yet diagnosed.
- A shader the bundled store does not hold is compiled the first time it is drawn, which pauses that frame. Each one pauses only once on a device. The store covers the menus and the first mission as far as it was played.
- The log repeats `Failed to load 3D-as-2D texture data`. No visible effect was found, and the cause is not yet diagnosed.
- Past the first mission's battle, the campaign has not been tried.
- The touch layout is the generic one shared by these ports. A controller is the better choice.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[111 C++ files]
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

When the driver is bundled the app uses it. Without it, or with `CODBO2_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Call of Duty: Black Ops II disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | Call of Duty: Black Ops II, one disc |
| Title ID | `415608C3` |
| Media ID | `05C7492A` |
| Executable version | `0.0.0.2` |
| Executable used | `default.xex` (campaign) |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Call of Duty - Black Ops II.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen codbo2_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 111 C++ files.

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
  -DCODBO2_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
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
local/build-mac/codbo2 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Call of Duty - Black Ops II.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true \
  --runtime.title_memory_mb=0
```

**Scripted gamepad.** With `CODBO2_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-up+a 0.2`, `hold rt` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). It drives the game without keyboard focus.

## Install and run

1. Sign `local/build-ios/codbo2.app` with your development identity, or sideload it. The bundle ID is `org.codbo2recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Call of Duty - Black Ops II.iso` inside the app's container.
3. Launch **COD Black Ops II** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen.

Choose **Campaign**. Xbox Live features are not available.

### Saving

The game shows "Checkpoint Reached" but keeps the checkpoint in memory. It writes it to storage when you choose **Save and Quit** in the pause menu, and **Resume Story** continues from there. If the app is closed without it, the mission starts again from its last written save.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DCODBO2_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 5-second window at 60 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**First launch after a clean install, 8.3 minutes.** The phone was at thermal state 2 throughout. The app carried a store of 799 shaders and 888 pipelines recorded on macOS. The session is split here by time.

| Part | Windows | Frame rate | Longest frame | GPU busy |
| --- | --- | --- | --- | --- |
| Title, menus, films, loading | 21 | 10 at 59.6 FPS or above, 4 below 55; mean 57.1, minimum 43.2 | 204 ms | 7–87% |
| First mission, first 2.5 minutes | 30 | 25 at 59.6 FPS or above, 2 below 55; mean 59.3, minimum 52.5 | 72 ms | 47–85% |
| First mission, next 3.3 minutes | 34 | 4 at 59.6 FPS or above, 24 below 55; mean 51.6, minimum 44.1 | 160 ms | 35–87% |
| Leaving to the menu | 3 | 47.3, 56.8 and 58.8 | 774 ms | 7–47% |

The session recorded 7 shaders and 11 pipelines that the bundled store did not hold. They have since been added to it, and it now holds 806 shaders and 899 pipelines.

**Launch.** On the first launch after a clean install the app copied the store into its cache in 7 ms and built it in 16.6 s. The second launch built 899 pipelines in 210 ms.

**macOS.** On an Apple M5 Max, the battle of the first mission ran at 59.8–60.0 FPS with the GPU 15–23% busy, in windows without new shaders. New shaders and checkpoint reloads added frames of 57–1,233 ms.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 111 C++ files holding 23,351 functions from the verified `default.xex`. The [manifest](codbo2_manifest.toml) maps the C runtime's `setjmp` (`0x826CA660`) and `longjmp` (`0x826CAAF0`) so that ReXGlue emits real non-local jumps. Both were found before the first run by their register save and restore.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Job queue

The engine splits each frame into jobs and wakes its worker threads by pulsing one event for every job it adds. The runtime's pulse sets the event, yields, sleeps for 10 µs and resets it, so the thread adding jobs slept once per job. A profile of the first mission on macOS showed the main thread in that call for more than half its time.

[game_fixes.cpp](game_fixes.cpp) replaces this one event with a host condition variable. A pulse wakes the workers that are waiting and costs almost nothing when none is. A worker reads the queue's job count once more before it sleeps, so a job added just before is not missed. A thread the runtime has asked to stop takes the original wait, where it can be stopped.

Two smaller costs went with it. The render backend polled for its next frame without a pause, which took 69–94% of a core. It now sleeps for up to 0.1 ms, or until a job or an event arrives, and takes 33–36% in the same mission on macOS. The queue also copies a 252-byte record per job, so the game's `memcpy` is mapped to the host's in the [manifest](codbo2_manifest.toml).

### Waiting for the GPU

The game's Direct3D library waits for the GPU in a loop paced by PowerPC pause instructions, which translate to nothing. [game_fixes.cpp](game_fixes.cpp) yields during the first millisecond of a wait and sleeps 0.1 ms at a time after that.

### AI states

`sub_822539B8` looks up the handler for an actor's state and jumps to it. The handlers are separate functions, but ReXGlue translated the jump as a `switch` with five empty cases. [CODGhostsiOS](https://github.com/ibuhs/CODGhostsiOS) has the same function and crashed there, so [game_fixes.cpp](game_fixes.cpp) replaces it with the same steps ending in a call to the handler. It was found by checking the 223 generated switches before the first run, not by a crash in this game.

### Memory

The app removes the runtime's default 480 MiB title memory limit with `--runtime.title_memory_mb=0`. The first mission also plays under the default on macOS. The limit stays off as a precaution for missions that have not been tried.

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
| [codbo2_manifest.toml](codbo2_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp), [renderer_options.h](renderer_options.h) | Job queue, GPU wait and AI state hooks, and renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing, with the scripted gamepad |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Call of Duty and Call of Duty: Black Ops II are the property of their respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

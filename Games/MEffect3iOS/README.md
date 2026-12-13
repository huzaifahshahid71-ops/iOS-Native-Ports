<div align="center">

# MEffect3iOS

**Mass Effect 3 for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Mass Effect 3, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the Prologue held the game's 30 FPS cap in 43 of 53 ten-second windows of a first session, with a mean of 29.7 FPS.

This repository holds only the build recipe, the iOS app shell, the Metal driver glue and the runtime patches. It contains no game code or assets. You need your own disc images and your own iOS signing.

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
| Title screen, main menu, New Game | Working on macOS and on an iPhone Duo |
| Campaign | The Prologue in Vancouver played on an iPhone Duo, and on macOS from its opening scenes to the end of the first fight with husks |
| Saves | Autosaves written on both; a save resumed in later launches on macOS |
| Two discs | The app changes discs by itself, see [Two discs](#two-discs). Tested on macOS from Disc 2 to Disc 1 |
| Frame rate | 30 FPS, the game's cap, in most of the Prologue on an iPhone Duo, see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- A shader the bundled store does not hold is compiled the first time it is drawn, and that frame takes longer. Each one pauses only once on a device.
- The last minute of the phone session had two windows at 24.6 and 23.6 FPS, with 102 frames over 50 ms between them and one of 532 ms. The phone recorded 55 new shaders in that session, but the log does not say which frames built them, so the cause is not confirmed.
- The campaign after the Prologue has not been tried, including the point where it moves to Disc 2.
- Multiplayer has not been tried.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[303 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS), extended to build every stored pipeline before the game starts, with one [patch](metal-driver/patches/xenos-sample-positions.patch) to the renderer, see [Renderer options](#renderer-options). The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `MASSEFFECT3_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Mass Effect 3 disc images, both discs, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

Both discs use title ID `4541095D` and executable version `0.0.0.14`, and each holds one executable, `default.xex`.

| Disc | Media ID |
| --- | --- |
| 1 of 2 | `445C882A` |
| 2 of 2 | `3FCD7B99` |

The two executables are encrypted with different keys but translate to identical C++, so one build runs either disc. [disc-manifest.json](disc-manifest.json) pins the hash of each, and `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Mass Effect 3.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen masseffect3_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages only that file. Code generation writes 303 C++ files.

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

The driver compiles the XeniOS graphics sources against the stand-in headers in [metal-driver/shim](metal-driver/shim) and links XeniOS's own static libraries. The script applies [metal-driver/patches](metal-driver/patches) to copies of the sources, so the XeniOS checkout stays unmodified. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`.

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
  -DMASSEFFECT3_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/masseffect3 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Mass Effect 3.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true
```

Use a controller, or set `MASSEFFECT3_INPUT` to the path of a text file to drive the game from a script: the host plays the commands written there on a virtual gamepad ([input_script.cpp](mac-app/input_script.cpp)), which works without giving the window keyboard focus.

## Install and run

1. Sign `local/build-ios/masseffect3.app` with your development identity, or sideload it. The bundle ID is `org.masseffect3recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy both verified disc images to `Documents/` inside the app's container, named `Mass Effect 3.iso` (Disc 1) and `Mass Effect 3 Disc 2.iso`.
3. Launch **Mass Effect 3** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DMASSEFFECT3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**First launch, about 10 minutes** (title, menus, a new game and the Prologue). The app carried a store of 946 shaders and 989 pipelines recorded on macOS. The phone was at thermal state 1, and at 2 for the last five windows.

| Measure | Result |
| --- | --- |
| Windows | 61 |
| Title, menus and opening movie | 8 windows at 29.2–30.0 FPS, the longest frame 131 ms |
| Prologue, opening scenes included | 53 windows, mean 29.7 FPS; 43 at 29.9–30.0, 8 at 29.4–29.8 and 2 at 24.6 and 23.6 |
| Longest frames in the Prologue | 37–85 ms in the windows at the cap; 69–152 ms in the eight just below it; 532 ms in the last window |
| GPU in the Prologue | 16–77% busy |
| Thread load, median and highest window | the two busiest game threads 25% (38%) and 21% (39%) of a core, the GPU command thread 17% (34%) |

The session recorded 55 shaders and 71 pipelines that the store did not hold. They have since been added to the store, which now holds 1,001 shaders and 1,060 pipelines.

**Launch.** On the first launch after a clean install, the app copied the store into its cache in 6 ms and built it in 5.5 s. The second launch, with the larger store, built it in 184 ms.

**macOS.** On an Apple M5 Max, 9.5 minutes from the title through the Prologue's rooftops and first fight gave 56 windows: 46 at 29.9–30.0 FPS, with a mean of 29.9 overall. The GPU was at most 17% busy.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 303 C++ files holding 76,374 functions from `default.xex`. The [manifest](masseffect3_manifest.toml) needed two things:

- The addresses of the C runtime's `setjmp` (`0x8331DFE0`) and `longjmp` (`0x8331DCC0`), so error recovery returns to the right place in native code.
- A hook in the occlusion query loop, described below.

### Two discs

The campaign spans two discs. When a save or mission needs the other one, the game calls `XamSwapDisc` and waits on an event that a console signals once the disc is in the drive. ReXGlue's version returns success without ever signalling it, so the game would wait for good.

[game_fixes.cpp](game_fixes.cpp) hooks the game's call. It mounts the other image as a second device, points the game's `game:` and `d:` drives at the requested disc and signals the event. The first disc stays mounted, so files the game still holds open keep working. If the other image is missing, the request stays pending and the log says so.

On macOS, starting from Disc 2 and resuming a Prologue save made the game ask for Disc 1; the hook changed the disc and the level loaded and ran at 30 FPS. The change from Disc 1 to Disc 2 runs the same code and has not been reached in the campaign.

### Waiting for the GPU

On macOS the game ran at 30 FPS from the start, but its rendering thread held 95–99% of a core even at the title screen. It waits for the GPU in two loops that pause with the Xbox processor's `db16cyc` instruction, which translates to nothing:

- Unreal Engine 3 culls objects with occlusion queries, and the thread asks for each answer until it arrives. A mid-function hook takes the place of the pause.
- The Direct3D library checks the GPU's progress for buffer space and fences. A hook on that check does the same.

Both give up the CPU for the first millisecond of a wait and then sleep 0.1 ms at a time. The thread fell to 6–9% of a core in the menus and 15–19% in the Prologue on macOS, at the same 30 FPS.

### Shader compilation

XeniOS compiles new shaders on background threads by default and meanwhile skips the draw or draws without the pixel shader. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw: nothing is drawn wrong or left out, at the cost of a pause the first time.

The app also sets `--metal_prebuild_stored_pipelines=true`, an option of the [driver](metal-driver/metal_driver.mm). At launch the driver builds every pipeline in the stored cache on its compile threads before the game starts, and the app shows a **Preparing shaders** screen with a progress bar. Compilation then returns to the synchronous mode for anything new.

The stored cache grows as the game is played. [shader_store_seed.h](ios-app/shader_store_seed.h) adds the shaders and pipelines bundled in the app to the cache on each launch, keeping what the device recorded itself, and [tools/merge_shader_store.py](tools/merge_shader_store.py) merges recordings from several devices into one store. It takes folders or the files players send from **Recorded Shaders**, recognising each file by its header and the title ID its name starts with. Imports in the app are staged and added at the next launch, because the driver appends to the store files while the game runs. The driver records pipelines per graphics API, so recordings from Vulkan or Direct3D emulators cannot be used.

### Renderer options

`--xenos_sample_positions=true`, added by the [patch](metal-driver/patches/xenos-sample-positions.patch), places multisampling samples where the console has them. In this game's Prologue the picture looked the same with it on and off; it is on to match the console.

The renderer's iOS default answers occlusion queries with an estimate instead of waiting for the GPU's count. A macOS run with that setting showed no missing scenery in the Prologue and no time spent waiting on the GPU, so the app keeps it.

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

Patches 0001 to 0017 are shared with the other ports they were written for. Patches 0007 to 0016 affect the Vulkan fallback driver only, and this game has no package that needs 0017.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, shader store merging |
| [masseffect3_manifest.toml](masseffect3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [game_fixes.cpp](game_fixes.cpp), [renderer_options.h](renderer_options.h) | Guest hooks and renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Mass Effect 3 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires discs you own.

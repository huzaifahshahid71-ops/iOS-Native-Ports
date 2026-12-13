<div align="center">

# Battle3iOS

**Battlefield 3 for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-27.5--30%20FPS-yellowgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Battlefield 3, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the first campaign mission was played to its end at 27.5–30 FPS (mean 29.6) against the game's 30 FPS cap, with the phone hot throughout.

This repository holds only the build recipe, the iOS app shell, the Metal driver glue, two small sets of game hooks and the runtime patches. It contains no game code or assets. You need your own disc images and your own iOS signing.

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
| Boot, intro movie, title screen, main menu | Working on macOS and on an iPhone Duo, including skipping the intro movie |
| HD Content | Installed by the app from Disc 1's package in 5.3 s on the iPhone Duo, see [HD Content](#hd-content) |
| Campaign | The first mission, Semper Fidelis, played to its end on the iPhone Duo, up to the load of the next mission; its opening played on macOS |
| Multiplayer and co-op | Not tried; they need Disc 1's code, which this port does not recompile, and Xbox Live |
| Frame rate | 30 FPS, the game's cap, at the title; 27.5–30.0 FPS (mean 29.6) in the first mission on an iPhone Duo at thermal state 2, see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- In the first mission on the iPhone Duo, 7 of 30 ten-second windows fell to 27.5–29.1 FPS, with single frames of up to 471 ms. That session compiled 158 shaders and 234 pipelines the bundled store did not yet hold; they have since been added to it.
- Missions after the first have not been played. Saving and resuming from a checkpoint have not been tried.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex + 3 modules<br/>PowerPC] -->|ReXGlue codegen| B[360 C++ files]
    B -->|clang, ARM64| C[Native game code<br/>app + 3 libraries]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [Battle4iOS](https://github.com/ibuhs/Battle4iOS), which can build every stored pipeline before the game starts. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `BF3_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Battlefield 3 disc images, both discs, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA/Europe release has two discs. Both use title ID `45410950` and executable version `0.0.0.5`.

| Disc | Media ID | Used for |
| --- | --- | --- |
| 1 of 2 (Multiplayer, Co-Op) | `61C746D7` | Only the 1,576,255,488-byte HD Content package at `content/0000000000000000/45410950/00000002/4541095000000000` |
| 2 of 2 (Single-Player Campaign) | `511536A8` | The game: `default.xex` (its embedded name is `BF.Launcher_Xenon_Retail.exe`), `bf.splash.xex`, `bf.main.xex` and `engine.buildinfo.xex` |

Both discs carry the four executables, with different bytes, so keep Disc 2's set together. [disc-manifest.json](disc-manifest.json) pins the hash of each executable on both discs and the size of the package. `stage.py` refuses any other revision and stages only from Disc 2.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executables, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Battlefield 3 Disc 2.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen bf3_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the four executable hashes, then stages only those four files, the manifest and the hook sources. Code generation writes 360 C++ files.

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
  -DBF3_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

This builds `default.xex` into the app and each of the other three modules into its own library in the bundle's `Frameworks` folder, with the [game hooks](game-fixes) compiled into the splash and main module libraries.

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
python3 tools/extract_hd_content.py '/path/to/Battlefield 3 Disc 1.iso' local/mac-run
local/build-mac/bf3 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Battlefield 3 Disc 2.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false --hid.mnk_mode=true
```

With `BF3_INPUT=/path/to/file` set, the Mac build attaches a virtual gamepad and plays the commands written to that file (`a 0.2`, `start 0.3`, `look-left 0.5`, `wait 2`, one per line), then deletes it. See [mac-app/input_script.cpp](mac-app/input_script.cpp). Add `--hid.shared_pads=true` so it drives player 1. This allows testing without keyboard focus on the game window.

## Install and run

1. Sign `local/build-ios/bf3.app` with your development identity, or sideload it. The bundle ID is `org.bf3recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified Disc 2 image to `Documents/Battlefield 3.iso` inside the app's container.
3. Extract the HD Content package from Disc 1 with `python3 tools/extract_hd_content.py '/path/to/Battlefield 3 Disc 1.iso' <folder>` and copy the resulting `4541095000000000` file to `Documents/` as well.
4. Launch **Battlefield 3** from the home screen. The first launch installs the package and deletes the copy, then builds the stored shaders behind a **Preparing shaders** screen.
5. From the main menu choose **Campaign**. The game asks for the campaign disc, and the app answers at once that it is in the drive, see [Disc swap](#disc-swap).

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DBF3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**First launch after a clean install, about 7.5 minutes** (HD Content install, intro, title, menus, then a new campaign through the first mission, Semper Fidelis, to the load of the next). The app carried a store of 254 shaders and 361 pipelines recorded on macOS. The phone was at thermal state 2 throughout.

| Measure | Result |
| --- | --- |
| Windows | 44 |
| Title | 2 windows at 29.8 and 30.0 FPS |
| Menus and main module load | 4 windows at 27.7–29.8 FPS, the longest frames 66–445 ms |
| Mission load and its opening movie | 6 windows at 29.6–30.0 FPS |
| Semper Fidelis | 30 windows at 27.5–30.0 FPS, mean 29.6: 14 at 29.9–30.0, 9 at 29.5–29.8, 7 at 27.5–29.1; the GPU 17–75% busy |
| Longest frames in the mission | 471, 388 and 236 ms; 77 frames over 50 ms across the 30 windows, none in 11 of them |
| Thread load in the mission, median per window | the five job threads 44–55% of a core each, the GPU command thread 38%, the main thread 33% |
| Start of the next mission's load | 2 windows at 28.9 and 29.7 FPS |

The session compiled 158 shaders and 234 pipelines that the store did not hold, at first use. They have since been added to the store, together with what the phone recorded after the measured windows, and the store now holds 478 shaders and 664 pipelines.

**Launch.** On that first launch the app copied the 254 shaders and 361 pipelines into its cache in 3 ms and built them in 3.1 s. The next launch, with the phone's cache already holding 478 shaders and 664 pipelines, built them in 240 ms. Installing the HD Content package took 5.3 s.

**macOS.** On an Apple M5 Max, about one minute of the first mission's opening gave 6 windows at 29.7–30.0 FPS with the GPU 9–19% busy. The title and menus were at 30.0 FPS apart from loading windows at 24.8–28.0 FPS.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 360 C++ files holding 102,222 functions from the four verified executables.

| Executable | Loaded at | Functions |
| --- | --- | --- |
| `default.xex` | `0x82000000` | 281 |
| `bf.splash.xex` | `0x83480000` | 8,312 |
| `bf.main.xex` | `0x82D80000` | 93,125 |
| `engine.buildinfo.xex` | `0x89000000` | 504 |

`default.xex` is only a launcher. It loads the splash module, then the main module, whose image covers the splash module's addresses, and the main module loads `engine.buildinfo.xex`. The [manifest](bf3_manifest.toml) lists each as a module, ReXGlue translates each one separately, and the runtime loads the matching native library when the game asks for it by its disc path. Unlike Battlefield 4, every module's function table fits where ReXGlue puts it by default.

The splash and main modules each carry the C runtime's `setjmp` and `longjmp`, used by protected script calls. The manifest names them so ReXGlue can translate them as a real jump buffer: in the splash module `0x83CC2250` and `0x83CC1E10`, in the main module `0x83DF2720` and `0x83DF29F0`. They were found before the first run by searching the generated code for the jump buffer's register stores, and are spaced as in Battlefield 4's modules.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Events the game writes itself

Skipping the intro movie froze the game on the title picture. The game builds its kernel events in its own memory, and the Xbox kernel uses that memory as the event. ReXGlue instead creates a host event the first time a guest event address is used, and keeps it. Two things the game does were therefore lost:

- Its event helper writes a new event in place, so a new event at the address of a freed one kept the old host state.
- Its audio render client signals a manual-reset "stop" event on shutdown, unregisters, then resets the event by storing 0 into it.

Skipping the movie shuts the movie's audio client down, and the game builds the next client at the same address. That client's stop event was still signalled on the host, so its callback returned without an audio frame each time. ReXGlue then stopped calling it, the game's audio engine stopped processing, and the movie player waited for ever for its voice to drain. [guest_events.h](game-fixes/guest_events.h) hooks both functions in both modules and, after each write, gives the host event the state the guest memory now holds, using the kernel's own `KeSetEvent` and `KeResetEvent`.

### Disc swap

Starting the campaign, the game asks XAM for Disc 2 with `XamSwapDisc`, shows a **Change Disc** box, and waits for an event that a console signals once that disc is in the drive. ReXGlue's `XamSwapDisc` does nothing, so the box stayed up. The port runs from Disc 2, so [main_fixes.cpp](game-fixes/main_fixes.cpp) signals the event when Disc 2 is requested, as a console with Disc 2 inserted would. A request for any other disc stays pending, and the game's box, with its Cancel button, stays up.

### HD Content

A console installs the HD Content package from Disc 1 and uses it with Disc 2's campaign; the game looks for its files on the content drive before the disc. The app installs the package itself ([hd_content.h](hd_content.h)): when `4541095000000000` is in `Documents/` at launch, it is installed into the content store, replacing an earlier install, and the copy is deleted. A failed install leaves both in place. Running without the package was not tried.

The runtime opens packages by mapping the whole file, which fails on iOS for a file this large. [Patch 0017](runtime-patches/0017-stream-large-packages.patch), written for Battlefield 4, reads the package's header and directory with bounded reads and streams file contents from it.

### Shader compilation

With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw instead of the draw being skipped or drawn without its pixel shader. In Battlefield 4 the asynchronous mode gave black flashes and flickering scenery on a cold cache; this port used the synchronous mode from the start.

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

The patches are shared with the other ports they were written for. 0007 to 0016 affect the Vulkan fallback driver only. This game needed no runtime patch of its own; its fixes are game hooks.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, HD Content extraction, shader store merging |
| [bf3_manifest.toml](bf3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [game-fixes/](game-fixes) | Hooks compiled into the splash and main module libraries: guest event sync, disc swap |
| [hd_content.h](hd_content.h), [renderer_options.h](renderer_options.h) | HD Content install and renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled launcher executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing, with a scripted virtual gamepad |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Battlefield 3 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires discs you own.

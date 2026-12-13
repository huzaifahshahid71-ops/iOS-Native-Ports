<div align="center">

# BattlefieldHardlineiOS

**Battlefield Hardline for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-28--29%20FPS-yellowgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Battlefield Hardline, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the campaign's Prologue ran at 28.0–28.8 FPS (mean 28.2) against the game's 30 FPS cap.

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
| Boot, title screen, main menu | Working on macOS and on an iPhone Duo |
| HD Content | Both packages installed by the app from Disc 1's files, in 6.8 s on the iPhone Duo, see [HD Content](#hd-content) |
| Campaign | Playable in the Prologue on the iPhone Duo. On macOS: the opening movie, the hotel raid with both arrests, the firefight and the evidence scan, a checkpoint reload, and resuming after a relaunch |
| Movies | Picture and sound stay together when the frame rate drops, see [Movies](#movies) |
| Multiplayer | Not available; it needs Disc 1's code, which this port does not recompile, and Xbox Live |
| Frame rate | 28.0–28.8 FPS (mean 28.2) in the Prologue on an iPhone Duo, against the game's 30 FPS cap, see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- Play on the iPhone Duo stays a little under the 30 FPS cap: about 20 frames in every 300 take longer than 50 ms. The GPU is 28–53% busy and about 3.5 processor cores are in use, so the limit is the processor.
- Visual artifacts were reported on the iPhone Duo with the first build. They have not been reproduced on macOS, and the cause is not diagnosed.
- Episodes after the Prologue have not been played. The Prologue's timed chase was started on macOS but not passed, because the scripted gamepad used for testing was too slow.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[Default.xex + 3 modules<br/>PowerPC] -->|ReXGlue codegen| B[497 C++ files]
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

When the driver is bundled the app uses it. Without it, or with `BFH_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Battlefield Hardline disc images, both discs, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The release has two discs. Both use title ID `454109E0` and executable version `0.0.0.3`.

| Disc | Media ID | Used for |
| --- | --- | --- |
| 1 of 2 | `2B4E0DEA` | Only the two HD Content packages in `Content/0000000000000000/454109E0/00000002`: `454109E000000001` (1,455,087,616 bytes) and `454109E000000002` (2,022,354,944 bytes) |
| 2 of 2 (single player) | `6D5C564F` | The game: `Default.xex`, `BF.Splash.xex`, `BF.Main.xex` and `Engine.BuildInfo.xex` |

Both discs carry the four executables, with different bytes, so keep Disc 2's set together. [disc-manifest.json](disc-manifest.json) pins the hash of each executable on both discs and the sizes of the packages. `stage.py` refuses any other revision and stages only from Disc 2.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executables, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Battlefield Hardline Disc 2.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen bfh_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the four executable hashes, then stages only those four files, the manifest and the hook sources. Code generation writes 497 C++ files.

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
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O2 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source" \
  -DBFH_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

This builds `Default.xex` into the app and each of the other three modules into its own library in the bundle's `Frameworks` folder, with the [game hooks](game-fixes) compiled into the splash and main module libraries.

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O2 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
python3 tools/extract_hd_content.py '/path/to/Battlefield Hardline Disc 1.iso' local/mac-run
local/build-mac/bfh --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Battlefield Hardline Disc 2.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false --kernel.headless=true
```

With `BFH_INPUT=/path/to/file` set, the Mac build attaches a virtual gamepad and plays the commands written to that file (`a 0.2`, `start 0.3`, `look-left 0.5`, `wait 2`, one per line), then deletes it. See [mac-app/input_script.cpp](mac-app/input_script.cpp). Add `--hid.shared_pads=true` so it drives player 1. This allows testing without keyboard focus on the game window.

## Install and run

1. Sign `local/build-ios/bfh.app` with your development identity, or sideload it. The bundle ID is `org.bfhrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified Disc 2 image to `Documents/Battlefield Hardline.iso` inside the app's container.
3. Extract the HD Content packages from Disc 1 with `python3 tools/extract_hd_content.py '/path/to/Battlefield Hardline Disc 1.iso' <folder>` and copy the resulting `454109E000000001` and `454109E000000002` files to `Documents/` as well.
4. Launch **Battlefield Hardline** from the home screen. The first launch installs the packages and deletes the copies, then builds the stored shaders behind a **Preparing shaders** screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DBFH_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**Current build, about 2.5 minutes** (title, menu, then play in the Prologue). The app carried a store of 655 shaders and 925 pipelines. The phone was at thermal state 0, then 1.

| Measure | Result |
| --- | --- |
| Title | 30.0 FPS; 29.5 FPS in the first window after launch |
| Play | 7 windows at 28.0–28.8 FPS, mean 28.2; the longest frame 121 ms; 16–27 frames over 50 ms per window; the GPU 28–53% busy |
| Processor load in play | about 3.5 cores: the main thread 61–70% of a core, the five job threads 42–52% each, the GPU command thread 17–21% |

Loading screens are not capped and are left out, as are the windows that mix loading and play.

**First build, first launch after a clean install, about 6 minutes**, with a store of 419 shaders and 532 pipelines recorded on macOS, and without the changes described in [Movies](#movies) and [Waiting threads](#waiting-threads). The phone was at thermal state 1, then 2. The opening movie ran at 27.9–28.9 FPS. Play ran at 27.4–29.3 FPS, then at 23.1–26.1 FPS in the last five windows, with single frames of up to 1,112 ms. That session recorded 236 shaders and 393 pipelines the store did not hold, which have since been added.

**Launch.** On the clean install the app copied its store into its cache in 4 ms and built 532 pipelines in 3.4 s. A later launch, with 925 pipelines already in the phone's cache, built them in 194 ms. Installing the two HD Content packages took 6.8 s.

**macOS.** On an Apple M5 Max, 59 of 68 windows at the game's 30 FPS cap were at 29.9 FPS or more, the lowest 29.2, through the menus and the Prologue up to the chase, with the GPU 1–20% busy.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 497 C++ files holding about 156,400 functions from the four verified executables.

| Executable | Loaded at | Functions |
| --- | --- | --- |
| `Default.xex` | `0x82000000` | 362 |
| `BF.Splash.xex` | `0x88000000` | 8,571 |
| `BF.Main.xex` | `0x88000000` | 147,307 |
| `Engine.BuildInfo.xex` | `0x8B000000` | 137 |

`Default.xex` is only a launcher. It loads the splash module, then the main module at the same address, and the main module loads `Engine.BuildInfo.xex`. The [manifest](bfh_manifest.toml) lists each as a module, ReXGlue translates each one separately, and the runtime loads the matching native library when the game asks for it by its disc path. The main module's function table would by default run over `Engine.BuildInfo.xex`, so the manifest moves it to `0x8C000000`.

The splash and main modules each carry the C runtime's `setjmp` and `longjmp`, used by protected script calls. The manifest names them so ReXGlue can translate them as a real jump buffer: in the splash module `0x887D6570` and `0x887D6130`, in the main module `0x8952C460` and `0x8952C730`.

One function in the main module, `sub_898B02A0`, ends in a jump through a table of handlers that the code generator took for a switch and left without targets. [main_fixes.cpp](game-fixes/main_fixes.cpp) replaces it with the table lookup it performs.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Movies

On the phone, the first build's cutscenes fell further and further behind their sound. The game decodes a movie into a pool of two pictures: one is on screen while the other waits. A new picture is therefore decoded only once per game frame, so below 30 FPS the picture falls behind, and it never catches up. The player does skip late pictures, but only when more than one is waiting.

A hook in [main_fixes.cpp](game-fixes/main_fixes.cpp) gives the pool five pictures. To check it, the macOS build was held at about 14 and then 9 FPS during the opening movie. With two pictures, the one shown ended 75 pictures, or 2.5 seconds, behind the one the sound called for, and stayed there after the frame rate recovered. With five, the two were equal in every sample.

### Waiting threads

The engine spreads each frame over five job threads and the main thread, and they wait for each other thousands of times a second. Several of those waits were expensive here:

- **The main thread's wait for jobs** searches every job queue, pauses with an instruction that does nothing on this host, and searches again. It now sleeps briefly after the first few tries. On macOS the main thread fell from about 90% of a core to about 20% in the menu and at the hotel door.
- **The job threads' events** were set and waited on about 12,000 times a second through the runtime's general event code. [job_events.h](game-fixes/job_events.h) gives them a small event of their own.
- **Direct3D's wait for the GPU** spins; it now yields, then sleeps ([waits.h](game-fixes/waits.h)).

Together with compiling the game code at `-O2`, the last two changes and a cheaper job pool lock took the opening movie on macOS from about 3.65 to about 2.75 billion processor cycles a second.

[frame_threads.h](game-fixes/frame_threads.h) also marks the main, job, GPU command and audio decoder threads as user-interactive, so iOS does not leave them on its slow cores.

### Job pools

The main module's job system keeps its free lists as a head pointer updated with `lwarx`/`stwcx.`. The recompiled code turns the reservation into a compare of the loaded value, so a pop can succeed on a head that was popped and pushed back in between, and a job node is lost. [main_fixes.cpp](game-fixes/main_fixes.cpp) holds a lock per pool around each push and pop. A second pair of hooks skips a completed job whose callback another worker has already run and cleared, instead of calling guest address 0. Both come from [Battle4iOS](https://github.com/ibuhs/Battle4iOS).

### Events the game writes itself

The game builds its kernel events in its own memory, and the Xbox kernel uses that memory as the event. ReXGlue instead creates a host event the first time a guest event address is used, and keeps it, so a new event written at the address of a freed one keeps the old state. In [Battle3iOS](https://github.com/ibuhs/Battle3iOS) this froze the game when the intro movie was skipped. This game has the same two functions, and [guest_events.h](game-fixes/guest_events.h) was applied to both modules before the first run.

### Disc swap

When content is on the other disc, the game asks XAM for it with `XamSwapDisc` and waits for an event that a console signals once that disc is in the drive. ReXGlue's `XamSwapDisc` does nothing. The port runs from Disc 2, so [main_fixes.cpp](game-fixes/main_fixes.cpp) signals the event when Disc 2 is requested. A request for Disc 1 stays pending.

### HD Content

The game refuses to start without its two HD Content packages, which a console installs from Disc 1. The app installs them itself ([hd_content.h](hd_content.h)): when `454109E000000001` or `454109E000000002` is in `Documents/` at launch, it is installed into the content store, replacing an earlier install, and the copy is deleted. A failed install leaves both in place.

The runtime opens packages by mapping the whole file, which fails on iOS for files this large. [Patch 0017](runtime-patches/0017-stream-large-packages.patch), written for Battlefield 4, reads the package's header and directory with bounded reads and streams file contents from it.

### Shader compilation

With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw instead of the draw being skipped or drawn without its pixel shader. In Battlefield 4 the asynchronous mode gave black flashes and flickering scenery on a cold cache; this port used the synchronous mode from the start.

The app also sets `--metal_prebuild_stored_pipelines=true`, an option of the [driver](metal-driver/metal_driver.mm). At launch the driver builds every pipeline in the stored cache on its compile threads before the game starts, and the app shows a **Preparing shaders** screen with a progress bar. Compilation then returns to the synchronous mode for anything new.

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

The patches are shared with the other ports they were written for. 0008, 0009 and 0011 to 0016 affect the Vulkan fallback driver only. This game needed no runtime patch of its own; its fixes are game hooks.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, HD Content extraction, shader store merging |
| [bfh_manifest.toml](bfh_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [game-fixes/](game-fixes) | Hooks compiled into the splash and main module libraries: movie pictures, thread waits, job pools, guest event sync, disc swap |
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

Battlefield Hardline is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires discs you own.

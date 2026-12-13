<div align="center">

# Battle4iOS

**Battlefield 4 for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-24--30%20FPS-yellow)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Battlefield 4, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the menus run at the game's 30 FPS cap and the campaign's first mission at 24–30 FPS.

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
| Boot, splash, title screen, main menu | Working on macOS and on an iPhone Duo |
| HD Content | Installed by the app from Disc 1's package in 1.9 s on the iPhone Duo, see [HD Content](#hd-content) |
| Campaign | The first mission, Baku, played on macOS and on the iPhone Duo, including resuming from a checkpoint save |
| Multiplayer | Not available: the game asks for an Xbox Live sign-in |
| Frame rate | 30 FPS, the game's cap, in menus; 23.9–29.8 FPS in Baku on an iPhone Duo, see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- On the iPhone Duo the campaign runs below the 30 FPS cap, with 1–57 frames over 50 ms in every 10-second window. The game's job threads, main thread and GPU command thread together keep more than four of the phone's six cores busy.
- A shader the bundled store does not hold is compiled the first time it is drawn, and that frame takes up to 0.9 s on the phone. Each one pauses only once on a device.
- On macOS the game stopped at the splash screen in 2 of about 15 launches. An audio voice waits for its buffers to drain while the audio engine has stopped processing them; the cause is not yet diagnosed. It has not happened on the phone.
- Missions after Baku have not been tried.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[Default.xex + 3 modules<br/>PowerPC] -->|ReXGlue codegen| B[432 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS), [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS) and [POPTFSiOS](https://github.com/ibuhs/POPTFSiOS), with one addition: it can build every stored pipeline before the game starts. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `BF4_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Battlefield 4 disc images, both discs, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA/Europe release has two discs. Both use title ID `454109BA` and executable version `0.0.0.5`.

| Disc | Media ID | Used for |
| --- | --- | --- |
| 1 of 2 | `5B5505FA` | Only the 1,948,311,552-byte HD Content package at `Content/0000000000000000/454109BA/00000002/454109BA00000000` |
| 2 of 2 | `48D23B6E` | The game: `Default.xex` (its embedded name is `BF.Launcher.exe`), `BF.Splash.xex`, `BF.Main.xex` and `Engine.BuildInfo.xex` |

Both discs carry the four executables, with different bytes, so keep Disc 2's set together. [disc-manifest.json](disc-manifest.json) pins the hash of each executable on both discs and the size of the package. `stage.py` refuses any other revision and stages only from Disc 2.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executables, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Battlefield 4 Disc 2.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen bf4_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the four executable hashes, then stages only those four files. Code generation writes 432 C++ files in about 30 seconds.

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
  -DBF4_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

This builds `Default.xex` into the app and each of the other three modules into its own library in the bundle's `Frameworks` folder.

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
python3 tools/extract_hd_content.py '/path/to/Battlefield 4 Disc 1.iso' local/mac-run
local/build-mac/bf4 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Battlefield 4 Disc 2.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false --hid.mnk_mode=true
```

## Install and run

1. Sign `local/build-ios/bf4.app` with your development identity, or sideload it. The bundle ID is `org.bf4recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified Disc 2 image to `Documents/Battlefield 4.iso` inside the app's container.
3. Extract the HD Content package from Disc 1 with `python3 tools/extract_hd_content.py '/path/to/Battlefield 4 Disc 1.iso' <folder>` and copy the resulting `454109BA00000000` file to `Documents/` as well.
4. Launch **Battlefield 4** from the home screen. The first launch installs the package and deletes the copy, then builds the stored shaders behind a **Preparing shaders** screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DBF4_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**Second launch after a clean install, about 9.5 minutes** (title, menus, then Baku resumed from a checkpoint). The app carried a store of 1,054 shaders and 1,396 pipelines recorded on macOS and on the phone. The phone was at thermal state 2 throughout.

| Measure | Result |
| --- | --- |
| Windows | 53 |
| Start-up, menus and mission load | 5 windows at 27.4–30.0 FPS, the longest frames 43–356 ms |
| Baku | 46 windows at 23.9–29.8 FPS, mean 27.8; 1–57 frames over 50 ms in each window; the GPU 20–72% busy |
| Longest frames in Baku | 890 ms, and 241–256 ms in the windows around it, while the game compiled shaders the store did not hold |
| Thread load in Baku, median per window | each of the five job threads 61% of a core, the main thread 60%, the GPU command thread 47% |
| End of the session | 2 windows at 30.0 FPS |

The session compiled 78 shaders and 108 pipelines that the store did not hold. They have since been added to the store, which now holds 1,132 shaders and 1,504 pipelines.

**Launch.** On the first launch after a clean install, the app copied 1,054 shaders and 1,396 pipelines into its cache in 7 ms and built them in 16.3 s. The second launch built them in 149 ms. Installing the HD Content package took 1.9 s.

**macOS.** On an Apple M5 Max with the store prebuilt, about 1.5 minutes of Baku gave 9 windows: 7 at 29.9–30.0 FPS, and two at 28.3 and 29.5 FPS with longest frames of 262 and 112 ms. The GPU was 15–20% busy. Other games were running on the same Mac.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 432 C++ files holding 131,814 functions from the four verified executables.

| Executable | Loaded at | Functions |
| --- | --- | --- |
| `Default.xex` | `0x82000000` | 359 |
| `BF.Splash.xex` | `0x88000000` | 8,570 |
| `BF.Main.xex` | `0x88000000` | 122,749 |
| `Engine.BuildInfo.xex` | `0x8B000000` | 136 |

`Default.xex` is only a launcher. It loads the splash module, then the main module at the same address, and the main module loads `Engine.BuildInfo.xex`. The [manifest](bf4_manifest.toml) lists each as a module, ReXGlue translates each one separately, and the runtime loads the matching native library when the game asks for it by its disc path. The main module's function table would by default start at `0x89A30000`, inside `Engine.BuildInfo.xex`, so the manifest moves it to `0x8C000000`.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### HD Content

The game refuses to start the campaign without its HD Content package, which a console installs from Disc 1 before Disc 2 is played. Without it the game asks for the content to be installed and then for the multiplayer disc. The app installs the package itself ([hd_content.h](hd_content.h)): when `454109BA00000000` is in `Documents/` at launch, it is installed into the content store, replacing an earlier install, and the copy is deleted. A failed install leaves both in place.

The runtime opens packages by mapping the whole file, which fails on iOS for a file of 1.9 GB: the guest memory leaves no room for it. [Patch 0017](runtime-patches/0017-stream-large-packages.patch) reads the package's header and directory with bounded reads instead, the way [patch 0005](runtime-patches/0005-stream-large-disc-images.patch) already reads large disc images, and streams file contents from it.

### Job pools

The main module's job system keeps its free lists as a head pointer updated with `lwarx`/`stwcx.`. The recompiled code turns the reservation into a compare of the loaded value, so a pop can succeed on a head that was popped and pushed back in between, and a job node is lost. [main_hooks.cpp](main_hooks.cpp) holds a mutex per pool from each reservation to its conditional store. A second pair of hooks skips a completed job whose callback another worker has already run and cleared, instead of calling guest address 0.

### Shader compilation

XeniOS compiles new shaders on background threads by default and meanwhile skips the draw or draws without the pixel shader. With an empty cache on macOS that gave black flashes and flickering scenery, with 8 placeholder and 6 skipped draws and a longest frame of 1,008 ms. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw. The same run then had no placeholder or skipped draws and a longest frame of 412 ms.

The app also sets `--metal_prebuild_stored_pipelines=true`, an option this project's [driver](metal-driver/metal_driver.mm) adds. At launch the driver builds every pipeline in the stored cache on its compile threads before the game starts, and the app shows a **Preparing shaders** screen with a progress bar. Compilation then returns to the synchronous mode for anything new.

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

Patches 0001 to 0016 are shared with the other ports they were written for, and 0007 to 0016 affect the Vulkan fallback driver only. Patch 0017 was written for this game.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, HD Content extraction, shader store merging |
| [bf4_manifest.toml](bf4_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [main_hooks.cpp](main_hooks.cpp), [hd_content.h](hd_content.h), [renderer_options.h](renderer_options.h) | Guest hooks, HD Content install and renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled launcher executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Battlefield 4 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires discs you own.

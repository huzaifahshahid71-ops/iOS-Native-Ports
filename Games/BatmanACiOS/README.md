<div align="center">

# BatmanACiOS

**Batman: Arkham City Game of the Year Edition for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-28.5--30%20FPS-green)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Batman: Arkham City Game of the Year Edition, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On a warm iPhone Duo the menus and a Catwoman episode run at or near the game's 30 FPS cap. The Game of the Year add-ons from the second disc are installed by the app.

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
| Boot, logos, title screen, main menu | Working on macOS and on an iPhone Duo |
| Story | On macOS, from a new game through the prologue to the first street fight in Arkham City, about 17 minutes |
| Game of the Year add-ons | Installed from Disc 2 at the first launch; the Catwoman episodes appear in the menu. One Catwoman episode played on macOS and on the iPhone Duo |
| Saves | On macOS, a save written in one session loaded in the next |
| Frame rate | 22 of 27 windows of Catwoman gameplay at the 30 FPS cap on the iPhone Duo, the rest at 28.8–29.8; see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- One game thread uses 92–96% of a CPU core on the phone and 94–99% on macOS for the whole session, in the menus as well as in play. The cause has not been diagnosed. It costs power and heat over a long session.
- A shader the bundled store does not hold is compiled the first time it is drawn, which pauses that frame. Each one pauses only once on a device. The store covers what was played on macOS and the phone: the title and menus, the prologue, the first street fight and one Catwoman episode.
- In the opening, the prompt to escape the chair needs the left stick rocked slowly from side to side. Quick flicks do not register.
- The story beyond the first street fight, Harley Quinn's Revenge, the challenge maps, the other add-ons, the story on the phone and saves on the phone have not been tried.
- The touch layout is the generic one shared by these ports. A controller is the better choice.

## How it works

```mermaid
flowchart LR
    A[Disc 1 default.xex<br/>PowerPC] -->|ReXGlue codegen| B[470 C++ files]
    B -->|clang, ARM64| C[Native game code]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Xenos GPU emulation]
    E -->|direct Metal driver| F[iPhone GPU]
    G[Disc 2 add-on packages] -->|installed at launch| D
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Emulated. Xbox 360 graphics commands and shaders are translated straight to Metal by the bundled driver. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, content packages, audio and input. |

### Direct Metal driver

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS), with one addition: it can build every stored pipeline before the game starts. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `BATMANAC_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Batman: Arkham City Game of the Year Edition disc images, both discs, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Disc 1 | Disc 2 |
| --- | --- | --- |
| Release | Batman: Arkham City Game of the Year Edition | |
| Title ID | `57520802` | `57520802` |
| Media ID | `5D278B66` | `69B8A24F` |
| Executable version | `0.0.0.11` | `0.0.0.11` |
| Used for | The game: `default.xex` and its data | The five add-on packages in `content/0000000000000000/57520802/00000002/` |

[disc-manifest.json](disc-manifest.json) pins the hash of each disc's `default.xex` and the size of each add-on package. `stage.py` and `tools/extract_dlc.py` refuse any other revision.

The game itself runs from Disc 1. Disc 2 is needed only for the add-ons: Catwoman, Harley Quinn's Revenge, The Arkham Bundle, the Challenge Map Pack and the Batman Inc. suit. Without them the game still runs: at start it shows a Catwoman content screen offering to launch Disc 2, which can be passed over.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the add-on packages, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Batman - Arkham City.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen batmanac_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 470 C++ files in about 32 seconds.

### 2. Copy the add-ons off Disc 2

```sh
python3 tools/extract_dlc.py '/path/to/Batman - Arkham City (Disc 2).iso'
```

This verifies Disc 2 and copies its five add-on packages, about 1.6 GB, to `local/dlc`.

### 3. Build the iOS runtime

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

### 4. Build the Metal driver

The driver compiles the XeniOS graphics sources unmodified against the stand-in headers in [metal-driver/shim](metal-driver/shim) and links XeniOS's own static libraries. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`.

```sh
XENIOS_SOURCE='/path/to/XeniOS' \
XENIOS_BUILD='/path/to/XeniOS/ios-release-build' \
REXGLUE_SDK="$rexglue_sdk" \
  metal-driver/build-ios.sh
```

The result is `local/xenios-gpu/ios/librexgpu-xenos-metal.dylib`.

### 5. Build the app

```sh
cmake -S ios-app -B local/build-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source" \
  -DBATMANAC_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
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
mkdir -p local/mac-run/DLC && cp local/dlc/* local/mac-run/DLC/
local/build-mac/batmanac --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Batman - Arkham City.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false --hid.mnk_mode=true \
  --hid.shared_pads=true --kernel.headless=true
```

The macOS build installs the add-ons from `DLC` under its root folder, as the phone does from `Documents/DLC`.

**Scripted gamepad.** With `BATMANAC_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-left 0.4` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). It drives the game without keyboard focus.

## Install and run

1. Sign `local/build-ios/batmanac.app` with your development identity, or sideload it. The bundle ID is `org.batmanacrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified Disc 1 image to `Documents/Batman - Arkham City.iso` inside the app's container.
3. Copy the five files from `local/dlc` into `Documents/DLC/` inside the app's container.
4. Launch **Batman: Arkham City** from the home screen. The first launch installs the add-ons, deletes the copies in `Documents/DLC` once each is installed, and builds the stored shaders behind a **Preparing shaders** screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DBATMANAC_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

**First launch, 6.2 minutes** (add-on install, title, menus, then a Catwoman episode for about 4.5 minutes). The phone was already warm and stayed at thermal state 2 throughout. The app carried a store of 890 shaders and 944 pipelines recorded on macOS.

| Measure | Result |
| --- | --- |
| Windows | 35 |
| Title, menus and the episode's load | 8 windows: 3 at 30.0 FPS, 5 at 28.5–29.7 with single frames of 134–452 ms while the menus and add-ons loaded; the GPU 2–22% busy |
| Catwoman episode | 27 windows: 22 at 29.9–30.0 FPS, 5 at 28.8–29.8 with single frames of 74–366 ms; mean 29.9 FPS |
| GPU in the episode | 9–74% busy |
| Longest frame in the session | 452 ms, in the menus |
| Thread load | one game thread 92–96% of a core throughout, the main thread 6–36% |

The session compiled 49 shaders and 56 pipelines that the store did not hold. They have since been added to the store, which now holds 939 shaders and 1,000 pipelines.

**Launch.** The first launch installed the five add-on packages in 5.2 s, the largest, Harley Quinn's Revenge, in 3.2 s. The app then checked its shader cache against the bundled store in 21 ms and built the 890 shaders and 944 pipelines in 12.8 s.

**macOS.** On an Apple M5 Max, with other games being built and tested on the same Mac, about 17 minutes from a cold shader cache through the prologue to the first street fight: 100 windows, 59 of them at 29.9–30.0 FPS, 25 at 29.0–29.8 and 16 below 29, with the GPU at most 14% busy. The slower windows came during loads and while new shaders compiled for the first time; the longest frame, 7.3 s, was the load into the first in-engine scene. A second session of about 3.5 minutes loaded that save and played Catwoman's first episode at 30.0 FPS after a 1.9 s load.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 470 C++ files holding 63,182 functions from Disc 1's `default.xex`. The [manifest](batmanac_manifest.toml) needed one thing: the C runtime's `setjmp` (`0x82D20080`) and `longjmp` (`0x82D1FD60`) are mapped so that ReXGlue emits real non-local jumps. Both were found before the first run by their register save and restore (`std r13,152(r3)`, `ld r13,152(r7)`).

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Game of the Year add-ons

On a console, Disc 2 installs its add-ons to the hard drive. Here [dlc_content.h](dlc_content.h) does the same at launch: every file in the app's `DLC` folder is installed through ReXGlue's content manager into the title's content storage, and the copy is deleted once it is installed. The game then finds the add-ons as it would on a console.

The game only saw them after one fix, in [game_fixes.cpp](game_fixes.cpp). The game opens each add-on with `XContentCreate`, which completes asynchronously. ReXGlue's implementation keeps the drive name the game passes in (`DLC0` to `DLC4`) as a view of the game's memory, and reads it about 100 ms later, when it mounts the package. By then the game's caller has returned and reused that stack memory, so the package was mounted under a garbage name, and every later `DLC0:` path failed with no device to serve it. The game showed the add-ons as missing. The fix hooks the game's own `XContentCreate` wrapper (`0x82D3DF40`) and waits there, for up to 10 seconds, until the operation completes, while the name is still intact. Each of the five packages then opens in 105–128 ms. The runtime itself is unchanged.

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

The patches are shared with the other ports they were written for. 0007 to 0016 affect the Vulkan fallback driver only.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, add-on extraction, shader store merging |
| [batmanac_manifest.toml](batmanac_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [dlc_content.h](dlc_content.h), [game_fixes.cpp](game_fixes.cpp) | Add-on installation and the `XContentCreate` fix, shared by both hosts |
| [renderer_options.h](renderer_options.h) | Renderer options, shared by both hosts |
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

Batman: Arkham City is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires discs you own.

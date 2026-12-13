<div align="center">

# TKNiOS

**Tekken 6 for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-60%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Tekken 6, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the game runs at its 60 FPS cap most of the time, and every shader recorded during testing is built before the game starts, so fights do not stop to compile them.

This repository holds only the build recipe, the iOS app shell, the Metal driver glue and the runtime patches. It contains no game code, assets or shaders. You need your own disc image and your own iOS signing.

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
| Boot, title screen, save data, main menu | Working; the save data is created without a dialog |
| Offline Mode: Arcade, Practice | Played on macOS; all 16 stages loaded and fought in Practice |
| Scenario Campaign | The opening story and first level played on macOS |
| iPhone Duo | About 4 minutes of play, 60 FPS in most windows, see [Performance](#performance) |
| Shaders | Built before the title starts, see [Shaders before the game starts](#shaders-before-the-game-starts) |

### Known issues

- The Scenario Campaign has not been played beyond its first level, and Arcade has not been played to its last stage or an ending. Shaders for anything not reached while recording are compiled the first time they appear.
- Ghost Battle, Team Battle, Time Attack, Survival, Gallery and the online modes have not been tried.
- 18 of the 47 frame windows on the phone ran at 55.3–59.4 FPS, 11 of them with no shader compiles; the cause has not been diagnosed.
- The touch layout is the generic one shared by these ports and has not been tuned for a fighting game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[218 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver of [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS) with one addition, the shader prebuild below. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `TEKKEN6_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver, and built for macOS if you want to record shaders on the Mac
- Your own Tekken 6 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA/Europe release (English, Japanese, French, German, Spanish, Italian, Korean, Russian), Rev 1, is a single disc.

| Field | Value |
| --- | --- |
| Title ID | `4E4D07FC` |
| Media ID | `7E3BCAE2` |
| Base executable version | `0.0.0.3` |
| Disc | 1 of 1 |
| Executables | `default.xex` |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++ and the compiled game code.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Tekken 6.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen tekken6_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and executable hash, then stages `default.xex` and the game fixes. Code generation writes 218 C++ files holding 25,482 functions.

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

### 4. Record the shaders (optional)

The app bundles whatever is in `local/shader-store/` and builds it before the game starts. It is the game's translated shaders, so it is not in this repository: record your own by playing the macOS build (below) through every stage and mode you want covered, then copy the Mac's store:

```sh
mkdir -p local/shader-store
cp ~/Library/Caches/rexgpu-xenos-metal/shaders/shareable/4E4D07FC.xsh \
   ~/Library/Caches/rexgpu-xenos-metal/shaders/shareable/4E4D07FC.metal.xpso \
   local/shader-store/
```

Without it the app still runs; each shader is then compiled the first time it is needed, and kept for later launches.

### 5. Build the app

```sh
cmake -S ios-app -B local/build-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source" \
  -DTEKKEN6_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

The app's configure step also builds the recompiled game code from [ios-cpu](ios-cpu). `-DTEKKEN6_SHADER_STORE=/path` points at a shader store other than `local/shader-store`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/tekken6 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Tekken 6.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false --hid.mnk_mode=true \
  --kernel.headless=true
```

`REX_METAL_PREBUILD_SHADERS=1` makes the Mac build wait for the stored shaders as the phone does. `TEKKEN6_INPUT=/path/to/file` with `--hid.shared_pads=true` adds a scripted gamepad for testing without keyboard focus, see [mac-app/input_script.cpp](mac-app/input_script.cpp).

## Install and run

1. Sign `local/build-ios/tekken6.app` with your development identity, or sideload it. The bundle ID is `org.tekken6recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Tekken 6.iso` inside the app's container.
3. Launch **Tekken 6** from the home screen. A **Building shaders** screen with a progress bar comes first, then the game.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DTEKKEN6_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test build was signed with a wildcard development profile that does not grant it, and the game ran without it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off.

**Background shader compilation.** On, the default, new shaders compile in the background while the game plays; some draws still wait, and effects can briefly be missing or look wrong. Turning this switch off in the settings panel compiles each new shader before its first draw instead, which pauses that frame but draws it correctly. It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo with the direct Metal driver, from the app's log in `Documents/logs`. The driver writes one line for every 300 frames the game presents, a 5-second window at 60 FPS.

**First launch with the bundled shaders, about 4 minutes of play.** The phone was at thermal state 2 throughout.

| Measure | Result |
| --- | --- |
| Shader prebuild | 2,483 stored shaders and pipelines (1,648 pipelines) built in 14.2 s before the title started |
| Windows | 47 |
| At the cap | 29 at 59.5–60.0 FPS, the longest frame 20–53 ms |
| Below the cap | 18 at 55.3–59.4 FPS, the longest frame 50–314 ms; the slowest was the first window after the prebuild |
| New shader compiles during play | 95, in 10 windows |
| GPU busy | 9–43%; the renderer never waited on the GPU |

On macOS (M5 Max), Practice on all 16 stages, the Scenario Campaign's first level and Arcade ran at 59.4–60.0 FPS outside stage loads. A soak on the Lightning Storm stage ran 6.5 minutes at 60.0 FPS.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 218 C++ files holding 25,482 functions from the verified executable, with the minimal [manifest](tekken6_manifest.toml). The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function. The fixes below are in [game_fixes.cpp](game_fixes.cpp), all tied to this executable's addresses.

### Table dispatches taken for jump tables

Three functions load a code address from a table and end in `mtctr; bctr`. The addresses are the starts of other functions, so the `bctr` is a tail call, but the code generator took each for a switch inside the function, with one or two cases or none and a trap in every other. The game stopped with a `SIGTRAP` a few seconds after boot. The replacements run the same instructions and tail call the function the table names.

### Pulsed condition variables

The game's condition variables are a mutex, an event and a counter. A waiter checks the counter under the mutex and, if it is not ready, releases the mutex and waits in one call (`SignalObjectAndWait`); a setter changes the counter and then *pulses* the event, which wakes only threads already waiting. On the console the release and the wait are one step, so the setter always finds the waiter asleep. The runtime releases the mutex and then starts waiting, and a pulse between the two is lost. That froze the game three ways: a black screen after about a second, a load screen that never finished, and the Lightning Storm stage (rain) about 30 seconds into a fight.

Six of the waiting loops re-check their counter after every wake, so their waits are limited to 1–4 ms and a lost pulse costs at most that. The rain job waits once for a pulse from the last of its batch jobs, with nothing to re-check; that pulse is made a set, and the rain job clears the event after waking.

### Shaders before the game starts

The driver saves every shader and pipeline it builds in a portable store (`Caches/rexgpu-xenos-metal/shaders/shareable/4E4D07FC.*`). The shaders were recorded on macOS through all 16 stages in Practice, Arcade and the Scenario Campaign's first level, and the app bundles that store. On launch [shader_prebuild.mm](ios-app/shader_prebuild.mm) copies it into the phone's cache, shows a progress screen and tells the driver to wait: the driver's `AttachTitle` holds the title back until the stored shaders and pipelines are rebuilt (`RexMetalSetShaderPrebuild` in [metal_driver.mm](metal-driver/metal_driver.mm)). Later launches load the shaders again in the same way. Shaders the recording did not reach compile in the background when first needed and are added to the phone's store.

### Save data dialog

With no save data the game asks, through a system dialog, to create it. The runtime draws that dialog itself and it takes no gamepad or touch input, so the app runs with `--kernel.headless=true`, which answers system dialogs with their default button: the save data is created and the game goes on.

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a ring buffer kept about 32 ms full. A mixer thread at the user-interactive scheduling class asks ReXGlue for one 256-sample period every 5.33 ms, matching the Xbox audio frame interval, and makes up periods it missed after a late wake-up.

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

The patches are shared with the other ports they were written for. Patches 0007 to 0016 affect the Vulkan fallback driver only.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [tekken6_manifest.toml](tekken6_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp) | Table dispatch and condition variable fixes |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled main executable |
| [ios-app/](ios-app) | App shell: entry point, shader prebuild screen, touch overlay, settings, audio driver, guest hooks |
| [mac-app/](mac-app) | Windowed macOS host for testing, with the scripted gamepad |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs and recorded shaders, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Tekken 6 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

<div align="center">

# MVC3

**Marvel vs. Capcom 3 for Xbox 360, recompiled to native ARM64 and running at 60 FPS on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2018%2B-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-Vulkan%20on%20Metal-orange)
![Frame rate](https://img.shields.io/badge/matches-60%20FPS-brightgreen)

</div>

MVC3 is an experimental static recompilation of the Xbox 360 release of Marvel vs. Capcom 3: Fate of Two Worlds, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time.

This repository holds only the build recipe, the iOS app shell and the runtime patches. It contains no game code or assets. You need your own disc image and your own iOS signing.

## Contents

- [Status](#status)
- [How it works](#how-it-works)
- [What you need](#what-you-need)
- [Build](#build)
- [Install and run](#install-and-run)
- [Controls, HUD and settings](#controls-hud-and-settings)
- [Technical notes](#technical-notes)
- [Repository layout](#repository-layout)
- [License](#license)

## Status

| Area | State |
| --- | --- |
| Boot, logos, title screen, menus | Working |
| Matches | Working at 60 FPS on an iPhone Duo |
| New characters, stages and effects | Smooth; a new object can appear a few frames late the first time |
| Audio | Working, paced RemoteIO driver |
| Gamepads | Working |
| Switching apps and returning | Working |
| Touch controls | Included; not yet tuned for a fighting game |
| Save data across launches | Not yet verified |

The game needed no title-specific fixes to boot. The one runtime change made for it, described under [Shader compilation stutter](#shader-compilation-stutter), applies to any game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[354 C++ files]
    B -->|clang, ARM64| C[Native game code]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Xenos GPU emulation]
    E -->|Vulkan| F[MoltenVK]
    F -->|Metal| G[iPhone GPU]
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Emulated. Xbox 360 graphics commands and shaders are translated to Vulkan, and MoltenVK runs Vulkan on Metal. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, audio and input. |

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release
- Your own Marvel vs. Capcom 3 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Title ID | `43430806` |
| Media ID | `6BBC631E` |
| Base executable version | `0.0.0.2` |
| Disc | 1 of 1 |
| Executable | `default.xex`, the only one on the disc |

[disc-manifest.json](disc-manifest.json) pins the executable's hash. `stage.py` refuses any other revision. The disc has no install package.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++ and the compiled game code.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Marvel vs. Capcom 3.iso'
"$rexglue_sdk/bin/rexglue" codegen local/mvc3_manifest.toml
```

`stage.py` verifies the disc revision and executable hash, then stages only `default.xex`. Code generation writes 354 C++ files in about six seconds.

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
cmake -S local/rexglue-source -B local/runtime-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY -DCMAKE_MACOSX_BUNDLE=OFF \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_BUILD_TESTS=OFF -DREXGLUE_ENABLE_TRACY=OFF \
  -DIconv_IS_BUILT_IN=OFF -DIconv_LIBRARY="$ios_sdk/usr/lib/libiconv.tbd" \
  -DREXGLUE_IOS_MOLTENVK_LIBRARY="$moltenvk_ios"
cmake --build local/runtime-ios --parallel 8 --target \
  rexapp rexxam rexxbdm rexfilesystem rexapu rexhid rexui rexgpu-xenos-vulkan \
  rexapu-sdl3 rexhid-sdl3 rexui-sdl3
```

### 3. Build the app

```sh
cmake -S ios-app -B local/ios-app -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source"
cmake --build local/ios-app --parallel 6
```

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It builds in under a minute and is the quickest way to check a change before touching a phone.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 12
local/build-mac/mvc3 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Marvel vs. Capcom 3.iso' \
  --gpu.driver=vulkan --ui.fullscreen=false --hid.mnk_mode=true
```

## Install and run

1. Sign `local/ios-app/mvc3.app` with your development identity, or sideload it. The bundle ID is `org.mvc3recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Marvel vs. Capcom 3.iso` inside the app's container.
3. Launch the app from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets`, or pass `-DMVC3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`, then configure again.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile.

## Controls, HUD and settings

**Gamepads.** Connecting a controller hides the touch controls and routes it to player one.

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved. **Reset** restores the default layout.

**Fit and Fill.** The top-right switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The top-left panel shows:

| Row | Meaning |
| --- | --- |
| FPS | Game frames presented per second |
| CPU | The app's share of available CPU capacity |
| GPU | Estimated GPU utilization from completed Vulkan submissions |
| RAM | The app's memory footprint |
| HEAT | iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum): Normal, Warm, Hot or Critical |

**Settings.** The gear button opens a panel for the HUD, frame rate limit, GPU readback, texture fetch compatibility, anisotropic filtering, GPU command batching, output density, gamma target, render resolution, FXAA and game speed. Options marked **Next Launch** apply when you reopen the app.

> [!IMPORTANT]
> Keep **GPU Readback** on **Off**. **Full** makes every render-target copy wait for the GPU and held matches to about 27 FPS on the test phone.

## Technical notes

### Shader compilation stutter

The first time a new combination of shaders appears, its Metal pipeline has to be compiled. The runtime does that on background threads, but two things still froze the game, for up to three seconds at a time, whenever a new character, stage or effect showed up:

- It compiled a second, placeholder pipeline on the render thread for each new combination, and then never drew with it, because draws with an unfinished pipeline are skipped.
- At the end of every GPU submission it waited for all background compiles to finish.

A timing log from the phone showed the stalls directly: frames of 3,256 ms, 1,985 ms and 1,516 ms, each spent waiting at the end of a submission while pipelines compiled. [Patch 0014](runtime-patches/0014-no-placeholder-pipelines.patch) removes both waits. A new object now appears a few frames late instead of stalling the frame. The app also sets `gpu.vulkan.async_skip_incomplete_frames=false` so those frames are presented.

Compiled shaders and pipeline descriptions are stored under `Documents/user/cache/shaders` and rebuilt at startup on later launches, so each one is only discovered once. A typical launch rebuilds several hundred pipelines in a few seconds.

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
| [0009](runtime-patches/0009-readback-size-limit.patch) | `gpu.xenos.readback_resolve_max_kb`, unused here |
| [0010](runtime-patches/0010-idle-yield-sleep.patch) | Idle workers sleep instead of spinning |
| [0011](runtime-patches/0011-guest-memory-uploads-at-submission-start.patch) | `gpu.vulkan.upload_guest_memory_at_submission_start`, unused here |
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop GPU work while the app is not active |
| [0013](runtime-patches/0013-resolve-to-texture.patch) | `gpu.xenos.resolve_to_texture`, unused here |
| [0014](runtime-patches/0014-no-placeholder-pipelines.patch) | No render-thread stalls for shader compilation |

Patches 0001 to 0013 are shared with the Crysis 3 port they were written for. The three options marked unused are off in [main.mm](ios-app/main.mm): this game does not need them, and one of them produced unloadable saves in Crysis 3.

### Background and foreground

iOS rejects GPU work from an app that is not in the foreground, and the Vulkan device is then lost. The app sets a flag when it resigns active, and patch 0012 makes the runtime stop submitting and presenting until the app is active again.

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a small ring buffer. A separate thread asks ReXGlue for 256 samples every 5.33 ms, matching the Xbox audio frame interval. The device callback only copies available samples and pads a short read with silence.

### Recompilation

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps the registration unit quick to compile. The [manifest](mvc3_manifest.toml) needs no overrides for this game.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [mvc3_manifest.toml](mvc3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the translated game code |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, host hooks |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notice |
| `local/` | Your private build outputs, ignored by git |

The app shell and patches carry no title-specific code, so this repository also works as a starting point for other games.

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE).

Marvel vs. Capcom 3 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

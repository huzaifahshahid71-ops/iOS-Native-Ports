<div align="center">

# CryiOS

**Crysis 3 for Xbox 360, recompiled to native ARM64 and running on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2018%2B-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/gameplay-30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

CryiOS is an experimental static recompilation of the Xbox 360 release of Crysis 3, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. The campaign loads and plays on an iPhone Duo.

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
| Boot, menus, campaign load | Working |
| Gameplay (Jailbreak level) | Playable |
| HDR lighting | Fixed, see [HDR lighting resolves](#hdr-lighting-resolves) |
| Audio | Working, paced RemoteIO driver |
| Touch controls and gamepads | Working |
| Switching apps and returning | Working |
| Frame rate | Stable 30 FPS on an iPhone Duo with the [direct Metal driver](#direct-metal-driver), including while the phone is hot |
| Checkpoint saves | **Unreliable with the default options**, see [Known issues](#known-issues) |

### Known issues

- **Checkpoint saves can be unloadable.** With the app's default performance options, saves written at checkpoints have failed to load, and Resume Game then returns to the menu. A run with `gpu.xenos.readback_resolve_max_kb`, `gpu.vulkan.upload_guest_memory_at_submission_start` and `gpu.xenos.resolve_to_texture` all turned off wrote saves that load. Which of the three is responsible has not been isolated yet. Until it is, turn those options off in [main.mm](ios-app/main.mm) if you care about saves.
- **The Vulkan fallback is much slower.** It runs at about 28 FPS on a warm phone and 14–26 FPS on a hot one, with occasional dips to about 10 FPS. Use the Metal driver.
- **The graphics entries in the settings panel apply to Vulkan only.** The Metal driver runs on its defaults.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[409 C++ files]
    B -->|clang, ARM64| C[Native game code]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Xenos GPU emulation]
    E -->|Vulkan| F[MoltenVK]
    F -->|Metal| G[iPhone GPU]
    E -->|direct Metal driver| G
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Emulated. Xbox 360 graphics commands and shaders are translated either straight to Metal by the bundled driver, or to Vulkan, which MoltenVK runs on Metal. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, audio and input. |

The GPU layer is where nearly all the remaining cost is.

### Direct Metal driver

The app can also render straight to Metal, without Vulkan or MoltenVK, using the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the same driver as in [RivalsiOS](https://github.com/ibuhs/RivalsiOS), where it took gameplay from 6–16 FPS to about 30 FPS.

| Check | Result |
| --- | --- |
| iPhone Duo, Jailbreak level | Stable 30 FPS, the game's cap. See [Performance](#performance). |
| macOS, Jailbreak level | Title, menus, level load and gameplay render correctly, including the HDR lighting and occluded geometry, at the 30 FPS cap with the GPU about 22% busy |

When the driver is bundled the app uses it. Set `CRYSIS3_GPU=vulkan` in the environment to use Vulkan instead. Runtime patches 0007 to 0013 and the optimization notes under [Performance](#performance) belong to the Vulkan path. The driver needs iOS 26.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release
- Your own Crysis 3 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA/Europe English/French release is a single disc.

| Field | Value |
| --- | --- |
| Title ID | `4541098E` |
| Media ID | `23955AA4` |
| Base executable version | `0.0.0.2` |
| Disc | 1 of 1 |
| Executable | `default.xex` (`Crysis3Release.exe`) |
| Xbox system libraries imported | `xboxkrnl.exe` and `xam.xex` |

[disc-manifest.json](disc-manifest.json) pins the hash of that executable. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which is ignored by git. Keep it private: it holds the original executable, the generated C++ and the compiled game code.

### 1. Recompile the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Crysis 3.iso'
"$rexglue_sdk/bin/rexglue" codegen local/crysis3_manifest.toml
cmake -S ios-cpu -B local/ios-cpu -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk"
cmake --build local/ios-cpu --parallel 6
```

`stage.py` verifies the disc revision and executable hash, then stages only `default.xex`. ReXGlue's host process reserves a 4 GiB virtual address range to analyze the game. See the [ReXGlue CLI reference](https://docs.rexglue.com/reference/cli/).

### 2. Build the iOS runtime

The released ReXGlue 0.13.1 libraries target macOS, so the runtime is built from source with the [runtime patches](runtime-patches) applied. Set `moltenvk_ios` to the full path of `static/MoltenVK.xcframework/ios-arm64/libMoltenVK.a` in the MoltenVK package.

```sh
mkdir -p local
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

### 3. Build the Metal driver (optional)

The driver compiles the XeniOS graphics sources unmodified against the stand-in headers in [metal-driver/shim](metal-driver/shim) and links XeniOS's own static libraries. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`.

```sh
XENIOS_SOURCE='/path/to/XeniOS' \
XENIOS_BUILD='/path/to/XeniOS/ios-release-build' \
REXGLUE_SDK="$rexglue_sdk" \
  metal-driver/build-ios.sh
```

The result is `local/xenios-gpu/ios/librexgpu-xenos-metal.dylib`. Add `-DCRYSIS3_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"` to the app's configure command below to bundle it.

### 4. Build the app

```sh
cmake -S ios-app -B local/ios-app -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" -DREXGLUE_IOS_SOURCE="$PWD/local/rexglue-source"
cmake --build local/ios-app --parallel 6
```

Pass `-DREXGLUE_RECOMP_OPTIMIZATION=O2` to compile the game code at `-O2`. That build also runs the level correctly; the CPU is not the limit, so it does not change the frame rate.

## Install and run

1. Sign the bundle in `local/ios-app` with your development identity, or sideload it. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Crysis 3.iso` inside the app's container.
3. Launch **Crysis 3** from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets`, or pass `-DCRYSIS3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/Crysis3.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile. The limit you get depends on the device and the installed signature.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved. **Reset** restores the default layout. Connecting a physical gamepad hides the touch controls and routes the controller to player one.

**Fit and Fill.** The top-right switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The top-left panel shows:

| Row | Meaning |
| --- | --- |
| FPS | Game frames presented per second |
| CPU | The app's share of available CPU capacity |
| GPU | Estimated GPU utilization from completed Vulkan submissions |
| RAM | The app's memory footprint |
| HEAT | iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum): Normal, Warm, Hot or Critical |

**Settings.** The gear button opens a panel for the HUD, frame rate limit, GPU readback, texture fetch compatibility, anisotropic filtering, GPU command batching, output density, gamma targets, render resolution and FXAA. Options marked **Next Launch** apply when you reopen the app. **Game Speed** offers half, normal and double speed for testing and resets on relaunch.

GPU readback must stay on **Fast** or **Full**. The engine's occlusion culling reads a small depth image back from the GPU each frame, and with readback off most of the level's geometry and characters disappear.

## Performance

Measured on an iPhone Duo in the Jailbreak level, with the game capped at 30 FPS.

| Thermal state | Direct Metal | Vulkan on MoltenVK |
| --- | --- | --- |
| Normal and warm | 30 FPS | About 28 FPS |
| Hot | 30 FPS | 14–26 FPS |

With Metal, a five-minute session logged 29 ten-second windows. The median was 31.2 FPS and the lowest 28.1; the 17 windows recorded while the phone was hot all stayed between 30.2 and 31.2 FPS. The GPU was about 89% busy in that hot stretch, so the cap is held with little headroom.

With Vulkan the CPU sits near 35%, the GPU is the limit, and heat is the main reason the frame rate drops over a session. The rest of this section describes the work done on that path.

### What has been done

| Change | Where | Effect |
| --- | --- | --- |
| Limit GPU-to-CPU readback to small copies | [0009](runtime-patches/0009-readback-size-limit.patch) | Stops about 74 MB per frame being copied to guest memory |
| Sleep in idle job workers that keep yielding | [0010](runtime-patches/0010-idle-yield-sleep.patch) | Frees four cores that were spinning |
| Sleep while the render thread waits for the GPU | [guest_hooks.mm](ios-app/guest_hooks.mm) | Frees one performance core |
| Upload guest vertex data at the start of a submission | [0011](runtime-patches/0011-guest-memory-uploads-at-submission-start.patch) | About 75 fewer render passes per frame on macOS |
| Draw render-target copies straight into the game's textures | [0013](runtime-patches/0013-resolve-to-texture.patch) | 82% of copied pixels skip three compute passes; about 4% less GPU time on macOS |

Together the first three lowered the HUD's CPU reading from 77% to 35%. The frame rate moved only from about 17 to 22 FPS at the time, because the GPU was already the limit.

### Where the time still goes

A count of the commands sent to the GPU in gameplay shows about 430 render passes per frame for about 1,740 draws, roughly four draws per pass. Every pass has a fixed cost on a tile-based phone GPU. Reducing that splitting is the open lead. The copy path above was expected to matter more than it did.

The release build of the engine ignores `r_Width`, `r_Height` and most effect variables, and reporting a 480p video mode does not change the 1152-pixel-wide render size, so the render resolution cannot be lowered from configuration.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 409 C++ translation units from the verified executable, plus registration and initialization units. All 411 compile to ARM64 Mach-O objects with Xcode 27.2, targeting iOS 18.0.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function. All 101,748 original registration calls matched that table in order. The replacement compiles in 1.67 seconds at `-O1`; the unmodified unit was still compiling after more than four minutes.

The [recompilation manifest](crysis3_manifest.toml) maps the Xbox CRT's `setjmp` and `longjmp` to ReXGlue's native jump handling. Lua uses those jumps to recover from errors while loading the campaign.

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
| [0008](runtime-patches/0008-integer-resolve-destinations.patch) | Correct HDR lighting copies |
| [0009](runtime-patches/0009-readback-size-limit.patch) | `gpu.xenos.readback_resolve_max_kb` |
| [0010](runtime-patches/0010-idle-yield-sleep.patch) | Idle workers sleep instead of spinning |
| [0011](runtime-patches/0011-guest-memory-uploads-at-submission-start.patch) | `gpu.vulkan.upload_guest_memory_at_submission_start` |
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop GPU work while the app is not active |
| [0013](runtime-patches/0013-resolve-to-texture.patch) | `gpu.xenos.resolve_to_texture` |

### HDR lighting resolves

Crysis 3 copies its HDR lighting buffers to textures using an integer destination format with an exponent bias, then samples them as integers. ReXGlue 0.13.1 wrote those copies as clamped fractions, which saturated every lit pixel and left gameplay washed out to near white while menus looked correct. Patch 0008 moves the destination's component width into the bias so the stored integers match what the game reads.

### Resolve to texture

Each render-target copy in the stock runtime costs three full-size compute passes: render target to the emulated EDRAM, EDRAM to guest memory, and guest memory to a host texture. Patch 0013 draws the source render target into the destination texture in one pass when exactly one texture is made from the destination and the CPU does not read it. Copies the CPU reads keep the original path. Old and new paths were compared in the same scene on macOS and matched within the noise of the rain animation.

### Background and foreground

iOS rejects GPU work from an app that is not in the foreground, and the Vulkan device is then lost. The app sets a flag when it resigns active, and patch 0012 makes the runtime stop submitting and presenting until the app is active again.

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a small ring buffer. A separate thread asks ReXGlue for 256 samples every 5.33 ms, matching the Xbox audio frame interval. The device callback only copies available samples and pads a short read with silence. The unpaced driver repeated 418 of 534 non-silent blocks in a startup capture; the paced one repeated none of 509.

### Compatibility baseline

The published XeniOS report lists the game as **Loads** with **Poor** performance on iPad Pro M5, and a desktop Xenia report documents its graphics issues. Both are useful references for the original game's rendering behavior: [XeniOS compatibility report](https://github.com/xenios-jp/xenios.jp/blob/main/COMPATIBILITY.md#loads) · [desktop Xenia report](https://github.com/xenia-project/game-compatibility/issues/571).

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [crysis3_manifest.toml](crysis3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled game code alone |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, guest hooks |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Crysis 3 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

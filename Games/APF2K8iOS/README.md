<div align="center">

# APF2K8iOS

**All-Pro Football 2K8 for Xbox 360, recompiled to native ARM64 and running on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-40--60%20FPS-yellowgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of All-Pro Football 2K8, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the title screen holds the game's 60 FPS and the attract-mode demo game runs at 40 to 55 FPS.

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
| Boot, title screen, profile prompt | Working on iPhone and macOS |
| Menus: Team Select, Team Create, All-Pro Player Select | Working on macOS, with 3D player models |
| Exhibition game: coin toss, kickoff, play calling, plays from scrimmage | Working on macOS at 60 FPS |
| Attract-mode demo game | Runs on an iPhone Duo at 40 to 55 FPS, see [Performance](#performance) |
| Playing a game on an iPhone Duo | Mostly playable, with hiccups |
| Profile and save data | The profile is created and found again on the next launch (macOS) |

Known issue: one guest thread keeps a CPU core 80 to 100% busy in menus and in the demo game, on both the Mac and the phone. The cause has not been diagnosed yet. It is the likely limit on the phone's frame rate in the demo game, because the GPU was idle about half the time.

The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[116 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the same driver as in [RivalsiOS](https://github.com/ibuhs/RivalsiOS), [CryiOS](https://github.com/ibuhs/CryiOS) and [cry2iOS](https://github.com/ibuhs/cry2iOS). The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `APF2K8_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested on the phone with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own All-Pro Football 2K8 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA release is a single disc.

| Field | Value |
| --- | --- |
| Title ID | `54540807` |
| Media ID | `7744078F` |
| Base executable version | `0.0.0.2` |
| Disc | 1 of 1 |
| Executable | `default.xex`, the only one on the disc |

[disc-manifest.json](disc-manifest.json) pins the executable's hash. `stage.py` refuses any other revision. Every address in [overrides.toml](overrides.toml) and [game_fixes.cpp](game_fixes.cpp) belongs to this revision only.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++ and the compiled game code.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/All-Pro Football 2K8.iso'
"$rexglue_sdk/bin/rexglue" codegen local/apf2k8_manifest.toml
```

`stage.py` verifies the disc revision and executable hash, then stages `default.xex`, the manifest, [overrides.toml](overrides.toml) and the macOS test host. Code generation writes 116 C++ files holding 40,693 functions in about 5 seconds.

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
  -DAPF2K8_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

The app's configure step also builds the recompiled game code from [ios-cpu](ios-cpu). A full build took about 7.5 minutes on an M5 Max.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) and [game_fixes.cpp](game_fixes.cpp) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
REX_METAL_OPTIONS=--shared_memory_zero_copy=false \
local/build-mac/apf2k8 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/All-Pro Football 2K8.iso' \
  --gpu.driver=metal --ui.fullscreen=false --hid.mnk_mode=true \
  --runtime.title_memory_mb=0
```

[Technical notes](#technical-notes) explains the last two settings. The iOS app sets both itself.

## Install and run

1. Sign `local/build-ios/apf2k8.app` with your development identity, or sideload it. The bundle ID is `org.apf2k8recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/All-Pro Football 2K8.iso` inside the app's container.
3. Launch **All-Pro Football 2K8** from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DAPF2K8_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The build measured here was signed with a wildcard development profile that does not grant it, and the game still ran. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile if your profile allows it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout.

**Menus.** At Team Select, push the left stick toward a team to take its side, then press **Menu** (Start) to begin the game. A on that screen does not start it.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off.

**Background shader compilation.** On, the default, new shaders compile in the background while the game plays; some draws still wait, and effects can briefly be missing or look wrong. Turning this switch off in the settings panel compiles each new shader before its first draw instead, which pauses that frame but draws it correctly. It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo with the direct Metal driver, in one session of 85 seconds with no input: the title screen, then the attract-mode demo game that starts when no button is pressed. iOS reported the thermal state as fair, then serious from about 55 seconds in.

| Measure | Title screen | Attract-mode demo game |
| --- | --- | --- |
| 300-frame windows | 4, all at 60.0 FPS | 8: one at 60.0, the others 40.3 to 55.4 FPS |
| GPU busy | 5–10% | 42–51% |
| Longest frame in a window | 20–21 ms | 21–37 ms in six windows; 117 ms and 181 ms in the two windows with shader compiles |

On macOS (M5 Max), the title, menus and an exhibition game hold 60.0 FPS with the GPU 2–31% busy.

The driver writes one line to `Documents/logs` for every 300 frames the game presents, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures above come from those lines.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 116 C++ files holding 40,693 functions from the verified executable. Two problems in the released code generator needed work in this repository.

**Short jump tables.** ReXGlue finds the size of a `switch` jump table from the first compare on the index register before the jump. In this game that compare is often an equality test for one case, such as `cmpwi r7,7` followed by `beq`, not the range check, so ReXGlue read 1 to 18 entries of tables that hold up to 80. The missing cases became traps. The first one stopped the game 0.4 seconds after launch. A check of all 1,356 `switch` statements against the space their tables occupy found 23 short ones. [overrides.toml](overrides.toml) declares each of those tables with its full list of targets, read from the loaded executable. The table ends where instruction words begin.

**Entry point name.** The word just before the entry point, `0x84BE9D04`, is padding that the gap-fill pass turned into a one-instruction function. It falls through into the entry point and calls it by its address-based name, but the generator names the entry point `xstart`, so the link failed. [game_fixes.cpp](game_fixes.cpp) supplies the missing name as a forward to `xstart`.

### Runtime settings

**`--runtime.title_memory_mb=0`.** At startup the game allocates a 426 MiB block of physical memory, frees it, and then keeps a 418 MiB heap. The runtime's title memory budget (default 480 MiB, at most 512) then refused the stack of the next thread the game created, and the game crashed reading through the missing thread. Setting the budget to 0 removes the cap. The phone session measured here ran with the cap removed and without the increased memory limit entitlement.

**`--shared_memory_zero_copy=false`** (a renderer option, passed in `REX_METAL_OPTIONS`). By default the Metal driver lets the GPU read guest memory directly. The GPU then reads a draw's vertex data when it executes, which is after the game has been told the draw is done. The game reuses its dynamic vertex buffers at that point, so for single frames the score bar text dropped out or was half drawn and stray decals flashed under the players where their shadows belong. With the option off, the driver copies the pages the game changed when the frame is submitted. In 12 seconds of the same kickoff on macOS, the score bar blinked 8 times with the default and 0 times with the option off, which matches the Vulkan driver.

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

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a small ring buffer. A separate thread asks ReXGlue for 256 samples every 5.33 ms, matching the Xbox audio frame interval, and the device callback only copies available samples.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [apf2k8_manifest.toml](apf2k8_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [overrides.toml](overrides.toml) | Full contents of the 23 jump tables the generator read short |
| [game_fixes.cpp](game_fixes.cpp) | Entry point name fix |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled main executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, guest hooks |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

All-Pro Football 2K8 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

<div align="center">

# FStreet3iOS

**FIFA Street 3 for Xbox 360, recompiled to native ARM64 and running on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-56--60%20FPS%20in%20matches-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of FIFA Street 3, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo it plays matches at 56–60 FPS outside shader compiles, with the phone at thermal state 2.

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
| Boot, logos, title screen | Working |
| Game profile: create, enable autosave | Working; the profile is written to the app's storage |
| Main menu, Play Now: team select, line-ups, match settings | Working |
| Match | About three and a half minutes of a match played on the iPhone Duo; on macOS about a minute and a half of a Brazil–England match in the Samba arena |
| Frame rate | 56–60 FPS in matches on an iPhone Duo outside shader compiles; 60 FPS on the title screen. See [Performance](#performance) |

### Known issues

- In the phone session the match ran at 59.2–59.8 FPS for its first minute, then at 56.4–58.9 FPS (each apart from one window with shader compiles), while the GPU's busy share rose from 42–47% to as much as 66%. The phone was at thermal state 2 throughout. The cause has not been diagnosed.
- Two game threads and the render thread each keep a processor core about 70–85% busy during a match.
- A match to the final whistle has not been confirmed. FIFA Street Challenge, Head to Head, Playground Picks, Practice Mode and My FIFA Street have not been tried. Xbox LIVE features are not available.
- A second launch on the phone (with saved shaders), and loading a saved profile, have not been tested.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[93 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the same driver as in [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CryiOS](https://github.com/ibuhs/CryiOS). The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `FSTREET3_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tried with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own FIFA Street 3 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA release (English, French, German, Spanish, Italian) is a single disc with one executable.

| Field | Value |
| --- | --- |
| Title ID | `4541083B` |
| Media ID | `7E7B76ED` |
| Executable version | `0.0.0.1` |
| Disc | 1 of 1 |
| Executables | `default.xex` |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision. Every address in the manifest belongs to this revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++ and the compiled game code.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/FIFA Street 3.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen fstreet3_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages only that file with the manifest. Code generation writes 93 C++ files in about 4 seconds.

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
  -DFSTREET3_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/fstreet3 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/FIFA Street 3.iso' \
  --gpu.driver=metal --ui.fullscreen=false --hid.mnk_mode=true
```

## Install and run

1. Sign `local/build-ios/fstreet3.app` with your development identity, or sideload it. The bundle ID is `org.fstreet3recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/FIFA Street 3.iso` inside the app's container.
3. Launch **FIFA Street 3** from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DFSTREET3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The game ran on the iPhone Duo without it. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile if your profile grants it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. In a match, A passes, X lobs, B shoots and RT sprints. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A physical controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off.

**Background shader compilation.** On, the default, new shaders compile in the background while the game plays; some draws still wait, and effects can briefly be missing or look wrong. Turning this switch off in the settings panel compiles each new shader before its first draw instead, which pauses that frame but draws it correctly. It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo with the direct Metal driver, on the app's first launch with no saved shaders: one session of about five and a half minutes covering the title screen, the front-end screens, a match load and about three and a half minutes of match gameplay. The phone was at thermal state 2 for the whole session. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 5-second window at 60 FPS; the figures come from those lines.

| Stretch | Windows | Result |
| --- | --- | --- |
| Match gameplay | 41 | 12 at 59.0–59.8 FPS, 15 at 58.0–58.9, 12 at 56.0–57.9, and 2 at 53.9 and 55.7 FPS, both with shader compiles. Mean 58.2 FPS. The longest frame in a window was 25–46 ms, apart from three windows with frames of 67, 86 and 249 ms. The GPU was 42–66% busy |
| Match load | 3 | 50.4–57.7 FPS, with single frames of up to 868 ms while 99 shaders compiled for the first time |
| Title screen and front end | 14 | 10 at 60.0 FPS with the GPU 14–18% busy; 2 at 30.0 FPS with the GPU 6% busy, and the 2 windows either side of them at 37.0 and 53.1 FPS |
| Start-up | 1 | 33.7 FPS while the first 14 shaders compiled |

The game reported gaps in its audio streams only in the first five seconds after start. The audio driver reported no short output callbacks.

On macOS the title screen ran at 60 FPS with the GPU 4–7% busy. In the match, after it loaded, 14 consecutive windows were at 58.6–60.0 FPS with no frame over 50 ms and the GPU 14–23% busy. That run started with no saved shaders.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 93 C++ files holding 23,358 functions from `default.xex`. The code generator reported no unresolved branches, and the game needed no function declarations or hooks.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### setjmp and longjmp

The game's C runtime contains `setjmp` (`0x82580FD0`), which stores `r13`–`r31` from offset 152 of its buffer and the vector registers from offset 320, and `longjmp` (`0x82580CB0`), which restores the same layout. Translated as ordinary functions, a `longjmp` cannot unwind the host stack. The [manifest](fstreet3_manifest.toml) names both, so the code generator emits ReXGlue's own implementations in their place. They were added before the first run.

### Shader compilation

The renderer compiles shaders in the background and, while a draw's pixel shader is still building, can draw it through a vertex-only stand-in that writes no colour. The first macOS run, with no saved shaders, used that stand-in nine times, six of them after the match was started. The match screenshots from that run showed no wrongly coloured objects, so the renderer's defaults are kept. Compiled shaders are saved and reloaded on later launches.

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

The patches are shared with the other ports they were written for. Patches 0007 to 0016 affect the Vulkan fallback driver only.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [fstreet3_manifest.toml](fstreet3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled game code |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, guest hooks |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

FIFA Street 3 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

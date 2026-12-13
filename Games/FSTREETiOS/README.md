<div align="center">

# FSTREETiOS

**FIFA Street (2012) for Xbox 360, recompiled to native ARM64 and running on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-60%20FPS%20in%20matches-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of FIFA Street (2012), built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo it plays 5-a-side matches at 60 FPS, the game's cap.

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
| Boot, logos, title screen, autosave notice, main menu | Working |
| Hit the Streets: match type, side and team select, match setup | Working, including the menu video previews |
| 5-a-side match | Played on the iPhone Duo; on macOS played through the first half to the half-time screen |
| Crowd | Correct, see [Shader compilation](#shader-compilation) |
| Frame rate | 60 FPS, the game's cap, in matches on an iPhone Duo; menus run at the game's 30 FPS menu cap. See [Performance](#performance) |

### Known issues

- A full match to the final whistle has not been played. World Tour, Panna Rules, Futsal, Last Man Standing, Custom Match, My Squad and the Practice Arena have not been tried.
- Xbox LIVE features are not available; the game shows "Not connected to EA servers".
- The game's render and main threads each keep a processor core about 95% busy, even on the title screen. This has not cost frame rate in the sessions measured, but it adds heat over a long session.
- The touch layout is the generic one shared by these ports and has not been tuned for this game.

## How it works

```mermaid
flowchart LR
    A[default.xex + 2 DLLs<br/>PowerPC] -->|ReXGlue codegen| B[413 C++ files]
    B -->|clang, ARM64| C[Native game code<br/>app + 2 libraries]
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

When the driver is bundled the app uses it. Without it, or with `FIFASTREET_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has been tried only on macOS, where it reached a match.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own FIFA Street disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA and Europe release (English, French, German, Spanish, Italian) is a single disc.

| Field | Value |
| --- | --- |
| Title ID | `4541097B` |
| Media ID | `78AA9072` |
| Base executable version | `0.0.0.3` |
| Disc | 1 of 1 |
| Executables | `default.xex`, `fifadllzf.xex.dll`, `footballcompengzf.xex.dll` |

[disc-manifest.json](disc-manifest.json) pins the hash of each of the three executables. `stage.py` refuses any other revision. Every address in the manifests belongs to this revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executables, the generated C++ and the compiled game code.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/FIFA Street.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen fifastreet_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the three executable hashes, then stages only those three files with the manifest and its override file. Code generation writes 413 C++ files in about 15 seconds.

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
  -DFIFASTREET_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

This builds the launcher into the app and each of the two game DLLs into its own library in the bundle's `Frameworks` folder.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
REX_METAL_OPTIONS=--async_shader_compilation=false \
local/build-mac/fifastreet --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/FIFA Street.iso' \
  --gpu.driver=metal --ui.fullscreen=false --hid.mnk_mode=true
```

## Install and run

1. Sign `local/build-ios/fifastreet.app` with your development identity, or sideload it. The bundle ID is `org.fifastreetrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/FIFA Street.iso` inside the app's container.
3. Launch **FIFA Street** from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DFIFASTREET_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The game ran on the iPhone Duo without it. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile if your profile grants it.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. FIFA Street's tricks use the right stick. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A physical controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off.

**Background shader compilation.** Off, the default, each new shader is compiled before its first draw, which pauses that frame. Turning this switch on in the settings panel compiles new shaders in the background, which can reduce pauses but can also draw the crowd in the wrong colour, see [Shader compilation](#shader-compilation). It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo with the direct Metal driver, on the app's first launch with no saved shaders: one session of about five and a half minutes covering the title screen, the menus, a match load and about one and a half minutes of a 5-a-side match with menus in between. The phone went from thermal state 0 on the title screen to 1 in the menus and 2 for the last minute and a half. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 5-second window at 60 FPS; the figures come from those lines.

| Stretch | Windows | Result |
| --- | --- | --- |
| Match gameplay | 16 | 15 at 60.0 FPS and one at 58.3 FPS. The longest frame was 20–26 ms apart from one of 169 ms. The GPU was 38–43% busy |
| Match load | 5 | 44.5–58.5 FPS, with single frames of 97–583 ms while shaders compiled for the first time |
| Menus shown during the match | 13 | 29.9–36.1 FPS, at the game's menu cap |
| Title screen | 8 | 7 at 59.4–60.0 FPS, one at 57.6 FPS with a 104 ms frame; the GPU 3–8% busy |
| Front-end menus and their loading | 4 | 2 at 30.0 FPS, 2 at 28.6–35.9 FPS while loading with frames of 331–433 ms |
| Transitions | 2 | 48.9 and 37.5 FPS |

Gameplay held 60 FPS at thermal state 2. The game reported short gaps in its audio streams only on the title screen.

On macOS the title screen ran at 60 FPS with the GPU 1–3% busy and the main menu at 30 FPS. In a 5-a-side match, played through the first half, most windows were at 59.8–60.0 FPS with the GPU 11–24% busy; the first session, with no saved shaders, also had windows at 48.5–58.8 FPS.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 413 C++ files holding 109,239 functions from the three verified executables. `default.xex` is only a small launcher; the game itself is in `fifadllzf.xex.dll`.

| Executable | Loaded at | Functions |
| --- | --- | --- |
| `default.xex` | `0x82000000` | 4,866 |
| `fifadllzf.xex.dll` | `0x82300000` | 102,400 |
| `dlc/dlc_footballcompeng/dlc/footballcompeng/footballcompengzf.xex.dll` | `0x88000000` | 1,973 |

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### The launcher's function table

ReXGlue places each executable's table of native function addresses directly after its image. `default.xex` ends at `0x821C0000` and its table would have reached `0x82412E90`, over the game DLL's image at `0x82300000`. With that layout the launcher could not load the DLL ("XEX image range 82300000-83EC0000 is in use") and showed the game's disc error. The [manifest](fifastreet_manifest.toml) moves the launcher's table to `0x87000000`, after the DLL's own table and below the competition DLL.

### Two shared code blocks

Two places in `fifadllzf.xex.dll` jump into code the compiler shared between functions. `sub_826D3620` is `mr r3, r4; b 0x826D3878`, a jump over other functions into a tail that reads only `r3`. `sub_82EB0848` jumps to `0x82EB07E0`, a block that `sub_82EB06E0` also reaches only through an unconditional jump at the end of its switch, and that reads `r3` to `r5`. The code generator had left those branches unresolved, which would have stopped the game with a fatal error. [overrides_fifa.toml](overrides_fifa.toml) declares both blocks as functions of their own, so the jumps become tail calls.

### Shader compilation

By default the renderer compiles shaders in the background and, while a draw's pixel shader is still building, draws it through a vertex-only stand-in that writes no colour. On macOS, with no saved shaders, the crowd in the first match appeared as solid magenta figures and stayed that way for the whole match; the log showed 8–11 stand-in draws. Turning off draw skipping or the vertex shader interpreter did not change it. With the shaders already saved, or with background compilation turned off, the crowd was drawn correctly, and the stand-in was never used. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` for the renderer ([renderer_options.h](renderer_options.h)), so each new shader is compiled when it is first needed. On macOS that run was also free of the long frames the background mode showed while loading the match (the longest frame 83 ms against 2.3 s). On the phone the first match load had single frames of up to 583 ms. Compiled shaders are saved and reloaded on later launches.

XeniOS answers occlusion queries in `fast` mode on iOS. The Mac build was run with that setting in a match and showed neither flicker nor missing objects, so it is left at the default.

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
| [fifastreet_manifest.toml](fifastreet_manifest.toml), [overrides_fifa.toml](overrides_fifa.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest, function declarations for the game DLL, and pinned disc hashes |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled launcher |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, guest hooks, and the two game DLL libraries |
| [mac-app/](mac-app) | Windowed macOS host for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

FIFA Street is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

<div align="center">

# BadCompanyiOS

**Battlefield: Bad Company for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Battlefield: Bad Company, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo the menus and the first mission run at the game's 30 FPS cap.

The shaders for the whole campaign can be generated from the game's own files instead of being recorded by playing it, so a mission does not pause to compile them the first time you see it. See [Shader compilation](#shader-compilation).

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
| Boot, logos, title screen, menus | Working on macOS and on an iPhone Duo |
| Campaign | First mission played on the iPhone Duo; on macOS its tutorial (barrels, wall breach, repair tool, driving) was played through |
| Checkpoints | Resumed in a later launch on macOS |
| Frame rate | 30 FPS, the game's cap, in 66 of 78 windows of a 13-minute session in the first mission on the iPhone Duo, mean 29.8; see [Performance](#performance) |
| Shaders | Compiled before first use, and the whole campaign's built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- An earlier build ran out of memory on the iPhone Duo and closed in the first mission, three minutes after its first launch had built the whole campaign's shaders. The driver now frees that memory before the game starts, see [Memory on the first launch](#memory-on-the-first-launch). The fix has been tested on macOS.
- The first launch with the campaign's shaders took 109 seconds on the iPhone Duo before the game started.
- Missions after the first and multiplayer have not been tried.
- The touch layout is the generic one shared by these ports and has not been tuned for this game. A controller is the better choice.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[182 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [Battle4iOS](https://github.com/ibuhs/Battle4iOS), which can build every stored pipeline before the game starts, with two [patches](metal-driver/patches) to the renderer for a store as large as this one. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `BFBC_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Battlefield: Bad Company disc image in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | Battlefield: Bad Company, Gold Edition, USA (English, French) |
| Title ID | `454107F9` |
| Media ID | `75F7BA6A` |
| Executable version | `0.0.0.8` |
| Executables | `default.xex` only |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Battlefield Bad Company.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen bfbc_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 182 C++ files.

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

The driver compiles the XeniOS graphics sources against the stand-in headers in [metal-driver/shim](metal-driver/shim) and links XeniOS's own static libraries. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. This project was built against XeniOS commit `0761cac`. The [patches](metal-driver/patches) are applied to copies of two source files; the XeniOS checkout is not changed.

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
  -DBFBC_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch. To make a store for the whole campaign:

1. Play the menus and the first mission on the macOS build below. It records what it uses in `~/Library/Caches/rexgpu-xenos-metal/shaders/shareable`. Copy `454107F9.xsh` and `454107F9.metal.xpso` from there to a folder such as `local/recorded`.
2. Generate the rest from the disc, which takes about 15 seconds:

```sh
python3 tools/generate_shader_store.py '/path/to/Battlefield Bad Company.iso' \
  local/recorded local/shader-store --xxhash /path/to/XeniOS/third_party/xxhash
```

The store is optional; without it each shader is compiled the first time it is drawn. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app), [game_fixes.cpp](game_fixes.cpp) and [renderer_options.h](renderer_options.h) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/bfbc --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Battlefield Bad Company.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true
```

**Scripted gamepad.** With `BFBC_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-up+a 0.2`, `hold rt` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). `look-right*0.4 0.1` moves a stick part of the way, and `shot <file.png>` saves the game's picture. It drives the game without keyboard focus.

## Install and run

1. Sign `local/build-ios/bfbc.app` with your development identity, or sideload it. The bundle ID is `org.bfbcrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Battlefield Bad Company.iso` inside the app's container.
3. Launch **Battlefield Bad Company** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen, which takes a few minutes with a store for the whole campaign; the phone stays awake meanwhile.

Cutscenes are skipped with Start (Menu), then Back (View).

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DBFBC_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, so the figures below are without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

| Measure | Session 1 | Session 2 |
| --- | --- | --- |
| Shader store | recorded on macOS: 1,389 shaders, 2,401 pipelines | generated for the campaign: 6,160 shaders, 11,933 pipelines |
| Building it at the first launch | 26.9 s | 108.8 s |
| Menus and mission load | 24 windows at 29.9–30.2 FPS, longest frame 70 ms | 10 windows at 29.6–30.0 FPS, longest frame 119 ms |
| First mission | 78 windows, 13 minutes: 66 at 29.9–30.0 FPS, 12 at 26.8–29.6; mean 29.8 | 7 windows, about a minute: all at 30.0 FPS |
| Longest frame in the mission | 625 ms | 46 ms |
| GPU in the mission | 7–54% busy | 26–49% busy |
| Thermal state | 1, then 2 for the last 7 minutes | 1, then 2 |

Each slow window in session 1 held one to four single pauses, and the session recorded 211 pipelines the store did not have. Session 2 used the generated store. It asked for 30 new pipelines and no draw waited for one. It ended when the app ran out of memory, which is the problem described in [Memory on the first launch](#memory-on-the-first-launch).

**macOS.** On an Apple M5 Max, with other games running on the same Mac: 29.8–30.0 FPS in the first mission with the generated store. A second launch prepared the whole store in 0.5–2.6 s.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 182 C++ files holding 54,237 functions from the verified `default.xex`. The [manifest](bfbc_manifest.toml) maps the C runtime's `setjmp` (`0x8290D040`) and `longjmp` (`0x8290D310`) so that ReXGlue emits real non-local jumps. Both were found before the first run by their register save and restore (`std r13,152(r3)`, `ld r13,152(r7)`).

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### Waiting threads

Two of the game's threads each used up to a whole core while they waited. [game_fixes.cpp](game_fixes.cpp) wraps the two functions their loops call, so the thread yields during the first millisecond of a wait and then sleeps 0.1 ms per turn.

- **The GPU wait.** The Xbox Direct3D library pauses with `db16cyc` instructions between checks (`sub_8216DFF8`). That pause translates to nothing, so the render job spun while the command ring paced its frames.
- **The job wait.** A Frostbite thread that waits for a job runs other queued jobs meanwhile (`sub_826A58D0`). With none queued, the loop asked again at once, so the main thread spun until the render job was done.

Measured on macOS, the render job's thread went from up to 96% of a core to 12–22% in the first mission, and the main thread from up to 90% to 28–38%, at the same frame rate.

### Shader compilation

XeniOS compiles new shaders on background threads by default and meanwhile skips the draw or draws without the pixel shader, which shows as black flashes or wrong colours the first time something appears. With the **Background shader compilation** switch off, as it is by default, the app sets `--async_shader_compilation=false` ([renderer_options.h](renderer_options.h)), so each new shader is compiled before its first draw instead. It also sets `--metal_prebuild_stored_pipelines=true`, with which the [driver](metal-driver/metal_driver.mm) builds every stored pipeline before the game starts, behind the **Preparing shaders** screen.

That moves the cost of every *recorded* shader to the launch. An unrecorded one still paused the game, for up to 0.6 s in session 1 above. [tools/generate_shader_store.py](tools/generate_shader_store.py) therefore generates the records for missions nobody has played:

- **What the disc lists.** Every level archive holds a `Dx9ShaderDatabase` with all its vertex and pixel shaders, the vertex declaration of each vertex shader, the materials with their textures, and 6,769–8,231 permutations that say which go together.
- **Vertex shaders.** Direct3D rewrites the vertex fetches of a shader for its declaration before the GPU sees it, so the code on the disc is not the code the renderer hashes. The tool repeats that: formats, swizzles, strides, the order of neighbouring fetches and their grouping into full and mini fetches. It matches 287 of the 291 vertex shaders recorded in the first mission byte for byte.
- **Render states.** Blending, depth and target formats are not in the database. The tool learns them, and how each texture format is decoded, from the recording of the first mission, and applies them to every permutation of the same kind.
- **Finite multiplies.** The renderer normally compiles a pipeline for the exact set of shader constants known to be finite. The generated records leave that open, which makes it build the general variant that fits every draw.

With every recorded first-mission pipeline removed as a test, 964 of the 982 that the mission asked for were covered by generated ones. The 18 others were compiled when they were drawn.

With synchronous compilation the renderer also waited for an exact variant when the general one was ready. [pipeline-cache.patch](metal-driver/patches/pipeline-cache.patch) draws with the general variant and builds the exact one in the background.

The stored cache grows as the game is played. [shader_store_seed.h](ios-app/shader_store_seed.h) adds the shaders and pipelines bundled in the app to the cache on each launch, keeping what the device recorded itself, and [tools/merge_shader_store.py](tools/merge_shader_store.py) merges recordings from several devices into one store.

### Memory on the first launch

Building 11,900 pipelines in one session left their compiled code and 1.1 GB of intermediate shader code (SPIR-V) in the app's memory. Later launches do not have this problem, because they load the pipelines from Metal's binary archives, which are mapped from files. The first launch did, and on the phone it ran out of memory in the first mission.

The patched driver builds in batches of 2,000, saves each batch to the archive and releases it, frees the SPIR-V, and then loads everything back from the files before the game starts. [archive-saved-in-parts.patch](metal-driver/patches/archive-saved-in-parts.patch) keeps each save small as well. Measured on macOS from an empty cache, the app used 2.0 GB at the title screen about a minute after the build, against 3.1–3.3 GB without the batches, and 3.1 GB in the first mission of the same session.

The driver logs its memory use every 300 frames, and on iOS also how much the system still allows.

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
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, shader store generation and merging |
| [bfbc_manifest.toml](bfbc_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp) | The two wait hooks, shared by both hosts |
| [renderer_options.h](renderer_options.h) | Renderer options, shared by both hosts |
| [templates/](templates) | Code generation template |
| [ios-cpu/](ios-cpu) | Build of the recompiled executable |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, settings, audio driver, shader store seeding and sharing |
| [mac-app/](mac-app) | Windowed macOS host for testing, with the scripted gamepad |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer, with its patches |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Battlefield: Bad Company is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

<div align="center">

# FightNight3iOS

**Fight Night Round 3 for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/iPhone%20Duo-30%20FPS%20in%20fights-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

This is an experimental static recompilation of the Xbox 360 release of Fight Night Round 3, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. On an iPhone Duo fights hold the game's 30 FPS cap.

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
| Boot, intro movies, title screen, profiles, menus | Working on macOS and on an iPhone Duo |
| Fights | Played on the iPhone Duo. On macOS: **Play Now**, **ESPN Classic** (Ali vs Frazier in a full arena) and **Hard Hits**, in the Warehouse, the Windy City Boxing Gym, the Aragon Ballroom and the arena, with corner scenes, knockdowns and results |
| Career | On macOS: a new career, a signed contract, training, a four-round fight to the judges' scores, and the career resumed after a relaunch |
| Create Champ, training games | On macOS: a boxer created and saved; Combo Dummy, Heavy Bag and Weightlifting |
| Frame rate | 30 FPS, the game's cap, in all 17 gameplay windows on the iPhone Duo; see [Performance](#performance) |
| Shaders | Compiled before first use, and every stored pipeline built behind a progress screen at launch, see [Shader compilation](#shader-compilation) |

### Known issues

- A shader the bundled store does not hold is compiled the first time it is drawn, which pauses that frame. Each one pauses only once on a device. The venues that are locked at the start of the game are not recorded.
- After a training game in Career, the question whether to overwrite the saved profile shows its two buttons as **N** and **Y** only. **N** is selected; choose **Y** to save. The cause has not been diagnosed.
- Sparring, the locked venues and the Xbox Live modes have not been tried.

## How it works

```mermaid
flowchart LR
    A[default.xex<br/>PowerPC] -->|ReXGlue codegen| B[112 C++ files]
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

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the driver from [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CODMW3iOS](https://github.com/ibuhs/CODMW3iOS), with one addition: it can build every stored pipeline before the game starts. The driver needs iOS 26.

When the driver is bundled the app uses it. Without it, or with `FIGHTNIGHT3_GPU=vulkan` in the environment, the app falls back to ReXGlue's Vulkan driver on MoltenVK. That path has not been tested with this game.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release, which the runtime links
- A [XeniOS](https://github.com/xenios-jp/XeniOS) checkout built for iOS, for the Metal driver
- Your own Fight Night Round 3 disc image in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | Fight Night Round 3, USA |
| Title ID | `454107DE` |
| Media ID | `022202E5` |
| Executable version | `0.0.0.2` |
| Executables | `default.xex` only |

[disc-manifest.json](disc-manifest.json) pins the hash of `default.xex`. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which git ignores. Keep it private: it holds the original executable, the generated C++, the compiled game code and any recorded shaders.

### 1. Translate the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Fight Night Round 3.iso'
cd local && "$rexglue_sdk/bin/rexglue" codegen fightnight3_manifest.toml && cd ..
```

`stage.py` verifies the disc revision and the executable's hash, then stages it. Code generation writes 112 C++ files.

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
  -DFIGHTNIGHT3_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

**Shader store.** Any `*.xsh` and `*.xpso` files in `local/shader-store` are copied into the app, and the app adds them to its shader cache at launch, see [Shader compilation](#shader-compilation). The folder is optional. Its files hold the game's own shader code, so they stay private like the rest of `local/`.

### Windowed macOS build for testing

`stage.py` also copies [mac-app](mac-app), [game_fixes.cpp](game_fixes.cpp) and [renderer_options.h](renderer_options.h) into `local/`, which makes `local/` a buildable source tree for the same translated code. It is the quickest way to check a change before touching a phone. For Metal on the Mac, build XeniOS for macOS, run `metal-driver/build-mac.sh` with the same variables as above, and copy `local/xenios-gpu/librexgpu-xenos-metal.dylib` next to the executable. The SDK's build step does not copy it.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 10
local/build-mac/fightnight3 --app.root="$PWD/local/mac-run" \
  --title.game_root='/path/to/Fight Night Round 3.iso' \
  --gpu.driver=metal --apu.mute=true --ui.fullscreen=false \
  --hid.shared_pads=true --kernel.headless=true
```

**Scripted gamepad.** With `FIGHTNIGHT3_INPUT=/path/to/input.txt` in the environment, the macOS build attaches a virtual gamepad and plays that file whenever it appears, then deletes it: one command per line, such as `a 0.1`, `stick-up+a 0.2`, `hold rt` or `wait 2` ([mac-app/input_script.cpp](mac-app/input_script.cpp)). It drives the game without keyboard focus.

## Install and run

1. Sign `local/build-ios/fightnight3.app` with your development identity, or sideload it. The bundle ID is `org.fightnight3recomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Fight Night Round 3.iso` inside the app's container.
3. Launch **Fight Night Round 3** from the home screen. The first launch builds the stored shaders behind a **Preparing shaders** screen.

The game keeps boxers, settings and the career in a profile, which it offers to create at the title screen. Xbox Live features are not available.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets` before configuring, or pass `-DFIGHTNIGHT3_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. The test builds were signed with a wildcard development profile that does not grant it, and the game ran without it.

**System dialogs.** The app runs the runtime with `--kernel.headless=true`, so Xbox system dialogs (keyboard, message boxes) return their default answer instead of waiting on a window that touch and gamepad input cannot reach.

## Controls, HUD and settings

### Throwing punches

Two things in the game itself can leave you with a boxer who does not punch:

- **The controller starts between the corners.** In **Play Now** and **Hard Hits**, the **Select Corner** screen shows the controller in the middle. Press left or right to move it to a corner before you press A. Otherwise the computer plays both boxers. During a fight, **Select Controller** in the pause menu does the same.
- **The default layout has no punch buttons.** Config 1 throws punches only with right-stick flicks: up for a jab, up and to the right for a cross. On touch, choose **Config 3** on the corner screen, in the pause menu or under **Options > Controller**:

| Control | Config 3 |
| --- | --- |
| X, Y | Left straight, right straight |
| A, B | Left hook, right hook |
| RB | Signature punch |
| RT | Block |
| LT | Lean, body punch |
| LB | Switch stance |
| D-pad | Taunt, clinch, illegal blow |
| Right stick | Punches, as in Config 1 |

### Overlay and settings

**Touch controls.** The landscape overlay provides two analog sticks, a D-pad, ABXY, both bumpers and triggers, stick clicks, View and Menu. Tap **Layout** to drag individual controls, then **Done** to play. Positions are saved, and **Reset** restores the default layout. A connected controller hides the touch controls.

**Fit and Fill.** The switch keeps the original aspect ratio (**Fit**) or stretches the image to the full display (**Fill**).

**Performance HUD.** The panel shows FPS, the app's CPU share, GPU use, memory footprint and the iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum). The gear button opens the settings panel, where the HUD can be turned off. The FPS figure covers half a second, so a single long frame shows as a brief drop to a few FPS.

**Recorded Shaders.** The settings panel shows how many shaders and pipelines the phone has recorded. **Share** sends a copy through the iOS share sheet (AirDrop, Messages, Mail, Files). **Import** takes store files someone else shared and adds what is new the next time the game starts, behind the **Preparing shaders** screen. Files recorded for another game or by another version of the app are refused.

**Background shader compilation.** This switch in the settings panel decides what happens to a shader the bundled store does not hold. Off, the default, compiles it before its first draw, which pauses that frame. On compiles it in the background, which can reduce pauses in new areas, though some draws still wait and effects can briefly be missing or look wrong. It takes effect after the game is fully closed and opened again. The stored shaders are built at launch either way.

## Performance

Measured on an iPhone Duo with the direct Metal driver. The driver writes one line to `Documents/logs` for every 300 frames the game presents, which is a 10-second window at 30 FPS and a 5-second window at 60 FPS, with the frame rate, the longest frame, the share of time the GPU was busy, the busiest threads and the phone's thermal state. The figures below come from those lines.

Two sessions: the first launch after a clean install, 3.3 minutes, with the phone at thermal state 1 and then 2, and a second launch, 1.8 minutes, at thermal state 2 and then 1. The app carried a store of 167 shaders and 348 pipelines recorded on macOS.

| Measure | First launch | Second launch |
| --- | --- | --- |
| Windows | 26 | 14 |
| Gameplay | 10 windows at 29.9–30.0 FPS, one frame of 84 ms, otherwise at most 40 ms | 7 windows at 30.0 FPS, longest frame 39 ms |
| Start-up and title | 4 windows at 55.8–60.0 FPS | 2 windows at 56.1 and 59.8 FPS |
| Menus | 5 windows at 52.0–55.4 FPS | 4 windows at 54.4–55.0 FPS |
| Loading, and changes between 60 and 30 FPS | 5 windows at 35.0–49.6 FPS, longest frame 568 ms | 1 window at 40.8 FPS, longest frame 53 ms |
| Scenes above 30 FPS between gameplay windows | 2 windows at 48.0 and 51.5 FPS, GPU 69–74% busy | None |
| GPU in gameplay | 27–42% busy | 27–42% busy |
| Main thread in gameplay | 20–29% of a core | 25–30% of a core |

The two sessions recorded 1 shader and 6 pipelines that the store did not hold. With later macOS recordings added, the store now holds 168 shaders and 356 pipelines.

**Menus.** Those sessions ran a build in which the frame's own work was added to a fixed wait for the controller thread. The wait now includes that work, see [Waiting for the controller](#waiting-for-the-controller). With that change the menus ran at up to 59.4 FPS on a Mac that was busy with other builds.

**Launch.** On the first launch after a clean install, the app copied its store into the cache in 2 ms and built it in 1.8 s. The second launch built 354 pipelines in 70 ms.

**macOS.** On an Apple M5 Max, fights ran at 30.0 FPS with the GPU 9–15% busy and the menus at 60.0 FPS when nothing else was running. The longest session, about 40 minutes with a full career fight, a full Hard Hits bout and three training games, ended without a crash.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generated 112 C++ files holding 30,541 functions from the verified `default.xex`. The [manifest](fightnight3_manifest.toml) names the C library's `setjmp` and `longjmp`, lists a row of small C++ thunks that code generation had merged into one function, and places three hooks inside the audio code.

The local [registration template](templates/codegen/register_cpp.inja) walks the existing function mapping table instead of emitting one call per function, which keeps that unit quick to compile.

### A buffer marked after it was handed over

The audio output thread has two buffers and marks each as mixed, submitted or free. It hands a buffer to XAudio and then marks it submitted; XAudio's callback, on another thread, marks it free. When XAudio has run out of sound it can play the buffer and call back before the first mark is stored, and the late mark then hides that the buffer is free. The thread waits for a buffer it already has, sound stops, and anything that waits for a sound to end never finishes: the loading screen of a training game stayed up for good.

Two hooks in [game_fixes.cpp](game_fixes.cpp) store the mark before the hand-over and skip the late one. With a 15 ms pause forced between the two steps, sound stopped within 500 buffers in the original order and was still running after 5,000 in the new one.

### A sound one frame short

The audio mixer polls a sound's XMA decoder until enough samples are there. The runtime's decoder keeps the tail of each 512-sample frame for the next one, so when a sound's data is used up its last frame never appears, and the mixer thread polled at 95% of a core until the scene changed. A hook in the poll loop runs the decoder once more and, if nothing comes, supplies that frame as silence.

### An angle that is not a number

The loader for arena crowds sorts spectators by the direction they face and has room for 8 directions. It compares directions with `acos`, and some of the game's unit vectors are slightly too long, so two equal directions gave `acos(1.0000001)`, which is not a number. Every such spectator opened a new group, and the loader wrote past the end of its stack. Inputs within 0.00001 of the limit are now taken as the limit, and the loader finds exactly 8 groups.

### Waiting for the controller

Each main-loop frame waits for a thread that sleeps 16 ms and then reads the controllers. The frame's own work and the host's late wake-ups came on top of those 16 ms, which held the menus at 53 FPS. The sleep now ends 14 ms after the previous one ended, and the display's refresh sets the rate. The clock of a training game still runs at real speed: 30 seconds on screen took 30.4 seconds.

### Waiting for the GPU

The Xbox Direct3D library waits for the GPU in a loop with a pause that translates to nothing. [game_fixes.cpp](game_fixes.cpp) wraps the check (`sub_82383350`): the thread yields during the first millisecond of a wait and sleeps 0.1 ms per check after that.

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

The patches are shared with the other ports they were written for. 0008, 0009 and 0011 to 0016 affect the Vulkan fallback driver only. 0017 is for games with large add-on packages, which this one does not use.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging, shader store merging |
| [fightnight3_manifest.toml](fightnight3_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hash |
| [game_fixes.cpp](game_fixes.cpp) | The audio, crowd and wait hooks, shared by both hosts |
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

Fight Night and all related names, boxers and marks are the property of their respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

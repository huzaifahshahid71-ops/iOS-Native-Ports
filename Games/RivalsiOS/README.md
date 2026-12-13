<div align="center">

# RivalsiOS

**Need for Speed Rivals for Xbox 360, recompiled to native ARM64 and rendered with Metal on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026%2B-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/gameplay-~30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

RivalsiOS is an experimental static recompilation of the Xbox 360 release of Need for Speed Rivals, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer, packaged here as a ReXGlue graphics driver. The game boots, loads the open world and plays at about 30 FPS on an iPhone Duo.

This repository holds only the build recipe, the app shell, the Metal driver glue and the runtime patches. It contains no game code or assets. You need your own disc image and your own iOS signing.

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
| Boot, HD-content install, intro, menus | Working |
| Open world and events | Playable |
| Frame rate on an iPhone Duo | About 30 FPS, the game's own cap, with occasional dips |
| Graphics | Correct with the Metal driver |
| Audio | Working, paced RemoteIO driver |
| Touch controls and gamepads | Working |
| macOS windowed build | Working, used for testing |

### Known issues

- **Occasional frame drops.** Over an eleven-minute session, four ten-second windows averaged 22.7 to 26.5 FPS instead of 30. The cause is not yet diagnosed. The driver's log now records the longest frame, GPU load, shader compiles and heat for each window to narrow it down.
- **First-run shader stutter.** Shaders compile the first time they are needed and are cached for later launches. A **Building shaders** banner shows while a backlog exists.
- **The startup movie cannot be skipped.** The game ignores button presses during it.
- **The settings panel still drives the Vulkan driver's options.** With the Metal driver most graphics entries have no effect and the renderer runs on its defaults.
- **Fit and Fill on Metal is new** and has only been exercised on macOS.

## How it works

```mermaid
flowchart LR
    A[4 Xbox 360 executables<br/>PowerPC] -->|ReXGlue codegen| B[419 C++ files]
    B -->|clang, ARM64| C[Native game code]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Metal driver<br/>XeniOS renderer]
    E -->|Metal| F[iPhone GPU]
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Xbox 360 graphics commands and shaders are translated directly to Metal by the XeniOS renderer. There is no Vulkan or MoltenVK layer in between. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, audio and input. |

The app falls back to ReXGlue's Vulkan driver on MoltenVK when the Metal driver is not bundled, or when the environment variable `RIVALS_GPU=vulkan` is set.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- A [XeniOS](https://github.com/xenios-jp/XeniOS) source tree and a Release build of it for iOS. This project was built against commit `0761cac`.
- An iPhone on iOS 26 or later. The Metal driver is built for iOS 26.0; the app without it targets iOS 18.0.
- Your own Need for Speed Rivals disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

| Field | Value |
| --- | --- |
| Release | USA and Europe, multilingual |
| Title ID | `454109C6` |
| Media ID | `603CD4F9` |
| Executable version | `0.0.0.4` |

| Disc file | Role | Guest image base |
| --- | --- | --- |
| `default.xex` | Launcher | `0x82000000` |
| `race.splash.xex` | Splash screen module | `0x88000000` |
| `race.main.xex` | Race engine module | `0x88000000` |
| `engine.buildinfo.xex` | Build information module | `0x8B000000` |

[disc-manifest.json](disc-manifest.json) pins the hashes of the four executables and the size of the 1.59 GB HD-content package. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which is ignored by git. Keep it private: it holds the original executables, the generated C++ and the compiled game code.

### 1. Recompile the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/NFS Rivals.iso'
"$rexglue_sdk/bin/rexglue" codegen local/nfs_rivals_manifest.toml
```

`stage.py` verifies the disc and stages only the four executables. The code generator reserves a 4 GiB virtual address range while it analyzes the game. See the [ReXGlue CLI reference](https://docs.rexglue.com/reference/cli/).

### 2. Build the iOS runtime

The released ReXGlue libraries target macOS, so the runtime is built from source with the [runtime patches](runtime-patches) applied. The libraries land in `local/rexglue-source/out/ios-arm64`. `moltenvk_ios` is only needed for the Vulkan fallback driver; it is the path of `static/MoltenVK.xcframework/ios-arm64/libMoltenVK.a` in the [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release.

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

### 3. Build the Metal driver

The driver compiles the XeniOS graphics sources unmodified against the small stand-in headers in [metal-driver/shim](metal-driver/shim), and links XeniOS's own static libraries for presentation and shader conversion. Build XeniOS for iOS first, following its instructions, with Ninja in Release mode. The script reads the compile commands from that build tree and expects its libraries in `obj/iOS`.

```sh
XENIOS_SOURCE='/path/to/XeniOS' \
XENIOS_BUILD='/path/to/XeniOS/ios-release-build' \
REXGLUE_SDK="$rexglue_sdk" \
  metal-driver/build-ios.sh
```

The result is `local/xenios-gpu/ios/librexgpu-xenos-metal.dylib`.

### 4. Build the app

```sh
cmake -S . -B local/build-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=18.0 \
  -DCMAKE_BUILD_TYPE=Release -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -DREXGLUE_SDK="$rexglue_sdk" \
  -DREXGLUE_RUNTIME="$PWD/local/rexglue-source/out/ios-arm64" \
  -DREXGLUE_IOS_HEADERS="$PWD/local/rexglue-source/include" \
  -DSDL3_HEADERS="$PWD/local/rexglue-source/thirdparty/sdl3/include" \
  -DRIVALS_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

Leave out `RIVALS_METAL_DRIVER` to build the Vulkan-only app.

### macOS test build

The same game code runs in a window on an Apple Silicon Mac, which is much faster to iterate on than the phone. Build the patched runtime for macOS (the same source tree, configured without the iOS options), build XeniOS for macOS with Ninja, Release and `-DXENIA_ENABLE_LTO=OFF`, then:

```sh
XENIOS_SOURCE='/path/to/XeniOS' XENIOS_BUILD='/path/to/XeniOS/mac-build' \
REXGLUE_SDK="$rexglue_sdk" metal-driver/build-mac.sh
cmake -S . -B local/build-mac -G Ninja \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_BUILD_TYPE=Release \
  -DREXGLUE_RECOMP_OPTIMIZATION=O1 -DREXGLUE_SDK="$rexglue_sdk" \
  -DREXGLUE_RUNTIME="$PWD/local/rexglue-source/out/mac-arm64" \
  -DRIVALS_METAL_DRIVER="$PWD/local/xenios-gpu/librexgpu-xenos-metal.dylib"
cmake --build local/build-mac --parallel 8
RIVALS_WINDOW=1 local/build-mac/nfs_rivals \
  --app.root="$PWD/local/mac-run" --title.game_root='/path/to/NFS Rivals.iso'
```

`RIVALS_WINDOW=1` opens a window with keyboard controls: **Space** A, **Backspace** B, **L** X, **P** Y, **1** LB, **3** RB, **Q** LT, **E** RT, **Return** Start, **Tab** Back.

## Install and run

1. Sign `local/build-ios/nfs_rivals.app` with your development identity, or sideload it. The bundle ID is `org.nfsrivalsrecomp.ios`. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/NFS Rivals.iso` inside the app's container.
3. Launch the app.

**First launch.** Rivals installs the HD-content package from the disc image into the app's storage. That takes about 3.2 GB while the package is staged and extracted, and about 1.6 GB afterwards. Later launches reuse it.

**Icon.** Place an asset catalog containing `AppIcon.appiconset` at `local/AppIcon.xcassets`, or pass `-DRIVALS_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

## Controls, HUD and settings

**Touch controls.** A steering pad on the left, **LT Brake** and **RT Gas** on the right, and **A**, **B**, **X**, **Y** with their driving actions shown underneath (Boost, Tech 2, E-Brake, Tech 1). The arrow buttons drive EasyDrive, and **LB**, **RB**, **Horn** and **Start** sit at the bottom centre. Tap **Layout** to drag individual controls, then **Done** to play; **Reset** restores the defaults. Connecting a physical gamepad hides the touch controls.

**Fit and Fill.** The top-right switch keeps the original aspect ratio (**Fit**) or stretches the picture to the full display (**Fill**).

**Performance HUD.** The top-left panel shows:

| Row | Meaning |
| --- | --- |
| FPS | Game frames presented per second |
| CPU | The app's share of available CPU capacity |
| GPU | Share of time the GPU spent on the game's command buffers |
| RAM | The app's memory footprint |
| HEAT | iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum): Normal, Warm, Hot or Critical |

**Building shaders.** A small banner at the top centre appears while the renderer has shaders or pipelines waiting to compile.

**Settings.** The gear button opens the HUD, graphics and game speed options. See [Known issues](#known-issues) for which of them apply to the Metal driver.

**Background shader compilation.** On, the default, new shaders compile in the background while the game plays; some draws still wait, and effects can briefly be missing or look wrong. Turning this switch off in the settings panel compiles each new shader before its first draw instead, which pauses that frame but draws it correctly. It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo in the open world, where the game caps itself at 30 FPS.

| Graphics path | Frame rate | Picture |
| --- | --- | --- |
| ReXGlue Vulkan driver on MoltenVK | 6 to 16 FPS, audio stuttering | Flickering assets and shaders |
| Direct Metal driver | About 30 FPS, dips to 22–27 FPS in a few ten-second windows | Correct |

Under Vulkan the game could only load with a full copy of GPU-written memory back to the CPU after every exporting draw, and the GPU thread spent 72% of its time stalled in that copy. The Metal renderer is designed to share the game's memory with the GPU instead of copying it.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generates 419 C++ translation units across the four executables. The app links the launcher and packages the three modules as native dynamic libraries, which the runtime loads when the launcher asks for them. The splash and race modules share a guest image base, so the splash module is released before the race module is mapped.

The [recompilation manifest](nfs_rivals_manifest.toml) records what each module needed:

- `setjmp` and `longjmp` are mapped to native jump handling in the splash and race modules. The splash decoder's JPEG error path and the race engine's protected Lua calls both rely on them.
- The race engine's function table is moved to `0x8C000000` so it does not cover the build-info module at `0x8B000000`.
- A handful of [mid-function hooks](race_hooks.cpp) guard null callbacks, null render resources and the job pools' free lists. These were added while the game still hung under Vulkan; which of them are still required has not been re-tested.

The splash module writes to its own code segment, so the launcher passes `--runtime.writable_code_segments=true`.

### The Metal driver

[metal-driver](metal-driver) turns the XeniOS renderer into a ReXGlue graphics driver named `metal`. The renderer itself is not modified.

| Piece | What it does |
| --- | --- |
| [shim/xenia](metal-driver/shim/xenia) | Stand-ins for the emulator headers the renderer includes (memory, kernel state, threads, processor). They forward to the ReXGlue runtime. |
| [metal_driver.mm](metal-driver/metal_driver.mm) | Implements ReXGlue's driver interface: hands over the window or view, guest memory, write tracking and interrupts, turns on the shader cache, and logs frame statistics. |
| [imgui_overlay.mm](metal-driver/imgui_overlay.mm) | Draws the runtime's ImGui overlay with Metal. |
| [recompile.py](metal-driver/recompile.py), [flags.py](metal-driver/flags.py) | Re-run a XeniOS build tree's compile commands with the stand-in headers first on the include path. |

Limits of the current glue:

- The renderer's hooks for noticing when the game reads memory the GPU wrote are not connected.
- The runtime calls write-tracking listeners while holding its own lock, and the renderer takes its global lock inside them. To avoid a deadlock the driver briefly releases the renderer's lock before it asks the runtime to watch a range. XeniOS itself never does that.
- The renderer's options are not exposed in the app.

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
| [0008](runtime-patches/0008-integer-resolve-destinations.patch) | Correct integer render-target copies |
| [0009](runtime-patches/0009-readback-size-limit.patch) | `gpu.xenos.readback_resolve_max_kb` |
| [0010](runtime-patches/0010-idle-yield-sleep.patch) | Idle workers sleep instead of spinning |
| [0011](runtime-patches/0011-guest-memory-uploads-at-submission-start.patch) | `gpu.vulkan.upload_guest_memory_at_submission_start` |
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop GPU work while the app is not active |
| [0013](runtime-patches/0013-resolve-to-texture.patch) | `gpu.xenos.resolve_to_texture` |
| [0014](runtime-patches/0014-no-placeholder-pipelines.patch) | With async shader compilation, a submission does not wait for pipelines still compiling |
| [0015](runtime-patches/0015-reset-gpu-ring-on-initialization.patch) | Reset both GPU ring positions when the race engine replaces the splash module's ring |
| [0016](runtime-patches/0016-memexport-readback-changed-words.patch) | Copy back only the words a shader export changed |

Patches 0007 to 0016 affect the Vulkan fallback driver only.

### The loading hang under Vulkan

While loading, Rivals waits for a value that a shader writes into game memory. The Vulkan driver's readback copied whole exported ranges back, including about 512 KB that covers the engine's job heap, and overwrote newer CPU-side data with stale copies. The game then hung at random points. Patch 0016 snapshots each range before the draw and writes back only the 32-bit words the GPU changed.

### Audio

The [iOS audio driver](ios/remoteio.mm) feeds a stereo RemoteIO device from a small ring buffer, paced to the Xbox audio frame interval.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [nfs_rivals_manifest.toml](nfs_rivals_manifest.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest and pinned disc hashes |
| [templates/](templates) | Code generation template |
| [CMakeLists.txt](CMakeLists.txt), [launch.mm](launch.mm), [race_hooks.cpp](race_hooks.cpp) | App build, entry point and guest hooks |
| [ios/](ios) | Touch overlay, settings, audio driver |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## License

The ReXGlue-derived patches and code generation template retain the [ReXGlue license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included. A built driver also contains XeniOS's bundled third-party libraries; check their licenses in the XeniOS tree before distributing a binary.

Need for Speed Rivals is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

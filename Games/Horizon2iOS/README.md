<div align="center">

# Horizon2iOS

**Forza Horizon 2 for Xbox 360, recompiled to native ARM64 and running on an iPhone.**

![Platform](https://img.shields.io/badge/platform-iOS%2026%2B-black)
![CPU](https://img.shields.io/badge/CPU-native%20ARM64-blue)
![Graphics](https://img.shields.io/badge/graphics-direct%20Metal-orange)
![Frame rate](https://img.shields.io/badge/gameplay-30%20FPS-brightgreen)
![Status](https://img.shields.io/badge/status-experimental-yellow)

</div>

Horizon2iOS is an experimental static recompilation of the Xbox 360 release of Forza Horizon 2, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ ahead of time and compiled for the phone, so no CPU is emulated at run time. Graphics go straight to Metal through the [XeniOS](https://github.com/xenios-jp/XeniOS) renderer. The open world drives at the game's 30 FPS cap on an iPhone Duo.

This repository holds only the build recipe, the iOS app shell, the Metal driver glue and the runtime patches. It contains no game code or assets. You need your own disc image and your own iOS signing.

## Contents

- [Status](#status)
- [How it works](#how-it-works)
- [What you need](#what-you-need)
- [Build](#build)
- [Install and run](#install-and-run)
- [Controls and HUD](#controls-and-hud)
- [Performance](#performance)
- [Technical notes](#technical-notes)
- [Repository layout](#repository-layout)
- [Credits](#credits)
- [License](#license)

## Status

| Area | State |
| --- | --- |
| Boot, intro video, video settings | Working |
| Open world driving | Playable |
| Frame rate | 30 FPS, the game's cap, on an iPhone Duo. See [Performance](#performance). |
| Audio | Working, paced RemoteIO driver |
| Touch controls and gamepads | Working |
| Switching apps and returning | Working |

### Known limits

- **Shader compilation stutters early on.** The first minutes of a new session compile a few hundred shaders, and the frame rate dips while they do. Compiled shaders are stored, so later sessions start smoother.
- **No settings panel.** The Metal driver runs on its defaults.
- **Not tested end to end.** Races, the festival hub, online features and long sessions have not been checked.

## How it works

```mermaid
flowchart LR
    A[default.xex and two DLLs<br/>PowerPC] -->|ReXGlue codegen| B[307 C++ files]
    B -->|clang, ARM64| C[Native game code<br/>one program, two libraries]
    C --> D[ReXGlue runtime<br/>kernel, XAM, files, audio, input]
    C --> E[Xenos GPU translation]
    E -->|direct Metal driver| F[iPhone GPU]
```

| Layer | Approach |
| --- | --- |
| CPU | Recompiled ahead of time to native ARM64. Nothing is interpreted or JIT-compiled. |
| GPU | Xbox 360 graphics commands and shaders are translated to Metal at run time by the bundled driver. Vulkan on MoltenVK is the fallback when the driver is not bundled. |
| System | Reimplemented. ReXGlue provides the Xbox kernel, XAM, file system, audio and input. |

The game is three executables: `default.xex` and two DLLs it loads after start, `xmediafacade_default.xex` and `speechfacade_default.xex`. Each is translated separately. The main one becomes the app's program and the other two become native libraries that the runtime loads when the game asks for them.

### Direct Metal driver

The app renders straight to Metal, without Vulkan or MoltenVK, using the XeniOS renderer packaged as a ReXGlue graphics driver in [metal-driver](metal-driver). It is the same driver as in [RivalsiOS](https://github.com/ibuhs/RivalsiOS) and [CryiOS](https://github.com/ibuhs/CryiOS). Set `FH2_GPU=vulkan` in the environment to use Vulkan instead. The driver needs iOS 26.

## What you need

- An Apple Silicon Mac with Xcode, CMake, Ninja and Python 3.9 or later
- The [ReXGlue 0.13.1](https://github.com/rexglue/rexglue-sdk/releases/tag/v0.13.1) macOS ARM64 SDK
- The [MoltenVK 1.4.2](https://github.com/KhronosGroup/MoltenVK/releases/expanded_assets/v1.4.2) iOS release
- A [XeniOS](https://github.com/xenios-jp/XeniOS) source tree built for iOS, for the Metal driver
- Your own Forza Horizon 2 disc image, in the revision below
- An iOS development signing identity, or another way to sideload

### Verified disc revision

The USA release is a single disc.

| Field | Value |
| --- | --- |
| Title ID | `4D530AA4` |
| Media ID | `7C7779D1` |
| Base executable version | `0.0.0.12` |
| Disc | 1 of 1 |
| Executables | `default.xex`, `xmediafacade_default.xex`, `speechfacade_default.xex` |

[disc-manifest.json](disc-manifest.json) pins the hash of each executable. `stage.py` refuses any other revision.

## Build

All commands run from the repository root. Everything generated lands in `local/`, which is ignored by git. Keep it private: it holds the original executables, the generated C++ and the compiled game code.

### 1. Recompile the game code

```sh
rexglue_sdk='/path/to/extracted/rexglue-sdk'
python3 stage.py '/path/to/Forza Horizon 2.iso'
(cd local && "$rexglue_sdk/bin/rexglue" codegen fh2_manifest.toml)
```

`stage.py` verifies the disc revision and the three executable hashes, then stages the executables, the manifest and its overrides. ReXGlue's host process reserves a 4 GiB virtual address range to analyze the game. See the [ReXGlue CLI reference](https://docs.rexglue.com/reference/cli/).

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

The app expects the finished libraries in `local/rexglue-source/out/ios-arm64`. Pass `-DREXGLUE_IOS_LIB_DIR=` in step 4 if yours are elsewhere.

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
  -DFH2_METAL_DRIVER="$PWD/local/xenios-gpu/ios/librexgpu-xenos-metal.dylib"
cmake --build local/build-ios --parallel 8
```

This compiles the main executable's code into the app and the two DLLs into `libfh2_xmediafacade_default.dylib` and `libfh2_speechfacade_default.dylib` in the bundle's `Frameworks` folder.

### Testing on macOS

The same generated code builds as a windowed Mac program, which is the quickest way to check a change. `stage.py` places its [build file](mac-app/CMakeLists.txt) in `local/`.

```sh
cmake -S local -B local/build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DREXGLUE_RECOMP_OPTIMIZATION=O1 \
  -Drexglue_DIR="$rexglue_sdk/lib/cmake/rexglue"
cmake --build local/build-mac --parallel 8
```

Build the Mac driver with `metal-driver/build-mac.sh`, copy it next to the program, and run with `--gpu.driver=metal --title.game_root='/path/to/Forza Horizon 2.iso'`.

## Install and run

1. Sign the bundle in `local/build-ios` with your development identity, or sideload it. Sign every library in `Frameworks` as well. The bundle contains compiled game code, so keep it with your private build outputs.
2. Copy the verified disc image to `Documents/Forza Horizon 2.iso` inside the app's container.
3. Launch **Forza Horizon 2** from the home screen.

**Icon.** To use your own icon, place an asset catalog with an `AppIcon.appiconset` at `local/AppIcon.xcassets`, or pass `-DFH2_APP_ICON_ASSETS=/path/to/AppIcon.xcassets`.

**Memory.** The [entitlements file](ios-app/App.entitlements) requests the [Increased Memory Limit](https://developer.apple.com/documentation/bundleresources/entitlements/com.apple.developer.kernel.increased-memory-limit) entitlement. When signing a Ninja build by hand, merge that key into the entitlements for your signing profile.

## Controls and HUD

**Touch controls.** The overlay is built for driving with two thumbs.

| Control | Where | Maps to |
| --- | --- | --- |
| Steering stick | Appears under your left thumb, anywhere in the lower left | Left stick |
| GAS and BRAKE pedals | Right edge | Right and left triggers |
| A, B, X, Y | Above the pedals | Face buttons |
| D-pad | Left side | D-pad: menus, rewind, telemetry |
| LB, RB, L3, R3, BACK, START | Top edge | Bumpers, stick clicks, Back and Start |
| Swipe on empty space | Anywhere else | Right stick, for the camera |

Buttons give haptic feedback. Connecting a physical gamepad hides the touch controls; a button brings them back.

**Fit and Fill.** Keeps the original aspect ratio or stretches the image to the full display.

**Mute.** Turns the game's audio off and on, and remembers the choice.

**Performance HUD.** The top-left panel shows:

| Row | Meaning |
| --- | --- |
| FPS | Game frames presented per second |
| CPU | The app's share of available CPU capacity |
| GPU | Share of time the GPU spent on the game's work |
| RAM | The app's memory footprint |
| HEAT | iOS [thermal state](https://developer.apple.com/documentation/foundation/processinfo/thermalstate-swift.enum): Normal, Warm, Hot or Critical |

**Background shader compilation.** On, the default, new shaders compile in the background while the game plays; some draws still wait, and effects can briefly be missing or look wrong. Turning this switch off in the settings panel compiles each new shader before its first draw instead, which pauses that frame but draws it correctly. It takes effect after the game is fully closed and opened again.

## Performance

Measured on an iPhone Duo from the driver's log, which reports every 300 frames.

| Stretch | Frame rate | GPU busy |
| --- | --- | --- |
| Intro and video settings, 4 minutes | 29.9–30.0 FPS | 16–23% |
| Start of a new game, 2 minutes, while shaders compile | 19–30 FPS | 14–39% |
| In game after that, 3.5 minutes | 29.3–30.0 FPS | 75–86% |

iOS reported the thermal state as Hot throughout both sessions. The second one logged 37 windows over six minutes with a median of 30.0 FPS. Four windows fell below 29 FPS, the lowest at 19.3, and each of them compiled between 49 and 216 shaders. Once the shaders are built the frame rate holds the cap with the GPU about 85% busy, so there is little headroom.

On macOS the same build holds 30 FPS in the opening drive with the GPU 14–29% busy.

## Technical notes

### Recompilation

ReXGlue 0.13.1 generates 307 C++ translation units: 243 for `default.xex`, 40 for the media DLL and 24 for the speech DLL. The local [registration template](templates/codegen/register_cpp.inja) walks the function mapping table instead of emitting one call per function, which keeps that file quick to compile.

The [manifest](fh2_manifest.toml) includes three override files that come from [FH2 Recompiled](#credits):

| File | Contents |
| --- | --- |
| [overrides.toml](overrides.toml) | Function boundaries the analyzer cannot find, the C runtime's `setjmp` and `longjmp`, and the XAPI fiber routines replaced by native ones |
| [overrides_xmediafacade.toml](overrides_xmediafacade.toml) | Thunks and initializers of the media DLL reached only through tables |
| [overrides_speechfacade.toml](overrides_speechfacade.toml) | The same for the speech DLL |

`setjmp` and `longjmp` matter in the paint shop, where the image decoders recover from errors with them. The fiber routines end in a hand-written context switch that a recompiled program cannot run, so all five are replaced.

### Saved registers stay in the guest context

`overrides.toml` keeps the condition, carry and count registers in C++ locals, which lets the compiler hold them in host registers. FH2 Recompiled also keeps the saved registers `r14` to `r31` in locals. Here that setting is off. With it on, the media DLL read a constructor's result as the pointer `1` one second after boot and the game crashed. Each DLL is its own library that keeps those registers in the shared guest context, and with the setting off the main executable does the same.

### Guards on game functions

[game_fixes.cpp](game_fixes.cpp) wraps three functions of the main executable. Each keeps the game's behaviour and adds a check the console never needed.

| Function | Guard |
| --- | --- |
| `sub_83201D50` | Destroying a null object does nothing instead of reading address 12 |
| `sub_82EC93F8` | A convex contact whose feature record points into page zero uses a real face of the hull |
| `sub_82ECEB88` | Two shapes at distance zero count as touching, so no zero vector is normalised |

They log a warning the first few times they act. None acted in the sessions measured above.

### Touch input

The [touch overlay](ios-app/fh2_touch_controls.mm) publishes an XInput-style state. The app applies it to an SDL virtual gamepad, which the runtime's input driver reads like any controller, so touch and a physical pad work side by side.

### Runtime patches

| Patch | Purpose |
| --- | --- |
| [0001](runtime-patches/0001-darwin-vm-region.patch) | Memory region queries on Darwin |
| [0002](runtime-patches/0002-ios-runtime-build.patch) | Build the runtime libraries for iPhoneOS |
| [0003](runtime-patches/0003-ios-metal-presentation.patch) | Present through the UIKit window's Metal layer |
| [0004](runtime-patches/0004-ios-guest-memory.patch) | Guest memory backing on iOS |
| [0005](runtime-patches/0005-stream-large-disc-images.patch) | Read large disc images in chunks when a whole-file mapping fails |
| [0006](runtime-patches/0006-ios-gpu-timing.patch) | GPU timing for the HUD |
| [0010](runtime-patches/0010-idle-yield-sleep.patch) | Idle workers sleep instead of spinning |
| [0012](runtime-patches/0012-pause-gpu-while-inactive.patch) | Stop GPU work while the app is not active |
| 0007–0009, 0011, 0013–0016 | Changes to the Vulkan fallback path |

### Background and foreground

iOS rejects GPU work from an app that is not in the foreground. The app sets a flag when it resigns active, and the runtime stops submitting and presenting until the app is active again.

### Audio

The [iOS audio driver](ios-app/remoteio.mm) feeds a stereo RemoteIO device from a small ring buffer. A separate thread asks ReXGlue for 256 samples every 5.33 ms, matching the Xbox audio frame interval. The device callback only copies available samples and pads a short read with silence.

## Repository layout

| Path | Contents |
| --- | --- |
| [stage.py](stage.py), [tools/](tools) | Disc verification and staging |
| [fh2_manifest.toml](fh2_manifest.toml), [overrides.toml](overrides.toml), [disc-manifest.json](disc-manifest.json) | Recompilation manifest, its overrides and the pinned disc hashes |
| [templates/](templates) | Code generation template |
| [game_fixes.cpp](game_fixes.cpp) | Guards on three game functions |
| [ios-cpu/](ios-cpu) | Build of the main executable's recompiled code |
| [ios-app/](ios-app) | App shell: entry point, touch overlay, audio driver, guest hooks |
| [mac-app/](mac-app) | Windowed macOS build for testing |
| [metal-driver/](metal-driver) | Direct Metal graphics driver built on the XeniOS renderer |
| [runtime-patches/](runtime-patches) | Patches for the ReXGlue 0.13.1 runtime |
| [third-party/](third-party) | Upstream license notices |
| `local/` | Your private build outputs, ignored by git |

## Credits

- **[FH2 Recompiled](https://github.com/Gabrick75/fh2-recompiled)** by Gabrick75 worked out the recompilation of this game. The override files, the three guards and the analysis behind them come from that project.
- **[FH2iOS](https://github.com/ibuhs/FH2iOS)**, the iOS port of FH2 Recompiled, is where the touch overlay comes from.
- **[ReXGlue](https://github.com/rexglue/rexglue-sdk)** provides the recompiler and the runtime.
- **[XeniOS](https://github.com/xenios-jp/XeniOS)** provides the Metal renderer.

## License

The override files, [game_fixes.cpp](game_fixes.cpp) and the touch overlay derive from FH2 Recompiled and are covered by the [GNU General Public License v3](third-party/FH2-Recompiled-LICENSE). The ReXGlue-derived patches and code generation template retain the [upstream license notice](third-party/ReXGlue-LICENSE). The Metal driver's stand-in headers mirror interfaces from XeniOS and Xenia, whose [license notice](third-party/XeniOS-LICENSE) is included.

Forza Horizon 2 is the property of its respective owners. This project is not affiliated with or endorsed by them, ships none of their code or assets, and requires a disc you own.

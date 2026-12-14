# NieR Gestalt — iOS & iPadOS Port (Apple Silicon / Metal)

[![Platform](https://img.shields.io/badge/Platform-iOS_&_iPadOS_16+-000000?logo=apple)](https://apple.com)
[![Architecture](https://img.shields.io/badge/Arch-ARM64_Apple_Silicon-blue)](https://apple.com)
[![Graphics](https://img.shields.io/badge/Graphics-Metal_via_MoltenVK-orange)](https://github.com)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-green.svg)](LICENSE)

An unofficial, native **iOS and iPadOS (ARM64)** port of **NieR Gestalt (Xbox 360)** powered by **static recompilation** (**ReXGlue** + **ReNut**). The original Xbox 360 PowerPC executable is translated directly into native ARM64 machine code, while Direct3D 9 / Xenos GPU commands are rendered natively on Apple Silicon via **Vulkan → MoltenVK → Metal** at up to **60 FPS**.

**This is not an emulator.** There is no PowerPC CPU interpreter or JIT overhead—the game runs as a native iPadOS application.

> **Legal Notice — Bring Your Own Copy:**  
> This repository contains **zero copyrighted game assets**. No game executables (`default.xex`), textures, audio, videos, or pre-extracted game shaders are included or distributed. You must supply your own legally dumped Xbox 360 copy of *NieR Gestalt* (extracted folder containing `default.xex` and game data archives).

---

## Table of Contents

- [Highlights & Features](#highlights--features)
- [Repository Structure](#repository-structure)
- [Building the `.ipa` from Scratch (macOS)](#building-the-ipa-from-scratch-macos) *(see [BUILDING.md](BUILDING.md))*
- [Installing & Adding Game Data on iPad](#installing--adding-game-data-on-ipad)
- [Recommended Video Settings (iPad A16 — 60 FPS)](#recommended-video-settings-ipad-a16--60-fps)
- [Controls (Gamepads & Touch)](#controls-gamepads--touch)
- [Known Limitations & Diagnostics](#known-limitations--diagnostics)
- [Technical Deep-Dive](#technical-deep-dive)
- [Acknowledgements](#acknowledgements)
- [AI Disclosure](#ai-disclosure)
- [License](#license)

---

## Highlights & Features

* **Native ARM64 Static Recompilation:** Runs natively on Apple Silicon iPads (tested on **iPad A16 / iPadOS** at **50–60 FPS** in combat and **60 FPS** in exploration/menus).
* **On-Device Live Xenos Shader Compiler (`ios_live_shader_compiler`):**
  * Automatically decompiles, transpiles, and compiles Xbox 360 (Xenos) shaders missing from the static cache **directly on the iPad** using embedded `XenosRecomp` + `glslang`.
  * Enforces direct constant literal inlining (`BANJO_RENUT_LITERALS_CBUF=0`) and Metal-compliant depth clipping (`discard` with `[[depth(any)]]`), ensuring all enemies (including small Shades), magic effects, and dynamic ground shadows render accurately without visual artifacts.
  * Persists compiled SPIR-V binaries in `Documents/shader_runtime_cache_v40/` across launches so runtime compilation only happens once per unseen shader.
* **Apple Silicon TBDR & Frame-Pacing Optimizations:**
  * Redirects `RenutFilesFolder()` (`pipeline_list.bin`) to `$HOME/Documents/` so Vulkan/Metal pipelines are pre-warmed during startup instead of stalling mid-combat.
  * Disables synchronous mid-frame GPU readback stalls during auto-exposure (`NIER_EXPOSURE_SYNC=0` on iOS), eliminating pipeline stalls on Apple TBDR GPUs.
* **Native iPadOS Experience:**
  * Fullscreen landscape orientation (`UIDeviceFamily = [1, 2]`), iOS **Game Mode** (`LSSupportsGameMode`), **Extended Gamepad** support (`GCController` — DualSense, Xbox, Switch Pro, MFi), customizable on-screen touch controls, and **Files** app document sharing (`UIFileSharingEnabled`).
  * In-game **Video, Controls, and Language** menus, **Real Widescreen** support (expands camera FOV and places HUD at the edges of 4:3 / 16:10 iPad displays without stretching), and built-in **Performance Meter**.

---

## Repository Structure

This repository is organized as a clean, self-contained iOS/iPadOS port layer with zero leftover platform clutter:

```text
NieR-Gestalt-iOS-Port/
├── README.md                                  # Main documentation, build instructions & iPad setup guide
├── TECHNICAL.md                               # Deep technical architecture (Live Xenos Compiler, TBDR & Metal fixes)
├── LICENSE                                    # GNU General Public License v3.0 (GPL-3.0)
├── .gitignore                                 # Excludes game dumps, build outputs, and macOS metadata
├── icon.png                                   # Opaque application icon embedded into NieR.app
├── cmake/
│   └── ios.toolchain.cmake                    # CMake cross-compilation toolchain for iphoneos (ARM64)
├── patches/
│   └── nier-ios-port.patch                    # Complete standalone unified diff against upstream
├── scripts/
│   ├── setup-ios.sh                           # Bootstrap script: clones upstream, applies patch, fetches MoltenVK & builds .ipa
│   ├── build-ios.sh                           # Builds ARM64 targets, stages dylibs, signs bundle & packages .ipa
│   └── export-ios-patch.sh                    # Exports working tree changes into patches/nier-ios-port.patch
└── src/                                       # Standalone iOS C++ source modules
    ├── ios_boot_log.cpp                       # Early iOS boot diagnostics logger
    ├── renut_stubs.cpp                        # iOS platform compatibility stubs
    └── renut_engine/gpu/render/
        ├── ios_live_shader_compiler.h         # Runtime Xenos shader compiler header
        ├── ios_live_shader_compiler.cpp       # On-device Xenos HLSL -> GLSL 450 -> SPIR-V compiler & cache
        └── ios_shader_common_embed.h          # Embedded Xenos shader common definitions
```

---

## Building the `.ipa` from Scratch (macOS)

### Prerequisites
* **macOS** with **Xcode** installed (iOS SDK 16.0 or newer) and Xcode Command Line Tools (`xcode-select --install`)
* **CMake** (`brew install cmake`), **Git**, and **Python 3**
* ~10 GB of free disk space for the build tree
* Your legally dumped Xbox 360 copy of *NieR Gestalt* (extracted folder containing `default.xex`)

### Step-by-Step Build
1. **Clone this repository:**
   ```bash
   gh repo clone Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS
   cd NieR-Gestalt-iOS-Port
   ```

2. **Provide your `default.xex` for static code generation:**
   ```bash
   mkdir -p ~/nier-gestalt-port/game
   cp /path/to/your/dumped/default.xex ~/nier-gestalt-port/game/default.xex
   ```

3. **Run the automated setup & build script:**
   ```bash
   ./scripts/setup-ios.sh
   ```
   This script will automatically:
   * Clone the pinned upstream repository (`KijenP/nier-gestalt-port` at commit `8158334687403e8aa65dcebadb593f8bad73d966`) and its submodules into `~/nier-gestalt-port`.
   * Apply `patches/nier-ios-port.patch` and copy `icon.png`.
   * Download the official `MoltenVK.xcframework` for iOS if not already present.
   * Configure CMake with `cmake/ios.toolchain.cmake` and execute `scripts/build-ios.sh`.

4. **Locate the output `.ipa`:**
   ```text
   ~/nier-gestalt-port/out/Nier_Gestalt_Lite.ipa
   ```

---

## Installing & Adding Game Data on iPad

1. **Sideload the `.ipa`:** Install `Nier_Gestalt_Lite.ipa` onto your iPad using **SideStore**, **AltStore**, **Sideloadly**, or **Xcode → Window → Devices and Simulators**.
2. **Copy your game files via the iPadOS Files app:**
   * Open the **Files** app on your iPad.
   * Navigate to **On My iPad → NieR**.
   * Copy your legally dumped *NieR Gestalt* game data folders/archives (extracted from your Xbox 360 disc/ISO alongside `default.xex`) directly into the **NieR** folder.
3. **Launch the game:**
   * Open **NieR** on your iPad.
   * *Note on first launch:* During your first play session, the renderer records encountered Vulkan pipelines to `Documents/pipeline_list.bin`. From the second launch onward, all recorded pipelines are pre-compiled at startup for smooth, stutter-free gameplay.

---

## Recommended Video Settings (iPad A16 — 60 FPS)

Open **Options → Video Options** inside the game to configure the optimal balance of visual fidelity and 60 FPS performance:

| Setting | Recommended Value | Why |
| :--- | :--- | :--- |
| **Resolution** | `720p` | Native Xbox 360 resolution (`1280x720`). `1080p` pushes A16 frame times over 16.67 ms. |
| **Resolution Scale** | `100%` (or `67%`) | `100%` runs smoothly at 50–60 FPS; `67%` + **AMD FSR** locks 60 FPS in heavy battles. |
| **3D Sharpness** | `Highest` (or `Auto`) | Uses NieR's native internal 3D scaler while keeping HUD, text, and menus sharp. |
| **Upscaling** | `AMD FSR` | Activates the built-in EASU spatial upscaler for crisp edges when scaling below native display resolution. |
| **Frame Rate** | `60 fps` | Unlocks 60 FPS gameplay with proper game speed. |
| **V-Sync** | `On` | Ensures consistent frame pacing on iPadOS displays. |
| **Shadow Resolution** | `1x` | NieR filters shadows in console texels; higher values (`2x`–`4x`) create blocky shadow edges (applies on restart). |
| **Anti-Aliasing (MSAA)** | `Off` | Avoids Xbox 360 EDRAM MSAA resolve overhead on MoltenVK (use **AMD FSR** or **FXAA** instead). |
| **Anisotropic Filter** | `4x` or `8x` | Sharpens floor and wall textures at virtually zero GPU cost. |
| **Screen Fit** | `Real Widescreen` | Expands horizontal FOV and places HUD elements cleanly at the edges of 4:3 / 16:10 iPad screens. |

---

## Controls (Gamepads & Touch)

* **Physical Controllers:** Any controller supported by **SDL3** and iPadOS **GameController** works out of the box via Bluetooth or USB-C (Xbox Series/One/360, PlayStation DualSense/DualShock 4, Nintendo Switch Pro, MFi). On-screen touch buttons automatically hide when a physical gamepad is connected.
* **Touch Controls:** Built-in virtual controls with original game button art, floating analog stick, right-side camera drag, context-sensitive menu/dialog controls, and an in-game button layout editor (**Options → Controls**).

---

## Known Limitations & Diagnostics

* **First-Time Shader Compilation:** When encountering rare shaders not included in the base cache for the very first time, the on-device live compiler compiles them in ~15–20 ms and saves them to `Documents/shader_runtime_cache_v40/`. Subsequent encounters load instantly from disk.
* **Logs:** Each launch creates a fresh diagnostic log at `On My iPad → NieR → nier.log` (and `log.txt`) via the iOS **Files** app for easy troubleshooting.

---

## Technical Deep-Dive

For a complete breakdown of how the on-device Xenos shader transpiler, constant literal inlining, Metal depth clipping, and Apple Silicon TBDR optimizations work under the hood, see **[TECHNICAL.md](TECHNICAL.md)**.

---

## Acknowledgements

This iOS/iPadOS port builds directly upon the tremendous work of the static recompilation and open-source graphics community:

* **[KijenP](https://github.com)** — Author of the upstream **NieR Gestalt PC & Android static recompilation port**, including the ReXGlue integration, custom in-game Video/Controls/Language menus, Real Widescreen patches, touch controls, and Android TBDR optimizations that made an ARM64 mobile port possible.
* **[masterspike52](https://github.com)** — Author of **ReNut**, the Direct3D 9 / Xenos-level native renderer for statically recompiled Xbox 360 titles that translates the game's draw calls directly to Vulkan without GPU emulation.
* **ReXGlue SDK & XenosRecomp Contributors** — For the PowerPC-to-C++ static recompilation toolchain and Xenos shader decompiler (`reblue-XenosRecomp`).
* **AdnanFoisal** — First contributor to the upstream mobile port, whose testing and fixes for mobile Vulkan drivers and touch interactions paved the way for mobile platforms.
* **Upstream Open-Source Libraries:** **MoltenVK** (Khronos Group), **glslang**, **SDL3**, **Vulkan / volk / VMA**, **Dear ImGui**, and **metal-cpp**.

---

## AI Disclosure

In the spirit of transparency (following the upstream project's convention), **artificial intelligence tools** (**Claude** by Anthropic and **Google Gemini**) were used during the development of this iOS/iPadOS port to assist with:

* Diagnosing MoltenVK / Metal shader translation edge cases (`BANJO_RENUT_LITERALS_CBUF`, `gl_FragDepth` / `discard` semantics, and bindless descriptor indexing).
* Drafting and iterating on the on-device `XenosRecomp` → GLSL 450 → SPIR-V runtime compiler (`ios_live_shader_compiler.cpp`), CMake iOS toolchain, packaging scripts, and documentation.

All architectural decisions, builds, on-device debugging sessions, performance profiling, and gameplay verification were directed, tested, and validated on physical iPad hardware by **Milan Radosavljević** ([vrkutak.com](https://vrkutak.com)).

---

## License

This project is licensed under the **GNU General Public License v3.0 (GPL-3.0)** — see the [LICENSE](LICENSE) file for details, in compliance with the upstream **ReNut** and **nier-gestalt-port** licenses.

*NieR* and *NieR Gestalt* are trademarks of Square Enix Co., Ltd. This is an independent, non-commercial fan preservation project and is not affiliated with or endorsed by Square Enix.

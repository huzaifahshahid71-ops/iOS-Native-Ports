# Tom Clancy's Ghost Recon 2 (Original Xbox) — Universal iOS & iPadOS Port

A native `arm64` static recompilation port of **Tom Clancy's Ghost Recon 2 (Original Xbox, 2004)** running natively on **iPhone (iOS 15.0+ / iOS 26)** and **iPad (iPadOS 15.0+ / iPadOS 26)** across **Apple A12 Bionic and newer** processors.

Verified on:
- **iPhone 17 Pro Max** (Apple A19 Pro, iOS 26, LiveContainer & Sideload)
- **iPad (A16)** (Apple A16 Bionic, iPadOS 26, Standalone Sideload via FlareStore)

> **Legal Notice:** This repository contains **only open-source port code, build scripts, patches, and documentation**. No copyrighted game binaries (`default.xbe`), textures (`.xpr`), videos (`.xmv`), audio banks (`.xwb`/`.xsb`), or level files are included. You must supply your own legally obtained copy of *Tom Clancy's Ghost Recon 2* for the Original Xbox.

---

## Documentation Index

1. **[Part 1: Engineering Post-Mortem — Every Problem We Encountered & Exact Solutions](docs/01-PROBLEMS-AND-SOLUTIONS.md)**
   - Complete chronological breakdown of all 9 technical issues (APFS case-sensitivity, missing menu/loading overlays & sky `.ren` files, silent DirectSound `music.xwb` streaming, audio crackling, iPadOS 26 `UIWindowScene` black screen & `SIGTRAP`, 120Hz ProMotion touch-drag aim inconsistency, Dear ImGui OTP menu touch passthrough, and `LS`/`RS` controls) with exact root causes and code-level fixes.
2. **[Part 2: Step-by-Step Build & Packaging Guide](docs/02-BUILD-AND-PACKAGING-GUIDE.md)**
   - Complete instructions and exact terminal commands to compile dependencies, apply patches, build the universal `arm64` binary with CMake + Ninja, and generate both `Lite` and `Full` `.ipa` packages (`www.vrkutak.com.gr2`).
3. **[Part 3: Port Architecture & Liquid Glass Controls Reference](docs/03-ARCHITECTURE-AND-CONTROLS.md)**
   - Detailed explanation of the Metal/MoltenVK pipeline, `GR2SceneDelegate` lifecycle, `LiquidGlassGamepad` virtual controller, 1:1 raw touch-drag math (`mkb_add_touch_look`), Edit Mode persistence, and OTP Port Options menu integration.

---

## Complete Feature Set

### Platform & Compatibility
- **Single Universal `.ipa` (`arm64`)**: Runs identically on iPhone and iPad (`UIDeviceFamily = [1, 2]`, `LSApplicationCategoryType = public.app-category.games`, `CFBundleIdentifier = www.vrkutak.com.gr2`).
- **Sideload & Container Ready**: Works out-of-the-box with **FlareStore**, **SideStore**, **AltStore**, and **LiveContainer** on iOS/iPadOS 15 through iOS/iPadOS 26.
- **Full-Screen Landscape Lock**: Enforces `UIInterfaceOrientationLandscapeLeft` and `UIInterfaceOrientationLandscapeRight` with automatic Retina/ProMotion `CAMetalLayer` drawable sizing.

### Graphics & Audio Engine
- **Native Metal GPU Execution via MoltenVK**: Translates Xbox NV2A pushbuffers, vertex programs, and pixel shader register combiners into Vulkan SPIR-V executed directly on Apple Silicon GPUs.
- **100% Original Game Assets Rendered**:
  - Full 3D outdoor/indoor environments, sky domes, fog, and mission lighting (`.ren` and `.remap` files).
  - Full-motion XMV cutscenes and menu background loops (`logoubi.xmv`, `logoredstorm.xmv`, `intro.xmv`, `shellmovie.xmv`).
  - Complete 2D HUD, squad command icons, sniper/weapon zoom reticles (`ZoomTexture.xpr`, `ZoomMask.xpr`), menu overlays (`UI_STARTBkgd_US.xpr`), and loading screens (`loading.xpr`).
- **48 kHz DirectSound / XAudio Emulation**:
  - Full streaming background music (`music.xwb`), streamed sound effects (`streamed_fx.xwb`), cached weapon/footstep effects (`cached_fx.xwb`), and squad voiceovers with crackle-free 2048-sample CoreAudio/SDL2 buffering.

### Controls & User Interface (`LiquidGlassGamepad`)
- **Monochrome Liquid Glass UIKit Overlay**: Translucent crystal-white blur controls (`UIBlurEffectStyleSystemUltraThinMaterialDark`) with double glass rims, custom vector icons (bullet, crosshair, magazine, stance, lean), adaptive screen scaling for iPhone & iPad, and zero frame-rate overhead.
- **Two Selectable Aiming Modes**:
  - **Twin-Stick Mode**: Floating left thumbstick for movement + dedicated right thumbstick for camera/aiming.
  - **1:1 Raw Touch-Drag Mode**: Frame-rate-independent raw angular camera rotation (`mkb_add_touch_look`) with a live **`0.25x` – `15.0x`** sensitivity slider.
- **Complete Xbox Controller Layout**: `A`, `B`, `X`, `Y`, `LB`, `RB`, `LT`, `RT`, **`LS`** (Left Stick Click), **`RS`** (Right Stick Click), `D-Pad`, `START`, `BACK`.
- **Interactive On-Screen Edit Mode**: Drag any button or thumbstick to any position and adjust per-control scale; custom layouts save persistently via `NSUserDefaults`.
- **Touch-Interactive OTP Port Menu**: Tap `OPT` to open the Dear ImGui Port Options overlay (internal resolution scaling, aspect ratio, vsync, debug/renderer toggles) and control every widget directly by touch.
- **Bluetooth Gamepad Support**: Native support for Xbox Wireless, PlayStation DualSense / DualShock 4, and MFi controllers.

---

## Quick Installation on iPhone & iPad

1. Sideload **`GhostRecon2-Universal-iOS-iPadOS-Lite.ipa`** using **FlareStore**, **SideStore**, **AltStore**, or **LiveContainer**.
2. Open the Apple **Files** app -> **On My iPhone / On My iPad** -> **Ghost Recon 2**.
3. Copy your Original Xbox `game/` folder (containing `default.xbe`, `sound/`, `video/`, `shell/`, `map/`, `RendererData/`, `textures/`, etc.) into **`Documents/game/`**.
4. Launch **Ghost Recon 2** in Landscape orientation.

---

## Credits & Acknowledgments

- **[ghostrecon2-recomp](https://github.com/ElKev118/ghostrecon2-recomp)** & **[xboxrecomp](https://github.com)** by **[ElKev118](https://github.com/ElKev118)** — Original Xbox static recompilation framework, NV2A pushbuffer/combiner-to-Vulkan backend, and APU/DirectSound emulation.
- **[MoltenVK](https://github.com)** (Khronos Group) — Vulkan-to-Metal translation layer enabling Vulkan SPIR-V shaders on iOS and iPadOS.
- **[SDL2](https://libsdl.org)** — Cross-platform windowing, `CAMetalLayer` view hosting, CoreAudio output, and controller input layer.
- **[Dear ImGui](https://github.com)** by *Omar Cornut* — In-game OTP Port Options menu overlay.
- **[glslang](https://github.com)** & **[volk](https://github.com)** — Runtime GLSL-to-SPIR-V shader compilation and dynamic Vulkan function loader.
- **LiquidGlassGamepad** (`www.vrkutak.com.gr2`) — Custom iOS/iPadOS UIKit translucent gamepad overlay, `GR2SceneDelegate` scene lifecycle bridge, and 1:1 raw touch-drag camera integration.

---

## License

The iOS/iPadOS port layer, `LiquidGlassGamepad`, build scripts, and documentation are licensed under the **MIT License** (see [`LICENSE`](LICENSE)). Upstream open-source dependencies (`xboxrecomp`, `ghostrecon2`, `MoltenVK`, `SDL2`, `Dear ImGui`, `glslang`, `volk`) remain under their respective licenses.

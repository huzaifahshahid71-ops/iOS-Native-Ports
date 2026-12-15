# Psi-Ops: The Mindgate Conspiracy — macOS (Apple Silicon) Port & Build Guide

This guide covers building, packaging, and running **Psi-Ops: The Mindgate Conspiracy** natively on **macOS (`arm64` / Apple Silicon)** using CMake, Ninja, SDL3, and MoltenVK.

---

## 1. Prerequisites (macOS Apple Silicon)

Install Xcode Command Line Tools and Homebrew dependencies:
```bash
xcode-select --install
brew install cmake ninja sdl3 vulkan-headers molten-vk glslang spirv-cross
```

---

## 2. Building the macOS Application Bundle

Configure and compile the release build:
```bash
cmake --preset macos-release
cmake --build --preset macos-release -- -jobs 8
```

To package a standalone, self-contained `.app` bundle (with `libMoltenVK.dylib`, `libSDL3.dylib`, `game.toml`, and precompiled `vk_shaders.bin` embedded inside `Contents/MacOS` and `Contents/Resources`):
```bash
python3 scripts/package_macos_app.py
```
The resulting `.app` bundle is written to `out/build/macos-release/Psi-Ops.app`.

---

## 3. Running on macOS

1. Place your retail Xbox `.iso` / `.xiso.iso` image in the same directory as `Psi-Ops.app` (or configure `iso_path` in `settings.toml`).
2. On first launch on an unsigned build, remove the quarantine attribute if downloaded from GitHub:
   ```bash
   xattr -dr com.apple.quarantine Psi-Ops.app
   open Psi-Ops.app
   ```
3. Press **`F1`** (or **`Start + Back`** on a controller) at any time to open the in-game **Settings & Upscaling** overlay (FSR 1.0, NIS, CAS, Bicubic, FPS cap, and controller/keyboard bindings).

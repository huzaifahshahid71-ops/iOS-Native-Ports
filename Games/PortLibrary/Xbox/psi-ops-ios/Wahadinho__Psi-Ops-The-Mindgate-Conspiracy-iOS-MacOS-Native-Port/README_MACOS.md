# Psi-Ops: The Mindgate Conspiracy ReComp — macOS (Apple Silicon)

> **Upstream Project & Credits:** This repository is a **macOS (Apple Silicon) & iOS / iPadOS (`arm64`) port fork** of the original [**Psi-Ops-The-Mindgate-Conspiracy-ReComp**](https://github.com/Anthonyp85/Psi-Ops-The-Mindgate-Conspiracy-ReComp) project created by [**Anthonyp85**](https://github.com/Anthonyp85). Huge thanks and full credit to **Anthonyp85** for the foundational Xbox static recompilation, `XboxXBERecomp` runtime, Vulkan/D3D12 graphics backend, 1:1 mouse/keyboard input pipeline, and read-only XISO loader that made these Apple platform ports possible.


Native static recompilation port of *Psi-Ops: The Mindgate Conspiracy* (Xbox) for **Apple Silicon Macs (M1 / M2 / M3 / M4)**.

## Quick Start (Running `Psi-Ops.app`)
1. Copy **`Psi-Ops.app`** into `/Applications`.
2. Clear the macOS Gatekeeper quarantine attribute once in Terminal:
   ```bash
   xattr -cr /Applications/Psi-Ops.app
   ```
   *(Or right-click / attempt to open, then approve via **System Settings -> Privacy & Security -> Open Anyway**).*
3. Launch **Psi-Ops** from **Applications** or **Spotlight**.
4. In the Launcher window, click **Browse** and select your legal retail `.iso` / `.xiso.iso` disc image (or extracted game directory containing `default.xbe` and `data/`), then click **PLAY PSI-OPS**.

## Controls & Shortcuts
- **F1:** Open Live Settings Overlay (Upscaling, Display, Audio, Controls, Diagnostics)
- **F2:** Open Quick Cheats Overlay
- **F3:** Capture GPU frame diagnostic dump
- **Esc:** In-game Pause Menu

## Documentation
- **`BUILD.md`** — Full CMake, Ninja, `xbe_recomp`, and `.app` packaging instructions.
- **`PORTING_NOTES.md`** — Detailed log of Apple Silicon memory, MoltenVK/Metal shader, and CRI Sofdec runtime fixes.
- **`MACOS_PORT.md`** — Comprehensive Serbian/English technical reference.

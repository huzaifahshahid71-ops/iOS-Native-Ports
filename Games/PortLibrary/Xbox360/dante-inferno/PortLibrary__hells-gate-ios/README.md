# Hell's Gate iOS

Unofficial experimental native iOS adaptation of [Hell's Gate Recomp](https://github.com/florinp93/hells-gate-recomp), using ARM64 static recompilation, ReXGlue, SDL3 and MoltenVK.

## PortLibrary Exclusive — Custom iOS Development

This iOS adaptation was developed and compiled specifically for PortLibrary, with custom iOS integration and original mobile-specific additions built on the work of the Hell's Gate Recomp project by [florinp93](https://github.com/florinp93/hells-gate-recomp) and the ReXGlue, SDL3 and MoltenVK contributors.

PortLibrary's custom implementation includes the native iOS launcher, ISO import workflow, touch controller, graphics settings, controller management, automatic control hiding and FPS display. The R9 and R10 development builds were compiled locally for this project rather than repackaged from an existing iOS release.

Exclusive here refers to PortLibrary's custom adaptation and builds, not ownership of the original game or upstream technology.

## Choose a development version

| Version | Highlights |
| --- | --- |
| [R10 — Auto-Hide & FPS](r10/README.md) | Latest development version; automatic controller hiding, FPS display, save diagnostics and simplified launcher |
| [R9 — Native Launcher](r9/README.md) | Alternative with manual hide/show controls and pre-launch graphics settings |

## Tested on real hardware — No JIT required for recompiled game code

The PortLibrary iOS port has successfully launched and reached playable gameplay on a real **iPhone 17 Pro (Apple A19 Pro), running iOS 27** in developer testing.

The game uses ahead-of-time (AOT) static recompilation of Xbox 360 PowerPC code into native ARM64 code. No separate JIT activation is needed for execution of the recompiled game code. Graphics are processed locally using Vulkan through MoltenVK, rather than cloud gaming or PC streaming.

R10 passed 27 component checks in a separate iOS Simulator harness. Full-game completion, sustained frame rate, save/load persistence and every graphics option have not yet been certified on physical hardware.

## System requirements

| Component | Requirement |
| --- | --- |
| Operating system | iOS / iPadOS 27.0 or newer (current binary deployment target) |
| Architecture | ARM64 |
| Recommended iPhone | iPhone 17 Pro / Pro Max (A19 Pro) or newer high-performance models |
| Suggested entry point for testing | iPhone 16 Pro / Pro Max (A18 Pro); compatibility and performance not yet verified |
| Recommended iPad candidates | iPad Pro with M4 or newer; iPad Air with M2 or newer (untested) |
| Memory | 8 GB RAM or more suggested; actual minimum not established |
| Storage | At least 6 GB additional free space for extracted game files; 15–20 GB free before downloading/importing the ISO is recommended |
| Game data | Compatible lawfully obtained Xbox 360 ISO and matching Title Update 2 |
| JIT | Not required for AOT-recompiled game code |

### Device compatibility

| Device | Status |
| --- | --- |
| iPhone 17 Pro (A19 Pro) | Gameplay confirmed on physical hardware |
| iPhone 17 Pro Max (A19 Pro) | Recommended candidate; not yet tested |
| iPhone 18 Pro / Pro Max (A20 Pro) | Promising candidate; not yet tested |
| iPhone 16 Pro / Pro Max (A18 Pro) | Experimental; start at 1× resolution |
| iPhone 15 Pro / Pro Max (A17 Pro) | Experimental; performance and memory limitations may apply |
| M-series iPads | Experimental; not yet tested |

Older iPhones are not currently recommended. These are performance estimates based on hardware capability, not a verified minimum-device list. Official device specifications: [Apple iPhone 17 Pro](https://support.apple.com/en-us/125090), [iPhone 16 Pro](https://support.apple.com/en-us/121031).

### Recommended initial graphics settings

- Resolution: 1× (720p-class internal rendering)
- Guest refresh rate: 30 Hz to begin with; try 60 Hz if performance is stable
- Anisotropic filtering: 2× or 4×
- VSync: On
- Display: Fit / preserve aspect ratio
- Show FPS: On

The refresh-rate option is not a guaranteed FPS limit or performance promise. 2× scaling is experimental and increases GPU and memory demand.

## Source companion

This repository contains the original iOS-specific modules for the two development versions. Shared ISO import modules and the bundle template are in `common/ios/`. Upstream integration changes and separately acquired dependencies are required; a fresh clone is not a standalone buildable game. No compiled IPA, game assets, title-update binaries, generated game code or upstream artwork are distributed here. The original game and upstream projects retain their respective rights. This project is not affiliated with the original game's publisher.

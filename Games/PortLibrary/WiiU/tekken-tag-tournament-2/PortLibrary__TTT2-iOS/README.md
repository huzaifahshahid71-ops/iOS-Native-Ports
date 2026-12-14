# Tekken Tag Tournament 2 — iOS

An experimental iOS/iPadOS adaptation of the TTT2 static-recompilation runtime, using ARM64 code and Vulkan through MoltenVK/Metal.

**Version:** 1.0.0 | **Minimum OS:** iOS 17 | **Website:** [PortLibrary](https://portlibrary.com/)

## Features

- WUA import and executable revision validation before launch.
- Native Apple AudioQueue stereo output and volume controls.
- Virtual gamepad with adjustable opacity, size and auto-hide; Apple GameController input.
- 720p/1080p rendering profiles with a 60 FPS target, memory-saving mode and shader caching.
- Standalone iOS application architecture; local gameplay rather than streaming.

## Requirements and status

Use your own compatible European Wii U WUA with update v16. Other regions and ISO/WUD/WUX boot are not implemented. No commercial game files, generated game code, or game-derived binaries are distributed in this source repository.

Mac Metal rendering was tested; the maintainer reports successful launch on an iPhone. Sustained frame rate, audio correctness and compatibility across devices remain to be validated.

## Development

This is a source integration snapshot, not a self-contained one-command build. The Xcode iPhoneOS SDK, CMake, Ninja, Python, the upstream recompiler/runtime sources, MoltenVK, Shaderc and zstd are required. Locally generated sources and game inputs must remain outside version control. See BUILDING.md for the upstream revisions and components.

## Credits

- [TTT2-NX](https://github.com/Erikssen04/ttt2-nx) — Erikssen04 and contributors.
- [Golden Fist Launcher](https://github.com/Petexy/Golden-Fist-Launcher) — Petexy / Linexy and contributors.
- [MoltenVK](https://github.com/KhronosGroup/MoltenVK), [Shaderc](https://github.com/google/shaderc), and [zstd](https://github.com/facebook/zstd).

Upstream license notices are preserved. This is an unofficial fan project, not affiliated with Bandai Namco. Tekken and its assets belong to their respective rights holders.

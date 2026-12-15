# Legal and Licensing

This page describes what the Open Blood Money repository contains, what terms apply to each part, and what licences cover the third-party libraries shipped in releases.

## What this repository contains

No game data files are included in this repository or in any release package. There is no disc image, no 3D model, no texture, no audio, no video, no level archive and no original executable from *Hitman: Blood Money*. To run the port you need your own Steam or retail PC installation of *Hitman: Blood Money*.

The source code in this repository is a clean-room reimplementation authored by the Open Blood Money contributors:

- `src/` holds the clean-room C and C++ engine and game reimplementation (including `src/scripts/` for the level scripts).
- `port/` holds the native SDL3 port, renderer, audio synthesizer, launcher, mod runtime, and port overrides listed in [`port/overrides.json`](../port/overrides.json).
- `tools/` holds the build, verification, packaging, modding, and level-building tools.

Third-party runtime libraries linked into original executables (such as the Sony SDK, GCC/newlib runtime, and zlib) have no source in `src/`.

## Non-affiliation and trademarks

Open Blood Money is an independent project. It is not affiliated with, endorsed by, or sponsored by IO Interactive, Eidos, Square Enix, Feral Interactive, or Sony.

"Hitman" and "Hitman: Blood Money" are trademarks of their owner. Other product and company names mentioned in this repository belong to their respective owners.

## Repository licensing

The Open Blood Money codebase is licensed under the MIT License ([`LICENSE`](../LICENSE)). [`LICENSE-SCOPE.md`](../LICENSE-SCOPE.md) summarizes what the MIT License covers alongside the game-rendered artwork and third-party files:

- **MIT License**: the clean-room reimplementation in `src/` (including `src/scripts/`), the entire native port in `port/` (platform adapters, renderer, audio, launcher, mod runtime, port overrides in `port/overrides.json`, built-in and example mods, Lua API, shaders, mobile wrappers, and script SDK), `tools/` (including the Blender add-on in `tools/port/blender_addon/`), the build and CI files, generated original example geometry (`tools/port/scene/levels/showcase.glb`), and code samples in `docs/`.
- **No licence granted by this project**: the game-derived renders and screenshots listed above.
- **Third-party tracked files and notices**: [`THIRD-PARTY-NOTICES.md`](../THIRD-PARTY-NOTICES.md) lists the SIL Open Font License 1.1 notices for the Barlow and Inter fonts in `port/launcher/assets/` and reproduces the STLport, SGI and Hewlett-Packard notices for the template headers in `src/common/zstl/` and `src/libraries/STLport-4.6.1/`.

### Documentation

Documentation prose and images created by the project under `docs/` are licensed under the [Creative Commons Attribution 4.0 International License (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/). Code samples in `docs/` are licensed under the MIT License ([`LICENSE`](../LICENSE)).

[`docs/images/header.jpg`](images/header.jpg) and the screenshots under [`docs/development/port/images/`](../docs/development/port/images/) are excluded from CC BY 4.0.

## Licences of libraries built into releases

The port builds against pinned third-party libraries defined in [`port/port.json`](../port/port.json) and compiled by [`port/CMakeLists.txt`](../port/CMakeLists.txt), [`tools/port/setup_port.py`](../tools/port/setup_port.py), and [`tools/port/build_mobile.py`](../tools/port/build_mobile.py):

| Component | Version | Licence | How it is built |
| --- | --- | --- | --- |
| SDL3 | 3.4.18 | zlib License | Shared library on Linux (`libSDL3.so.0`), macOS (`libSDL3.0.dylib`) and Android (`libSDL3.so`); linked statically on Windows and iOS. Built with the changes in [`port/patches/sdl3/`](../port/patches/sdl3/), which mark the altered source |
| Dear ImGui | 1.93.0 | MIT License | Linked statically on all targets |
| Lua | 5.5.1 | MIT License | Linked statically on all targets |
| zlib and minizip | 1.3.1 | zlib License | `minizip` (`contrib/minizip/ioapi.c`, `unzip.c`) is linked statically on all targets; `zlib` is linked statically on Windows and dynamically against the system library on Linux, macOS, Android and iOS |
| FFmpeg (`libavformat`, `libavcodec`, `libswscale`, `libavutil`) | 9.0.2 | GNU LGPL 2.1 or later | Linked statically on all targets with LGPL-only options (`FFMPEG_OPTIONS` in `tools/port/setup_port.py`) |
| Barlow fonts | — | SIL Open Font License 1.1 | `Barlow-Medium.ttf`, `BarlowCondensed-SemiBold.ttf` and `BarlowCondensed-Bold.ttf`, embedded in the binary on all targets |
| Inter fonts | — | SIL Open Font License 1.1 | `Inter-Medium.ttf`, `Inter-Bold.ttf` and `InterDisplay-Black.ttf`, embedded in the binary on all targets |
| STLport / SGI / HP STL | 4.6.1 | STLport / HP / SGI notices | Reconstructed template headers in `src/common/zstl/` and `src/libraries/STLport-4.6.1/` compiled into the port (`THIRD-PARTY-NOTICES.md`) |

Build-time tools also pinned in `port/port.json` (DirectX Shader Compiler, SPIRV-Cross under the Apache License 2.0, zig, CMake and Ninja) are run during the build to compile shaders or cross-compile binaries and are not linked into release executables.

### FFmpeg source and relinking

Every desktop release archive carries the licence texts (along with `LICENSE`, `LICENSE-SCOPE.md` and `THIRD-PARTY-NOTICES.md`) in `licences/`. The Android APK carries them in `assets/licences/`, and the iOS IPA carries them in `OpenBloodMoney.app/licences/`.

The exact FFmpeg source tarball (`ffmpeg-9.0.2.tar.xz`) is available upstream at `https://ffmpeg.org/releases/ffmpeg-9.0.2.tar.xz`. `licences/FFmpeg.txt` lists the version, URL, SHA-256 checksum, configure flags (`FFMPEG_OPTIONS`) and the LGPL 2.1 text.

To rebuild and relink Open Blood Money with a modified FFmpeg:

- **Desktop (Linux, macOS, Windows)**: build your modified FFmpeg into a prefix directory and configure CMake on `port/` with `-DOB_FFMPEG_ROOT=<prefix>` (or replace the built libraries under `tools/third_party/port/ffmpeg-9.0.2` or `tools/third_party/port/windows-zig-0.17.1/prefix`), then rebuild `openbloodmoney`.
- **Mobile (Android, iOS)**: the Android release is a signed APK (`.apk`) and the iOS release an unsigned IPA (`-unsigned.ipa`). Cross-compile your modified FFmpeg with the target flags in [`tools/port/build_mobile.py`](../tools/port/build_mobile.py) into `tools/third_party/port/mobile/<target>/ffmpeg-9.0.2` (or pass `-DOB_FFMPEG_ROOT=<prefix>` to CMake) and run `python3 tools/port/build_mobile.py android` (using the Android SDK and NDK) or `python3 tools/port/build_mobile.py ios` (on macOS with Xcode) to produce a relinked package. The Android build signs the APK with your local Android debug key, or with your own key through `OB_ANDROID_KEYSTORE`; sign the IPA with your own signing identity for installation.

## Contributions

Contributions to the codebase are accepted under the MIT License ([`LICENSE`](../LICENSE)). Contributions to documentation under `docs/` are accepted under CC BY 4.0.

Contributors must not submit game data files (disc images, models, textures, audio, video, level archives or executables) or source code copied from leaked or proprietary sources of other releases.

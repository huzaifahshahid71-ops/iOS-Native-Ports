# Platform roadmap

Windows 0.1 is feature-complete for this release. Linux, Android and iOS build from the same
translated code; only Windows has been played past the opening.

## 0.2 and after

Definition of done for 0.2 is still the handoff: 2x/3x fades and edges fixed, 1x unchanged, all
existing packages rebuilt, new tag. Nothing on this list ships inside 0.2 unless it is free.

| Priority | Item | Effort | Why |
| --- | --- | --- | --- |
| P0 | Fade ghosting at 2x/3x | S | Blocks the 0.2 definition of done. |
| P0 | Jagged edges at 2x/3x | M | Same. Runtime-side, needs captures. |
| P0 | 0.2 packaging and tag | S/M | Same. |
| P1 | **HD texture pack install, all platforms** | L | Done: Windows, Linux, Android and iOS each install a .zip or folder, check the manifest and force it on. |
| P1 | **HD texture pack dump** | M | Done: `PS2_DUMP_TEXTURES` writes every replaceable texture as a PNG plus the manifest. Each launcher has **Make a pack...**. |
| P1 | **macOS release** | L | 0.2, not 0.3. See the macOS section below. |
| P2 | Support bundle button | S | One click writes log, settings and GPU info into a zip for issue reports. |
| P2 | Update check in the launcher | S | Read the latest GitHub release, show a quiet "0.3 is out" line. |
| P2 | Save slots with thumbnails | M | The F1 menu has one quick save today. |
| P2 | Frame pacing / latency validation | S | `PS2_FRAME_LATENCY` and the present queue, recorded per platform. |
| P3 | Real widescreen (Hor+) | M | Needs a game patch, not a stretch. `scripts/pnach.py` exists. |
| P3 | Extracted-disc / CHD installs | L | `tools/ps2_disc_toolkit` is the starting point. |
| P3 | Native VU1/IOP | L | Only if performance becomes the blocker. |
| P3 | Recomp Achievements | L | Not started; separate project. |

## Windows 0.1 — release candidate

- [x] Launcher, import, settings, bypass, exclusive/borderless full screen
- [x] Keyboard and gamepad editing in the launcher (arrows/Tab/Enter capture fixed)
- [x] Binding files ship with defaults and reload in-game within a second
- [x] Package, checksums, screenshots, release verifier, local Git history
- [ ] Play a battle (chapter 1)
- [ ] Listen to the audio by ear
- [ ] Save/load round trip through the game's own menu
- [ ] Disc 2 gameplay past boot
- [ ] Clean Windows account or second PC
- [ ] Create the GitHub repo/tag and upload the assets
- [ ] Replace the download table in `RELEASE-PAGE-0.3.md` with live URLs

## Linux — package built

- [x] Build the generated game + runtime with clang/CMake on Linux
- [x] Native Tk launcher: import, language, display/graphics, controls editors, play
- [x] Vulkan path, keyboard and controller input
- [x] Portable layout: `discs/`, `game/`, `launcher.ini`
- [x] Tar.gz + AppImage packages, checksums, README; boot-tested under WSLg
- [ ] Install on a clean distro and play a chapter
- [ ] Keep the same no-ISO, own-disc rules

## Android — APK built

- [x] arm64 NDK build of the runtime and generated C++
- [x] SDL2 + wgpu Vulkan Android surface
- [x] Controller support
- [x] SAF file picker that copies the ISO into app storage
- [x] Gradle project, icons, five-page rail launcher, debug-signed APK
- [x] Touch overlay (stick, face buttons, shoulders, Start/Select, tap-to-advance)
- [ ] Remove the runtime `clang++` path; ship precompiled code/VU coverage for unseen code
- [ ] Test 1x/720p on a real phone, then a mid-range device
- [ ] Install and sign-off notes for sideloading

## iOS — IPA built

- [x] Metal backend through wgpu + SDL2 iOS
- [x] Native UIKit launcher, Files import, local storage
- [x] Icons, Info.plist, unsigned IPA and packaging script
- [ ] Signing and install on a device (needs the user's certificate)
- [x] Touch overlay (stick, face buttons, shoulders, Start/Select, tap-to-advance) and controller support
- [ ] No JIT and no compiler on device: all reachable EE/VU code must be precompiled
- [ ] Memory/thermal testing on device
- [ ] Install notes; no App Store claim

## Shared prerequisite

The current runtime translates unseen code while it runs. Android and iOS cannot ship a
compiler on the device, so the mobile ports depend on complete precompiled coverage. That means
the battle and Disc 2 coverage work comes before mobile can be called finished.

## macOS — 0.2, not built yet, but not a port

macOS is a 0.2 item. It is recorded here so the shape of the work is known.

The runtime we build on already supports macOS. Do not budget this as "port the game".

What already exists upstream (`ps2-native-recomp`):

- `CMakeLists.txt` links Metal, QuartzCore, Foundation, CoreFoundation, IOKit and IOSurface on
  `APPLE`, and builds the tools and the runtime on `macos-15` arm64 in GitHub Actions.
- `host/window.cpp` creates a `SDL_MetalView` for Cocoa (and UIKit for iOS) and hands the layer to
  wgpu; `gpu.cpp` has the Metal surface source and the Apple storage-buffer limit fix (7 buffers
  in the GS pass against wgpu's Metal default of 4).
- `runtime/src/live_build.cpp` has a full `__APPLE__` branch: `.dylib`, `dlopen`, `_NSGetExecutablePath`.
- `scripts/fetch_wgpu.sh` already pins and checksums a `macos-aarch64` build.
- `host/crash.cpp` has arm64 and x86_64 Mach backends; RAM statistics read through Mach.
- There is an upstream macOS maintainer, and the Rebloom iOS build already proves the Metal path
  with this code base.

What is missing, in order:

- [ ] Reconcile `rebloom-changes.patch` with the local runtime tree (the tree has newer changes,
      including an `Android` surface kind and `host/touch.*`, that the patch does not carry).
- [ ] Add a macOS job to this repository's CI: checkout the runtime at the pinned commit, apply the
      patch, build arm64, run the GPU-free tests. First signal that the patch is Apple-clean.
- [ ] Build `SakuraWarsV` for arm64 and boot it on real hardware. Confirm no `MAP_JIT` issue: the VU
      path is a bytecode interpreter, and live translation shells out to `clang++`, so nothing needs
      a JIT entitlement. It does need Xcode Command Line Tools on the player's machine unless live
      translation is switched off and coverage is complete.
- [ ] Package as a `.app` (Info.plist, `.icns`, resources in `Contents/Resources`, saves in
      `~/Library/Application Support/Rebloom`). No `.app` target exists in CMake today.
- [ ] Launcher. The Windows launcher is WinForms and cannot be reused; `linux/launcher.py` is the
      closest base (tkinter, `open` instead of `xdg-open`). Budget a real layout/DPI pass.
- [ ] Decide signing. Unsigned builds need right-click Open or `xattr -d com.apple.quarantine`.
      Notarized builds need an Apple Developer Program membership, Developer ID, hardened runtime
      and `notarytool`.
- [ ] `recomplauncher.json`: add `system.macos.version` and a `.app` entry to `start.program`.
      The schema already supports both.
- [ ] Validate the 0.2 rendering fixes on Metal. The scale guard is backend-neutral; the GS
      bilinear/STQ work is not proven on Metal until someone looks at a fade.

Hardware is the gate, not code. GitHub can compile and run headless tests on macOS, but the
acceptance criteria are visual and a controller test. A Mac (or a tester) is required before
anything is called release-ready.

## HD texture packs

Both halves work. **Make a pack...** in a launcher's Texture pack section starts the game once with
`PS2_DUMP_TEXTURES` set and writes every texture the override path can replace into
`texture-dump/`: one PNG each at the texture's own size, plus `textures_index.tsv` with the content
key. Edit a PNG, keep the size rule (1x, 2x, 4x or 8x), then install the folder. All four launchers
install a `.zip` or folder, check the manifest and force it on at launch.

`docs/HD-TEXTURES.md` documents the format, the size and alpha rules, what the dump covers and does not,
and the log lines that prove it worked.

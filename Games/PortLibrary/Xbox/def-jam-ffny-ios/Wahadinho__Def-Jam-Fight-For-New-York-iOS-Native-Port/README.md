# Def Jam: Fight for NY — iOS & iPadOS Native Port

Static XBE recompilation of *Def Jam: Fight for NY* (Original Xbox) ported natively to **iOS and iPadOS** using **SDL3**, **Vulkan / MoltenVK (Metal)**, and custom **UIKit Liquid Glass** controls.

## Key Features
- **Locked 60 FPS on Apple Silicon:** Enabled Vulkan swapchain Triple Buffering (`minImageCount = 3` & `maximumDrawableCount = 3`), disabled background frame readback (`RECOMP_RECORD_FPS=0`), and compiled Release `arm64` binaries with `-O3 -ffast-math`.
- **Shaped Liquid Glass Touch Controls:** Action-shaped translucent buttons matching the Original Xbox layout (`Y` Punch, `X` Kick, `A` Grab, `B` Run, `RT` Block, `LT` Strong), grouped Left D-Pad, grouped Right Analog directional pad for Blazin' moves, and an interactive **Drag & Pinch-to-Resize Layout Editor**.
- **External Game Files via Apple Files App:** Supports lightweight `.ipa` sideloading where your extracted Xbox `game/` folder (`default.xbe`) lives inside `On My iPad / iPhone -> Def Jam FFNY -> game/`.


## iOS Launcher & Mod Manager
- **Open the Thunderstore community & Check for updates:** Opens the Thunderstore mod page or this repository's GitHub Releases directly in Safari / your default browser.
- **Open Mods Folder & Browse for ZIP...:** Opens the iOS **Files** app (`Def Jam FFNY/mods/`) or the native iOS Document Picker to select and extract downloaded `.zip` texture/language packs directly on-device.
- **Known Limitation (`Refresh catalogue`):** Fetching the live mod catalogue directly inside the launcher UI is not currently supported on iOS; use **Open the Thunderstore community** to download mod `.zip` archives in your browser and import them via **Browse for ZIP...** (or `prepare_ios_mods.sh` for Fighter packs).

## Building from Source (macOS)
1. Install Xcode, CMake, Ninja, and GitHub CLI (`gh`).
2. Clone this repository: `gh repo clone Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port`
3. Run the automated build script: `chmod +x scripts/build_ios_ipa.sh && ./scripts/build_ios_ipa.sh`
4. Sideload `DefJamFFNY-iOS-Lite.ipa` from your Desktop via SideStore, AltStore, FlairStore, Feather, TrollStore, or LiveContainer, then copy your extracted Xbox `game/` folder into the app's Documents directory.

## Credits & Acknowledgements
- **vyanhursky** — Original author of [DefJamFFNY-recomp](https://github.com), the static recompilation and PC enhancements for *Def Jam: Fight for NY*.
- **sp00nz** — Creator of `xboxrecomp` and the NV2A-to-Vulkan translation layer.
- **Khronos Group & MoltenVK** — Vulkan-to-Metal translation on Apple platforms.
- **libsdl-org / SDL3** — Cross-platform windowing, audio, and virtual gamepad input.
- **EA Chicago / AKI Corporation** — Original creators of *Def Jam: Fight for NY*.

## AI Assistance & Legal Notice
Parts of the iOS/iPadOS platform adaptation, Liquid Glass UIKit controls, build scripts, and documentation were developed with AI coding assistance and tested on real iPad hardware. This repository contains no copyrighted game files; you must provide your own legally dumped Original Xbox copy of *Def Jam: Fight for NY*.

## Mods & Custom Music
- Copy extracted **Texture Packs** or **Language Mods** into `On My iPad / iPhone -> Def Jam FFNY -> mods/`, then enable them in-game via **MENU -> Mods**.
- For **Fighter Mods** (e.g., custom characters like 2Pac with `fighters.json`):
  1. On macOS, run `./scripts/prepare_ios_mods.sh /path/to/fighter-mod.zip <mod-folder-id>` (this compiles the fighter resources into `~/Desktop/DefJamFFNY-iOS-Mods/`).
  2. Copy both `mods/` and `mod-manager/` from that output folder into `On My iPad / iPhone -> Def Jam FFNY` via Apple's **Files** app (no `.ipa` rebuild needed).
  3. **Adding more fighters later:** Keep the same output folder on your Mac and run `./scripts/prepare_ios_mods.sh` again with the next `.zip` — all enabled fighters will be merged together without affecting your `save/` folder.

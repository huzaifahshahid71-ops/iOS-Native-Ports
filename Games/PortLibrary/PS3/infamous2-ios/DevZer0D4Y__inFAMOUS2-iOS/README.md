# inFAMOUS 2 for iOS

*inFAMOUS 2* (PS3, 2011) as a native iPhone app. The game's PowerPC (PPU) and SPU code is translated
ahead of time and compiled for ARM64, and the RSX is drawn with Metal: no emulator, no interpreter, no JIT.
Built on [erikomis/infamous2-recomp](https://github.com/erikomis/infamous2-recomp) (the macOS port) and
the [ps3recomp](https://github.com/sp00nznet/ps3recomp) toolkit.

**No game or firmware files are included. You need your own copy of the game.**

Work in progress: it boots, plays the logos, menus, the intro comic, cutscenes and gameplay in the prologue
and New Marais. See [Status](#status).

## Features

- Native ARM64 code for the game's PPU threads, its SPU programs and SPURS job modules; firmware
  (liblv2, libsysmodule, libsre) in LLE, also translated
- Widescreen that fills the phone's screen (hor+ camera, HUD kept at 16:9), with a switch to turn it off
- Resolution 50–100 % with MetalFX upscaling, SMAA, 4× anisotropic filtering
- Frame rate: **Up to 30** or **Steady 20**; menus and movies at 30
- On-screen DualShock you can move, resize and fade (the slider button under Select/Start), with rumble on
  the phone's haptics; a Bluetooth controller takes over when connected
- The game's language follows the device's (menus, subtitles, movies; a dub you did not copy plays in English)
- The first-boot HDD install (~2.4 GB) is stored as APFS clones of the disc files: no extra space used
- Pauses in the background; shader cache and pipeline archive kept between runs

## What you need

- **inFAMOUS 2, European disc `BCES01143`, version 01.00**, as a folder dump (`PS3_GAME/...`). The app's
  code is compiled from this executable, so other releases do not run with this IPA (the source also
  builds for `NPUA80638` 1.03).
- The disc's `EBOOT.BIN` **decrypted** to `EBOOT.elf` on a computer, with [RPCS3](https://rpcs3.net):
  install the firmware (`rpcs3 --headless --installfw PS3UPDAT.PUP`), then
  `rpcs3 --decrypt PS3_GAME/USRDIR/EBOOT.BIN`.
- An iPhone with iOS 17 or later (A12 or newer). Tested on an iPhone 16 Pro Max; older phones are slower.
- About 10 GB free on the phone with the English dub (each further dub ~380 MB).

## Install

1. Download the IPA from [Releases](../../releases), then sign and install it with your usual tool
   (ESign, AltStore, SideStore, Sideloadly, ...).
2. Copy the game into the app's Documents (Files → On My iPhone → inFAMOUS 2):

   ```
   infamous2/vfs/PS3_GAME/...                the disc's PS3_GAME folder
   infamous2/vfs/PS3_GAME/USRDIR/EBOOT.elf   the decrypted executable, beside EBOOT.BIN
   ```

   From a Mac, `ios/tools/push_game_data_devicectl.py` sends it from the dump's `.7z` (or an extracted
   copy, `--local`) over USB or Wi-Fi and resumes where it stopped (`--langs english,italian,...` picks
   the dubs).
3. Open the app. The first start installs the game's HDD data, as on a PS3.

App name: **inFAMOUS 2**. Bundle ID: `com.devz.infamous2`.

Logs are written to `Documents/logs/` (`latest.log`). `Documents/env.txt` (one `NAME=value` per line)
overrides the built-in settings, which are described in [ios/README.md](ios/README.md).

## Status

- European disc `BCES01143` 01.00: everything lifted; boots to the 3D main menu, new game, the intro comic,
  the boat cutscenes and gameplay.
- iPhone 16 Pro Max: menus and movies at 30 fps; gameplay renders about 17–25 fps, so **Up to 30** is not
  reached in play. The SPU work (the Edge geometry job above all) is what limits the phone.
- Frame generation (30 shown from 15 rendered, with measured motion) is in the app but off by default: it
  flickers on effects and edges. `PS3_FRAMEGEN=1` in `env.txt` turns it on (experimental).
- Heartbeat rumble is off on the EU disc (its addresses are not mapped yet).

The full log of what changed in each build, with measurements, is in [ios/README.md](ios/README.md#status).

## Building from source

On a Mac with Apple silicon and Xcode:

```sh
tools/setup_toolkit.sh                         # ps3recomp fork + this port's patches (incl. iOS) in ./ps3recomp-fork
python3 -m venv .venv && .venv/bin/pip install -r ps3recomp-fork/requirements.txt
```

Build glslang 16.6.0, SPIRV-Cross (C API) and SDL3 as static arm64 iOS libraries into one prefix
([ios/README.md](ios/README.md#building-dependencies)), put the decrypted files in a work folder, then:

```sh
PREFIX=<ios prefix> IF2_EXE=BCES01143-01.00 ios/tools/lift_and_build_ios.sh <work>
ios/tools/make_ipa.sh <work>/build-ios/Infamous2Recomp.app inFAMOUS2-iOS.ipa <build number> [icon.png]
```

`<work>` holds `infamous2/game/EBOOT.elf` and the decrypted firmware modules
`infamous2/fw/{liblv2,libsysmodule,libsre}.prx`. The lift and the build stay in `<work>`: generated code
comes from the game and the firmware, so it never goes into this repository
(`scripts/install_hooks.sh` installs a pre-commit check that refuses game files and machine paths).

| Folder | What it is |
| --- | --- |
| [`ios/`](ios/README.md) | The iOS app: UIKit shell, touch controls, per-game CMake, toolkit patch, build and device tools |
| [`infamous2-lle/`](infamous2-lle/README.md) | The port's sources (shared with the Mac build) and its lifting tools |
| `tools/setup_toolkit.sh` | Clones the ps3recomp fork at the commit in use and applies the patches |
| [`launcher/`](launcher/README.md), [`infamous2/`](infamous2/README.md) | From the macOS port, kept as they were |

The macOS port's own README is [README-macOS.md](README-macOS.md).

## Credits

This port exists because of erikomis's macOS port, Ned Heller's ps3recomp, NoahBPeterson's inFAMOUS 1 fork
and the authors of the upstream pull requests it applies. The full list is in [CREDITS.md](CREDITS.md).

## License

MIT, see [LICENSE](LICENSE). inFAMOUS 2 © 2011 Sony Computer Entertainment America LLC, developed by
Sucker Punch Productions. This project is not affiliated with or endorsed by Sony or Sucker Punch.

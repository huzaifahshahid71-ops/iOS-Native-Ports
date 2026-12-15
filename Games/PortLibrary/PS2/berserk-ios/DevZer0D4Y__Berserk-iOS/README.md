# Berserk for iOS

*Berserk: Millennium Falcon Hen Seima Senki no Shou* (PS2, 2004) as a native iPhone and iPad app. The game's code is
translated ahead of time and compiled for ARM64: no emulator, no interpreter, no JIT. Built with
[PS2Apple](https://github.com/royilkom-alt/PS2Apple)'s static recompiler.

**No game files are included. You need your own copy of the game as an ISO.**

## Features

- Native ARM64 code for the game (EE), its IOP modules and its VU microprograms; the GS is drawn with Metal
- Widescreen 16:9 without stretching the 3D view, with menus and HUD optionally kept at 4:3
- Internal resolution 1×, 2× or 3×, at a fixed 30 FPS
- On-screen controls you can move, resize (50–150 %) and hide; Bluetooth controllers work too
- Cheats: infinite health, infinite EXP
- English or Italian through Wesker90's fan translation applied to your ISO

## Install

1. Download `Berserk-iOS-1.0.0.ipa` from [Releases](../../releases).
2. Sign and install it with your usual tool (AltStore, SideStore, Sideloadly, ESign, ...). Needs iOS or iPadOS 18 or later.
3. Copy your ISO to the iPhone (for example Files → On My iPhone → Berserk). Open the app, tap **Play** and select the ISO on
   first launch. The app remembers it, and the game saves to its own memory card.

App name: **Berserk**. Bundle ID: `com.devz.berserk`.

## Your disc

- **Japanese release, SLPM-65688**, as a complete ISO (4,273,537,024 bytes).
- **English or Italian:** apply *Berserk ps2 patch ENG/ITA v1.1* by Wesker90
  ([berserkdarkness.altervista.org](http://www.berserkdarkness.altervista.org)) to your ISO with xdelta3 or Delta Patcher, and
  select the patched ISO. The patch does not change the game's code, so the app accepts it.
- The Korean release (SLKA-25213) has different code and is not in this build.

## Settings

The launcher's **Mods** tab:

| Switch | What it does |
| --- | --- |
| Widescreen 16:9 | Community widescreen patch: wider field of view, shown at 16:9 without stretching. Films stay 4:3. |
| Keep menus and HUD at 4:3 | With widescreen on, text, menus and the HUD keep their shape instead of being stretched. |
| Internal resolution | 1× is coolest, 2× is recommended, 3× runs hot in combat. |
| Cheat · Infinite health | The health gauge never goes down. |
| Cheat · Infinite EXP | EXP stays at 999999. |

## Building from source

See [Backend/ports/berserk/README.md](Backend/ports/berserk/README.md) for how the port works and how to build it. In short,
on a Mac with Apple silicon and Xcode, from `Backend`:

```sh
python3 ports/berserk/port.py build --iso Berserk-J.iso --out out --build 1
```

A build can also carry the translations and the HD texture pack as switches (`--mods`); those builds contain data from your
disc and a third-party pack, so keep them for yourself.

`scripts/check_private.sh` (installed as a pre-commit hook by `scripts/install_hooks.sh`) refuses commits that would add disc
images, executables, generated game code or other game data.

## Credits

- [PS2Apple](https://github.com/royilkom-alt/PS2Apple) by AppleJr (MIT); its own README is kept as
  [PS2Apple-README.md](PS2Apple-README.md)
- [ps2-native-recomp](https://github.com/exoteric33/ps2-native-recomp) by Samir Nuri and exoteric33 (MIT)
- Widescreen patch: Arapapa ([PCSX2 patches](https://github.com/PCSX2/pcsx2_patches))
- English and Italian translations: Wesker90
- MPEG decoder tables adapted from [Play!](https://github.com/jpd002/Play-) (BSD-2-Clause); SDL3, wgpu-native and xxHash under
  their own licenses ([licenses](licenses/README.md), [app notices](Backend/ports/berserk/ios/Licenses))

## Legal

Berserk is © Kentaro Miura / Hakusensha. The game is © Sammy / Yuke's. PlayStation is a trademark of Sony Interactive
Entertainment. This project is not affiliated with or endorsed by any of them. It contains no game data: use your own disc.

The source is under the MIT license ([LICENSE](LICENSE)); third-party components keep their own licenses.

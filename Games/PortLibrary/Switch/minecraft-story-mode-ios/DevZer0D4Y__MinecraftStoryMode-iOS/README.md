# Minecraft Story Mode for iOS

A static recompilation of **Minecraft: Story Mode - The Complete Adventure** (Nintendo Switch) into a native iPhone /
iPad app. The game's own AArch64 code is lifted to C ahead of time and compiled for iOS; its NVN graphics run on Metal,
its services on a small Horizon runtime. It is not an emulator.

**No game files are included, and none are in this repository.** You need your own copy of the game (the Switch
version, 1.0.0, title `010059C002AC2000`) and the keys of your own console. The recompiled code is built on your Mac from
your files, and the IPA it makes holds that code: it is for your own device; don't share it.

## Features

- **Touch screen like the Switch in handheld mode**: the game's own touch support (menus, dialogue choices, walking,
  quick-time events). There is no on-screen controller; a game controller works too.
- **Fills the whole screen without stretching**: the game renders at your screen's own shape (about 1568 x 720 on a
  19.5:9 iPhone), cutscenes are no longer held at 16:9, and the game's 16:9-sized full-screen layers (title backdrop,
  fades, the dimming behind menus, the cutscene border) are carried out to the screen's edges.
- 60 fps cap.
- **Imports your dump on the phone**: tap *Import* in the launcher and pick your NSP, NSZ, XCI or XCZ together with
  your `prod.keys` (or put them in Files → On My iPhone → MCSM). It is decrypted and unpacked on the
  device; afterwards the launcher offers to delete the dump to free its space.
- A launcher that checks your game files and shows your save folder.
- **Your save in a folder**: the game's save data is `Save/` in the app's Documents (Files app → On My iPhone →
  MCSM → Save).
- Resolution set automatically (up to 900 lines, lowered when the phone gets hot), a Sharpness slider, a
  30 / 60 fps choice, an on-screen frame-rate counter (*Show FPS*), controller support.
- Offline: the game's network features (Telltale account, sharing) report no connection.

## Building (on a Mac with Xcode)

1. **Extract your game** from your own NSZ / NSP with your own `prod.keys`:

   ```
   python3 -m venv venv && venv/bin/pip install nsz cryptography zstandard unicorn capstone lz4 pillow
   venv/bin/python tools/nsz_extract.py "Minecraft Story Mode.nsz" prod.keys work
   ```

   This writes `work/exefs` (the code) and `work/romfs` (the game data).

2. **SDL3 for iOS** in one folder (`include/`, `lib/`): SDL 3.4+ built for `iphoneos` (static `libSDL3.a`).

3. **Build the IPA:**

   ```
   GAME=work DEPS=<that folder> PY="venv/bin/python" ios/build.sh
   ```

   The first build lifts the game's code to C and compiles the generated files (minutes). `ICON=<png>` uses your own
   app icon (it isn't kept in this repository).

4. **Install** the IPA with your sideloading tool (ESign, AltStore, SideStore, Sideloadly). Let it keep the
   *Increased Memory Limit* and *Extended Virtual Addressing* entitlements. The bundle ID is
   `com.devz.mcsm` and the app is named MCSM on the home screen.

5. **Add the game data**: open the app, tap *Import* and pick your dump and `prod.keys` in the file picker (both at
   once), or copy them into the app's folder in the Files app first. It needs about the dump's size free again (the dump
   itself can live on iCloud Drive or a USB drive). Already extracted? Copy `exefs/` and `romfs/` into the app's `game`
   folder instead, or over USB: `ios/push-game-files.sh work`.

## Running it on a Mac (development)

Needs SDL3 and FFmpeg from Homebrew. `make gen GAME=work && make -j8`, then `build/mcsm work`. `MCSM_ASPECT=2.1727`
renders at an iPhone's shape, `MCSM_OFFSCREEN=1` without a window, `MCSM_INPUT_LIVE=<file>` takes commands such as
`TOUCH_<x>_<y>:<frames>` while it runs.

## How it works

- `tools/` — the recompiler: `gen.py` / `lifter.py` lift each module (`main`, `sdk`) to C; `nsz_extract.py` reads
  your NSZ / NSP; `builds.py` / `patches_mcsm.py` hold the per-build knowledge; `modules.py` lists what a dump's
  modules import from each other.
- `runtime/` — the Horizon kernel and services (`kernel.c`, `ipc.c`, `services/`), host implementations of SDK
  libraries (`hle/`: NVN bootstrap, `vi`, touch screen, `setjmp` / `longjmp` for the game's Lua, the 2018 SDK's
  address space, offline network), the NVN → Metal renderer and the Maxwell shader translator (`nvn/`).
- `ios/` — the app: launcher, the on-device importer (`importer.c`: NSP / NSZ / XCI / XCZ, NCA decryption, NCZ
  streams), the frame-rate counter, build and packaging scripts.
- `tools/check_private.sh` refuses a commit holding game files, keys or generated code (`tools/install_hooks.sh`
  installs it as the pre-commit hook).

## Credits

- **[LAS Recomp](https://github.com/peiikai/LASRecomp)** (MIT, Peiikai): the recompiler, the runtime and the NVN-on-Metal
  renderer this port is built from (`LICENSE.LASRecomp`).
- **[nxnative](https://github.com/seedds/nxnative)** (MIT, seedds): its notes and host code were a reference for SDK
  behaviour.
- **SMAA** (MIT, `third_party/smaa`), **zstd** (BSD, Meta; its decoder in `third_party/zstd`), **SDL3** (zlib).

Minecraft is © Mojang Studios / Microsoft; Minecraft: Story Mode was developed by Telltale Games. This project is not
affiliated with them or with Nintendo.

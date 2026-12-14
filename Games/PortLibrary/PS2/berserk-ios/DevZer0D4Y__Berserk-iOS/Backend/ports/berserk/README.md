# Berserk for iPhone and iPad (native)

*Berserk: Millennium Falcon Hen Seima Senki no Shou* (PS2, 2004) as a native iOS app, built with PS2Apple's static recompiler.

## What "native" means here

| PS2 part | In this app |
| --- | --- |
| EE (main CPU): the game's code | translated to C++ ahead of time, compiled for ARM64. The analysis alone finds every function the executable can reach: calls, address constants, tables of virtual functions and constructors, and functions that only a computed pointer reaches; the desktop runs found no further entry point |
| IOP modules (pad, memory card, Sammy's sound driver, CRI ADX, ...) | captured during the build's desktop run, translated to C++ (`recomp/iop_recomp.py`), compiled for ARM64; the IOP interpreter is compiled out (`PS2_IOP_NATIVE`) |
| VU0/VU1 microprograms | taken from the executable itself (`microcode.py`: the game keeps all its microcode there as VIF MPG packets; every combination of the pieces that share VU memory), plus what the desktop run uploaded; compiled with `vurecomp --snapshots`. A piece the game uploads at another address runs the code compiled for it, relocated. The VU interpreter is compiled out (`PS2_VU_NATIVE`) |
| GS, SPU2, IPU, DMA, kernel | the engine's C++ and Metal compute implementation of the hardware |

There is no interpreter and no JIT in the app. The build runs the game once more on the Mac with the same restriction and
fails if any guest code would need one (the "native-only desktop check").

## Discs

Each release's game code is compiled into the app from that release's boot executable; the app picks the compiled code that
matches the ISO selected in Files:

- **Exact match** (boot executable SHA-256): the releases the app was built with.
- **Same code, different data**: any other ISO whose boot executable has byte-identical code where the compiled code lies (the app
  stores those ranges and their hashes). This covers copies already translated with the Wesker90 patches (they do not touch the
  executable) and editions that only change data.
- **Different code** (e.g. the Korean release, unless it was built in): refused with a message. There is no interpreter to run code
  that was not compiled.

Building in a release without its 4 GB disc: `--elf SLKA_252.13` compiles it from its boot executable alone (a few MB). It is
translated statically, the entry points the Japanese disc's desktop run found are located in it by an address-independent
signature, and its VU programs and IOP modules use the compiled ones when they are the same (matched by content at run time). Such a
release is not run on the desktop before it is packaged; anything it needs that was not compiled stops the game with its address.

## Extras (Settings → Mods)

| Switch | What it does |
| --- | --- |
| Widescreen 16:9 | PCSX2 community patch (camera field of view 0.8 → 0.6), compiled into both versions of the two instructions it changes and chosen at start. The picture is shown at 16:9 without stretching the 3D view; films stay 4:3. |
| Keep menus and HUD at 4:3 | With widescreen: the 2D the game draws flat on the screen (text, portraits, gauges, minimap, menus) is narrowed to 3/4 about the middle, so it is not stretched; full-screen backdrops stay full width. |
| Internal resolution | 1×, 2× or 3× of 640x448, drawn on the GPU. 2× holds 30 FPS on recent iPhones; 3× runs hot in combat. |
| Cheat · Infinite health | The health gauge is never subtracted from (compiled into the game code as a switch). |
| Cheat · Infinite EXP | Keeps EXP at 999999 while it is on. |
| Translation | *Builds made with `--mods` only.* Original, English or Italian (fan translations by Wesker90, v1.1). Japanese disc only. Applied as a sector overlay over your ISO: your file is never modified. |
| HD texture pack | *Builds made with `--mods` only.* Community HD textures in PCSX2 format, sampled at their own resolution (up to 4× the original). A texture is hashed again only when the GS memory pages it lies in were written. |

The game runs at a fixed 30 FPS (the rate it was made for). The on-screen controls can be moved, resized (50–150 %) and hidden
per group in the controls editor; a Bluetooth controller works too.

The published IPA carries no disc data and no third-party packs, so it has no Translation or HD switch: for English or Italian,
apply Wesker90's v1.1 xdelta patch to your own ISO (with xdelta3 or Delta Patcher) and select the patched ISO. The patch does not
change the boot executable, so the app accepts the patched ISO as it is.

## Building

Needs a Mac with Apple silicon, full Xcode (iOS SDK), CMake, Ninja and Python 3.12 or later (Homebrew's `python@3.12` is used
by default; point `PS2APPLE_PYTHON` at another one). Run from `Backend`:

```sh
python3 ports/berserk/mods.py overlay --iso Berserk-J.iso --patch Berserk_ps2_patch_ENG.xdelta --out mods/eng.bkov
python3 ports/berserk/mods.py overlay --iso Berserk-J.iso --patch Berserk_ps2_patch_ITA.xdelta --out mods/ita.bkov
python3 ports/berserk/mods.py textures --pack Berserk.rar --out mods/Textures --max-scale 4
python3 ports/berserk/port.py build --iso Berserk-J.iso [--iso Berserk-K.iso | --elf SLKA_252.13] --mods mods --out out --build 1
```

The `mods.py` steps and `--mods` are optional: without them the build is the same app as the published IPA. A build with
`--mods` holds sectors of your disc and a third-party texture pack: keep it for yourself. The translation overlays need the
complete, unmodified Japanese ISO (4,273,537,024 bytes). `--workspace` (default `~/Library/Application Support/PS2 Native Easy
Builder`) holds the intermediate files, a few GB. Sign and install the IPA as any PS2Apple build, then select your ISO in
Files on first launch.

## Credits

Engine: PS2Apple / ps2-native-recomp (MIT). Widescreen patch: Arapapa (PCSX2 patches). Translations: Wesker90
(berserkdarkness.altervista.org). Texture hashing follows PCSX2's texture replacement format (GPL-3.0). xxHash (BSD-2-Clause).

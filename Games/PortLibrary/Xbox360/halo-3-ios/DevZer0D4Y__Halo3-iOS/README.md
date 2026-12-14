# Halo 3 for iOS

Halo 3 (Xbox 360) running natively on iOS. The game's code is statically
recompiled to ARM and its graphics are translated to Metal; there is no
emulator. Campaign, multiplayer menus, Forge and Theater work, with touch
controls or a controller.

This is an iOS port of [halo-3-recomp](https://github.com/george0815/halo-3-recomp)
by George Hunter Shipman.

**No game files are included.** You need your own copy of Halo 3 for Xbox
360, dumped from your own disc ([how to dump it](docs/DUMPING.md)).

**[Download the latest release](https://github.com/DevZer0D4Y/Halo3-iOS/releases/latest)**

## Requirements

- iPhone or iPad on **iOS 17 or later**, with about 6 GB free. Tested on an
  iPhone 16 Pro Max.
- A sideloading app: ESign, AltStore, SideStore or Sideloadly.
- Your own dump of **Halo 3, Europe/Canada disc**, with no title update. The
  released IPA was built from that disc's `default.xex`
  (SHA-1 `4b2413dc59781982469292c9a08cf13f0528a341`). Other discs and versions
  are untested and may not start. To use another one, build the IPA yourself
  (see [Building](#building)).

## Installing

### 1. Install the IPA

Download `Halo3.ipa` from the [release](https://github.com/DevZer0D4Y/Halo3-iOS/releases/latest)
and sign it with your sideloading app. The signature must keep the app's two
entitlements, **extended virtual addressing** and **increased memory
limit**: the game needs a 4 GB address space and won't start without them.

### 2. Open the app once

Launch Halo 3. With no game files it says *"Copy your own Halo 3 files into
this app's folder"*. That's expected: the app has now created its folder.
Close it.

### 3. Get the files from your disc

You need the disc's contents as plain files. From an ISO of your disc, on a
Mac or PC with Python 3:

```sh
git clone https://github.com/DevZer0D4Y/Halo3-iOS
python3 Halo3-iOS/tools/xdvdfs_extract.py "Halo 3.iso" Halo3-files
```

`extract-xiso` and `xdvdfs` work too. If you copied the disc with a modded
console (Aurora/FSD, XeXMenu), you already have the files.

### 4. Arrange them like this

`default.xex` goes at the **top** of the app's folder. **Everything else from
the disc goes inside a folder named `game`:**

```
Halo 3            (the app's folder)
├── default.xex
└── game/
    ├── maps/
    ├── bink/
    ├── waves/
    ├── WaveShell-Xbox.dll
    └── WavesLibDLL.dll
```

Don't add a `default_patched.xex` or any title update files: the app would
load them instead, and the released IPA doesn't match them.

### 5. Copy them to the iPhone

Pick one:

- **Mac:** connect the iPhone, open it in **Finder** → **Files** tab, and
  drag `default.xex` and the `game` folder onto **Halo 3**.
- **Windows:** in the **Apple Devices** app (or iTunes) → your iPhone →
  **Files** / **File Sharing** → **Halo 3** → add `default.xex` and the
  `game` folder.
- **On the iPhone:** put the files on a USB drive or in iCloud Drive, then in
  the **Files** app copy them into **On My iPhone → Halo 3**.

The copy is about 5 GB, so give it a few minutes.

### 6. Play

Open Halo 3. The first launch after an install says *"Preparing shaders"* for
a moment, then the game starts. Later launches are quicker.

### Troubleshooting

- *"Copy your own Halo 3 files…"* still appears: `default.xex` isn't at the
  top of the folder, or `game/maps` is missing (often an extra folder level,
  such as `game/Halo3-files/maps`).
- The app closes right away: check that the signature kept both
  entitlements, and that the disc is the Europe/Canada version.
- Each run writes `h3recomp.log` into the app's folder. Attach it to bug
  reports, with a screenshot.

## Controls

**Touch:** an on-screen gamepad (move stick, look by swiping, fire, jump,
grenades, reload, melee, swap, equipment, Start and Back). It hides while a
controller is connected.

**Controllers:** any controller iOS supports (Xbox, PlayStation, MFi, phone
controllers such as GameSir), with rumble. Buttons are read by position, as on an
Xbox pad. Some phone controllers report them differently: **hold both stick
clicks (L3 + R3) for one second** to switch to the next layout. A message
names it, and the choice is remembered:

1. Standard
2. A/B and X/Y swapped
3. Bumpers and triggers swapped
4. Face buttons, bumpers and triggers swapped
5. Sticks swapped

Halo 3's own schemes (Settings → Controls: Bumper Jumper, Southpaw...) apply
on top of the layout.

## Saving

On the console, Halo 3 only writes its *Resume Solo Game* save when you pick
*Save and Quit*. iOS closes apps without warning, so this port copies every
campaign checkpoint into that save as soon as the game has written it, and
again when the app goes to the background. To continue, pick **Resume Solo
Game** from the main menu. Starting a new campaign replaces it, as on the
console.

Your profile (Halo's settings, controls, emblem, unlocked missions) is saved
as you change it. Everything lives in the app's `hdd/` folder: back that up
to keep your progress when you reinstall.

## Performance

The game runs at 30 fps, like the console. Shaders are prepared on the
first launch after an install. A shader met for the first time later is
built in the background, so an object may take a moment to appear instead of
the game freezing. Busy areas can dip into the 20s.

## Known issues

Some graphical glitches remain on iPhone. They come from translating the
Xbox 360's GPU to Apple's, not from the game, and they don't affect saving or
progress:

- **Lighting patches on faces and objects.** Halo 3 draws characters and
  objects twice. A first pass lays down depth and base colour; a second pass,
  with a different vertex shader, adds lighting only where its depth exactly
  matches the first. The Xbox 360's GPU produces bit-identical depth for both
  passes. Apple's GPUs compile the two shaders with their own compiler and
  floating-point hardware, and on some triangles the second pass lands a few
  bits behind and is dropped, which shows the unlit colour (bright or orange
  patches). Strict vertex math and a small depth tolerance reduce it, but a
  bit-exact match can't be guaranteed on every GPU and iOS version.
- **Square artifacts in a few cutscenes.** The Xbox 360 renders into 10 MB of
  on-chip EDRAM, which is emulated on top of Apple's tile-based GPUs. Newer
  chips (A15 / M2 and later) compress render targets in 32×32 tiles and
  handle them differently from older ones, so rare black or unlit squares
  can show on characters in some scenes.
- **Forge.** Objects can look unlit or flicker for a moment while a new
  shader is built.

## Building

Build your own IPA from your own disc on a Mac (Apple Silicon, Xcode with the
iOS SDK, CMake, Ninja, Python 3):

1. Put your `default.xex` in `private/` and the rest of the disc in
   `private/game/` ([dumping guide](docs/DUMPING.md)).
2. `tools/recompile.sh`: recompiles the game's code to C++, after applying
   this port's XenonRecomp fixes (`tools/patches/xenonrecomp-h3.patch`).
3. `ios/build.sh` (optionally `ICON=<square image>`): builds the IPA.

Details, dependencies and the differences from the PC build are in
[ios/README.md](ios/README.md). The IPA contains code recompiled from your
game: keep it for your own devices.

The PC build (Linux/Windows, Vulkan) from the original project is described
in [docs/PC.md](docs/PC.md).

## Credits

- [halo-3-recomp](https://github.com/george0815/halo-3-recomp) by George
  Hunter Shipman: the recompilation, runtime and PC port this is built on
- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) by hedge-dev: the
  PowerPC to C++ recompiler
- [Xenia](https://github.com/xenia-project/xenia): the reference for Xbox 360
  kernel and GPU behaviour
- [SDL](https://github.com/libsdl-org/SDL), [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross),
  [glslang](https://github.com/KhronosGroup/glslang) and
  [FFmpeg](https://ffmpeg.org)

## License

MIT, see [LICENSE](LICENSE). Halo is a trademark of Microsoft. This project
is not affiliated with or endorsed by Microsoft, Bungie or 343 Industries,
and it contains no game files.

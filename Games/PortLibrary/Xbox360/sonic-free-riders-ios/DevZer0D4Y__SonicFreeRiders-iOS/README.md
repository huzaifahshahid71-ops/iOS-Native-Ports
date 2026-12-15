# Sonic Free Riders for iPhone and iPad

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3818-sonic-free-riders/)

A static recompilation of *Sonic Free Riders* (Xbox 360 Kinect, 2010) for iOS, based on
[Free Riders Recompiled](https://github.com/YuutaTsubasa/Free-Riders-Recompiled) by YuutaTsubasa.
The game's PowerPC code is translated ahead of time to C++ and compiled for arm64, and runs on a
runtime that provides the Xbox 360 kernel, audio, input, the Kinect and graphics (Vulkan on Metal
through MoltenVK). No Kinect is needed: races are played with touch controls, tilt or a controller.

**No game content is included. You need your own copy of the Xbox 360 game.**

## Requirements

- An iPhone or iPad with an A15 Bionic or newer (iPhone 13, iPad mini 6th generation and later)
  and iOS 15 or later.
- *Sonic Free Riders (USA, Europe)* for Xbox 360: a disc image (ISO) or a folder with the disc's
  files. The app checks the game's `default.xex` (SHA-256
  `3d58636bec9b92948f7dbe423c0aa96753349ba014194c4e62d2f809c14643a7`); other releases are turned
  away.
- About 4 GB of free space while installing; the game takes about 2 GB afterwards.

## How to play

1. **Download** `SonicFreeRiders-iOS-1.0.0.ipa` from the
   [latest release](https://github.com/DevZer0D4Y/SonicFreeRiders-iOS/releases/latest) (or build it
   yourself, see [Building](#building)).
2. **Install it** with a sideloading tool: AltStore, SideStore, Sideloadly, ESign or TrollStore.
   The IPA is unsigned; the tool signs it. Your game files and saves are kept when you re-sign it.
3. **Copy the game to the device**, for example into the app's folder in the Files app
   (On My iPhone > Free Riders).
4. Open the app, choose **Install from a disc image or folder**, and pick the image or folder. The
   launcher copies the game's files into the app; the image or folder can be deleted afterwards.
5. Press **Start game**.

Saves, settings and `game.log` are in the app's Documents folder, visible in the Files app.

## Controls

Without a controller, translucent touch buttons cover the game's actions. They hide while an
MFi, Xbox or PlayStation controller is connected.

| Touch | Controller | In a race |
|---|---|---|
| Left half of the screen (stick) | Left stick | Lean to turn; spin in the air for tricks |
| A | A | Hold to crouch, release to jump |
| X | X | Kick dash |
| B | B | Brake; grab rails and poles |
| Y | Y | Switch stance |
| LB / RB | LB / RB | Power skills |
| RT | RT | Use an item |
| Right stick | Right stick | Reach for rings at your side (left/right), raise your hands (up) |
| START | Start | Pause |

**Tilt to steer** (in the launcher's Controls page) turns while you tilt the device. In menus,
the touch stick and buttons work like a controller's D-pad and buttons.

## Settings for slower devices

The launcher's Graphics page sets the rendering resolution. On a device that cannot keep 60 fps, races
keep real time by drawing fewer frames.

Test options for troubleshooting go in a file named `extra.env` in the app's Documents folder,
one `NAME=VALUE` per line; they apply at the next start. For example,
`SFR_RACE_SKIP_DRAWING=0` makes frames that are not shown run all of their drawing work.

## Building

On an Apple Silicon Mac with Xcode, CMake 3.25+, Ninja and Python 3, with your own disc:

```bash
python3 scripts/bootstrap.py
python3 scripts/fetch_ios_dependencies.py
ios/build_ios.sh "path/to/Sonic Free Riders.iso"   # or a folder with the disc's files
```

The IPA is written to `out/ios/`. Details: [docs/ios.md](docs/ios.md) and
[docs/building.md](docs/building.md).

## Credits

- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) and
  [XenosRecomp](https://github.com/sonicnext-dev/XenosRecomp): the PowerPC and
  shader recompilers.
- [Unleashed Recompiled](https://github.com/hedge-dev/UnleashedRecomp) and
  [Marathon Recompiled](https://github.com/sonicnext-dev/MarathonRecomp): the
  ports this project learned from (runtime layout, graphics, the launcher's
  shape). None of their art is used; the launcher's art and sounds are drawn
  and synthesized by its own code.
- [Plume](https://github.com/renderbag/plume) (rendering),
  [SDL](https://www.libsdl.org) (Linux and Android), [Dear ImGui](https://github.com/ocornut/imgui)
  (launcher), [DirectX Shader Compiler](https://github.com/microsoft/DirectXShaderCompiler)
  (through [dxc-bin](https://github.com/renderbag/dxc-bin)).
- [Xenia](https://github.com/xenia-project/xenia): reference for the Xbox 360
  kernel's behaviour and GPU texture formats/layouts.
- [Xenia Canary's netplay build](https://github.com/AdrianCassar/xenia-canary)
  (`netplay_canary_experimental`, BSD licence): reference for the Xbox LIVE
  structures and message numbers online play answers. None of its code is used.
- [ONNX Runtime](https://github.com/microsoft/onnxruntime) (camera pose inference),
  [OpenCV Zoo](https://github.com/opencv/opencv_zoo) and
  [MediaPipe](https://github.com/google-ai-edge/mediapipe) (person detection and
  3D pose models). Dependency versions and licences: [THIRD_PARTY.md](THIRD_PARTY.md).
- [No Kinect Patch](https://gamebanana.com/mods/456720) by Rei-SanTH (tested
  by SmileyWorld, MagicShad and ivaschia): its reverse-engineering notes showed
  where the game reads the Kinect's voice commands and hand cursor, which
  guided the Kinect emulation here. The patch is licensed CC BY-NC-ND 4.0;
  none of its code or files are used or included.

### Contributors

- [knuckleslee](https://github.com/knuckleslee): code and research — D3D12 on Windows 10 ([#14](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/14)), the Avatar's body
  type ([#15](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/15)), playing with a real Kinect ([#21](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/21)), the benchmark workflow ([#51](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/51)), the pause gestures, steadier menus, window statistics, adjustment windows and save folder ([#99](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/99)–[#104](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/104)), and detailed
  performance measurements on a 4-core PC that led to faster races ([#33](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/33), [#52](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/52), [#62](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/62), [#65](https://github.com/YuutaTsubasa/Free-Riders-Recompiled/issues/65)).
- Players who reported problems, sent logs and crash dumps, and tested fixes: [Anim233](https://github.com/Anim233), [dareon88](https://github.com/dareon88), [Didgo1](https://github.com/Didgo1), [Diego-Yoshi](https://github.com/Diego-Yoshi), [francisc0frank0](https://github.com/francisc0frank0), [Infeernuss](https://github.com/Infeernuss), [Janybrito](https://github.com/Janybrito), [Joka2010](https://github.com/Joka2010), [JolTH-dot](https://github.com/JolTH-dot), [KillerBunny12](https://github.com/KillerBunny12), [Koyurofox](https://github.com/Koyurofox), [Larry654](https://github.com/Larry654), [MegaCrashFan](https://github.com/MegaCrashFan), [Minuteworld94](https://github.com/Minuteworld94), [mymes1](https://github.com/mymes1), [shiny-ribbon](https://github.com/shiny-ribbon), [tameradel578-cmyk](https://github.com/tameradel578-cmyk).

- [Free Riders Recompiled](https://github.com/YuutaTsubasa/Free-Riders-Recompiled) by
  YuutaTsubasa and its contributors: the recompilation, runtime and launcher this port is built on.

*Sonic Free Riders* is © SEGA. This project is not affiliated with or endorsed by SEGA or
Microsoft. The app icon uses the game's promotional artwork.

## License

The project's code is licensed under the GNU General Public License v3.0 or later
([COPYING](COPYING)). Licences and exact revisions of dependencies:
[THIRD_PARTY.md](THIRD_PARTY.md), [config/dependencies.lock.json](config/dependencies.lock.json).
The game's own code and data remain SEGA's and are not covered by that grant.

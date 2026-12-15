# SEGA Superstars Tennis for iOS

A native iPhone and iPad port of **SEGA Superstars Tennis (Xbox 360, 2008)**, built by statically recompiling the original PowerPC code to arm64 with [ReXGlue](https://github.com/rexglue/rexglue-sdk). Graphics run through Vulkan on Metal using MoltenVK. Based on [Sega Superstars Tennis ReMatch](https://github.com/m1ndcrap/Sega-Superstars-Tennis-ReMatch) by m1ndcrap.

**You need your own copy of the Xbox 360 game. Game assets and disc images are not included.**

**[Releases](https://github.com/DevZer0D4Y/SegaSuperstarsTennis-iOS/releases)** · [Changelog](CHANGELOG.md) · [Detailed guide](ios/tennis/README.md)

If you want to support me and remain up-to-date about this and other projects, you can in different ways:

Ko-Fi: https://ko-fi.com/dev_zer0

Discord: https://discord.gg/uFChheZEWX

YouTube: https://www.youtube.com/@develop_erZ

## Features

- Direct Xbox 360 ISO/XISO loading, without extracting the disc.
- Support for extracted game files.
- Matches at up to 60 FPS on recent iPhones, capped at 60.
- On-screen touch controls and controller support (MFi, Xbox, PlayStation).
- Pause and resume when switching apps or locking the phone; the picture stays sharp after notifications, Control Center and screenshots.
- The game's language follows the device: English, French, German, Spanish or Italian.
- Persistent shader and pipeline caches across launches.
- Apple Game Mode support on compatible devices and iOS versions.

## Requirements

- An iPhone or iPad running **iOS/iPadOS 15 or later**, with an A15 Bionic or newer recommended. Development and playtesting have used an **iPhone 14 Pro Max**.
- Your own Xbox 360 copy of *SEGA Superstars Tennis* (title ID **534507F5**), as an ISO/XISO or extracted disc files.
- About **4 GB** of free storage for the game data. Importing an ISO copies it into the app's storage.
- A sideloading tool to sign and install the IPA, such as ESign, AltStore, SideStore or Sideloadly.

A controller is recommended, but the game can also be played with touch controls.

## Installation

1. Obtain the IPA from a [release](https://github.com/DevZer0D4Y/SegaSuperstarsTennis-iOS/releases) or [build it from source](#building).
2. Sign and install it with your preferred sideloading tool. With ESign, import the IPA, then sign and install it inside ESign.
3. Open **Superstars Tennis** and tap **Choose ISO**.
4. Select your Xbox 360 ISO/XISO in the Files app. Wait for the import to finish, then the game starts.

To update an existing installation, use the same signing identity and bundle identifier (`com.devz.sstrematch`) to keep the app's data.

### Game files

You can also copy an image named `game.iso` (or `game.xiso`) into **Files → On My iPhone → Superstars Tennis**. The app reads it directly, and it takes priority over extracted files.

For an extracted disc, place the files in `game/`, with `default.xex` directly inside that folder:

```text
Superstars Tennis/
├── game.iso              Imported disc image, if using an ISO
├── game/                 Extracted disc files, if using a folder
│   ├── default.xex
│   ├── RESOURCE.PAC
│   ├── resource/         Movie, Sound, ShaderCache
│   └── Media/
├── userdata/             Saves and profile data
├── cache/                Shader and pipeline caches
└── sst_rematch.toml      Settings
```

Keep the disc's original paths and file names. The `$SystemUpdate` folder is not needed. The app creates `userdata/`, `cache/` and `sst_rematch.toml`.

## Playing and settings

The touch gamepad appears automatically when no controller is connected. Edit `sst_rematch.toml` in the Files app to change settings, then restart the app for the changes to apply.

| Setting | Default | Description |
|---|---|---|
| `present_letterbox` | `false` | Fills the screen. Set to `true` to keep the original 16:9 picture with side bars. |
| `touch_controls` | `"auto"` | Shows controls when no controller is connected. Also accepts `"on"` or `"off"`. |
| `touch_controls_opacity` | `1.0` | Dims the on-screen controls, from `0.1` to `1.0`. |
| `user_language` | Automatic | Overrides the language: `1` English, `3` German, `4` French, `5` Spanish, `6` Italian. |
| `framerate_limit` | `60` | Most frames per second. |

Switching apps or locking the phone pauses rendering, audio and game time. Returning resumes the same session while the app remains in memory. iOS can terminate a suspended app under memory pressure.

## Status and known issues

Current version: **1.0.0 (build 3)**.

- The first match on a new court can pause for several seconds while its shaders compile. Later matches reuse the shader cache.
- After a long session, or while charging, a hot phone can drop matches toward 30 FPS as iOS slows the processor. Menus stay at 60.
- Xbox LIVE features are not available.

See the [changelog](CHANGELOG.md) for the changes in each version.

## Building

Requires an **Apple Silicon Mac**, **Xcode 16 or newer**, **CMake 3.25+**, **Ninja** and **Python 3**. The release build used Xcode 27.0.

The game's code is recompiled from your own executable, so the build needs your disc's `default.xex`. From the repository root:

```sh
bash ios/build.sh "path/to/your/disc/default.xex"
```

The path can also be the extracted disc folder that holds `default.xex`. The script builds the ReXGlue code generator and iOS runtime, generates the game's C++ from your executable, builds the app and packages:

```text
ios/tennis/out/SEGA-Superstars-Tennis-iOS.ipa
```

Your `default.xex` is copied to the ignored `ios/game_xex/` folder, and the generated code stays in the ignored `ios/tennis/generated/default/`; neither is ever committed. The first build compiles the whole runtime and takes a while. The resulting IPA needs signing with your sideloading tool before installation; packaging refuses to include game files, signing files or build machine paths.

Build parallelism defaults to two jobs. To change it:

```sh
JOBS=3 bash ios/build.sh "path/to/your/disc/default.xex"
```

For manual builds, device transfer and testing tools, see the [detailed guide](ios/tennis/README.md#building).

## Source layout

| Path | Contents |
|---|---|
| [`ios/tennis/`](ios/tennis/) | App, iOS integration, performance hooks and IPA packaging |
| [`ios/rexglue-sdk/`](ios/rexglue-sdk/) | Matching iOS port of the ReXGlue runtime and vendored dependencies |
| [`ios/build.sh`](ios/build.sh) | Runtime build, code generation, app build and IPA packaging |

The original desktop project remains in the repository root.

## Credits

- [Sega Superstars Tennis ReMatch](https://github.com/m1ndcrap/Sega-Superstars-Tennis-ReMatch) by **m1ndcrap**.
- [ReXGlue](https://github.com/rexglue/rexglue-sdk) by **Tom Clay**, and the [Xenia](https://xenia.jp) project.
- MoltenVK, SDL3, FFmpeg and the other libraries included with the runtime.

## License

The iOS port's own code ([`ios/tennis/`](ios/tennis/) and [`ios/build.sh`](ios/build.sh)) is licensed under the [MIT License](ios/tennis/LICENSE). The ReXGlue runtime keeps its [own license](ios/rexglue-sdk/LICENSE), and vendored libraries retain their own licenses and attribution. The original project files in the repository root belong to their author.

This is an unofficial fan project, unaffiliated with SEGA or Microsoft. Original game content and trademarks belong to their respective owners. No game assets, disc images, signing certificates or provisioning profiles are distributed with this source.

## Support and community

[Ko-Fi](https://ko-fi.com/dev_zer0) · [Discord](https://discord.gg/uFChheZEWX) · [YouTube](https://www.youtube.com/@develop_erZ)

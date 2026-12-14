# SEGA Superstars Tennis for iPhone and iPad: detailed guide

The iOS app around [Sega Superstars Tennis ReMatch](https://github.com/m1ndcrap/Sega-Superstars-Tennis-ReMatch),
the static recompilation of *SEGA Superstars Tennis* (Xbox 360, 2008). The game's PowerPC code is
translated ahead of time to C++ and compiled for arm64; the iOS port of the
[ReXGlue](https://github.com/rexglue/rexglue-sdk) runtime in [`../rexglue-sdk`](../rexglue-sdk)
(derived from Xenia) supplies the Xbox 360 kernel, audio and input, and the graphics run through
Vulkan on Metal (MoltenVK).

For installing and playing, see the [main README](../../README.md). This guide covers what the app
does on iOS, building by hand, and the tools for testing on a device.

## What the app does on iOS

- **Paths.** iOS starts the app with no arguments and its bundle is read-only, so everything lives
  in the app's Documents folder, which the Files app shows: `game/` or `game.iso`, `userdata/`,
  `cache/` and `sst_rematch.toml` (`src/sst_rematch_app.h`).
- **Disc images.** With no game data, the app offers **Choose ISO** (`src/iso_import.mm`): the
  chosen ISO/XISO is copied into Documents as `game.iso`, checked for `default.xex`, and read in
  place from then on.
- **Settings for an iPhone GPU.** The defaults in `SetDefaults()` come from the Simpsons, NFSMW and
  MC360 ports of this runtime: host render targets, tight render areas, direct uploads into shared
  memory, single-sampled MSAA views and FIFO presentation capped at 60 FPS.
- **No memexport readback.** The game's shaders export vertex data to memory 30-50 times a frame
  in a match, for the GPU's own later draws. Reading every export back for the CPU made the GPU
  thread wait for the GPU each time: 12-14 FPS on an iPhone 14 Pro Max. `readback_memexport =
  false` (the app's default) gives the same picture at full speed.
- **No spinning waits.** Direct3D's wait for the GPU (`sub_8230DFE8`) and the audio threads'
  barrier (`sub_82518018`) poll with `db16cyc`, a delay hint that does nothing once recompiled.
  They spun cores at full power, heating the phone into throttling, and now sleep for 50 and 20 µs
  per poll (`src/spin_waits.cpp`, `config/hooks.toml`; `spin_wait_sleep = false` restores them).
- **Background.** Switching apps or locking the phone pauses audio, the guest clock and the GPU;
  the session resumes where it was.
- **Language.** The console language defaults to the device's when the disc has it (English,
  French, German, Spanish, Italian).

The runtime in `../rexglue-sdk` is the iOS port used by the Simpsons port, with these additions:
the swap chain stays landscape when iOS lays a landscape-only app out in portrait for its
background snapshot (`src/ui/surface_mac.cpp`), the per-draw `PM4_CONTEXT_UPDATE` log line is debug
level, the `ios-arm64` preset targets iOS 15, and MoltenVK's `include/MoltenVK` link is present.

## Building

`bash ../build.sh <default.xex>` does everything below. By hand, on a Mac with Xcode, CMake 3.25+,
Ninja and Python 3, from this folder:

```bash
# 1. The SDK: the code generator for the Mac, and the runtime for iOS.
(cd ../rexglue-sdk &&
 cmake --preset mac-arm64 -DREXGLUE_REGISTER_PACKAGE=OFF -DREXGLUE_ENABLE_TRACY=OFF &&
 cmake --build out/build/mac-arm64 --config Release --target rexglue --parallel 2 &&
 cmake --preset ios-arm64 -DREXGLUE_REGISTER_PACKAGE=OFF &&
 cmake --build out/build/ios-arm64 --config Release --parallel 2 &&
 cmake --install out/build/ios-arm64 --config Release)

# 2. The game code, from your own default.xex in ../game_xex/.
export REXGLUE_HOST_TOOL="$PWD/../rexglue-sdk/out/mac-arm64/Release/rexglue"
export REXGLUE_IOS_SDK="$PWD/../rexglue-sdk/out/install/ios-arm64"
"$REXGLUE_HOST_TOOL" codegen sst_rematch_manifest.toml

# 3. The app and its IPA (out/SEGA-Superstars-Tennis-iOS.ipa).
cmake --preset ios-arm64-release
cmake --build --preset ios-arm64-release --parallel 2
bash ios/make-ipa.sh
```

The `mac-arm64-release` preset builds the same app for macOS (set `REXGLUE_MAC_SDK` to a macOS
install of the runtime), to test the port's code paths on a Mac with `--game_data_root=<disc folder>`.

## Device tools

All take `DEVICE` (from `xcrun devicectl list devices`, default: the first connected device).

| Script | |
|---|---|
| `ios/send-to-esign.sh` | Builds the IPA and copies it into ESign's folder on the phone. |
| `ios/push-game-data.sh <disc folder>` | Copies an extracted disc into the app's `game/` folder. |
| `ios/sign-and-install.sh` | Signs the app with your development profile and installs it. |
| `ios/device-test.sh <seconds> [script] [shots]` | Unattended run: launches, waits, pulls the log and screenshots. |

### Unattended testing

Two environment variables drive unattended runs (`xcrun devicectl device process launch -e`):

- `SST_AUTOPLAY`: a scripted gamepad, e.g. `18:START,21:START,24:A,27:X,33-120/1.2:A`
  (`X` on the main menu starts a quick match).
- `SST_SHOTS`: seconds between screenshots of the game's image, saved to `userdata/shots`.

`REX_GPU_PROFILE=1` adds the runtime's performance counters and sampling profiler to the log in
`userdata/logs`.

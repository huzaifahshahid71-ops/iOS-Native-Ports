# The window port from tmnt-port: what was done

`ports/sdl/` and the window's part of `CMakeLists.txt`. Nothing here was compiled or run (only `make_icon.py`
was). It does not link until the runtime's pack functions are there (see "What it needs from the runtime").

## Taken from tmnt-port as it was (prefixes renamed: `TMNT_` to `SSRIDERS_`)

- `controllerdb/` (SDL_GameControllerDB and `embed.cmake`; the array is `ssriders_controller_db`).
- `font/` (Kenney Mini), `letters.c/h`, `port_sdl.h`.
- The shape of `main.c`, `controls.c/h`, `touch.c/h` and `sdl2_layer.h`.
- In `main.c`: the mappings' hint before `SDL_Init`, the joysticks' log, a TV's remote after the joysticks, the
  pointer hidden, the logs of the last runs, VSYNC with `wait_for_frame` and `frame_behind` (off with `--fast` and on
  the devices), full screen (F11, Alt+Enter), the devices' branches.

From simpsons-port: `first_run.c`'s logic (rewritten with SDL 3 calls), `rom_set_7z.c/h` and `lzma/`.

## Changed for Sunset Riders

- **The picture and the sound** are Sunset's: `ssriders_video_vblank_start/_end` into a 288x224 frame,
  `ssriders_sound_mix` (stereo, `ssriders_sound_mix_rate()`), `game_reset(service, sound)`. Kept from the window
  0.1.0: the pacing with `SDL_DelayNS`, two frames of silence ahead in the audio queue, `--script`, `--fast`,
  `--service` and the three hash files.
- **No frameskip.**
- **Controls**: up, down, left, right, shoot, jump and coin, for 4 players (P1 arrows, Z or left Ctrl, X or left Alt,
  5; P2 RFDG, A, S, 6; P3 IJKL, right Ctrl, right Shift, 7; P4 keypad 8246, 0, period, 8; pad: A, B, Back). TMNT's
  SPECIAL attack is gone. `controls.ini` changes them and is not opened in a `--script` run.
- **Touch**: SHOOT and JUMP, COIN and START.
- **INTEGER SCALE** on F4; F3 smooth or sharp.
- **The assets**: the pack beside the executable (or the .app, or where the game keeps its files), else an `assets`
  folder up to three levels up, else the first run makes the pack from `ssriders.zip`, `ssriders.7z` or `rom/`
  (`--game` names one), asking for a drop where there is none. A stale pack is made again.
- **The first run** passes the sound, tiles, sprites, samples and EEPROM memories to the ROM set's load. The program's
  region has none: the game reads its data by pieces (`program_at`).
- **The icon**: `tools/make_icon.py` (tmnt-port's) makes every platform's icons from Sebas's pictures into
  `ports/` (`ports/sdl/icon/ssriders.ico` the Windows one). CMake takes `SSRIDERS_PC_ICON` (a player's own picture),
  else that `.ico`, else one made of `local/icon_cormano.png` (`--ico`; without Pillow in the Python CMake finds, the
  256x256 PNG goes into the `.ico` as it is). Where the pictures' icons are not committed, a build with no `local/`
  has none.
- **CMake**: `SSRIDERS_STATIC_SDL` (SDL 3.4.20 by hash, and MSVC's static runtime set before the first target),
  Release by default for single-configuration generators (it reaches every target; with Visual Studio keep
  `--config Release`), `ssriders_7z`, `ssriders_controller_db`, `font.bmp` and `SDL3.dll` beside the executable,
  `MACOSX_BUNDLE`.

## The console version's points

No console target yet. Under `#ifdef SSRIDERS_CONSOLE`, or marked by a "console" comment, in `main.c`:

- the includes (`console.h`) and the settings' defaults at the top;
- WIDE: a phone's screen changing (`follow_screen`) and the wider picture in `present`;
- OPTIONS > FPS, OPTIONS > VIDEO (PIXELS, INTEGER SCALE, full screen), OPTIONS > VOLUME;
- the pause when the app goes to the background, CONTROLS waiting for a key, START;
- the frame's end: script controls on their slots, a LAN game, WIDE for the next frame, settings saved, quit asked;
- the settings read at the start (`load_settings`);
- a LAN game's start (the board reset and `program_run` again).

`controls.h` takes its enum from `console.h` and `touch.c` has one block of its own. None of these blocks was ever
compiled.

## What it needs from the runtime (the assets-pack work)

1. `game/assets.h` with `game_assets_pack_write`, `game_assets_is_pack`, `game_assets_pack_load_into`,
   `game_assets_pack_load_bytes_into`, `game_assets_rom_set_load_into` and `game_assets_version`, and
   `GAME_ASSETS_PACK_FILE`. `assets_pack.h` declares them as simpsons-port does while the header does not name the
   pack; once it does, `assets_pack.h` is only the include and can go.
2. `game_load` taking a pack as well as a folder, as simpsons-port's does.
3. `ssriders_sound_data` set for a pack loaded from bytes (Android): `game_load` sets it today, from a flag map that
   is static in `game.c`. Setting it in `game_reset`, or offering a load from bytes, solves it.
4. The sources added to the libraries the window links (`ssriders_game`, `ssriders_rom_set`).

## Still missing for the devices

- The devices' CMake files (`ports/switch`, `android`, `anbernic`, `ios`), their packages and makers.
- On Anbernic: `first_run.c`, `rom_set_7z.c` and `lzma/` have to be compiled too (the pack is made on the device), and
  the SDL stub has to have `SDL_RWFromFile`, `SDL_RWclose` and `SDL_Delay`.
- Not brought from the donors: the input prompts' pictures (console), `portable.txt`, Back+Start to quit, the EEPROM
  kept between runs (`ssriders.nv`), a package target, an icon on Linux and macOS. (`--prepare` and
  `recomplauncher.json` came later, with RecompLauncher's `RECOMPLAUNCHER_DATA`.)
- `README.md`'s "Playing" section still describes the 0.1.0 window ("It opens no ROM set", no `controls.ini`, F4 or
  first run): to be rewritten once this builds.

## To build and check (after the assets-pack work is merged)

From the repository's root, in PowerShell. In this worktree there is no `local/`: add
`"-DSSRIDERS_PC_ICON=D:/vs-cheviman/sunset-port/local/icon_cormano.png"` to the first command.

```powershell
cmake -S . -B build/frames -G "Visual Studio 18 2026" -A x64 -DSSRIDERS_FRAME_TIMING=ON "-DSSRIDERS_BIN_DIR=build/frames/bin"
cmake --build build/frames --config Release --target ssriders_game_headless ssriders
New-Item -ItemType Directory -Force build/join
build/frames/bin/ssriders_game_headless --assets assets --script tests/controls/join.txt --hashes build/join/h_state.txt --video-hashes build/join/h_video.txt --sound-hashes build/join/h_sound.txt
build/frames/bin/ssriders --assets assets --script tests/controls/join.txt --fast --hashes build/join/w_state.txt --video-hashes build/join/w_video.txt --sound-hashes build/join/w_sound.txt | Out-Null
fc.exe /b build\join\h_state.txt build\join\w_state.txt
fc.exe /b build\join\h_video.txt build\join\w_video.txt
fc.exe /b build\join\h_sound.txt build\join\w_sound.txt
```

The three comparisons must find no difference, over the script's 7,001 frames. (`| Out-Null` makes PowerShell wait
for the window, which is not a console program.)

Then, by hand:

1. **The pack**: `ssriders --assets assets --write-pack build/join/ssriders.assets`, and the window's run above with
   `--assets build/join/ssriders.assets` gives the same hashes.
2. **The first run**: with no pack and no `assets` folder within three levels of the executable, `ssriders --game
   <the folder or the .zip of the set>` makes the pack and starts; with no set at all the window asks for it, and a
   `.zip` or `.7z` dropped on it makes the pack.
3. **The window**: F3, F4, F11, a game controller (the log names it and its mapping), the keys of two players, the
   icon in the title bar.
4. **A static build**: `-DSSRIDERS_STATIC_SDL=ON` in a build folder of its own; the executable runs with no
   `SDL3.dll`.

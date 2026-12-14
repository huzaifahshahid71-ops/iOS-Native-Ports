# inFAMOUS 2 on iOS

The iOS build of this port: the same lifted PPU/SPU code and ps3recomp
runtime as the Mac build, with the Metal backend drawing into a UIKit view.
Work in progress; see **Status**.

## What is here

| Path | What it is |
| --- | --- |
| `app/ps3ios_shell.m` | The app: `main()` / UIKit window, `[perf]` and `[prof]` log lines (frame rate, CPU per thread kind, and with `PS3_IOS_PROF=<Hz>` each busy thread's hottest functions, sampled in-process), a full-screen `CAMetalLayer` view the Metal backend draws into (`ps3_ios_metal_layer()`), touch controls (`GCVirtualController`, read by SDL3 like any pad), logs, and the program's own `main()` (compiled as `ps3_ios_entry`) on a 64 MB-stack thread |
| `app/ps3ios_touch.m` | On-screen DualShock (floating sticks, d-pad, face, shoulders, L3/R3, Select/Start) as an SDL3 virtual gamepad that reports a DualShock 4, so cellPad reads it like a pad and the game keeps PlayStation prompts; rumble on the phone's haptics; detached while a real controller is connected. A settings panel (the slider button under Select/Start): drag a control to move it, tap one to size just that one (or empty space for all), opacity for all, Reset / Done; saved in the app's preferences (`PS3TouchLayout`). `PS3_IOS_TOUCH=0` off, `=apple` Apple's GCVirtualController, `PS3_IOS_TOUCH_ALPHA` opacity until one is saved |
| `app/ps3ios_entry.h` | Force-included into the program's main source so `ps3_ios_entry` keeps C linkage |
| `app/Info.plist.in` | Bundle template: landscape, full screen, Files-app access, controller keys, `PS3Args` / `PS3Env` |
| `sdl2shim/SDL2/SDL.h` | The SDL2 calls of `cellPad.c` / `cellAudio.c` on SDL3 (sdl2-compat cannot be used: it dlopens SDL3) |
| `patches/ps3recomp-fork-ios.patch` | Toolkit changes, applied after `infamous2-lle/patches/ps3recomp-fork-770660a-with-upstream-prs.patch` (`tools/setup_toolkit.sh` applies both) |
| `game/ios_game.cmake` | The game's arguments and environment on iOS (what `run.sh` sets on a Mac) |
| `hosttest/` | ps3recomp's host harness as an iOS app: cellGcm -> RSX -> Metal on the device with no game |
| `tools/make_ipa.sh` | Unsigned IPA for ESign |

Toolkit patch contents: CMake (SDL3 + shim and UIKit on iOS, no desktop test
executables), `mach_vm_region` through `vm_region_64` (`apple_mach_vm.h`), the
Metal backend's iOS `create_window` (adopts the shell's layer; the backend no
longer forces headless on iOS), ImageIO for `PS3_LUT`, the overlay without
NSEvent input (controller navigation only), and the macOS-only `sample` /
`libproc` diagnostics left out.

## Runtime behaviour on iOS

- **Pause in the background:** the game's frame loop (main.cpp) calls `ps3_ios_frame_gate()`;
  from resign-active until the app is active again it parks there (no vblank ticks, FIFO
  drains or presents), since iOS refuses GPU work from background apps.
- **Install without duplicates** (toolkit `runtime/ppu/ppu_fs_dedupe.h`): the disc's
  first-boot HDD install (~2.4 GB) is compared with the disc files as it is written and each
  matching file becomes an APFS clone of the disc file. `PS3_INSTALL_DEDUPE=0` copies.
- **Scene lifecycle:** iOS 27 ends apps without it before their code runs
  (`_UIApplicationEvaluateRuntimeIssueForNoSceneLifecycleAdoption`), so the window and
  pause/resume live in `PS3SceneDelegate` (Info.plist `UIApplicationSceneManifest`).
- **Language:** the device's (Settings > General > Language), as a PS3 set to it: no
  `PS3_LANG` is passed, so `cellSysutil.c` reads the preferred languages. Every language's
  subtitle archive is on the device (0.1 MB each); a dub that is not (`<lang>.psarc`,
  ~380 MB) is served as `PS3_VOICE_FALLBACK` (default english) by `ppu_fs_lang.h`, with
  menus, subtitles and the movies' voice track still in the device's language.
  `push_game_data_devicectl.py --langs english,italian,...` sends dubs. `PS3_LANG=<code>`
  in `env.txt` overrides.
- **Performance cores:** `PS3_QOS=1` and `PS3_HOT_QOS=1` by default (2 P + 4 E cores);
  the guest's main PPU thread (the shell's `ps3-entry`) is created USER_INTERACTIVE, as
  the Mac's main thread is, instead of a plain pthread's DEFAULT.
- **Compiled for A12 and later** (`-mcpu=apple-a12`, the iOS 17 floor): ARMv8.3 with LSE
  atomics and RCPC; clang's iOS default is the 2013 `apple-a7` (ARMv8.0, load/store-exclusive
  loops for every guest lock, reservation and SPURS atomic).
- **Quiet log** (`PS3_VERBOSE=0`): with stderr in a file the runtime otherwise writes
  ~500 `[WAIT]`/`[evt]` lines a second from the game's threads through one lock.
- **`[perf]` lines** every 10 s of play: fps, CPU cores per thread kind (spu, ppu-main,
  ppu, rsx, shaders, other; threads are named), the busiest threads, thermal state.
  `PS3_IOS_FPS=1` in `env.txt` shows the frame rate on screen.
- **120 Hz presents** on ProMotion phones (`CADisableMinimumFrameDurationOnPhone`).
- **Shader cache** in `Library/Application Support/shader-cache` (Caches is emptied by iOS
  when storage runs low).
- **Audio** plays with the silent switch on (`PS3_IOS_AUDIO_CATEGORY` changes the session).

## Device files (Documents, also in the Files app)

```
infamous2/vfs/PS3_GAME/...            the disc's PS3_GAME folder
infamous2/vfs/PS3_GAME/USRDIR/EBOOT.elf   the decrypted executable
infamous2/vfs/dev_hdd0/               the game's HDD install
infamous2/dev_flash/                  firmware files the runtime reads
infamous2/gamedata/                   saves
args.txt, env.txt                     extra arguments / environment ($DOCS, $LIBRARY expand)
logs/run-<date>-<time>.log, logs/latest.log
```

## Building (dependencies)

All static, arm64, iOS 17+, into one prefix:

- glslang 16.6.0 (`-DENABLE_HLSL=ON -DENABLE_OPT=OFF`, the version the Mac build uses)
- SPIRV-Cross with the C API (`-DSPIRV_CROSS_ENABLE_C_API=ON`, MSL/GLSL/HLSL/CPP/reflect/util)
- SDL3 (static)

```sh
cmake -S ios/hosttest -B build-hosttest-ios -G Ninja -DCMAKE_SYSTEM_NAME=iOS \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=$PREFIX -DCMAKE_FIND_ROOT_PATH=$PREFIX \
  -DPS3RECOMP_DIR=$PWD/ps3recomp-fork -DPS3RECOMP_IOS_SDL2_SHIM=$PWD/ios/sdl2shim
```

The game itself configures the same way from `infamous2-lle/` (plus
`-DPS3IOS_DIR=$PWD/ios`) once the lift has produced `recompiled/`, `lle/`,
`lle_spu/` and `spu/`.

## Building the game

1. Decrypt with RPCS3 (official macOS build): `rpcs3 --headless --installfw PS3UPDAT.PUP`
   (firmware 4.93, from Sony), then `rpcs3 --decrypt <file>` once per file for the
   disc's `EBOOT.BIN` and `dev_flash/sys/external/{liblv2,libsysmodule,libsre}.sprx`.
2. `IF2_EXE=BCES01143-01.00 ios/tools/lift_and_build_ios.sh <work>` (or
   `NPUA80638-01.03`): lifts firmware, PPU, SPU images, job/data/reloc modules and
   builds `<work>/build-ios/Infamous2Recomp.app`. The per-executable values are in the
   script's header.
3. `ios/tools/make_ipa.sh <app> <out.ipa> <build-number> <ICON0.PNG>`.
4. `ios/tools/push_game_data.py --archive <dump.7z> --bundle com.devz.infamous2
   --dest infamous2/vfs --eboot <EBOOT.elf>` once the app is installed: streams the
   dump (English: 9.6 GB) into the app's Documents over USB; resumable.
   `ios/tools/deliver.sh` does 3-4 unattended (waits for the phone and the install).

## Status

- Runs on an iPhone 16 Pro Max (iOS 27.2.1) from build 5 (scene lifecycle). European
  disc BCES01143 01.00: EBOOT and firmware decrypted, everything lifted.
- On an M1 (Mac build of the same lift) prologue gameplay runs 44-63 fps with about 6.3
  cores busy: the five SPURS SPUs ~4.8 (a third of all CPU is the Edge geometry job
  `jobmod_d0d15ec83992`), the PPU main thread 0.6, the RSX thread 0.6. A phone has 2
  performance cores, so the SPU work is the ceiling there.
- Build 6 on the phone ([perf] lines): menus and movies 30 fps, prologue gameplay
  10-12 fps, GPU ~35 ms/frame, ~4.7 cores busy: the guest main thread 100% the whole
  time (its usleep(3) poll, lr 0x000AAD5C, spins: iOS honours a 3 us nanosleep, macOS
  sleeps ~50 us; build 7 sets PS3_USLEEP_MIN_US=100), SPU 2.3-2.4, an unnamed thread
  80-90% (not on the Mac; build 7's [prof] lines name it).
- Build 8 on the phone: menus/movies 30 fps, gameplay 8-26 fps, GPU 32-42 ms/frame (an M1:
  13-29), and no frame generation (the camera never matched: the main thread runs further
  ahead of the light job there than the two camera blocks reach). Touch: buttons from START
  up pressed the next button along (SDL packs a virtual pad's buttons by its mask; no GUIDE
  bit) and L2/R2 rested half pressed (held, past 3000).
- Build 9: touch fixed; PS3_RES_SCALE=0.75 (960x540; ~40% less GPU on an M1, picture
  checked); camera history for frame generation (gpu_light.c; Mac, live blocks off: 569-600
  of 600 frames); PS3_SPU_QOS=initiated (the PPU main and RSX threads get the fast cores);
  Metal encoding on its own thread; the 30 fps cap holds the frame and the drain
  (present_or_hold in main.cpp); audio mixer polls every 2.7 ms instead of 1 ms. M1
  gameplay GPU profile at 720p (Metal System Trace, PS3_GPU_LABELS=1): the game's own
  1280x720 draws ~9 ms, render-target copies ~4.4 ms, shadow map 1.7, half-res passes 1.5,
  depth resolves 1.2, clears 1.0, SSAO 0.8, light 0.6. No GPU waits on the RSX thread.
- Build 9 on the phone: GPU 16-21 ms/frame at 0.75 (was 32-42), gameplay 11-21 fps in the
  bayou. Cole's face showed the scene through it: build 9 kept Edge's triangle trim on
  below 1x, wrong -- a 960x540 grid's pixel centres are not among the 1280x720 ones the
  trim tests (reverted in build 10: trim off at any scale but 1). Frame generation and the
  Metal encoder thread stayed OFF on the phone although Info.plist set them (live
  ps3_toggles knobs; plain getenv settings worked): build 10 re-reads the toggles from the
  environment at the program's start (ps3_toggles_env_reload, logged) and logs why frames
  miss interpolation ([rsx framegen] engine/backend lines).
- Build 11: a resolution setting that works on the phone. The in-game menu never loaded or
  saved its settings on iOS (its constructor read PS3_OVERLAY_INI before the shell set it)
  and offered only 720p and up; now ps3_overlay_preload_late() reads the file at the
  program's start, the shell lists its Info.plist keys in PS3_ENV_DEFAULTS so a saved
  choice wins over them (env.txt still wins over both), the menu offers 50/62.5/75/87.5%
  below native, and the touch panel ("Controls & display") has Resolution 50-100% and a
  MetalFX switch (ps3_overlay_setting_get/_set, same file). With PS3_UPSCALE=metalfx (iOS
  default) the drawable is the screen's pixels fitted to 16:9 and MetalFX upscales into it.
  Applies at the next start (render targets are sized once per session). Checked on the
  Mac: file 0.625 over default 0.75 -> 800x450; env 0.75 over file -> 960x540.
- Build 11 on the phone: the panel's resolution and MetalFX work; frame generation runs
  (on screen ~2x rendered). 100%: 15-18 rendered, GPU 43-46 ms (bound); 50%: ~19 rendered,
  GPU 12 ms, 3.7 of 6 cores busy (threads waiting on each other, not throughput).
  Cutscene cuts were interpolated (doubled heads): build 12 detects a cut against the
  camera's recent motion (rsx_draw_engine.c eng_fg_present; Mac: all 17 cuts, no false
  ones in play) and adds a 20 s performance trace button to the panel (ps3_ft_start,
  trace-<date>.txt in Documents/infamous2, for tools/ftrace_report.py). SPU runtime
  overhead measured 25-29% of SPU time over ~20 functions of 1-5% each.
- Build 13: a steady 30 on screen. PS3_FPS_LOCK=30 (main.cpp): in play (frame generation
  running) the game renders exactly 15, every 4th vblank, and each frame is shown as the
  interpolated picture and the real one; without a camera (menus, movies) it renders 30.
  PS3_DISPLAY_FPS=30 presents every drawable with afterMinimumDuration 1/30 s. [display]
  log lines measure what reached the screen. Mac windowed, phone settings: 29-30 pictures/s,
  spacing median 34 ms, 95% under 34 ms; the gaps left are single 67 ms holds at frames not
  interpolated (camera cuts, first frame of a shot) and load hiccups. The phone renders
  14-21 in play, so 15 is held except in its heaviest moments.
- Build 14: frame generation's motion is measured between the two pictures (PS3_FG_ME,
  rsx_metal_framegen.h). The camera's motion alone moved everything that travels with the
  camera -- the characters on the boat to New Marais, the boat's deck, the player the
  camera follows -- by the camera's motion: heads doubled a head's width apart and the deck
  smeared (phone, build 13; the opening cutscene reproduced it on the Mac). Coarse-to-fine
  block search on luma mips (compute, 64 threads a block), the camera's vector one of the
  guesses and kept on flat blocks, then a per-pixel choice over 3x3. A gate shows the real
  frame instead of the interpolated one when 5% of blocks move over 32 px between rendered
  frames, 10% are unexplained or 45% of the picture would be uncovered (PS3_FG_GATE_FAST /
  PS3_FG_GATE / PS3_FG_GATE_AREA): the torn pictures (comic panel changes, explosions, whip
  pans) all had it, clean dialogue and walking shots none. Diagnostics: PS3_FRAMEGEN_TEST
  (tools/framegen_test.py, now scores camera-only vs measured) and PS3_FG_LIVEDUMP
  (tools/framegen_live.py, the live path at the phone's 15 a second). Left: a smear on a
  fast-moving hand for one 33 ms picture.
- Build 14 on the phone (50%): menus 30, play rendered at exactly 15 with 30 pictures/s on
  screen, but the frame generation gate showed the real frame instead of the interpolated
  one for 96-137 of every 150 frames ("fast": any camera turn moves 5% of blocks over 32 px
  between two of the phone's frames; "uncovered" 45%), so play looked like 15 a second with
  a judder. SPU threads ~30% busy, GPU 17-26 ms of the 66 ms a frame has: the phone was
  waiting, not working.
- Build 15: the gate holds only what interpolation cannot do (10% of blocks unexplained:
  flashes, explosions, lightning; or 30% of blocks moving over 64 px of a 720-line picture:
  a whip pan); the uncovered test is off. PS3_FG_GATE_MOTION=camera counts the motion
  beyond the camera's instead (diagnostic: the camera's vectors measured 1.15-1.6x the
  pictures' own motion in turns on the Mac at 15 a second). Widescreen on the EU disc:
  the hor+ camera patch at BCES01143 addresses (camera constructor func_0044025C, width
  entry 0x00948D90, spare int 0x008C9FF0; game_patches.cpp), PS3_ASPECT=screen (the
  shell resolves the device's shape, 2868:1320), HUD kept 16:9 (PS3_ASPECT_HUD_AFTER),
  and a "Fill the screen" switch in the touch panel. SMAA before the MetalFX upscale
  (PS3_AA=smaa: the scaled picture's stair-steps were what crawled) and 4x anisotropic
  filtering (PS3_ANISO=4: the deck and walls at a slant). Live dumps also save the
  camera's vectors (L<k>_mvc) and both gate variants' counts.
- Widescreen costs: more geometry for the SPU job that limits the phone (22% wider view)
  and 22% more pixels; the switch turns it off.
- Build 15 on the phone (50%, widescreen): 147 of 148 frames of play interpolated, 9 held
  (was 137 of 150); GPU 18-20 ms. Still flickering to the eye; the counter reads
  "30 (15)". Generated pictures keep the real frames' brightness and 93-97% of their
  detail (Mac dumps): the flicker is local (effects, edges, characters wrong in one
  picture of two), not a global pulse.
- Build 16: "Frame generation (30 fps)" switch in the touch panel, live
  (ps3_toggle_set_live) and kept for the next start (NSUserDefaults PS3FrameGen; an
  env.txt line wins): with it off the game shows only real frames. Where the block search
  finds no match on a block that hardly moves (lightning, sparks, smoke over a still
  background) the picture before the frame is the frame itself, faded in over a block's
  best match 0.08..0.14 (PS3_FG_LOCAL; fg_pick_fs). On moving blocks that pasted the
  frame's own copy of an arm beside the interpolated one (dark patches, Mac): limited to
  blocks under 1.5-4 px of motion (pasted-onto-motion area max 6.9% -> 0.3% of the
  picture). Live dumps save the shown picture too (L<k>_shown).
- Build 16 on the phone, frame generation off: no flicker (A/B on the phone), real frames
  27-29 fps cool, 20-22 within ~2 minutes (thermal state fair; GPU 14 -> 32 ms a frame).
  [perf] rsx 0.37-0.42 cores while [prof] had the RSX thread busy (running OR ready to
  run) 92%: it waited for a core half the time. Cause: PS3_HOT_QOS's SetThreadPriority
  (win32_compat apply_priority) called pthread_setschedparam before the QoS class, which
  takes a thread out of QoS (class 0x00, fixed priority 35, under the USER_INITIATED SPU
  threads) and makes the QoS call fail (EPERM; checked with a test program). The frame
  clock -- the thread the frame rate hangs on -- had no class since build 9.
- Build 17: apply_priority on Apple sets only the QoS class for the calling thread (the
  frame clock logs "[rsx] frame clock thread QoS 0x21"). Frame rate in the touch panel,
  live and kept: "30 (gen.)" (frame generation), "Up to 30" (real frames, the new
  default: PS3_FRAMEGEN=0), "Steady 20" (PS3_FPS_LOCK=20: every 3rd vblank; Mac 19.6-20.0).
  MetalFX upscales to at most 2x the picture (PS3_UPSCALE_MAX=2; Core Animation scales the
  rest) and the sampling profiler runs at 25 Hz: less GPU and heat. Widescreen costs ~12%
  of the frame rate (Mac A/B in play, uncapped: 32 vs 36 fps); the panel switch turns it
  off.
- Build 17 on the phone: the frame clock now QoS 0x21 and no longer starved (busy 53%,
  0.45-0.59 cores), thermal state nominal throughout, play 17-25 fps with hitches of
  0.3-1.4 s: "[shader cache] parallel: 526 builds, encoding waited 102 times, 17265 ms" --
  every translation came from the cache, but each run compiled the MSL and built each
  pipeline state again, and the frame waited.
- Build 18: shader warm-up (PS3_SHADER_PREWARM, two UTILITY threads compile every cached
  translation while the logos, menus and intro play; eng_function takes the finished
  function) and a Metal binary archive of the pipeline states (pso-<time>.metalar next to
  the MSL: earlier runs' files looked up read-only with FailOnBinaryArchiveMiss, this run's
  additions written every 20 s and when the app leaves the foreground; newest 12 kept;
  PS3_PSO_ARCHIVE=0 off). Mac: the second run took 201 of 210 pipeline states from the
  archive. The parallel line now splits the builds' time (functions / pipeline states /
  archive hits / warm-up). Widescreen: 2D-only frames (menus, motion comics, loading
  screens, movies) stretch to fill instead of 16:9 with bars (PS3_ASPECT_2D=bars for the
  old way), and an overlay draw whose positions already cover the clip space (the main
  menu's full-screen tint: a lighter 16:9 band in the middle) stretches with the 3D picture
  (PS3_ASPECT_HUD_FULLSCREEN=0 pins it). The panel's Frame rate is "Up to 30" / "Steady 20";
  frame generation is only reachable through env.txt.
- Build 19 (build 18 was never installed; 19 carries it): inline guest stores in the lifted
  PPU code (ppu_recomp.h vm_write8..64_inl, the generator in ps3recomp-fork/tools/
  ppu_lifter.py; on for the lifted sources only, PPU_INLINE_STORES). Every store had been a
  call whose ordinary path the compiler split off as "cold" into outlined fragments: on the
  phone ~30% of the PPU main thread (vm_write64 13%, .cold 7%, vm_write32 ~5%, outlined
  ~10%). Same rules as VM_WRITE_COH (an SPU-reserved line before the store goes out of line,
  after it vm_coh_after_store raises the event). Mac: store cost against the lifted PPU code
  1.02 -> 0.64-0.75. The out-of-line stores keep the plain store on the hot path
  (__builtin_expect in VM_WRITE_COH). Tried and reverted: SPU registers in locals in the
  Edge job's lifted functions -- relative to an untouched function of the same job they
  got 25-60% slower (loading and writing back 50-100 registers a call, more than the 32
  vector registers hold).
- EU adaptation: same Wws_Job policy module (at 0x887100), same SPU programs, 25 of 27
  job modules identical to the US 1.03 ones (incl. GPU light, SSAO and Edge); the GPU
  light/SSAO offloads use EU addresses. Heartbeat rumble and PS3_ASPECT stay off (their
  EU addresses are not mapped).

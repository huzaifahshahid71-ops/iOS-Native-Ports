# Halo 3 on iPhone / iPad

The same recompiled game and runtime as the PC build, cross-compiled for iOS
(arm64, iOS 17+), with the GPU on Metal and an on-screen gamepad.

## What's different on Apple platforms

| Piece | PC | Apple (macOS and iOS) |
|---|---|---|
| Physical memory views | memfd mapped three times | shared memory + `vm_remap` (`memory.cpp`); host pages are 16 KiB, so the 0xE0000000 view starts at physical 0, not 0x1000 |
| PPC `sync`/`lwsync`/`eieio` | nothing (x86 orders stores) | real fences (`PPC_FENCE_*`, XenonRecomp patch) plus acquire/release on the GPU ring (`command_processor.cpp`) |
| Shaders | GLSL → SPIR-V (shaderc) → Vulkan | GLSL → SPIR-V → MSL (SPIRV-Cross, `gpu/renderer/msl.cpp`) → SDL_GPU Metal; on iOS shaderc is replaced by glslang (`gpu/shaderc_glslang/`) |
| Fibers | ucontext | ucontext (built with `_XOPEN_SOURCE`) |
| Profiler (`H3_PROFILE`) | SIGPROF sampler | off; use Instruments |
| Input | keyboard, mouse, gamepad | + touch overlay (`H3Recomp/ios/touch`, MC360/MW2's; hides while a controller is connected) |

## Build

1. On the Mac, recompile your own game as for PC ([docs/PC.md](../docs/PC.md)):
   `private/default.xex`, `cmake --preset release && cmake --build --preset release`,
   `tools/recompile.sh`. It first applies `tools/patches/xenonrecomp-h3.patch`
   to the XenonRecomp submodule (ARM memory fences and recompiler fixes the
   port needs).
2. iOS libraries in `~/Halo3-iOS/deps-ios` (override with `DEPS`):
   `SDL3/` (static), `glslang/` and `spirv-cross/` (headers + static libs).
3. `ios/build.sh` → `~/Halo3-iOS/Halo3-iOS-<version>-<build>.ipa`. It builds
   the iOS FFmpeg (`tools/build_ffmpeg.sh ios`) the first time.
4. Sideload it (ESign, AltStore...). The signer must keep
   `ios/Halo3.entitlements`: extended virtual addressing is needed for the
   4 GiB guest address space.

`STUB=1 PPC=<dir> ios/build.sh` with `tools/make_stub_ppc.py <dir>` builds an
app without game code (it only asks for the files), to check that the port
compiles.

## On the device

Copy into the app's folder (Files app → On My iPhone → Halo 3, or Finder):

```
default.xex        (default_patched.xex if you recompiled a title update)
game/              the rest of the disc: maps/ and so on
```

The app creates `hdd/`, `shadercache/` and `settings.ini` there and writes
`h3recomp.log` (the previous run: `h3recomp.prev.log`).

The IPA holds code recompiled from your files: keep it for your own devices.

## Controls

The on-screen gamepad shows while no controller is connected. With a
controller (Xbox, PlayStation, MFi, GameSir...), buttons are read by
position, as on an Xbox pad. Some phone controllers report them differently:
**hold both stick clicks (L3 + R3) for one second** to switch to the next
layout. A message names it and it's saved in `settings.ini`
(`gamepad_layout`):

1. Standard
2. A/B and X/Y swapped
3. Bumpers and triggers swapped
4. Face buttons, bumpers and triggers swapped
5. Sticks swapped

Halo 3's own schemes (Settings → Controls: Bumper Jumper, Southpaw...) apply
on top of the layout.

## Saving

On the console, Halo 3 only writes its *Resume Solo Game* save when you pick
*Save and Quit*. iOS closes apps without warning, so the iOS build copies
every campaign checkpoint into that save as soon as the game has written it,
and again when the app goes to the background. To continue, pick **Resume
Solo Game** from the main menu. Starting a new campaign replaces it, as on
the console. `H3_AUTOSAVE=0` turns this off.

## Performance

The game runs at its console frame rate, 30 fps. Shaders are compiled ahead
of time on the first launch after an install ("Preparing shaders"). A shader
met for the first time later is built in the background, and its object may
take a moment to appear instead of freezing the game. Busy areas can dip
into the 20s on the GPU.

## Known issues

Some graphical glitches remain on iPhone. They come from translating the
Xbox 360's GPU to Apple's, not from the game, and they don't affect saving
or progress:

- **Lighting patches on faces and objects.** Halo 3 draws characters and
  objects twice. A first pass lays down depth and base colour; a second pass,
  with a different vertex shader, adds lighting only where its depth exactly
  matches the first. The Xbox 360's GPU produces bit-identical depth for both
  passes. Apple's GPUs compile the two shaders with their own compiler and
  floating-point hardware, and on some triangles the second pass lands a few
  bits behind and is dropped, which shows the unlit colour (bright or orange
  patches). The runtime compensates with strict vertex math and a small depth
  tolerance for those passes. A bit-exact match can't be guaranteed on every
  GPU and iOS version, so some patches can still appear.
- **Square artifacts in some cutscenes.** The Xbox 360 renders into 10 MB of
  on-chip EDRAM, which the runtime emulates on top of Apple's tile-based
  GPUs. Newer chips (A15 / M2 and later) compress render targets in 32×32
  tiles and handle them differently from older ones, and rare black or unlit
  squares can show on characters in a few scenes.
- **Forge.** Objects can look unlit or flicker for a moment while a new
  shader is being built.

Bug reports with a screenshot and `h3recomp.log` from the app's folder are
welcome.

# Third-party code and tools

The game links libraries that Nintendo, Metrowerks and others wrote, and one REL carries a copy of SGI's GLU tessellator. This repository contains C reconstructions of that code (no original binaries) so that the whole game builds from source. This page lists where each part comes from and under which terms it is here.

**What the MIT licence covers.** The MIT licence in [LICENSE](../LICENSE) covers this repository's contributors' own work: Paper Cut's code and the decompilation contributors' reconstruction work. It does not license the original code those reconstructions stand for. The game, the Dolphin SDK, the Metrowerks runtime libraries and MusyX were written by Nintendo, Metrowerks (now NXP), Factor 5 and their other owners, and the rights in them stay with those owners. The reconstructions of those libraries come from community decompilation projects, linked below, and are here on those projects' own terms.

## Libraries in `libs/`

| Folder | What it is | Where it comes from | Licence in this tree |
|---|---|---|---|
| `libs/dolsdk2004/` | Nintendo's Dolphin SDK libraries (OS, GX, DVD, VI, PAD, CARD, AR/ARQ, THP, ...), as built into the game | The community decompilation of the archive libraries of the 2004-04-20 Dolphin SDK, [doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004). It came into this tree with the upstream project's setup (2025) and was completed and extended here. | Not MIT. That project publishes no licence; the original SDK's rights are Nintendo's |
| `libs/musyx/` | MusyX, the sound library (Factor 5) | The community MusyX decompilation by Axiomatic Data Laboratories, [AxioDL/musyx](https://github.com/AxioDL/musyx), extended here | The MIT licence this copy came with (`libs/musyx/LICENSE`; the project is CC0 today) covers the reconstruction work; the original library's rights stay with its owners |
| `libs/msl/` | Metrowerks Standard Library (C library and math) | Decompiled as part of the game's community decompilation, [LLCOOLT/ttyd](https://github.com/LLCOOLT/ttyd) (2026) | Not MIT. The original library's rights are Metrowerks' (now NXP's) |
| `libs/runtime/` | Metrowerks PowerPC EABI runtime (`__mem`, `__va_arg`, `runtime.c`, ...) | Decompiled as part of the game's community decompilation, [LLCOOLT/ttyd](https://github.com/LLCOOLT/ttyd) (2026) | Not MIT. The original library's rights are Metrowerks' (now NXP's) |
| `libs/trk/` | Metrowerks Target Resident Kernel, the debugger stub linked into the game | Decompiled as part of the game's community decompilation, [LLCOOLT/ttyd](https://github.com/LLCOOLT/ttyd) (2026) | Not MIT. The original library's rights are Metrowerks' (now NXP's) |
| `libs/opus_rfc6716/` | The Opus decoder for the Switch remake's music the player extracted themselves (`port/src/common/nx_opus_pc.c`, [REMAKE_MUSIC.md](REMAKE_MUSIC.md)): the decoder's part of the reference implementation (CELT, SILK's decoder, `src/opus.c`, `src/opus_decoder.c`, the headers), floating point | The source code in Appendix A of [RFC 6716](https://www.rfc-editor.org/rfc/rfc6716) (2012), extracted as the RFC describes, unchanged; SILK's encoder, the Opus encoder, the multistream code and the demos are left out | BSD (3 clauses), `libs/opus_rfc6716/COPYING` |
| `libs/libvpx/` | The VP9 video decoder for the Switch remake's movies, read from the player's own dump on the device (`port/src/aurora/remake_movie_aurora.c`, `port/include/port/remake_movie.h`): libvpx's VP9 decoder (`vp9/common`, `vp9/decoder`, `vp9/vp9_dx_iface.c`) and the parts of `vpx`, `vpx_dsp`, `vpx_mem`, `vpx_ports`, `vpx_scale` and `vpx_util` it uses, plain C | The WebM Project's [libvpx](https://chromium.googlesource.com/webm/libvpx) (tag v1.15.2), those files unchanged; the encoders, VP8, the assembly and intrinsics, the tools and the tests are left out. `vpx_config.h` and `vpx_version.h` are this project's (libvpx's build writes them); `vp9_rtcd.h`, `vpx_dsp_rtcd.h` and `vpx_scale_rtcd.h` are its `build/make/rtcd.pl`'s output for its generic (plain C) target | BSD (3 clauses), `libs/libvpx/LICENSE`, with the WebM Project's patent grant in `libs/libvpx/PATENTS` |
| `libs/audio_decoders/` | The players' own music files' decoders (`port/src/common/music_pc.c`): `stb_vorbis.c` (Ogg Vorbis, v1.22), `dr_mp3.h` (v0.7.4), `dr_flac.h` (v0.13.4) | Sean Barrett's [stb](https://github.com/nothings/stb) (commit 1ee679c) and David Reid's [dr_libs](https://github.com/mackron/dr_libs) (commits 51e61d3 and dfe8377), unchanged | Public domain, or MIT No Attribution (each file's end) |
| `libs/qrcodegen/` | The QR code the Saves tab shows to send saves to another device (`port/settings/features/save_transfer.cpp`): `qrcodegen.c`, `qrcodegen.h` (v1.8.0) | Project Nayuki's [QR Code generator library](https://github.com/nayuki/QR-Code-generator) (tag v1.8.0), unchanged | MIT, `libs/qrcodegen/LICENSE` |
| `libs/rl_achievements/` | Recomp Achievements' library, which tells RecompLauncher the achievements earned when it started the game (`port/src/common/recomp_ach_pc.c`): `include/`, `src/` and, under `third_party/`, cJSON and rcheevos' runtime and util | Ripalda's [RecompAchievements](https://github.com/elripalda/RecompAchievements) (tag v1.2.0, its `sdk/` folder), unchanged; its RetroAchievements part's dependencies (rcheevos' client, hashing and API code), tests, samples and bridges are left out | The Recomp Achievements License 1.0, `libs/rl_achievements/LICENSE` (free for any game; an open-source game may use it under its own licence); cJSON and rcheevos MIT, their `LICENSE` files |
| `libs/lua/` | [Lua](https://www.lua.org) 5.4.8, the language of Lua mods (`port/mods/lua_host.cpp`, [LUA_MODDING.md](LUA_MODDING.md)): `src/`, the core and the base, string, table, math, utf8 and coroutine libraries | lua.org's `lua-5.4.8.tar.gz`, unchanged; the io, os, package and debug libraries and the stand-alone interpreters are left out. `libs/lua/lua_port.h` (this project's) fixes its random seeds and hashes tables by creation number, for online play; `libs/lua/lua_port.c` and `lua_port_match.c` (this project's) number its allocations and carry a copy of its pattern matching (from `lstrlib.c`) that counts its steps | MIT, `libs/lua/LICENSE` |

The assembly in these folders is code that the original libraries shipped as assembly (for example paired-single math, cache and context routines, the TRK exception vectors). It is reproduced as assembly on purpose.

`src/sdk/` holds SDK demo-library code (`DEMOInit.c`, `DEMOPad.c`) and helpers that the game compiled as part of its own source; like the rest of `src/`, they are reconstructions of Nintendo's code: the repository licence covers the reconstruction work only.

## Archipelago data in `port/archipelago/`

`ttyd_ap_data.h`, `ttyd_rando_logic.h` and `ttyd_ap_enemies.h` are generated by `tools/port/gen_ttyd_ap.py` from the TTYD apworld, [jamesbrq/ArchipelagoTTYD](https://github.com/jamesbrq/ArchipelagoTTYD), and are built into the PC and phone builds. The apworld is under the MIT licence:

```
MIT License

Copyright (c) 2025 jamesbrq

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

The TTYD Archipelago game mod (GPL) is not used: none of its code or data is in Paper Cut.

## Names and file layouts from other projects

These readers include no code from the projects below, only the names and layouts they document:

| Paper Cut file | What it takes | From | Licence |
|---|---|---|---|
| `port/src/common/remake_script_pc.cpp`, `port/include/port/remake_script.h` | AngelScript 2.35.0's instruction names and their argument layout (`asBCInfo`), and the layout of its compiled-module stream, to read the remake's compiled scripts | [AngelScript](https://www.angelcode.com/angelscript/) by Andreas Jönsson | zlib |
| `port/settings/hd/remake_fx.cpp` | the field names of the remake's particle files (VFXB) | [EffectLibrary](https://github.com/KillzXGaming/EffectLibrary) by KillzXGaming | MIT |
| `port/settings/hd/remake_3d.cpp`, `remake_tex.cpp` | the BFRES and BNTX file layouts | the community's format pages ([nintendo-formats.com](https://nintendo-formats.com)) | documentation |

## SGI GLU tessellator in `rels/tst/`

The developer test REL `tst.rel` (European release only) contains a copy of the GLU polygon tessellator (libtess, by Eric Veach) from the OpenGL Sample Implementation by Silicon Graphics, Inc. Its reconstruction is in `rels/tst/src/glu/` with headers in `rels/tst/include/glu/`.

It is under the SGI Free Software License B, version 2.0. Five of the eleven source files (`priorityq.c`, `priorityq-heap.c`, `render.c`, `sweep.c`, `tess.c`) carry the full notice at the top; `geom.c`, `mesh.c` and `tessmono.c` name the licence in their header; `dict.c`, `memalloc.c`, `normal.c` and the headers do not repeat it. These files cannot gain lines at the top without changing the build (the tessellator's assertions record source line numbers), so the notice for all of them is reproduced here:

```
SGI FREE SOFTWARE LICENSE B (Version 2.0, Sept. 18, 2008)
Copyright (C) 1991-2000 Silicon Graphics, Inc. All Rights Reserved.

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the "Software"),
to deal in the Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the
Software is furnished to do so, subject to the following conditions:

The above copyright notice including the dates of first publication and
either this permission notice or a reference to
http://oss.sgi.com/projects/FreeB/
shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
SILICON GRAPHICS, INC. BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF
OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Except as contained in this notice, the name of Silicon Graphics, Inc.
shall not be used in advertising or otherwise to promote the sale, use or
other dealings in this Software without prior written authorization from
Silicon Graphics, Inc.
```

## Fredoka font in `port/assets/fonts/`

The launcher's typeface is [Fredoka](https://github.com/hafontia/Fredoka-One) by The Fredoka Project Authors, under the SIL Open Font License 1.1 (`port/assets/fonts/OFL.txt`). The files are static Bold (700) and Medium (500) instances made with fontTools' `varLib.instancer` from the variable `Fredoka[wdth,wght].ttf` in [google/fonts](https://github.com/google/fonts/tree/main/ofl/fredoka) (November 2026), embedded in the PC builds.

## Atkinson Hyperlegible font in `port/assets/fonts/`

Readable text (Accessibility) draws the game's letters, the in-game menus' and the launcher's in [Atkinson Hyperlegible](https://github.com/google/fonts/tree/main/ofl/atkinsonhyperlegible) by the Braille Institute of America, a typeface made for low-vision readers, under the SIL Open Font License 1.1 (`port/assets/fonts/OFL-AtkinsonHyperlegible.txt`). The Regular and Bold files are google/fonts' own (November 2026), unchanged, embedded in the PC builds. Letters it doesn't have (Japanese, and a few symbols) stay in the game's or the launcher's own font.

## Noto fonts in `port/assets/fonts/`

Paper Cut's own menus in Russian, Polish, Korean, Simplified Chinese and the other languages its built-in fonts can't write (the settings page, the launcher, and its own text in the game's windows) use [Noto Sans](https://github.com/notofonts/latin-greek-cyrillic) by the Noto Project Authors (version 2.015, from [notofonts.github.io](https://github.com/notofonts/notofonts.github.io/tree/main/fonts/NotoSans)) and [Noto Sans CJK](https://github.com/notofonts/noto-cjk) SC and KR by Adobe (version 2.004), all under the SIL Open Font License 1.1 (`port/assets/fonts/OFL-NotoSans.txt`, `port/assets/fonts/OFL-NotoSansCJK.txt`). The `-pc` files are the upstream Medium weights cut down with fontTools' subsetter to the letters Paper Cut uses (`tools/port/subset_fonts.py`, which names the upstream URLs; no outlines are changed), embedded in the PC and phone builds. The game's own story and dialogue are never drawn with them.

## Upscaling network weights in `port/assets/hd/`

HD textures ([HD_TEXTURES.md](HD_TEXTURES.md)) run the **realesr-animevideov3** network of [Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN) by Xintao Wang (SRVGGNetCompact, about 0.6 million weights), under the BSD 3-Clause License (`port/assets/hd/LICENSE-Real-ESRGAN.txt`). `realesr-animevideov3.pcsr` holds those weights unchanged (fp16) in Paper Cut's own file format, converted once by `tools/port/esr_convert.py`; it is embedded in the PC and phone builds. The network itself is Paper Cut's own WGSL (`port/settings/hd/hd_gpu.cpp`), written from the architecture: no Real-ESRGAN, ncnn or PyTorch code is included. Paper Cut ships the weights and its code only: the textures are made on the player's device from the player's own disc and are never shipped or uploaded.

The classic scaler for pixel art is written from the paper "MMPX Style-Preserving Pixel Art Magnification" by Morgan McGuire and Mara Gagiu (Journal of Computer Graphics Techniques, 2021), whose reference code is MIT; the one for painted art is Paper Cut's own edge-following filter.

## Controller mappings in `port/assets/controllers/`

`gamecontrollerdb.txt` is the community [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) (commit 07af1d5, 2026-11-02). It holds SDL mappings for about 2,300 controller models, so that controllers SDL doesn't know itself work as gamepads. It's under the zlib licence (`port/assets/controllers/LICENSE`) and embedded in the PC builds.

## Libraries in the PC builds

Paper Cut's builds embed or link these (Aurora's dependencies, fetched when the build is configured). Every desktop package carries their notices and licence texts in `THIRD_PARTY.txt` (written by `tools/port/third_party.py` from the build's own copies) and the font's in `OFL.txt`; the phone apps name them on the launcher's About tab.

| Component | Used for | Licence |
|---|---|---|
| [Aurora](https://github.com/encounter/aurora) (`extern/aurora`, with `port/patches/aurora`) | the GameCube platform layer: graphics, input, audio, disc | MIT |
| [SDL 3](https://libsdl.org) | windows, input, audio | zlib |
| [Dawn](https://dawn.googlesource.com/dawn) | WebGPU (its library includes Dawn's own third-party code: Tint, SPIRV-Tools, Abseil, ...) | BSD 3-Clause |
| [DirectX Shader Compiler](https://github.com/microsoft/DirectXShaderCompiler) (Windows: `dxcompiler.dll`, `dxil.dll`, from Dawn's package) | Direct3D 12 shaders | University of Illinois/NCSA; `dxil.dll` under Microsoft's terms |
| [nod](https://github.com/encounter/nod) | reading disc images | MIT or Apache 2.0 |
| [Dear ImGui](https://github.com/ocornut/imgui), [FreeType](https://freetype.org) | the settings page and launcher; font rendering | MIT; FreeType License |
| libpng, zlib, Zstandard, xxHash | images, compression, hashing | libpng License; zlib; BSD 3-Clause; BSD 2-Clause |
| {fmt}, Abseil, Tracy, SQLite | Aurora's support code (formatting, containers, the profiler client, the pipeline cache) | MIT; Apache 2.0; BSD 3-Clause; public domain |
| Real-ESRGAN's realesr-animevideov3 weights (`port/assets/hd/`) | HD textures' upscaling network | BSD 3-Clause |
| MusyX (`libs/musyx/`), the SGI tessellator (`rels/tst/`), Fredoka, Atkinson Hyperlegible, Noto Sans and Noto Sans CJK (`port/assets/fonts/`), SDL_GameControllerDB (`port/assets/controllers/`), the apworld's data (`port/archipelago/`) | above | MIT (MusyX's reconstruction, see above); SGI Free Software License B; SIL OFL 1.1; zlib; MIT |
| stb_vorbis, dr_mp3, dr_flac (`libs/audio_decoders/`) | the players' own music (OGG, MP3, FLAC); the remake opening's Vorbis sound | public domain, or MIT No Attribution |
| [libvpx](https://chromium.googlesource.com/webm/libvpx) v1.15.2's VP9 decoder (`libs/libvpx/`), the Opus reference decoder (`libs/opus_rfc6716/`) | the Switch remake's movies and music from the player's own dump (not in headless builds) | BSD 3-Clause (libvpx with the WebM Project's patent grant) |
| [QR Code generator](https://github.com/nayuki/QR-Code-generator) v1.8.0 (`libs/qrcodegen/`, unchanged) | the QR code for sending saves to another device | MIT |
| [Recomp Achievements](https://github.com/elripalda/RecompAchievements) v1.2.0 (`libs/rl_achievements/`, unchanged), with cJSON and rcheevos' runtime | telling RecompLauncher the achievements earned (not on iPhone, iPad or the web) | Recomp Achievements License 1.0; MIT |
| [Lua](https://www.lua.org) 5.4.8 (`libs/lua/`, unchanged, linked in) | Lua mods' scripts | MIT |
| [Mbed TLS](https://github.com/Mbed-TLS/mbedtls) 3.6.7 (fetched by CMake, pinned by hash) | online play's TLS to its relay and its rooms' sealing (`port/src/common/online_ws_pc.c`, `online_seal_pc.c`) | Apache 2.0 |
| [libjuice](https://github.com/paullouisageneau/libjuice) 1.7.4 (fetched by CMake, pinned by hash, unchanged; its source is at that address) | online play's direct connection between players, ICE over UDP (`port/src/common/online_ice_pc.c`); not in the browser build | MPL 2.0 |
| [libarchive](https://github.com/libarchive/libarchive) 3.8.1 (fetched by CMake, pinned by hash, unchanged; only its reader and RAR formats are built) | reading .rar mods (`port/settings/features/mods_archive.cpp`) | BSD 2-Clause |
| [libadrenotools](https://github.com/bylaws/libadrenotools) and [liblinkernsbypass](https://github.com/bylaws/liblinkernsbypass) by Billy Laws (fetched by CMake at a pinned commit, unchanged; Android arm64 only) | loading a GPU driver package the player downloaded themselves ([GPU_DRIVERS.md](GPU_DRIVERS.md), `port/android/native/gpu_driver_android.c`); the APK carries its four hook libraries; the notice and licence text are on the launcher's About tab | BSD 2-Clause (below) |
| The relay's root certificates (`port/src/common/online_roots.inc`, from curl's copy of Mozilla's list, `tools/port/gen_online_roots.py`) | checking the relay is Cloudflare's | MPL 2.0 (Mozilla's list) |

On Windows the desktop package also carries Microsoft's Visual C++ runtime DLLs, redistributed under the Visual Studio licence terms.

### libadrenotools and liblinkernsbypass (Android arm64)

Both are under this licence, with the same notice:

```
BSD 2-Clause License

Copyright (c) 2021, Billy Laws

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

Paper Cut ships no GPU driver and downloads none: the driver packages are the player's own.

### Video encoders: the system's, none shipped

Saving a replay as a video ([VIDEO_EXPORT.md](VIDEO_EXPORT.md)) uses only encoders the operating system
already has, called through its own interfaces: Media Foundation on Windows (`mfplat`, `mfreadwrite`),
AVFoundation and VideoToolbox on macOS and iOS, MediaCodec on Android (`libmediandk`). Paper Cut includes no
H.264, AAC or other codec, no GPL code and nothing patent-encumbered for it: those licences are the system's.
On Linux it runs a system `ffmpeg` when the player has one, as a separate program (never linked or shipped;
its licence and the encoders it was built with are the player's install's); without one, and wherever no
encoder can be used, it writes a lossless PNG sequence (zlib, above) and a WAV file instead.

## Build scripts in `tools/`

`tools/project.py`, `tools/download_tool.py`, `tools/decompctx.py`, `tools/transform_dep.py` and `tools/changes_fmt.py` come from [dtk-template](https://github.com/encounter/dtk-template), the decomp-toolkit project template. `tools/ninja_syntax.py` is from the [ninja](https://github.com/ninja-build/ninja) project (Apache License 2.0, notice in the file). The other scripts were written for this project; Paper Cut's, in `tools/port/`, are described in [TECHNICAL.md](TECHNICAL.md).

## Build-time tools

These are not in the repository. The first build downloads them into `build/`, at the versions pinned in `configure.py` (see the decompilation's [BUILDING.md](https://github.com/LLCOOLT/ttyd/blob/main/docs/BUILDING.md)); each comes under its own licence from its authors.

| Tool | Used for | Source |
|---|---|---|
| decomp-toolkit (`dtk`) | splitting the original files, linking RELs, the hash check | [encounter/decomp-toolkit](https://github.com/encounter/decomp-toolkit) |
| objdiff-cli | progress reports (`report.json`) | [encounter/objdiff](https://github.com/encounter/objdiff) |
| sjiswrap | converting UTF-8 sources to Shift-JIS for the compiler | [encounter/sjiswrap](https://github.com/encounter/sjiswrap) |
| Metrowerks CodeWarrior compilers and linker (GC/2.6 for the game and the link, GC/1.2.5n for the SDK, GC/1.3.2 for MusyX) | compiling and linking | the decomp.dev compiler archive (`files.decomp.dev`) |
| GNU binutils for PowerPC | assembling the original assembly routines | [encounter/gc-wii-binutils](https://github.com/encounter/gc-wii-binutils) (a build of [GNU binutils](https://www.gnu.org/software/binutils/)) |
| wibo (Linux) | running the Windows compilers | [decompals/wibo](https://github.com/decompals/wibo) |

`tools/ttydasm` (a Rust program) pulls its Rust crates from crates.io when you build it with Cargo.

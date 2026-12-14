# Third-party notices

TheftPad combines its own iOS and iPadOS code with the components below. Each
keeps its own copyright and licence. The app bundle carries these texts in its
`Notices` folder.

| Component | Version | Licence | Use in TheftPad |
|---|---|---|---|
| [reG2](https://github.com/reG2-project/reG2) port (`port/`) | `049db766` with `patches/reG2` | GNU AGPL 3.0 or later, with the "Based on reG2" notice of `port/NOTICE` | The SDL3 platform layer, OpenGL ES renderer, menus, settings and saves around the game code, built into `reg2.framework`; its installer (`port/setup/install.cpp`) runs the game-data import |
| [gta2_re](https://github.com/CriminalRETeam/gta2_re) game code (reG2's `Source/`) | as vendored by reG2 `049db766` | **No licence.** reG2 states that this code "is not ours to license" | The decompiled GTA2 (PC 10.5) game logic, built into `reg2.framework` |
| [SDL](https://libsdl.org) | 3.4.18 with TheftPad’s UIKit scene-bounds fix in `patches/SDL3` | zlib | Window, OpenGL ES context, input, controllers, audio, app lifecycle (`SDL3.framework`) |
| [OpenAL Soft](https://github.com/kcat/openal-soft) | 1.25.2 | LGPL 2.1 or later | reG2's 3D SOUND, loaded at run time from `Frameworks/libopenal.1.dylib` |
| [libbink](https://github.com/raynorpat/libbink) | as vendored by reG2 | LGPL 2.1 | The intro movie's Bink decoder, linked statically into `reg2.framework`; this repository and reG2's hold its source |
| [ENet](http://enet.bespin.org) | 1.3.18, vendored by reG2 | MIT | reG2's network game code, compiled into `reg2.framework` |
| [libarchive](https://github.com/libarchive/libarchive) | 3.8.11 | BSD 2-Clause | Import from disc images and archives |
| [unshield](https://github.com/twogood/unshield) | 1.6.2 | MIT | Import from InstallShield cabinets (the original CD and the 2004 installer) |
| [zlib](https://github.com/madler/zlib) | 1.3.2 | zlib | Compression for the import |
| [xz](https://github.com/tukaani-project/xz) | 5.8.4 | 0BSD | Compression for the import |
| reG2's gamepad prompt pictures | as vendored by reG2 | CC0 | Button pictures in reG2's menus |

TheftPad's touch controls, three-dot menu, settings panel and layout editor
are adapted from SunPad's `SunPadGameOverlay` and `SunPadSettings`
(Chris Sotraidis, GPL-3.0-or-later), by the same author.

Grand Theft Auto and GTA2 are trademarks of Take-Two Interactive. TheftPad is
unofficial and is not affiliated with or endorsed by Rockstar Games or
Take-Two Interactive. No game data, executable, music or artwork from GTA2 is
part of this repository or of any build it produces; the owner imports their
own copy on their device. See [`docs/LEGAL_AND_PROVENANCE.md`](docs/LEGAL_AND_PROVENANCE.md).

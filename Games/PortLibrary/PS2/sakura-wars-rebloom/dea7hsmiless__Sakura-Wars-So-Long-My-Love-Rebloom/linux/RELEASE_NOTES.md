# Rebloom 0.3 — release notes

Third release. 0.2 made the game installable and playable. 0.3 is about telling you whether your
copy is the right one, and making a bug report possible without a conversation.

## Your disc is now checked against Redump

The launcher profile declares the disc it expects. **0.3 adds the verified checksums**, so
RecompLauncher can tell you whether the ISO you imported is the release this build was made for,
rather than merely one with the right serial number.

| Disc | Size (bytes) | CRC32 |
| --- | --- | --- |
| Disc 1 — English voices (SLUS-21927) | 7,702,773,760 | `8c68b2fa` |
| Disc 2 — Japanese voices (SLUS-21930) | 7,702,380,544 | `0eecb56f` |

These come from the Redump PlayStation 2 datfile and were confirmed against a real disc image:
the file is exactly 7,702,773,760 bytes and its CRC32 computes to `8c68b2fa`. A rip that has been
rebuilt, trimmed or patched will now be reported as not matching instead of being accepted
silently.

## New: update check

The launcher asks GitHub once at startup whether a newer release exists. If there is one, a quiet
line appears in the footer; click it to open the release page. If you are offline, GitHub is
unreachable, or there is nothing newer, nothing is shown at all. The check never blocks the
launcher and never delays Play.

## New: support bundle

The Support page has a **Write support bundle** button. It writes one zip to your Desktop:

- launcher version, Windows version, CPU count and UI scale
- your launcher settings
- the launcher log
- the game's log, if there is one
- `recomplauncher.json`
- your GPU name and driver version

Attach that to an issue and most of the first round of questions answers itself. **Memory cards,
save states and disc images are never included** — the bundle is built from an explicit list of
files, not by walking the game folder, so a save cannot be swept up by accident.

Linux gets the same update check and the same support bundle as Windows; on Linux the bundle is
written to your Desktop, or to your home folder if there is no Desktop.

## Texture packs: they now actually replace textures

Reports that "the pack is installed but nothing looks different" had two separate causes, and both
are fixed in the game itself this time.

**The game could not identify most of the textures it drew.** It only remembered a texture's
identity at the moment it was uploaded, then forgot it a few frames later — so long after an upload
there was no way to know which texture it was looking at, and no replacement was ever applied. It
now keeps a durable record of what each area of graphics memory holds, and re-reads memory every
few frames so a texture that has since been overwritten is recognised again. In testing this took
the number of textures the pack was *offered* from 3 to roughly 10,000 in the same stretch of game.

**A pack image larger than the upload it replaces was rejected.** The game recorded the size of the
fragment it saw uploaded, then compared that against the full size a draw asks for, decided they
disagreed, and ignored the replacement. Replacement images are now accepted at 1x, 2x, 4x or 8x of
the size actually drawn, and an image that covers only part of a texture is placed at the top-left
rather than being thrown away.

**Measured results, on both discs:**

- Disc 2 with its own pack: **23 of 25 frames visibly change**.
- Disc 1 with a pack made from its own textures: **17 of 20 frames**.
- With no pack installed the game runs exactly as before, to the same cycle count.

**A crash on Linux is also fixed.** With any pack loaded, the GPU buffer for replacements grew to
160 MB, and a driver that allows only the Vulkan-guaranteed 128 MB could not bind it — the game
aborted. The replacement buffer is now sized to what the driver reports, with room to spare.

**One honest limit.** The widely available pack is authored for Disc 2 (SLUS-21930, Japanese
voices). Disc 1 shares only a small part of its artwork with it — measured at 0.6% of sampled
textures — so Disc 2's pack will improve a little on Disc 1 and a lot on Disc 2, and that is a
property of the two discs, not of this build. A pack generated from your own disc, with the
launcher's dump option, now loads and applies properly.

## Texture packs: the launcher tells you when a pack is not working

Before the runtime fix, "pack installed but nothing looks different" could also mean the launcher
had picked a pack the game could never load. Three launcher changes:

- **The Textures page says which of three states the pack is in** — *N replacement textures
  ready*, *selected but not usable* (with the exact folder that was searched), or *no pack
  installed*. A pack that cannot be used is now red, not quietly "loaded".
- **Play warns before starting.** If a pack is selected but unusable, you get one clear dialog
  naming the folder it looked in, and the option to open Settings instead of launching a game
  that would look identical to having no pack.
- **Every play writes one line to the log** saying which pack, if any, that run will use. That
  line goes into the support bundle, so "did my pack load" is answered without a conversation.

**Linux gained real pack support.** The Linux launcher recognised manifest packs only and never
told the game about a PCSX2 `.dds` pack, so those packs did nothing at all on Linux. It now finds
them and passes the folder to the game, the same way Windows does.

**Android and iOS had the same bug, and are fixed too.** Both set only the PNG-override variable
and never `PS2_TEX_PACK`, so PCSX2 `.dds` packs were silently inert on both. All four platforms
now detect a `.dds` folder, accept it when you install it, and hand it to the game.

**A pack one folder deeper is now found.** Many archives unpack to `<name>\SLUS-21930\replacements\`.
All four launchers previously looked only one level down and missed that shape.

`textures\README.txt` in the package now explains where packs have to live, the two layouts that
work, and how to check that a pack actually loaded.

## Version numbers now tell the truth

Three of the four interfaces were reporting the wrong version, which made every bug report harder
to act on:

- Windows and Linux said **"Launcher 0.1"** on the About page. Now 0.3.
- Android said **"0.1"** in its About card and its status line. Now 0.3.
- iOS said **"0.1"**. Now 0.3.

## Unchanged, and still true

- **Saves carry over.** Copy the new files over the old folder; do not delete it. Memory cards and
  save states live in `game/data` and no update replaces them.
- **No game data is included.** Bring your own disc.
- AVX2 remains off by default on Windows and Linux.

## Known issues

- Fades can ghost and edges can look jagged at 2x and 3x. Still open; 1x is unaffected.
- The film player is built into the runtime and remains off. It is not claimed by this release.
- Texture packs load and apply, but how much of the screen changes depends on the pack. A pack
  authored for the other disc covers only part of the artwork; see the note above.
- Linux has one unresolved report of the game not launching. It is not closed.

## Requirements

Linux x86-64, glibc 2.39+, Vulkan 1.1, X11 or Wayland, and your own discs. No game data is
included. The AppImage needs FUSE 2, or run it with `--appimage-extract-and-run`.

The AppImage stores discs, saves and `launcher.ini` in `~/.local/share/rebloom` (or
`REBLOOM_HOME`); the tar.gz stays portable.

## Credits

- **ps2-native-recomp** by exoteric33 — the recompiler and runtime.
- **ps2-web-recomp** by Samir Nuri — the code generator underneath it.
- **wgpu-native**, **SDL2** — see `THIRD-PARTY.md`.

# HD texture packs: making one, and installing one

Both halves work now. The runtime can dump a game's textures into a pack skeleton
(`PS2_DUMP_TEXTURES`), and all four launchers install a finished pack from Settings.

## Making a pack

Run the game once with `PS2_DUMP_TEXTURES` set to a folder:

```sh
PS2_DUMP_TEXTURES=/tmp/sakura-dump ./game/SakuraWarsV --disc "...iso" --game-dir game/data
```

Windows: `$env:PS2_DUMP_TEXTURES = 'C:\sakura-dump'` in PowerShell, or
`set PS2_DUMP_TEXTURES=C:\sakura-dump` in `cmd`, before starting the game. The launchers pass
environment variables through, so setting it before opening the launcher works too.

Play as far as the art you want to redo. The game writes:

```
sakura-dump/
  textures_index.tsv          the manifest, appended as textures appear
  tex/<key>_<w>x<h>.png       one PNG per texture, at the texture's own size
```

The dump is written **while you play**, not at exit, so closing the window — or killing the process
— still leaves a usable manifest and a complete PNG for everything seen so far. A texture uploaded
every frame is written once.

Then edit. Keep the key and the two size columns exactly as they are: the key is a content hash of
the console's own bytes, and it is the only thing the game can match a replacement by. The recorded
size is the texture the game uploads, not your PNG's.

- Replace a PNG with the same picture at **2x, 4x or 8x** the recorded size and it is used as an HD
  override.
- Any other size is ignored, silently, and the console texture is drawn instead.
- Colours are 8-bit RGBA. Alpha is the PS2's 0–128 range, scaled to 0–255 in the PNG.

Point the launcher at the folder (Settings → Texture pack → **Add folder...**) or set
`PS2_TEX_OVERRIDE_DIR=<folder>`, and start again.

### What the dump covers

Only textures the override path can replace: `PSMT8`, `PSMT4`, `PSMCT32`, `PSMCT16` and `PSMCT16S`.
That is most of what a game draws, but not everything. Textures drawn straight from a render target,
some streaming cases, and anything the runtime never sees as an upload are not dumped and cannot be
replaced.

Indexed textures are converted through the palette the GPU holds when they are first seen, so a
texture whose palette changes later is recorded with the colours it had at that moment.

### Check it works

```
[gpu] PS2_DUMP_TEXTURES: writing textures to C:\sakura-dump
[gpu] PS2_DUMP_TEXTURES: 412 textures written to C:\sakura-dump
```

Only the second line appears at a clean exit; the PNGs and the manifest are there either way. Then,
with the pack installed:

```
[gpu] indexed 412 moddable textures from ...\textures_index.tsv (live 1x/HD .png overrides active)
[gpu] loaded live 2x .png texture override: ...\tex\title_logo.png (512x512)
```

If the first line is missing, the manifest was not found or had no parseable lines. If the second is
missing, the size rule failed: the PNG is not exactly 1x, 2x, 4x or 8x the recorded size.

## Installing a pack

All four launchers install packs the same way. A pack is a `.zip` (or an unpacked folder) that
contains `textures_index.tsv` plus the PNGs it names. The launcher copies it into its own data
folder, normalises the manifest to the pack root, remembers the folder name, and points the game
at it.

**Windows** — Settings -> Graphics -> **Install .zip...** or **Add folder...**. The chooser lists
every installed pack; **Remove** deletes the copy, **Open folder** shows where packs live. Dropping
a `.zip` on the Settings page installs it. (A `.iso` anywhere still imports a disc.) Packs live in
`textures\` beside the launcher, or beside `launcher.ini` when `--data` is used. From a script:
`"Rebloom Launcher.exe" --install-pack <file.zip|folder> [--data <dir>]` prints the installed
folder and exits 0, or prints the reason and exits 1.

**Linux** — Settings -> Texture pack -> **Install .zip...** / **Add folder...** / **Remove** /
**Open folder**. Packs live in `~/.local/share/rebloom/textures` (or `$REBLOOM_HOME/textures`).
From a script: `python launcher.py --install-pack <file.zip|folder> [--data <dir>]`.

**Android** — Settings -> Texture pack -> **Install .zip...**. The picker takes the archive through
the Storage Access Framework, so no storage permission is needed. Packs live in the app's own
folder, `Android/data/com.rebloom.sakurawarsv/files/data/textures`. **Game's own** turns the pack
off without deleting it; **Remove pack** deletes the copy.

**iOS** — Settings -> Texture pack -> **Install .zip...**. The document picker copies the archive
into the app. Packs live in the app's Documents folder,
`game-data/textures`. **Game's own (none)** turns the pack off; **Remove pack** deletes the copy.

Every launcher sets `PS2_TEX_OVERRIDE_DIR` to the folder that holds the manifest and
`PS2_TEX_OVERRIDE_ALL=1` when a pack is active. Without the second variable, a pack whose archive
kept the author's timestamps can silently do nothing; the launchers force every entry instead.

A pack that has no `textures_index.tsv` is refused with an explanation, because the game ignores a
folder of loose PNGs. That message is the only documentation a player meets at the moment they
need it.

The Windows player package ships an empty `textures\` folder with a short README, so a pack can
also be dropped there by hand; the Settings page lists it on the next open.

A pack that has no `textures_index.tsv` is refused with an explanation, because the game ignores a
folder of loose PNGs. That message is the only documentation a player meets at the moment they need
it.

## What a pack is

A pack is a folder with two things:

```
my-pack/
  textures_index.tsv          the manifest
  tex/<anything>.png          the replacement images
```

Nothing else. The game looks for `textures_index.tsv` in the folder the launcher points at, and
only then for the PNGs named in it. **A folder of loose PNGs does nothing.** That is why the
launcher's "HD textures" field and the 0.1 release notes (which say `game/textures`) are
misleading: the folder is ignored unless it holds a manifest.

## Enabling it

| Variable | Value | Meaning |
| --- | --- | --- |
| `PS2_TEX_OVERRIDE_DIR` | folder | Where the manifest lives. Wins over the variable below. |
| `PS2_TEX_OVERRIDES` | folder | Same, older name. Also accepts a path to the `.tsv` itself. |
| `PS2_TEX_OVERRIDES` | `1` | Search the default locations instead (below). |
| `PS2_TEX_OVERRIDES` | unset or `0` | Off. This is the default. |
| `PS2_TEX_OVERRIDE_ALL` | `1` | Apply every entry in the manifest, ignoring the change test. Use this to hand a finished pack to someone else. |
| `PS2_TEX_HOT_RELOAD` | `1` | Re-check the PNGs every 120 frames so an edit shows without restarting. Never happens while a batch is drawing. |

Default search locations when `PS2_TEX_OVERRIDES=1`:

```
assets_unpacked/textures_index.tsv
mods/textures_index.tsv
../assets_unpacked/textures_index.tsv
games/<name>/assets_unpacked/textures_index.tsv
games/<name>/assets_unpacked/<sub>/textures_index.tsv
../games/<name>/...   (same two shapes)
```

The Windows and Linux launchers install packs from Settings and pass the manifest folder to the
game, so a player who uses the installer does not touch these variables.

## The manifest

Plain text, one texture per line, six tab-separated fields, `#` starts a comment, CRLF is fine.
The separator is a real tab character; the spacing below is only for reading.

```
<key hex>  <width>  <height>  <mtime_ns>  <size bytes>  <relative png path>
```

Example:

```
# key              w    h    mtime_ns        size   file
9c1f0b6a2d4e8f31   256  256  0               0      tex/title_logo.png
0a7d33c48b1e5f92   128  512  0               0      tex/chr_ayame_body.png
```

- `key` is a 64-bit hexadecimal content key. **The author cannot choose it.** It is computed from
  the console's own texture bytes, as explained below.
- `width` and `height` are the console's texture size, not the PNG's. The PNG must be exactly
  1x, 2x, 4x or 8x those dimensions. Anything else is ignored, silently.
- `mtime_ns` and `size` are the reference metadata used by the change test. Writing `0 0` makes
  the entry always count as changed, which is what you want for a pack you intend to hand out.
- Several lines may share a key; the first whose file counts as changed is used. This is how a
  pack can carry alternatives for the same texture.

## The key

`content_key()` in `runtime/src/gs/gpu/gpu.cpp` hashes the **unswizzled 1x texture** as it is
uploaded to graphics memory, sampled every 8 bytes across the image plus the last 8 bytes. It is
stable for a given upload but it is not a filename, a hash of the PNG, or anything a person can
guess. It also only exists for the formats the override path understands:

```
PSMT8, PSMT4, PSMCT32, PSMCT16, PSMCT16S
```

The override therefore applies only when three things line up: the uploaded texture's decoded
width and height match `orig_w` and `orig_h`, the content key matches a manifest line, and that
line counts as changed.

## The change test

`check_tex_entry_stat()` compares the PNG's size and modification time on disk against the
manifest's two numbers:

```
changed = PS2_TEX_OVERRIDE_ALL == "1"
       || size  != <size bytes>
       || mtime != <mtime_ns>      (whole seconds outside Linux)
```

If nothing is "changed", the entry is inert and the console texture draws as usual. This is what
hot reload rides on: you edit a PNG, its stat changes, and the next check picks it up. It is also
the trap for distributed packs: a zip that preserves the author's timestamps and a manifest that
recorded them will load nothing until the player flips `PS2_TEX_OVERRIDE_ALL=1`.

## Size rules

The replacement must be an exact multiple of the console texture, and the multiple is read from
the PNG itself:

| PNG size | Effect |
| --- | --- |
| `w x h` | 1x replacement, same pixels, useful for recolours and fixes |
| `2w x 2h` | 2x detail |
| `4w x 4h` | 4x detail |
| `8w x 8h` | 8x detail |
| anything else | rejected, silently: the console texture is used |

Accepted PNGs: 8-bit, non-interlaced, colour type 0, 2, 3 (with palette and optional `tRNS`),
4 or 6. Alpha is rescaled from 0-255 to the console's 0-128 range.

Overrides get 28 MiB of decoded texture space of their own. When it fills up the cache is
recycled and the textures reload.

## Caveats

- Extracted textures are the game's art. Keep a dump to yourself. An edited pack is the editor's
  own work, but it is still derivative of the original.
- Packs replace what the game uploads; they cannot add geometry, change text drawn as sprites, or
  fix UV seams.
- Textures that never pass through an upload the runtime sees (some FMV paths, some streaming
  cases) cannot be replaced.
- A wrong-sized PNG is ignored rather than stretched, so a pack can look half-applied.

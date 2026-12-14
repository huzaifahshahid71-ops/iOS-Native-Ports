# Rebloom 0.3

Third release. 0.2 made the game installable and playable. 0.3 is about telling you whether your
copy is the right one, making a bug report possible without a conversation, and getting texture
packs to actually appear on screen.

## Your disc is now checked against Redump

The launcher profile declares the disc it expects. **0.3 adds the verified checksums**, so
RecompLauncher can tell you whether the ISO you imported is the release this build was made for,
rather than merely one with the right serial number.

| Disc | Size (bytes) | CRC32 |
| --- | --- | --- |
| Disc 1 — English voices (SLUS-21927) | 7,702,773,760 | `8c68b2fa` |
| Disc 2 — Japanese voices (SLUS-21930) | 7,702,380,544 | `0eecb56f` |

These come from the Redump PlayStation 2 datfile and were confirmed against a real disc image: the
file is exactly 7,702,773,760 bytes and its CRC32 computes to `8c68b2fa`. A rip that has been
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

## Texture packs now actually replace textures

Reports that "the pack is installed but nothing looks different" were correct: the game could not
identify most of the textures it drew, so no replacement was ever applied. Two fixes inside the
game:

- **It remembers what is in graphics memory.** A texture's identity used to be forgotten a few
  frames after it was uploaded. It is now kept, and memory is re-read every few frames so a texture
  that has been overwritten is recognised again. In the same stretch of game, the number of
  textures offered to a pack went from **3 to roughly 10,000**.
- **Larger replacement images are accepted.** The game compared the size of the piece it saw
  uploaded against the full size a draw asks for, found they disagreed, and ignored the image. It
  now takes 1x, 2x, 4x or 8x images and places a smaller one at the top-left.

Measured on both discs: Disc 2 with its own pack changes **23 of 25 frames**; Disc 1 with a pack
made from its own textures changes **17 of 20**. With no pack, the game runs exactly as before.

**A Linux crash with packs is also fixed.** The replacement buffer grew past what some drivers
allow to be bound at once, and the game aborted. It is now sized to the driver's own limit.

**About the pack most people have.** The available pack is authored for Disc 2 (SLUS-21930). Disc 1
shares only a little of its artwork with it — measured at 0.6% of sampled textures — so it improves
Disc 1 slightly and Disc 2 substantially. That is a property of the two discs, not of this build.
The launcher's texture dump can now make a pack from your own disc, and that pack loads properly.

The launcher also stops pretending. The Textures page reports whether a pack is *ready*,
*selected but not usable* (naming the folder it searched) or *not installed*; Play warns before
starting with an unusable pack; and every run writes one line to the log saying which pack it used.
Linux, Android and iOS now pass PCSX2 `.dds` packs to the game at all, and a pack one folder deeper
(`<name>\SLUS-21930\replacements\`) is found on all four platforms.

## Version numbers now tell the truth

Three of the four interfaces were reporting the wrong version, which made every bug report harder
to act on:

- Windows and Linux said **"Launcher 0.1"** on the About page. Now 0.3.
- Android said **"0.1"** in its About card and its status line. Now 0.3.
- iOS said **"0.1"**. Now 0.3.

## Updating

**Copy the new files over the old folder. Do not delete the old folder first.**

Your memory cards and save states live in `game/data`. Deleting the folder deletes them. Copying
new files over the top replaces the program and leaves your saves where they are.

On Android, install the new APK directly over the old one. It is signed with the same key, so the
update is accepted and your saves stay.

## Still not fixed

- Fades can ghost and edges can look jagged at 2x and 3x. Open since 0.2; 1x is unaffected.
- The film player is built into the runtime and remains off by default. 0.3 does not claim it.
- A pack authored for one disc covers only part of the other disc's artwork; see above.
- One Linux report of the game not launching is still open and unresolved.

## Downloads

| Platform | File | Notes |
| --- | --- | --- |
| Windows | `Rebloom-0.3-Windows-x86_64.zip` | Windows 10/11 x64; Direct3D 12 or Vulkan |
| Linux | `Rebloom-0.3-x86_64.AppImage` | x86-64, glibc 2.39+, Vulkan 1.1 |
| Linux alternative | `Rebloom-0.3-Linux-x86_64.tar.gz` | Same package, for systems that cannot run an AppImage |
| Android | `Rebloom-0.3-android-arm64.apk` | Android 9+ arm64; debug-signed sideload |
| iOS | `Rebloom-0.3-ios-unsigned.ipa` | iOS 16.4+ arm64; sign with your own certificate |

No game data, disc image or BIOS is included. Use your own discs.

Rebloom is a community static recompilation. Not affiliated with Sega or Red Entertainment.

# TheftPad

<p align="center">
  <img src="apple/ios/Assets.xcassets/AppIcon.appiconset/AppIcon.png" width="128" height="128" alt="TheftPad app icon">
</p>

<p align="center">
  <img alt="iOS and iPadOS 16+" src="https://img.shields.io/badge/iOS%20%2F%20iPadOS-16%2B-0A84FF?logo=apple">
  <img alt="Native ARM64" src="https://img.shields.io/badge/native-ARM64-30D158">
  <img alt="Built on reG2" src="https://img.shields.io/badge/engine-reG2-FF9F0A">
  <img alt="OpenGL ES renderer" src="https://img.shields.io/badge/renderer-OpenGL%20ES-5E5CE6">
  <img alt="Experimental" src="https://img.shields.io/badge/status-experimental-FFD60A">
  <img alt="Tested on iPad Pro M2" src="https://img.shields.io/badge/iPad%20Pro%20M2-gameplay%20tested-30D158">
  <img alt="Game data not included" src="https://img.shields.io/badge/game%20data-not%20included-FF453A">
  <a href="https://github.com/chrissotraidis/padmint"><img alt="Build TheftPad with PadMint" src="https://img.shields.io/badge/PadMint-build%20your%20own-3EB489"></a>
  <a href="https://discord.gg/xwHfUD2bxW"><img alt="Join the community on Discord" src="https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&amp;logoColor=white"></a>
</p>

<p align="center">
  <a href="#get-theftpad"><strong>Get TheftPad</strong></a> ·
  <a href="#testing-on-your-ipad">Test on iPad</a> ·
  <a href="#touch-controls">Touch controls</a> ·
  <a href="#the--menu">Menu</a> ·
  <a href="#current-status">Status</a> ·
  <a href="#frequently-asked-questions">FAQ</a> ·
  <a href="https://discord.gg/xwHfUD2bxW">Discord</a>
</p>

**Grand Theft Auto 2 on iPhone and iPad, running natively.** TheftPad brings
touch controls, controller support and the ••• menu of MeleePad and SunPad to
GTA2. Build your personal copy on your Apple Silicon Mac with
[PadMint](https://github.com/chrissotraidis/padmint) or from source, then import
your own copy of the PC game on the device.

![TheftPad's touch controls on iPad: the move stick and weapon pill on the left, the green fire button, red jump button, car and horn buttons, next-weapon and pause pills on the right, and the ••• menu button in the corner](docs/readme/theftpad-on-foot-ipad.jpg)

<sub>TheftPad's controls and menus are shown over an original illustrated city
that stands in for the game in every picture here. The repository contains no
GTA2 artwork.</sub>

The game runs on [reG2](https://github.com/reG2-project/reG2), the SDL3 port of
the [gta2_re](https://github.com/CriminalRETeam/gta2_re) decompilation of
GTA2. It is compiled to ARM64, runs the game's original 30 steps per second and
is drawn by reG2's OpenGL ES renderer at the screen's full resolution. There is
no emulator, JIT or streaming. TheftPad provides the iOS app, controls and
integration. See [credits](#credits).

> [!NOTE]
> **AI disclosure:** TheftPad uses substantial AI assistance for code, tests,
> documentation, debugging and maintenance. The maintainer reviews accepted
> changes. Build, test and device records describe what was checked. Upstream
> authors are not responsible for TheftPad-specific changes.

<table>
  <tr>
    <td width="50%"><img src="docs/readme/theftpad-driving-ipad.jpg" alt="In a vehicle on iPad: the accelerator slider and purple brake at the bottom, the red handbrake button and the get-out button"></td>
    <td width="50%"><img src="docs/readme/theftpad-menu-controls-ipad.jpg" alt="The ••• menu open on iPad with its Controls group: Touch Control Settings, Aim Stick, Floating Move Stick, Left-Handed Layout and Hide Touch Controls With a Controller"></td>
  </tr>
  <tr>
    <td align="center"><sub>Driving: accelerator slider, brake and handbrake</sub></td>
    <td align="center"><sub>The ••• menu and its Controls group</sub></td>
  </tr>
  <tr>
    <td><img src="docs/readme/theftpad-on-foot-iphone.jpg" alt="TheftPad's touch controls on a landscape iPhone"></td>
    <td><img src="docs/readme/theftpad-settings-iphone.jpg" alt="The Touch Control Settings panel on iPhone: opacity, size, floating move stick, aim stick, left-handed, auto-hide with controller, move controls and reset"></td>
  </tr>
  <tr>
    <td align="center"><sub>The same layout on iPhone</sub></td>
    <td align="center"><sub>Touch Control Settings</sub></td>
  </tr>
</table>

## Get TheftPad

TheftPad publishes its source code and [PadMint](https://github.com/chrissotraidis/padmint)
build recipe, not prebuilt IPAs. Because compiled builds include the unlicensed
`gta2_re` decompiled game code, you build your own personal copy on an Apple
Silicon Mac and keep that IPA for yourself (**never share or upload it**).

You need an Apple Silicon Mac with full Xcode (and its iOS platform),
[Homebrew](https://brew.sh), about 5 GB of free space, and an iPhone or iPad on
iOS/iPadOS 16 or later with Developer Mode on. Once, in Terminal:

```sh
brew install cmake ninja xcodegen
```

### Build with PadMint (easiest)

1. Download [PadMint](https://github.com/chrissotraidis/padmint/releases/latest),
   unzip it and double-click `PadMint.command`.
2. In the PadMint page that opens in your browser, choose **TheftPad** and click
   **Make my copy**. PadMint fetches the pinned reG2 sources, applies TheftPad's
   port patches, builds `reg2.framework` and `TheftPad.app`, audits the IPA and
   saves it to your Downloads folder.
3. Install the IPA with AltStore Classic, SideStore or Sideloadly
   ([`docs/INSTALL_IPA.md`](docs/INSTALL_IPA.md)).

### Build from source

From a checkout of this repository:

```sh
./scripts/bootstrap-dependencies.sh            # reG2 at the pinned revision + TheftPad's patches
./scripts/ios-build-deps.sh all                # SDL3, OpenAL Soft and the import libraries
./scripts/ios-build-engine.sh device           # reg2.framework
TP_DEVELOPMENT_TEAM=<team-id> ./scripts/ios-build-app.sh device Debug
xcrun devicectl device install app --device <udid> \
  build/ios-app/device/DerivedData/Build/Products/Debug-iphoneos/TheftPad.app
```

`<team-id>` is your Apple development team and `<udid>` comes from
`xcrun devicectl list devices`.

**Unsigned IPA from source:** run `./scripts/ios-build-app.sh device Release`,
then `./scripts/package-ios.sh`, and install the IPA with AltStore Classic,
SideStore, Sideloadly or another tool that re-signs it
([`docs/INSTALL_IPA.md`](docs/INSTALL_IPA.md)).

### Developer Mode, signing and updates

Before the first install, connect your iPhone or iPad by cable, trust the Mac,
and turn on **Settings › Privacy & Security › Developer Mode** (the device
restarts). A build signed with a free Apple ID stops opening after seven days,
and a paid developer account's build lasts a year. Install again to renew it.
Saves stay.

**Updating:** install over your existing TheftPad with the same signing team.
Saves, settings and touch layouts carry over.

Every build step, the Simulator tests and the macOS reference build are in
[`docs/BUILDING.md`](docs/BUILDING.md).

## First launch

<img src="docs/readme/theftpad-first-launch.png" alt="TheftPad's first-launch screen asking for the GTA2 folder or file" width="560" align="right">

1. Open TheftPad. It asks for your copy of GTA2 for PC. The Steam release, the
   original CD and the 2004 Rockstar Classics installer all work.
2. Tap **Choose GTA2 Folder or File…** and pick the GTA2 folder, its `data`
   folder, a `.zip` of it, the disc image or the installer.
3. Or copy the folder into **Files › On My iPad › TheftPad › Import** and tap
   **Import from TheftPad Folder**. From a Mac,
   `./scripts/prepare-game-data.sh <GTA2 folder> --device <udid>` copies it
   there.

TheftPad checks the files, copies them into its own storage and starts the
game. An import never overwrites saves or settings.

<br clear="right">

## Testing on your iPad

The Steam installation was imported on a 12.9-inch iPad Pro (M2) running
iPadOS 27.2.1. Build 23 reached Downtown at 2732×2048 in landscape and
passed the touch gameplay and ••• menu test. The
[iPad hands-on checklist](docs/TESTING.md#ipad-hands-on-checklist) covers the
import, the ••• menu, walking, driving with two thumbs, the aim stick, touch
settings, saves, a controller and a 20-minute session.

If something goes wrong, open a
[bug report](https://github.com/chrissotraidis/theftpad/issues/new?template=bug_report.yml)
with the build from **••• › Help & About › About TheftPad** and the log from
**••• › Help & About › Share Diagnostic Log…**. Read the log before attaching
it, and never attach game files or screenshots of the game.

## Touch controls

The layout is MeleePad's, slot for slot. The stick, the A/B/X/Y cluster and its
colours, the L, R and START pills and their sizes all match, with GTA2's
actions on the slots whose role they share and a symbol in place of each
letter.

| MeleePad slot | TheftPad control | Does |
|---|---|---|
| Main stick | Floating move stick (touch the lower-left play area to show it, drag to move, lift to hide it) | Walk, steer, move through menus |
| A, large green | Target | Fire (✓ in menus) |
| B, red | Arrow | Jump (P is the handbrake in a vehicle, back in menus) |
| X, light | Car | Get in a vehicle (walking figure to get out) |
| Y, light | Speaker | Horn |
| L pill | « | Previous weapon |
| R pill | » | Next weapon on foot |
| START pill | ⏸ | Pause |
| C-stick, yellow | Aim stick | Hidden until you turn it on |
| In a vehicle | Accelerator slider and purple brake | Touch further right for more throttle, and the last quarter is full |
| Top right | **•••** | The menu (opening it pauses the game) |

GTA2's original controls never need the aim stick, so it starts hidden. **••• ›
Controls › Aim Stick** shows it. Choosing TWIN STICK in the game's **OPTIONS ›
CONTROLS** shows it on foot and in vehicles with a roof gun.

**••• › Controls › Touch Control Settings…** sets opacity and size, the floating
stick, left-handed play and hiding the overlay while a controller is
connected. **Move controls** lets you drag and resize every control, and iPhone
and iPad keep separate layouts.

Pair an Xbox Wireless Controller in iPad **Settings › Bluetooth**. By default,
connecting an extended gamepad hides the gameplay controls and leaves **•••**
available. Disconnect it to bring the touch controls back. Both touch and
controller bindings use the game's **OPTIONS › CONTROLS** menu.

On iPadOS 26 and later, the game uses its iPad window's dimensions when the
window rotates or moves to an external display. Physical TV output and HDMI
disconnect/reconnect are still awaiting a hardware test.

## The ••• menu

The button in the top-right corner opens the same grouped menu as MeleePad and
pauses the game while it is open.

| Group | What's in it |
|---|---|
| **Resume Game** | Closes the menu and unpauses |
| **Controls** | Touch Control Settings, Aim Stick, Floating Move Stick, Left-Handed Layout, Hide Touch Controls With a Controller |
| **Game Data & Saves** | Import or Reimport Game Data, Import from TheftPad Folder, Back Up Saves to Files, Remove Stored Game Data |
| **Help & About** | Share Diagnostic Log, About TheftPad |

## Current status

| Area | Working now | Known limits |
|---|---|---|
| Game | Downtown on iPad Pro M2 and all three districts in the Simulator | Residential and Industrial still need a device run |
| Touch | On foot, driving, menus, pause and resume, with layouts checked for size, overlap and HUD clearance on iPhone and iPad Simulators | Feel and simultaneous touches need a device |
| Saves | SAVE AND QUIT, then load after a relaunch, by touch, in the Simulator | Backup to Files not yet tried on a device |
| Sound | Music, radio stations and 3D sound load | Not yet heard on a device |
| Controllers | Apple Game Controller input through SDL, with automatic touch handoff | Physical Xbox gameplay still needs a hands-on check |
| Distribution | Public source and PadMint recipe; audited unsigned IPA built locally | No prebuilt IPA download, TestFlight or App Store build |

The Simulator draws OpenGL ES in software. Sustained frame rate, two-thumb
driving and controller feel still need a hands-on iPad session. Dated evidence is in
[`docs/TESTING.md`](docs/TESTING.md), and open problems are in
[`docs/KNOWN_ISSUES.md`](docs/KNOWN_ISSUES.md).

## Frequently asked questions

<details>
<summary><strong>Is this emulation? Does it need a JIT?</strong></summary>

No to both. reG2 is GTA2's decompiled game code ported to SDL3, and TheftPad
compiles it ahead of time into native ARM64 code for iOS. Nothing is translated
or interpreted while you play.

</details>

<details>
<summary><strong>Which copy of GTA2 do I need?</strong></summary>

GTA2 for PC: the Steam release, the original 1999 CD or the 2004 Rockstar
Classics installer. TheftPad imports a GTA2 folder or its `data` folder, a
`.zip` or `.7z` of an installed game, the CD or its `.iso`, or the Rockstar
Classics installer, on the device. Nothing is uploaded.

</details>

<details>
<summary><strong>Can I download an IPA?</strong></summary>

No. The decompiled game code inside every compiled build has no licence, so
TheftPad publishes its source and PadMint recipe rather than prebuilt IPAs.
Build your personal copy on an Apple Silicon Mac with
[PadMint](https://github.com/chrissotraidis/padmint) or from source, and keep it
for your own devices.

</details>

<details>
<summary><strong>How do I drive?</strong></summary>

Walk to a car and press the car button. The accelerator slider and brake
appear, and the move stick steers. Touch the slider further right for more
throttle. The red button becomes the handbrake, and the walking figure gets you
out.

</details>

<details>
<summary><strong>How do I save?</strong></summary>

At a church, as in the original. With **OPTIONS › GAME › AUTOSAVE** on, the
game also saves after each job and when you choose **SAVE AND QUIT** from the
pause menu. Use **••• › Game Data & Saves › Back Up Saves to Files** before
deleting the app or changing its signing team.

</details>

<details>
<summary><strong>Which devices are supported?</strong></summary>

iPhone and iPad with iOS or iPadOS 16 or later. TheftPad has run on a
12.9-inch iPad Pro (M2) with iPadOS 27.2.1 and in the iOS Simulator on
iPad Pro 13-inch, iPhone 17 Pro and iPhone 17e.

</details>

More answers about importing, signing, controls, saves and legal questions are
in the [full FAQ](docs/FAQ.md).

## Build and contribute

| Path | Purpose |
|---|---|
| [`apple/ios/`](apple/ios/) | The app: engine loading, import, touch overlay and menu, virtual gamepad, settings |
| [`apple/ios-uitests/`](apple/ios-uitests/) | Simulator UI tests that play through the touch controls |
| [`patches/reG2/`](patches/reG2/) | TheftPad's patches to reG2's port |
| [`scripts/`](scripts/) | Dependencies, engine, app, packaging, game-data, test and README-picture scripts |
| [`docs/`](docs/) | Building, testing, status, FAQ, legal |

Never attach game data, saves or game screenshots to an issue or commit.
Read [`CONTRIBUTING.md`](CONTRIBUTING.md) first. Commits are credited to
people only, so they must not carry AI co-author lines. Questions and test
reports are welcome on [Discord](https://discord.gg/xwHfUD2bxW).

## Credits

- [reG2](https://github.com/reG2-project/reG2), AGPL-3.0, provides the port,
  renderer, menus and saves TheftPad runs.
- [gta2_re](https://github.com/CriminalRETeam/gta2_re) by the CriminalRETeam
  provides the decompiled game code.
- [SDL](https://libsdl.org), [OpenAL Soft](https://github.com/kcat/openal-soft),
  [libbink](https://github.com/raynorpat/libbink), [ENet](http://enet.bespin.org),
  [libarchive](https://github.com/libarchive/libarchive),
  [unshield](https://github.com/twogood/unshield), zlib and xz
  ([`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)).
- The touch overlay, menu and settings panel come from
  [SunPad](https://github.com/chrissotraidis/sunpad) and
  [MeleePad](https://github.com/chrissotraidis/meleepad).

## Legal

TheftPad is unofficial and not affiliated with or endorsed by Rockstar Games
or Take-Two Interactive. Grand Theft Auto and GTA2 are trademarks of Take-Two
Interactive. No game data, executable, music, movie or artwork from GTA2 is in
this repository or any build, and you supply your own copy. TheftPad is
AGPL-3.0-or-later, as is the reG2 code it builds on ([`LICENSE`](LICENSE)).
The decompiled game code has no licence, which is why TheftPad publishes only
its source and PadMint recipe and does not distribute compiled builds
([`docs/LEGAL_AND_PROVENANCE.md`](docs/LEGAL_AND_PROVENANCE.md)).

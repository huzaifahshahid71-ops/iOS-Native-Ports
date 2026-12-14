# OpenTTDPad

<p align="center">
  <img src="os/ios/AppIcon.png" width="128" height="128" alt="OpenTTDPad app icon: the OpenTTD logo">
</p>

<p align="center">
  <img alt="iPadOS 17+" src="https://img.shields.io/badge/iPadOS-17%2B-0A84FF?logo=apple">
  <img alt="Native ARM64" src="https://img.shields.io/badge/runtime-native%20ARM64-30D158">
  <img alt="Source port of OpenTTD 15.3" src="https://img.shields.io/badge/game%20code-OpenTTD%2015.3%20source%20port-FF9F0A">
  <img alt="Preview" src="https://img.shields.io/badge/status-preview-FFD60A">
  <img alt="Original TTD data not required" src="https://img.shields.io/badge/original%20TTD%20data-not%20required-8E8E93">
  <a href="https://github.com/chrissotraidis/padmint"><img alt="Build OpenTTDPad with PadMint" src="https://img.shields.io/badge/PadMint-build%20your%20own-3EB489"></a>
  <a href="https://discord.gg/xwHfUD2bxW"><img alt="Join the community on Discord" src="https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&amp;logoColor=white"></a>
</p>

**OpenTTD on iPad, built for touch.**
Railways, roads, ships and planes, built with your fingers. OpenTTDPad brings
touch-first construction, a precision loupe, Apple Pencil, trackpad and keyboard
support, desktop-compatible saves, and free graphics, sound and music.

OpenTTDPad is an unofficial iPadOS port of [OpenTTD](https://www.openttd.org/),
the open-source transport simulation based on Transport Tycoon Deluxe. The
OpenTTD 15.3 simulation, economy, pathfinding and save format are untouched.
OpenTTDPad adds what an iPad needs: a gesture system that turns fingers into
OpenTTD actions, controls that stay out of the way, Files integration, native
MIDI music, international text, verified HTTPS for Online Content, and
reproducible builds. Every game mode, the scenario editor, AI opponents,
multiplayer and Online Content are there, with the free OpenGFX, OpenSFX and
OpenMSX sets built in. See [screenshots](docs/SCREENSHOTS.md).

> [!NOTE]
> **OpenTTDPad is a preview.** It plays on a physical iPad Pro with iPadOS 27.
> Pencil, trackpad and keyboard still need testing on real hardware.
> [Tell us how it goes.](https://github.com/chrissotraidis/OpenTTDPad/issues/new/choose)

## Get OpenTTDPad

You need an iPad on iPadOS 17 or later, and about 65 MB of free space. Nothing
else is needed. The free OpenGFX graphics, OpenSFX sounds and OpenMSX music are
built in, and no original Transport Tycoon Deluxe data is downloaded or bundled.

**Download the app (easiest)**

1. Download `OpenTTDPad-unsigned.ipa` from the
   [latest release](https://github.com/chrissotraidis/OpenTTDPad/releases/latest) (0.2.1).
2. Install it with a sideloading tool that signs it with your own Apple ID, such
   as [Sideloadly](https://sideloadly.io/) (Mac or Windows) or
   [AltStore](https://altstore.io/). Developers can sign it with Xcode or `devicectl`.
3. Open OpenTTDPad and tap **New Game**.

**Build your own copy with PadMint (Apple Silicon Mac)**

With Xcode 26 or newer and its iOS platform installed, open
[PadMint](https://github.com/chrissotraidis/padmint) and choose **OpenTTDPad**.
There is no game file to pick. PadMint builds the latest release in about
10 minutes with about 4 GB of free space, and checks the result.

**Build from source** on an Apple Silicon Mac with Xcode, CMake, Ninja, Git, curl
and unzip, and about 10 GB of free space. See [building OpenTTDPad](docs/BUILDING.md).

**Updating:** install the new version over the existing app with the same Apple ID,
and your saves stay. Deleting OpenTTDPad first also deletes its saves, settings
and downloaded content. With a free Apple ID, iPadOS stops opening sideloaded
apps after seven days. Refresh or reinstall over the existing app.

## Current status

**OpenTTDPad 0.2.1** is the current release, still a preview. When iPadOS shows
OpenTTDPad on a TV or monitor as an extended display, the game now comes up the
right way up and fills the screen. 0.2.0, the first public preview, made it run on
iPadOS 27, placed taps exactly where your finger lands, fixed a pinch-zoom crash,
tidied the controls and added an About page with links, credits and every license.

| Area | State |
|---|---|
| Physical iPad | iPad Pro 12.9" (6th gen), iPadOS 27.2.1: games load and play by touch, music and saves work |
| External display | 0.2.1 on the same iPad Pro connected to a 1280×720 TV, November 2026: installed in place with saves kept, opened from PadMint and played |
| Simulator | iOS 27 iPad Pro, iPad and iPad mini: touch, construction, settings, export and lifecycle tests pass |
| Engine | OpenTTD 15.3, gameplay and saves unchanged |
| Content | OpenGFX 8.0, OpenSFX 1.0.3, OpenMSX 0.4.2, TimGM6mb MIDI |
| Not yet checked on hardware | Pencil, trackpad, keyboard, Stage Manager, Bluetooth audio, multiplayer, long sessions |

Release notes: [0.2.1](docs/releases/v0.2.1.md) and [0.2.0](docs/releases/v0.2.0.md).
Day-by-day evidence is in [docs/STATUS.md](docs/STATUS.md).

## Frequently asked questions

<details>
<summary><strong>Is there an App Store version?</strong></summary>

No. Download the unsigned IPA and install it with Sideloadly, AltStore or Xcode,
or build your own copy with PadMint. No jailbreak is needed.

</details>

<details>
<summary><strong>It stopped opening after a week</strong></summary>

Apps signed with a free Apple ID expire after seven days. Refresh it in your
sideloading tool, or install the IPA again over the existing app. Your saves and
settings are kept. A paid Apple Developer account signs for a year.

</details>

<details>
<summary><strong>Which iPads does it run on?</strong></summary>

Any iPad with iPadOS 17 or later, in landscape. It has been played on an iPad Pro
12.9-inch (6th generation) with iPadOS 27, and tested in the Simulator on iPad Pro,
iPad and iPad mini. iPhone is not supported.

</details>

<details>
<summary><strong>Do I need the original Transport Tycoon Deluxe?</strong></summary>

No. The free OpenGFX, OpenSFX and OpenMSX sets are built in, so a new game works
offline straight away. If you own the original game you can add its data
through OpenTTD's normal data folders. It is never bundled here.

</details>

<a id="controls"></a>
<details>
<summary><strong>How do the touch controls work?</strong></summary>

| Gesture | Result |
|---|---|
| Tap | Select, activate or place |
| Pinch | Zoom around the point between your fingers |
| Two-finger drag | Move the map, from anywhere |
| Drag with a construction tool | Build continuously |
| Drag a window | Move the window |
| Double-tap | Double-click |
| Two-finger tap | Secondary action (right-click) |
| Touch and hold | Precision loupe: move to aim, lift to tap |
| Second finger while building, or **Cancel** | Stop the tool without a stray placement |

One finger taps, builds and moves windows, so an accidental brush never scrolls
you away. The **⋯** button under the toolbar's Help button opens saves and Files,
Touch Controls (sensitivity, enlarged targets, left- or right-handed layout,
haptics) and About. It steps aside when a game window docks in that corner. Small
OpenTTD buttons get touch targets of at least 44 points without changing their look.

</details>

<details>
<summary><strong>Can I use a mouse, trackpad, keyboard or Apple Pencil?</strong></summary>

Yes. Mouse, trackpad, scroll wheel and keyboard shortcuts behave as in desktop
OpenTTD, and Apple Pencil works like a finger. These haven't been checked on
hardware yet, and reports are welcome.

</details>

<details>
<summary><strong>How do I get add-ons, scenarios and new vehicles?</strong></summary>

Tap **Online Content** on the title screen to browse OpenTTD's free catalog of
NewGRFs, AIs, scenarios and heightmaps over verified HTTPS. You can also import
files with **⋯ → Import Save or Content**.

</details>

<details>
<summary><strong>Does multiplayer work?</strong></summary>

OpenTTD's multiplayer code is unchanged, but joining or hosting a network game
from an iPad hasn't been tested yet.

</details>

<details>
<summary><strong>Does it work with an external display?</strong></summary>

Yes. The game window follows its scene to a connected display and adopts that
screen's resolution, the same fix the other Pad ports use. OpenTTDPad 0.2.1 was
played on an iPad Pro connected to a 1280×720 TV. Stage Manager hasn't been
checked yet.

</details>

<details>
<summary><strong>Where are my saves, and can I move them to a computer?</strong></summary>

In the Files app under **On My iPad → OpenTTDPad → OpenTTD → save**. **⋯ → Export
All Saves** shares them all as one ZIP, and **⋯ → Import Save or Content** brings
saves, scenarios and heightmaps in. Saves are ordinary OpenTTD 15.3 files, so you
can open exported saves in desktop OpenTTD 15.3 and import desktop saves the same way.

</details>

<details>
<summary><strong>Is this an official OpenTTD release?</strong></summary>

No. OpenTTDPad is an independent community port, not affiliated with or
endorsed by the OpenTTD team.

</details>

<details>
<summary><strong>What does OpenTTDPad change in OpenTTD?</strong></summary>

Only the iPad layer: the app shell, touch input, on-screen controls, Files,
music playback and fonts. The simulation, economy, rules and save format are
OpenTTD 15.3's. Every edit to an upstream file is listed in
[docs/PATCHES.md](docs/PATCHES.md).

</details>

<details>
<summary><strong>Was AI used to make it?</strong></summary>

Yes. OpenTTDPad uses substantial AI assistance for code, tests, documentation,
debugging and maintenance. There is no audited percentage of AI-generated code.
Build, test and device-acceptance records state what has actually been checked.
This describes OpenTTDPad's workflow, not the authorship of OpenTTD or its other
upstream projects.

</details>

## Report a problem

**After a crash,** open Files → On My iPad → OpenTTDPad → OpenTTD and attach the
newest `crash….json.log` and its `.png` to a
[bug report](https://github.com/chrissotraidis/OpenTTDPad/issues/new/choose). The
log records where the crash happened and why. For other problems, include your
iPad model, iPadOS version, what you did, what happened and a screenshot.

If it also happens in desktop OpenTTD, report it to
[OpenTTD](https://github.com/OpenTTD/OpenTTD/issues). Anything iPad-specific,
such as touch, layout, Files or crashes, belongs
[here](https://github.com/chrissotraidis/OpenTTDPad/issues/new/choose). Never
attach signing material or credentials, and follow [SECURITY.md](SECURITY.md)
for security-sensitive reports.

## Build and contribute

Development uses an Apple Silicon Mac with Xcode, CMake, Ninja, Git, curl and
unzip. `./scripts/bootstrap-reference.sh` fetches the pinned sources and free
content, and `./scripts/check-local.sh` runs the full set of checks on a Mac.
For code, read [CONTRIBUTING.md](CONTRIBUTING.md).

[Build instructions](docs/BUILDING.md) · [Architecture](docs/02-architecture.md) ·
[Touch design](docs/03-touch-interaction.md) · [Patches](docs/PATCHES.md) ·
[Releasing](docs/RELEASING.md) · [Planning documents](docs/README.md)

## Community and support

[Join the Discord](https://discord.gg/xwHfUD2bxW) for help and news. It is one
community for OpenTTDPad and its sibling projects, such as KartPad, BlueWake and
MeleePad. The most useful help right now is reports from real iPads, through
the [issue forms](https://github.com/chrissotraidis/OpenTTDPad/issues/new/choose).

## License

OpenTTDPad and OpenTTD are free software under the
[GNU General Public License version 2](LICENSE). Bundled content and libraries
keep their own compatible licenses, listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). Each release includes the
complete corresponding source.

## Legal

OpenTTDPad is an independent community project. It is not an official OpenTTD
release and is not affiliated with or endorsed by OpenTTD, Transport Tycoon
Deluxe, or their respective rights holders.

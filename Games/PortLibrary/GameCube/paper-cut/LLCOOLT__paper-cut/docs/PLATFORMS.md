# Where Paper Cut runs

Paper Cut plays from your own disc image of the GameCube game on every platform; nothing from the game
comes with any download. This page lists the platforms beyond the release's own downloads, how to get
Paper Cut there, and the ones that aren't planned.

| Platform | How | Status |
| --- | --- | --- |
| Windows x64 | the release zip; or winget / Scoop (below) | released |
| Windows on ARM (Snapdragon X and others) | the windows-arm64 zip (below); the x64 zip also runs under Windows' emulation | native build untried |
| macOS (Apple silicon and Intel) | the release zip, one universal app; or a Homebrew tap (below) | Intel untried |
| Linux x64 | the zip, the AppImage or the Flatpak bundle from the release; or the AUR (below) | released |
| Linux ARM64 (Raspberry Pi 5, Asahi Linux, Snapdragon laptops) | the linux-arm64 zip, AppImage or Flatpak bundle; or the AUR (below) | untried |
| Linux handhelds (Knulli, ROCKNIX, muOS and others) | PortMaster: [HANDHELDS.md](HANDHELDS.md) | experimental, untested on a device |
| Raspberry Pi 5 | the linux-arm64 packages, with a preset of its own (below) | untried |
| Android phones, tablets and handhelds | the release APKs | released |
| Android TV / Google TV | the same APK, sideloaded (below) | untried on a TV |
| Meta Quest | the same APK, sideloaded as a flat app ([Meta Quest](#meta-quest)) | untried |
| Chromebooks | the APK; Intel and AMD Chromebooks the x86_64 APK (below) | untried |
| iPhone and iPad | the IPAs through AltStore or SideStore | iPhone released; iPad untested |
| Steam Deck and Steam | General > More > Add to Steam: [STEAM.md](STEAM.md), [STEAM_DECK.md](STEAM_DECK.md) | released |

Not planned: Nintendo consoles (Switch, 3DS, Wii U), store listings that would need rights to the
game (Steam, the Microsoft Store, Google Play, the App Store, the Meta Horizon Store), and Flathub
(its rules don't accept apps made with AI-assisted code, which Paper Cut is). The Flatpak bundle on
each release installs the same way without Flathub.

## Package managers

`packaging/` holds a definition for each of these, all pointing at the GitHub release's own files with
their SHA-256. `tools/port/package_managers.py <version>` writes them again for a new release (it reads
the release's `SHA256SUMS.txt`). They aren't published in any registry yet; until they are, each can be
used from this repository as shown.

- **winget** (Windows): `packaging/winget/manifests/l/LLCOOLT/PaperCut/<version>/`, the layout
  `microsoft/winget-pkgs` uses. From a checkout: `winget install --manifest
  packaging/winget/manifests/l/LLCOOLT/PaperCut/<version>` (after `winget settings --enable
  LocalManifestFiles` as administrator). Installs the zip as a portable app; `papercut` starts it.
- **Scoop** (Windows): `packaging/scoop/paper-cut.json`. `scoop install
  https://raw.githubusercontent.com/LLCOOLT/paper-cut/main/packaging/scoop/paper-cut.json`. A Start menu
  shortcut and the `papercut` command.
- **Homebrew** (macOS; Apple silicon, and Intel from 0.6.0): `packaging/homebrew/Casks/paper-cut.rb`, a cask for a tap of
  Paper Cut's own (`brew tap LLCOOLT/tap` once that tap exists, then `brew install --cask paper-cut`).
  Paper Cut updates itself, so the cask says `auto_updates`; uninstalling never removes your saves.
- **AUR** (Arch Linux, x86_64 and from 0.6.0 aarch64): `packaging/aur/paper-cut-bin/` (`PKGBUILD` and `.SRCINFO`). `makepkg -si` in that
  folder installs the Linux zip under `/opt/paper-cut`, with the `papercut` command, the desktop entry,
  icon and AppStream data. Updates come through pacman (the in-game updater steps aside, as the folder
  isn't writable).

Your saves and settings live in your user folder (`%APPDATA%\ttyd`, `~/Library/Application
Support/ttyd`, `~/.local/share/ttyd`), never in the install, so a package manager's update or uninstall
leaves them alone ([UPDATES.md](UPDATES.md)).

## Windows on ARM

`papercut-<version>-windows-arm64.zip` is the native build: unzip it and start `Paper Cut.exe`, as on
x64 (its updates come as the ARM64 zip). The x64 zip also runs on ARM64 Windows, through the system's
emulation, slower and with more battery use.

The ARM64 build uses `cmake/toolchains/windows-arm64-clang.cmake`, from an x64 or an ARM64 Windows
machine: LLVM clang and Visual Studio (or the Build Tools) with the **MSVC v143 - VS 2022 C++
ARM64/ARM64EC build tools** component and the Windows SDK. Dawn (Direct3D 12 and Vulkan), SDL3 and nod
come as their prebuilt ARM64 packages. Without that component the configure stops at its compiler
check (`could not open 'msvcrtd.lib'`), and `tools/port/release.py` skips the zip and says so.

```bash
cmake -S . -B build-pc-us-arm64 -G Ninja --toolchain cmake/toolchains/windows-arm64-clang.cmake \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DTTYD_VERSION=G8ME01 -DTTYD_BACKEND=aurora
ninja -C build-pc-us-arm64 ttyd papercut
```

Differences from x64: an integer division by zero gives 0 as on the other ARM64 platforms (Android,
Apple silicon) rather than the GameCube's result, and two developer tools (`TTYD_PROFILE`,
`TTYD_INTERP_AUDIT`) are x64 only.

## Linux on ARM64

`papercut-<version>-linux-arm64.zip`, `Paper_Cut-<version>-aarch64.AppImage` and
`papercut-<version>-linux-arm64.flatpak` are the same packages as the x64 ones, built for 64-bit ARM:
the Raspberry Pi 5, Apple silicon Macs running Asahi Linux, Snapdragon X laptops running Linux, and
boards like the Orange Pi 5. They need a 64-bit system with glibc 2.35 or newer (Raspberry Pi OS
Bookworm, Ubuntu 22.04, Fedora Asahi Remix) and a Vulkan driver (Mesa's v3dv on the Pi, Honeykrisp on
Asahi, Turnip on Snapdragon, PanVK on RK3588). Start `papercut` from the zip, or the AppImage; the
AppImage updates itself as on x64. On the AUR, `paper-cut-bin` installs the ARM64 zip on aarch64.

Asahi Linux runs with 16 KB memory pages, which some programs don't expect: untried there so far.

## Raspberry Pi 5

The Pi 5's GPU has a conformant Vulkan 1.3 driver in Raspberry Pi OS (Mesa's v3dv), which is what Paper
Cut draws with. Untried so far. Use the linux-arm64 packages above on a 64-bit Raspberry Pi OS
(Bookworm or newer; 32-bit Pi OS can't run it), in the desktop (Wayland or X11).

At the first start on a Pi, Paper Cut picks a preset for it, once: the costly effects off (bloom,
HDR, soft shadows and bounce light, supersampling, anti-aliasing, the paper effects, rewind) and the internal
resolution at 2x (1280x960) on a Pi 5. A Pi 4 (or 400) is about half as fast: 1x (640x480), drawn at 30
frames a second (the game still runs at 60). Your window, screen shape and controls are left as they
are, and every setting can go back up in Graphics. `TTYD_RASPBERRY_PI=5`, `4` or `0` in the environment
overrides the board's detection.

- **The PortMaster build** also runs on the Pi: unzip the PortMaster package anywhere and start
  `LD_LIBRARY_PATH=papercut/libs papercut/ttyd-us` (from the console, without a desktop, add
  `SDL_VIDEO_DRIVER=kmsdrm`). With PortMaster installed on the Pi, the package installs and starts as
  on a handheld.
- **Built on the Pi:** the Linux instructions in [TECHNICAL.md](TECHNICAL.md) work on a 64-bit Pi OS (Dawn
  and nod come prebuilt for aarch64 with `-DAURORA_NOD_PROVIDER=package`; otherwise nod is built with
  Rust's `cargo`). Use a Pi 5 with 8 GB and a fast SD card or an SSD: the build is long.

## Android TV, Meta Quest and Chromebooks

The Android APK declares a touch screen and a controller as optional, so it installs on TVs, headsets
and Chromebooks, and shows on Android TV's and Google TV's home screen with its own banner.

- **Android TV / Google TV:** sideload the APK (with a downloader app or `adb install`). A controller is
  needed. The disc image is picked with Android's file picker: from a USB drive, or from the box's
  storage after copying it there. An Nvidia Shield TV is the strongest box for it; a Chromecast with
  Google TV is likely too slow.
- **Meta Quest:** see [Meta Quest](#meta-quest) below.
- **Chromebooks:** the APK installs with Android's "Install unknown apps" (or `adb` with ChromeOS's
  Android debugging on). ARM Chromebooks (MediaTek, Qualcomm) take the usual `android-arm64` APK; Intel
  and AMD Chromebooks the `android-x86_64` one, when the release has it (the arm64 APK runs there only
  through ChromeOS's ARM translation, slowly, if at all). Paper Cut opens as a resizable window
  (1280x720 at first). The keyboard and the touchpad or mouse play and work the menus as on a
  computer; using either hides the on-screen controls until the screen is touched again, as a
  controller does. A Vulkan-capable Chromebook is needed (most from 2021 on).

## Meta Quest

Paper Cut runs on a Meta Quest (Quest 2, 3 and 3S) as a flat Android app: a panel in your space,
like a big tablet screen, not a VR game. The APK says nothing that would make the headset treat it
as an immersive app, so Horizon OS shows it as a 2D panel you can move and resize.

1. Turn on developer mode for the headset (the Meta Horizon app on your phone, with a developer
   account of your own) and connect it to a computer.
2. Install the APK (`papercut-<version>-android-arm64.apk`: it plays US, JP and EU discs) with SideQuest or
   `adb install`. It shows under Apps > Unknown sources.
3. Copy your disc image over USB into the headset's `Download/` folder, start Paper Cut, and pick the
   disc image in the launcher.
4. Pair a Bluetooth controller to play (Settings > Devices > Bluetooth). Without one, the Touch
   controllers' pointer (or a hand-tracking pinch) clicks the panel: the menus, and the on-screen
   controls, which take each click as a touch.

The Touch controllers' own buttons don't reach flat apps, so they can't play the game directly. A
stereoscopic picture in the headset is not part of this (the Stereoscopic 3D setting is for 3D screens and
glasses).

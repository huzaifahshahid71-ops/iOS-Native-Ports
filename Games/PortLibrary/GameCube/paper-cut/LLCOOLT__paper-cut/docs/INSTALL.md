# Installing Paper Cut

Paper Cut needs your own copy of the game. Nothing from the game comes with any download.

## 1. Make a disc image of your game

You need a disc image of your own Paper Mario: The Thousand-Year Door disc (Japanese, US or European).

- Dump the disc with a Wii (or a Wii U in vWii mode) running **CleanRip**, or with a computer drive that can read
  GameCube discs. Dolphin's [ripping guide](https://dolphin-emu.org/docs/guides/ripping-games/) walks through
  CleanRip step by step.
- `.iso`, `.gcm` and `.rvz` all work. To make a smaller file, Dolphin can convert the image you dumped to `.rvz`
  (right-click it in Dolphin's game list > Convert File).

## 2. Pick your download

Get it from [Releases](https://github.com/LLCOOLT/paper-cut/releases/latest). `<version>` is the release number.

| You have | Download | Then |
|---|---|---|
| Windows PC | `papercut-<version>-windows-x64.zip` | Unzip it anywhere and start `Paper Cut.exe`. |
| Mac | `papercut-<version>-macos-universal.zip` | Unzip it and open `Paper Cut.app`. |
| Linux PC | `Paper_Cut-<version>-x86_64.AppImage` (or the zip, or the `.flatpak`) | Make the AppImage executable and start it. |
| Steam Deck | `Paper_Cut-<version>-x86_64.AppImage` | See [Steam Deck](#steam-deck) below. |
| Android | `papercut-<version>-android-arm64.apk` | Open it to install (allow "Install unknown apps" when asked). |
| iPhone | `papercut-<version>-ios-unsigned.ipa` | See [iPhone](#iphone) below. |
| Linux handheld | `papercut-<version>-portmaster.zip` | Experimental and untested on a device: see [HANDHELDS.md](HANDHELDS.md). |

Every download plays all three regions (US, JP and EU discs): Paper Cut finds your disc's region by itself.

**Coming from Paper Cut (JP) or (EU) on a phone?** Since 0.7.0 there is one app; the old JP and EU apps get a last
update that moves your saves and settings into it. Your old app's data is never changed or deleted by the move.

- Android: install `papercut-<version>-android-arm64.apk`, then install `papercut-<version>-move-from-jp-android.apk`
  (or `-eu-`) over your old Paper Cut (JP) app, open it and tap **Move to Paper Cut**. Paper Cut copies and checks
  everything, asks before replacing anything it has, and keeps a backup. Uninstall the old app only once you've
  seen your saves in Paper Cut.
- iPhone: install `papercut-<version>-move-from-jp-ios-unsigned.ipa` (or `-eu-`) over the old app with your
  sideloading tool, open it, tap **Export** and save the file to Files. In Paper Cut: **Settings > Saves > Move from
  an older Paper Cut > Import from an older Paper Cut**, and pick that file.

Paper Cut on a phone keeps a backup of all your saves and settings before the update and before each move:
**Settings > Saves > Backups of everything** puts one back.

## 3. First start

The program isn't signed by Microsoft or Apple, so the system warns you the first time:

- **Windows:** "Windows protected your PC". Click **More info**, then **Run anyway**.
- **macOS:** "Paper Cut.app can't be opened". Open **System Settings > Privacy & Security**, scroll down and click
  **Open Anyway**. (Before macOS 15: right-click the app > Open.)

Then the launcher opens. Choose your language and a style of play (you can change all of it later), add your disc
image on the **Play** tab, pick it and press **Play**.

## Steam Deck

1. Hold the power button > **Switch to Desktop**.
2. Download `Paper_Cut-<version>-x86_64.AppImage` with the browser.
3. Right-click the file > **Properties > Permissions** > tick **Is executable**.
4. Double-click it once. Add your disc image on the Play tab.
5. In Paper Cut: **Settings > General > More > Add to Steam**. Close Steam first (Steam > Exit), or the change is
   lost.
6. Use **Return to Gaming Mode** on the desktop. Paper Cut is in your library under Non-Steam.

Use the AppImage for now: the Flatpak has had trouble starting in Game Mode. More in [STEAM_DECK.md](STEAM_DECK.md).

## iPhone

What it takes: a computer once, an Apple ID, and the IPA.

1. Install **AltStore** or **SideStore** on the phone (their sites have the steps; both need a computer the first
   time).
2. Open the IPA with it to install. On a free Apple ID the app has to be refreshed in AltStore or SideStore every
   7 days. From three days before it runs out, Paper Cut reminds you once a day (Settings > General > Install
   expiry). Refreshing, or installing the same IPA over it, keeps your saves; only deleting the app loses them.
3. Copy your disc image into the app's folder: the **Files** app > On My iPhone > the app's folder (TTYD US, JP or EU), or from a
   computer through Finder's device window (Files tab). `.rvz` is the smallest. Or tap **Choose File** at the first
   start.
4. For updates, add Paper Cut's source in AltStore or SideStore (Sources, +):
   `https://github.com/LLCOOLT/paper-cut/releases/latest/download/altstore-source.json`

The iPad is untested.

## Updates

Windows, Mac, Linux zip and Android update from inside the game. The AppImage updates with AppImageUpdate, or
download the new one. The Flatpak and the IPA don't update by themselves: download the new file from the release
page (or let AltStore or SideStore do it). Paper Cut is not on Flathub or any app store. More in
[UPDATES.md](UPDATES.md).

## If it won't start

- After a crash, the next start offers to copy the crash report. It is `last_crash.txt` in your user folder:
  `%APPDATA%\ttyd` on Windows, `~/Library/Application Support/ttyd` on macOS, `~/.local/share/ttyd` on Linux
  (Flatpak: `~/.var/app/io.github.llcoolt.PaperCut/data/ttyd`). On Linux, `start_linux.txt` there says how far the
  start got.
- **Settings > General > Updates and help > Report a problem** gathers all of it for you.
- **Make a report file** (the launcher's About page, and Settings > General > Updates and help) zips your settings, system and last log for whoever is helping you. It holds no saves, and your name is taken out of folder paths.
- On Linux handhelds the log is `ports/papercut/log.txt`.

## Help

- [Discord](https://discord.gg/qkSQuRPzcQ) for questions.
- [GitHub issues](https://github.com/LLCOOLT/paper-cut/issues/new/choose) for bugs: say your platform, the Paper Cut
  version and your disc's game ID.

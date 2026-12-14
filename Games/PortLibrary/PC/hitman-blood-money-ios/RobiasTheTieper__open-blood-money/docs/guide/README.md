# Getting Started

Install the port and play from your own Hitman: Blood Money PC installation.

## What you need

Download the package for your system from [GitHub Releases](https://github.com/RobiasTheTieper/open-blood-money/releases). Supply a Steam or retail PC installation of Hitman: Blood Money (either the folder or a ZIP archive of it). The desktop renderer uses Vulkan on Windows and Linux and Metal on macOS.

| System | Archive | Runs on |
| --- | --- | --- |
| Windows | `openbloodmoney-VERSION-windows-x86_64.zip` | 64-bit Windows 10 or later |
| macOS | `openbloodmoney-VERSION-macos-arm64.zip` | Apple silicon, macOS 11 or later |
| Linux | `openbloodmoney-VERSION-linux-x86_64.tar.gz` | x86-64 with glibc 2.39 or later (Ubuntu 24.04 or newer) |
| Android | `openbloodmoney-VERSION-android-arm64.apk` | Android 11 or later, arm64 |
| iOS | `openbloodmoney-VERSION-ios-arm64-unsigned.ipa` | iOS 16 or later, arm64 |

## Step 1: Install

- **Windows**: extract the zip anywhere and start `openbloodmoney.exe`.
- **macOS**: unzip `OpenBloodMoney.app`. It is not signed by an Apple developer, so macOS blocks its first start: open it from Finder with Control-click, **Open**, or clear the download flag in Terminal with `xattr -dr com.apple.quarantine OpenBloodMoney.app`.
- **Linux**: extract the archive and start `./openbloodmoney`. `libSDL3.so.0` sits beside it and is found through the executable's `$ORIGIN` run path.
- **Android**: open the APK on the device and allow your browser or file manager to install unknown apps when Android asks. Updates install over the previous version and keep its settings.
- **iOS** Sign the app with a certificate and provisioning profile for your device before installing the IPA. Select the game files in the launcher after installation.

## Step 2: Choose your game

Choose **Play** if Steam or a local PC installation was detected, or **Select PC Data** to choose your installation archive (on desktop, a ZIP or the installed game's `HitmanBloodMoney.exe`). **Quick Play** starts a mission with your chosen difficulty and loadout.

| Row | What it does |
| --- | --- |
| **PLAY** | Starts the game from the title screen, with your profile and saves |
| **QUICK PLAY** | Starts any mission at the difficulty and with the loadout you choose |
| **CONTRACTS** | Appears when a contracts mod is active. Plays community contracts: custom target lists and rules on the stock levels |
| **MODS** | Turns mods on and off, orders them, and picks the active gamemode |
| **SETTINGS** | Display, graphics, audio, gameplay, controls, button bindings and game files |
| **QUIT** | Closes the launcher |

`openbloodmoney "Hitman Blood Money" [Option=Value ...]` skips the launcher and starts the game straight away with the saved settings.

## Step 3: Play

The keyboard and mouse use the layout of the PC version: WASD moves, the mouse looks, left click fires, right click holsters (hold it for the inventory), E acts, Space picks up, G drops (hold it to throw), left Shift runs, left Ctrl sneaks, R reloads, M opens the map, B the objectives, 1 to 7 pick a weapon and Esc opens the in-game menu. A controller works at the same time, so you can walk with the left stick and look with the mouse; the prompts on screen follow whichever you used last. Settings, **Buttons** rebinds every control. [Launcher and Settings](launcher.md) has the full list.

Use `openbloodmoney --help` for startup and configuration options. For example, `openbloodmoney --pc-install "Hitman Blood Money" --mission M01 --difficulty normal` starts A Vintage Year directly. [Command-line options](../modding/tools.md#starting-from-the-command-line)

## Where your files are

By default, Open Blood Money keeps its user files in your system's application data folder:

| System | Default user directory |
| --- | --- |
| Windows | `%APPDATA%\Open Blood Money\` |
| macOS | `~/Library/Application Support/Open Blood Money/` |
| Linux | `$XDG_DATA_HOME/Open Blood Money/` (or `~/.local/share/Open Blood Money/`) |
| iOS | The app's `Documents` folder (visible in the Files app) |
| Android | App internal storage for `obm.config.json` and saves; app external storage (`Android/data/<package>/files/`) for `mods/` and `contracts/`; app cache directory for `pc-zip-cache/` |

Run `openbloodmoney --print-user-dir` to print the resolved user directory and exit. The chosen directory is also logged once at startup.

### Resolution order and portable mode

On desktop, Open Blood Money chooses the user directory in this order:

1. `--user-dir <directory>` on the command line.
2. The `OPENBLOOD_USER_DIR` environment variable.
3. **Portable mode**: if `obm.config.json` or an empty `portable.txt` file sits beside the executable, that folder is used (never inside a macOS `.app` bundle).
4. The system default folder listed above.

If the chosen directory is not writable, Open Blood Money logs one error line and falls back to the system default folder. You can also choose separate save and settings directories in the launcher's [Files settings](launcher.md#game-files-and-storage).

### Backing up saves

Back up every `*.obmprofile.json` file from the user directory. Include `mod_saves/` if you use gamemodes with separate saves, and `obm.config.json` if you want to keep your settings and bindings. On iOS, copy those files from the Open Blood Money folder in the Files app.

| File or folder | Contents |
| --- | --- |
| `obm.config.json` | Launcher settings, bindings, and mod configuration |
| `*.obmprofile.json` | Profiles, campaign progress, and saves |
| `mods/` | Installed mods ([Creating Mods](../modding/README.md)) |
| `contracts/` | Community contracts as JSON files |
| `mod_saves/` | Mod storage and separate gamemode saves |
| `crash.txt` | Crash report from the last unexpected exit |

## The pages

| Page | Contents |
| --- | --- |
| [Launcher and Settings](launcher.md) | Every launcher page and setting, the controls, the settings file and its keys |
| [Enhancements](enhancements.md) | Optional graphics and gameplay additions: anti-aliasing, ambient occlusion, field of view, quick save, photo mode, the features of the *Reprisal* release and more |
| [Frame Rate](frame-rate.md) | Frame rates above the original 30 and how the game's timing keeps up |
| [Resolution and Widescreen](resolution-and-widescreen.md) | Render resolution, aspect ratios and texture filtering |
| [Building from Source](building.md) | Building the port yourself on Linux and macOS, and for Windows |

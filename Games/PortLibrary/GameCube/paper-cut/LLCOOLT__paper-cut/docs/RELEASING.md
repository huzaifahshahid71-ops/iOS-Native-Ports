CI and releases
===============

GitHub runs Paper Cut's checks and builds on two **self-hosted runners**: a
Windows PC and a Mac, both with the disc images the tests need. Self-hosted
jobs use no GitHub Actions minutes. The GitHub-hosted workflow
(`pc-port.yml`) stays manual-only.

| Workflow | When | What |
|---|---|---|
| [`ci.yml`](../.github/workflows/ci.yml) | a push to `main`, `modding` or a `v*` branch, or by hand | `tools/port/local_ci.py` on Windows (every stage on `main` and by hand, `--quick` otherwise), and its headless stages on Linux in a container on the Mac; the logs as artifacts |
| [`release.yml`](../.github/workflows/release.yml) | a tag `v<version>`, or by hand (the Mac alone) | every local CI stage, then `tools/port/release.py` on the Windows runner and then the Mac runner: release builds and a **draft** GitHub release |

Steps that download (configuring and building, which fetch dependencies; Gradle; the container's packages; GitHub's API) are retried after 30 seconds and 2 minutes, so a passing outage of a server doesn't fail a run.

**Pull requests don't run on the runners.** The repository is public, and a pull request's workflows run the pull request's own files, so one from a fork could run anything on these machines as you. None of the workflows on `main` has a `pull_request` trigger. A fork could add a workflow of its own, so the repository's Actions settings must require approval for fork pull requests from all outside contributors (Settings > Actions > General). Approve one only after reading every file it changes.

## The Windows runner

- **Where it lives:** a runner folder of its own on the Windows machine, registered to `LLCOOLT/paper-cut` with the label `ttyd-port` (the repository's old name; a rename keeps runners). The workflows ask for `[self-hosted, ttyd-port]`.
- **Other runners:** a runner for another repository (such as the decomp's, `LLCOOLT/ttyd`) needs a folder of its own.
- **Starting it:** run `run.cmd` in that folder. Jobs run only while it's running, as your user, with your tools on the path: Python, LLVM, Git, `gh`, the Android SDK. To keep it running without a terminal, install it as a service (`config.cmd`'s service option, as administrator). The service then needs the same tools on its path.
- **Disc data:** `.env` in the runner's folder sets `TTYD_LOCAL_DATA` to a checkout that has the disc images and extracted data (`orig/`, `data/`). `tools/port/ci_link_data.py` links them into the runner's checkout as directory junctions. They stay on this machine: git ignores them, and nothing uploads them.
- **Build folders:** the runner's checkout keeps its build folders between runs (`clean: false`). The first run builds everything from scratch, the later ones only what changed.

## Cutting a release

1. Write `docs/release_notes/<version>.md`: what the release is and what's in it. `release.py` adds the checksums and the "no game data" line. The game's What's new page is made from the same file at build time (`tools/port/whats_new.py`): its "Highlights" section, one short line per bullet (about 50 characters, around nine of them: the first start's one screen), then its "What's new" and "Fixed" sections, each bullet's bold name and first sentence, so keep those short. The highlights are translated by their English in `port/assets/lang/<code>/whats-new.txt` (then `tools/port/gen_lang.py`); one with no translation shows in English.
2. Tag the commit and push the tag:
   ```bash
   git tag v0.1.0
   ```
   ```bash
   git push origin v0.1.0
   ```
3. Pushing the tag no longer starts a build: releases ship the hand-tested packages. Build and test them on each machine (`python tools/port/release.py <version>`, below), then upload those exact files with `--publish`; a rebuild would replace them with untested ones, so the Release workflow runs only by hand, to try the runners. The packages and the draft release hold:
   - `papercut-<version>-windows-x64.zip`: `Paper Cut.exe` (the launcher) and the three versions' builds (`ttyd-jp`, `ttyd-us`, `ttyd-eu`), their libraries, the C runtime, README, LICENSE, `docs/MODDING.md`, the example mods (with `hello-native`'s library), `HOW TO PLAY.txt` and `recomplauncher.json` ([RecompLauncher](#recomplauncher));
   - `papercut-<version>-windows-arm64.zip`: the same for Windows on ARM (Snapdragon X laptops), cross-compiled with [`cmake/toolchains/windows-arm64-clang.cmake`](../cmake/toolchains/windows-arm64-clang.cmake). It needs Visual Studio's (or the Build Tools') **MSVC v143 - VS 2022 C++ ARM64/ARM64EC build tools** component (the ARM64 libraries and C runtime); without it `release.py` skips this zip and says why;
   - `papercut-<version>-android-arm64.apk`: debug-signed, one app for every version (`port/android/universal`: the three game libraries as compressed assets, the app id `dev.ttyd.port.us`, so the US app updates in place);
   - `papercut-<version>-move-from-<jp|eu>-android.apk`: the bridges (`port/android/bridge`), the old Paper Cut (JP) and (EU) apps' last update: installed over the old app with its data, it hands its files to the universal app, which checks and imports them. No native code. `--old-app-names` also writes the universal APK as `papercut-<version>-us-android-arm64.apk` and the bridges as `-jp-`/`-eu-android-arm64.apk`, the names the one-version apps' in-game updaters ask for; `--per-region` adds the one-version APKs for tests (`-<jp|us|eu>-only-android-arm64.apk`);
   - optional, `--targets android-x86_64`: `papercut-<version>-android-x86_64.apk` for Intel and AMD Chromebooks. Dawn has no prebuilt x86_64 Android package, so its first build compiles Dawn from source (long), and Rust needs `rustup target add x86_64-linux-android`;
   - `SHA256SUMS.txt`.

   Then the Mac runner adds to the same draft:
   - `papercut-<version>-macos-universal.zip`: `Paper Cut.app`, holding the three versions' builds, each one universal (an arm64 and an x86_64 build joined with `lipo`: Apple silicon and Intel Macs), signed ad hoc, or with the Developer ID and notarized when the signing secrets are set ([Code signing](#code-signing)), with the same extras. The same file is uploaded as `papercut-<version>-macos-arm64.zip` too, the name the in-game updater of earlier releases asks for;
   - `papercut-<version>-ios-unsigned.ipa`: one app for every version, for AltStore, SideStore or Sideloadly (`port/ios/ios.cmake`, `TTYD_IOS_UNIVERSAL`: each version's game a framework, the launcher `ios_stub.m` loads one; the US app's bundle id);
   - `papercut-<version>-move-from-<jp|eu>-ios-unsigned.ipa`: the iOS bridges (`port/ios/bridge`), the old JP and EU apps' last update, which exports their saves for the universal app's Import (`altstore-source.json` offers them as those apps' update);
   - `papercut-<version>-linux-x64.zip`: the three builds and the `papercut` script, built in an Ubuntu 22.04 container ([`tools/port/linux-release.Dockerfile`](../tools/port/linux-release.Dockerfile)) with the C++ runtime linked in, so they run on Ubuntu 22.04 (glibc 2.35) and newer; the release stops if any program or library asks for a newer glibc or libstdc++ ([`tools/port/linux_packages.py`](../tools/port/linux_packages.py));
   - `Paper_Cut-<version>-x86_64.AppImage` and its `.zsync` (AppImageUpdate's; the AppImage carries the update information that finds it), made from the zip. The name is the AppImage catalog's entry (`data/Paper_Cut` in [AppImage/appimage.github.io](https://github.com/AppImage/appimage.github.io)), whose test runs it on the oldest Ubuntu LTS in standard support, without network;
   - `papercut-<version>-linux-x64.flatpak`: a Flatpak bundle of the same builds;
   - `papercut-<version>-linux-x64.tar.xz`: the zip's files as a tarball, at its top with `recomplauncher.json` beside the programs, which RecompLauncher installs where the AppImage won't unpack;
   - the same four for Linux ARM64 (Raspberry Pi 5, Asahi Linux, Snapdragon laptops): `papercut-<version>-linux-arm64.zip`, `Paper_Cut-<version>-aarch64.AppImage` (with its `.zsync`, and the same file as `papercut-<version>-linux-arm64.AppImage`, the processor's name RecompLauncher reads), `papercut-<version>-linux-arm64.flatpak` and `papercut-<version>-linux-arm64.tar.xz`, built natively in the same container's ARM64 image (`tools/port/linux_container.py --arch arm64`; native on Apple silicon). The PortMaster zip for handhelds stays separate (`--targets portmaster`, [HANDHELDS.md](HANDHELDS.md));
   - `SHA256SUMS.txt` and the notes' SHA-256 block made again from every file the release then holds (downloaded back and hashed), so a re-run of either job, whose rebuilt packages hash differently, never leaves stale sums.

   **Android boot check on the Mac** (`tools/port/emu_boot.py`: `boot`, `install`, `run NAME TTYD_DISC={files}/disc.iso TTYD_MAP=gor_01 TTYD_EXIT_FRAMES=900`, `smoke PKG`). The game ends a warp run with `_Exit(0)` right after printing `[warp] ok: <map> ran N frames`, and Android's stdout-to-logcat thread dies with it, so that line is often missing from logcat. `run` prints a `VERDICT`: pass on the `[warp] ok` line, or on the `<map>.png` screenshot listed on the device with a real size (the game saves it only after the 900 frames; the `[shot] wrote` line can be lost too), never with a crash line.

   With `--publish`, `release.py` also stops when the checkout differs from the tag, when it can't check every package for the disc's bytes (each runner needs its data linked, `tools/port/ci_link_data.py`), or when a Linux package (AppImage, `.zsync`, Flatpak) wasn't made. Each release build starts from a fresh CMake cache. A pre-release tag (`v0.5.0-playtest`, `v0.5.1-rc2`) keeps its full name in every build; the Android versionCode and iOS build number put a release above its pre-releases ([TECHNICAL.md](TECHNICAL.md), Android).
4. Check the draft on GitHub (Releases), then publish it.

**If the Windows job fails after local CI passed** (packaging, a download), re-running it repeats the CI. Instead, on the Windows PC at the tagged commit, `python tools/port/release.py <version> --publish v<version>` makes the Windows and Android packages and the draft; then re-run only the run's Mac job (`gh run rerun <run id> --job <the apple job's id>`), which adds its packages to that draft.

To build the packages without publishing, run `python tools/port/release.py 0.1.0` (they go to `dist/`). `--targets` picks what to build (`desktop`, `windows-arm64`, `android`, `android-x86_64`, `ios`, `linux`, `linux-arm64`, `portmaster`; by default Windows builds `desktop,windows-arm64,android` and a Mac `desktop,ios,linux,linux-arm64`). Running the Release workflow by hand builds the Mac's packages alone, as an artifact, to try the Mac runner.

## RecompLauncher

[RecompLauncher](https://recomplauncher.com/game/paper-cut) installs and updates Paper Cut from these releases. What it needs is `recomplauncher.json` at the top of the repository: the disc it asks the player for (checked by its game ID, and against Redump's dumps of the three discs for its verified badge), the program it starts with the disc as one argument (`--game=<disc>`, so a disc not chosen leaves no `--game` behind), its windowless setup step (`--prepare`: `progress` lines, a `wrong-input game` line for a disc it can't use, `progress 1 Already built` when this release prepared that version already), where the saves and settings are, and a few settings it shows. `release.py` puts it at the top of every desktop package (Windows, macOS and Linux zips, beside the program) and `tools/port/linux_packages.py` at the AppImage's root too, where the launcher reads it; the Flatpak carries the zip's copy. Keep it in step when a setting it names changes. Its Difficulty is a per-save-file setting: under the launcher a change its page made to settings.txt since the game's last write is kept for the next file loaded, as one made in Paper Cut's own launcher, and a settings.txt the page made before the first start is read as a first start (no upgrade step changes it). The launcher sets `RECOMPLAUNCHER=1` for the game: the in-game updater stays off then ([UPDATES.md](UPDATES.md)), and its `RECOMPLAUNCHER_DATA` folder holds the user folder and caches ([PORTABLE.md](PORTABLE.md)). A disc of another region given with Skip the launcher on starts that region's build, as Paper Cut's own launcher does. With `RECOMPLAUNCHER_MODE=bigpicture` (Play pressed in its Big Picture) the game starts full screen for that run, settings.txt keeping the player's display mode, and the launcher shows a controller's buttons and focus from the start. Its settings' `defaults` can't differ by system, so its Display mode reads Windowed until the first start, which on a Steam Deck is full screen: under the launcher that start writes settings.txt at once, and the page shows the real mode from then on. On Android it takes an APK from the same release by the processor in its name, and a Play passes the `RECOMPLAUNCHER` extra, which the app turns into the same variable (its updater then stays off). A release made with `--old-app-names` also holds the JP and EU bridges as `papercut-<version>-<jp|eu>-android-arm64.apk`, so the game's Systems card in RecompLauncher's developer hub names the APK it takes: `papercut-<version>-android-arm64.apk`. Its Easy Setup also offers the player's own Paper Mario 64 ROM, Super Paper Mario, Sticker Star and the folder extracted from their Switch remake as optional add-ons, which the setup step links (`--link-pm64=`, `--link-spm=`, `--link-ss=`, `--link-remake=`, each a `wrong-input` line when it isn't that game) as Games and mods does. `exit_codes` names the ways a run ends that aren't a crash: 1 a disc that couldn't be opened, 71 a start that couldn't bring its graphics up (the boot-fail box, closed), and on Windows `Paper Cut.exe`'s own two; on Linux and macOS a restart or another version's start keeps the program the launcher started waiting for the new one, with its status. On Android the saves stay in the app's own folder and RecompLauncher reaches them through its save door (`SaveDoorProvider`: only RecompLauncher's signed app, only the memory cards and the save library, nothing written while the game runs), so its cloud saves need nothing moved.

## Pipeline seed

Every package carries Aurora's pipeline seed, `initial_pipeline_cache.db`: the GameCube render states the game draws with, so the first start builds their GPU pipelines on its "Preparing graphics" screen instead of while the player walks past a paper note or talks to someone (a hitch each time, and on a slow GPU, characters that stay invisible until theirs is ready). It holds render states only, nothing of the disc's, but it is made by playing your own disc, so it lives in `data/initial_pipeline_cache.db` and is never committed. The desktop builds copy it beside the executables (macOS and iOS into the app bundle), and the APKs carry it uncompressed in their assets (`port/android/app/build.gradle`).

Before it builds anything, `release.py`:

1. **Refreshes it** (`--refresh-seed`, on by default; `--no-refresh-seed` skips it): every Aurora cache the latest test pass left (`testpass/.cache` in the git-ignored output folder, one per build and runner thread: `tools/port/testpass.py`) and each `--seed-from DIR` (a map sweep's `--shots` folder, say) is merged into it with `tools/port/pipeline_cache.py`, keeping only the configuration versions this checkout's Aurora writes.
2. **Requires it:** it must be there, use the schema this checkout's Aurora reads, and hold at least `--seed-min` (4000) GX pipelines at the GX configuration version that Aurora writes (`GXPipelineConfigVersion` in `extern/aurora`, as `port/patches/aurora` leave it). An Aurora change that bumps that version makes every older seed useless: run the test pass on the new build first. Otherwise the release stops and says why.
3. **Checks each package** holds that very file (and, in an APK, stored uncompressed at `assets/initial_pipeline_cache.db`).

`python tools/port/pipeline_cache.py check data/initial_pipeline_cache.db` runs the same check by hand, and `info` lists what a seed holds. The test pass's `gfx_seed_no_on_demand` scenario plays with the seed on a fresh cache and fails if any pipeline is still built on demand after "Preparing graphics" (Aurora logs each one as `Pipeline built on demand`).

## The Mac runner

- **Registered** to `LLCOOLT/paper-cut` with the label `ttyd-port-mac` (only that: the Windows jobs ask for `ttyd-port`). Run it as a service (`./svc.sh install`, `./svc.sh start`) so it starts on its own; it must be awake and online while a release runs.
- **The runner's build** must match the Mac: the ARM64 runner on Apple silicon (an x64 runner there runs under Rosetta and builds for Intel).
- **Tools:** Xcode, Homebrew's `cmake ninja llvm python`, Rust with `rustup target add aarch64-apple-ios`, and Docker or OrbStack for the Linux packages. The workflow's first step prints each one's version.
- **Disc data**, for the Linux CI job's tests that play the game: `.env` sets `TTYD_LOCAL_DATA` to a folder outside `~/Documents` (which a service can't read), holding `orig/<version>/` (the disc images) and `data/<version>/` (each disc extracted with `tools/port/extract_disc.py`). Release builds hold none of it.
- **The Linux CI job** runs local CI's headless stages in the Ubuntu container (`tools/port/linux_container.py`), with that folder mounted at its own path.

## Linux packages on a Windows PC

The Linux x64 packages (zip, AppImage, Flatpak) can also be built on an x86-64 Windows PC, natively (no emulation), with the same Ubuntu 22.04 container as on the Mac, so they ask for the same glibc (2.35) and are checked the same way:

```
python tools/port/release.py <version> --targets linux
```

- **Setup, once:** WSL with an Ubuntu distro (`wsl --install -d Ubuntu-24.04`), and in it `apt-get install docker.io git` (or Docker Desktop with its WSL integration for that distro). The distro's own glibc doesn't matter: the build runs in the container. `$PAPERCUT_WSL_DISTRO` picks the distro when it isn't WSL's default one.
- **The checkout in WSL:** a Windows checkout can't be mounted as it is (its `.git` file and junctions name Windows paths), so `linux_container.py` keeps a clone in WSL's own file system (`$PAPERCUT_WSL_CHECKOUT`, default `/root/papercut-linux`), brings it to this checkout's commit and Aurora to its pinned commit before each run, and copies the pipeline seed in. Only committed work is built: the run says so when the checkout has changes.
- **The packages** come back to `dist-linux/` in the Windows checkout (mounted into the container), and `release.py` copies them into `--out` (`dist/`) as on the Mac.
- **Build folders:** `$PAPERCUT_LINUX_BUILD_DIR` puts the container's `build-release-*` folders in a Windows folder (another drive, say); without it they stay in the WSL clone.
- **Caches:** the shared dependency cache (`~/.papercut-deps`, or `$PAPERCUT_DEPS`) is mounted as on the Mac, so the first run stores the `linux-x86_64` packages it had to download and later runs download nothing. The builds compile through the container's ccache, kept in WSL's own file system and shared by every run from every checkout (`$PAPERCUT_WSL_CCACHE`, default `/root/papercut-ccache`, at most 5 GB). It can't be the Windows builds' ccache folder: on a Windows drive, ccache's locks hang under WSL (and a Windows clang's objects never match a Linux build anyway).
- **Checking a build by hand:** `objdump -T <program> | grep -o 'GLIBC_[0-9.]*' | sort -uV | tail -1` prints the newest glibc a program asks for; `linux_packages.py` stops the release when any asks for more than 2.35.

## Code signing

Releases are unsigned on Windows and signed ad hoc on the Mac until the repository has signing secrets. `release.py` signs whenever its environment has them, and otherwise prints a line saying it didn't and goes on as before. The release workflow passes these repository secrets (Settings > Secrets and variables > Actions); an unset one is empty.

**Windows (Authenticode):** `release.py` signs `Paper Cut.exe`, the three builds, the example mod's library and any library not already signed (Microsoft's keep their own signature), with a SHA-256 signature and an RFC 3161 timestamp, before zipping. Then `signtool verify /pa` checks them.

| Secret | |
|---|---|
| `PAPERCUT_SIGN_PFX_BASE64`, `PAPERCUT_SIGN_PFX_PASSWORD` | a code-signing certificate as a `.pfx`, base64-encoded (`PAPERCUT_SIGN_PFX` takes a path instead, outside CI) |
| `PAPERCUT_SIGN_THUMBPRINT` | or a certificate in the runner's certificate store by its SHA-1 thumbprint: a hardware token's (EV certificates, and OV ones issued since June 2023, come on a token or in a cloud HSM) |
| `PAPERCUT_SIGN_TIMESTAMP` (a variable) | the timestamp server; DigiCert's by default |

`signtool` comes from the Windows SDK (`PAPERCUT_SIGNTOOL` overrides where). A token-held certificate needs its driver on the Windows runner, and the runner's user signed in to it.

**macOS (Developer ID and notarization):** the app's libraries and executables are signed inside out with the Developer ID, the hardened runtime and a secure timestamp, with one entitlement: library validation off, so code mods built by players still load. With notarization credentials too, the app is sent to Apple's notary service, waited for, stapled and checked with `spctl`, and the zip says nothing about Open Anyway.

| Secret | |
|---|---|
| `PAPERCUT_MACOS_SIGN_IDENTITY` | the identity's name, `Developer ID Application: <name> (<team ID>)` |
| `PAPERCUT_MACOS_CERT_P12_BASE64`, `PAPERCUT_MACOS_CERT_PASSWORD` | the certificate and its key as a `.p12`, base64-encoded: imported into a keychain of the run's own (without them, the Mac runner's login keychain must have it) |
| `PAPERCUT_NOTARY_KEY_BASE64`, `PAPERCUT_NOTARY_KEY_ID`, `PAPERCUT_NOTARY_ISSUER` | an App Store Connect API key (`.p8`) for `notarytool` (`PAPERCUT_NOTARY_KEY` takes a path instead, outside CI) |
| `PAPERCUT_NOTARY_APPLE_ID`, `PAPERCUT_NOTARY_PASSWORD`, `PAPERCUT_NOTARY_TEAM_ID` | or an Apple ID with an app-specific password |

The iOS `.ipa` files stay unsigned (AltStore, SideStore and Sideloadly sign them on install), and the APKs debug-signed.

## Nothing from the disc

The usual builds compile in a few pieces extracted from the disc when a checkout has them: the memory card banner and icon, and the DSP microcode (`build/<version>/include/assets`). A release must not contain them.

- **Separate builds:** `release.py` builds in its own folders (`build-release-<jp|us>`) with `-DTTYD_NO_DISC_ASSETS=ON`, which forces the stand-ins. The APKs get the same through Gradle's `-PnoDiscAssets`.
- **A check:** it then searches every executable and library it packages for bytes of each extracted asset, and stops the release if it finds one. (Where there are no extracted assets to compare with, as on the Mac, the builds had nothing to compile in.)
- **The disc image itself:** it never goes in a package. Players supply their own.
- **No console keys:** releases contain no console keys, and Paper Cut never uses or asks for any. nod, the disc reader, carries the Wii common keys; every build takes a copy of nod with them zeroed ([`cmake/NodNoKeys.cmake`](../cmake/NodNoKeys.cmake): built from source, its tables zeroed and [`port/patches/nod`](../port/patches/nod) applied; prebuilt, the keys' bytes zeroed in its libraries). The game's GameCube disc isn't encrypted, so nothing is lost. An encrypted Wii image doesn't open, whatever its format (ISO, WBFS, RVZ, WIA, NKit: nod decrypts each partition's title key with the common key when it opens any of them; a nod built from source says "encrypted Wii discs aren't supported"); Wii images saved decrypted still open. `release.py` checks every file of every package for the keys (by SHA-256: [`tools/port/check_no_keys.py`](../tools/port/check_no_keys.py), which also checks files given to it alone) and stops the release if it finds one.

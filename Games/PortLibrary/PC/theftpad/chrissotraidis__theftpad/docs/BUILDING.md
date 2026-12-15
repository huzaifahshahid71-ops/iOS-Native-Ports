# Building TheftPad

Everything builds on an Apple Silicon Mac. The scripts never download or
bundle game data.

## Requirements

- Xcode 26 or later with the iOS SDK and its command-line tools
- CMake 3.20+, Ninja, XcodeGen, rsync and Git (`brew install cmake ninja xcodegen`)
- for a device build: an Apple ID or Apple Developer account in Xcode
- your own copy of Grand Theft Auto 2 for PC

## 1. Upstream and library sources

```sh
./scripts/bootstrap-dependencies.sh
```

Clones reG2 into `build/upstream/reG2`, checks out the revision pinned in
`scripts/pins.sh` on a local `theftpad` branch, applies `patches/reG2`, and
downloads SDL3, OpenAL Soft, unshield, libarchive, zlib and xz at the versions
and SHA-256 sums reG2 pins (`port/packaging/versions.sh`).

The iOS dependency build applies `patches/SDL3/uikit-scene-bounds.patch` to
SDL 3.4.18. Scene-backed windows supply their own oriented bounds on iPad.

## 2. iOS libraries, engine and app

```sh
./scripts/ios-build-deps.sh all             # SDL3.framework + import libraries, device and Simulator
./scripts/ios-build-engine.sh device        # reg2.framework
./scripts/ios-build-app.sh device Release   # TheftPad.app, unsigned
```

Use `simulator` instead of `device` for the arm64 Simulator. Outputs:

| Product | Path |
|---|---|
| `SDL3.framework`, static libraries | `build/ios-deps/<platform>` |
| `reg2.framework` | `build/ios-engine/<platform>` |
| `TheftPad.app` | `build/ios-app/<platform>/DerivedData/Build/Products/<configuration>-<sdk>/` |

To sign for your own device directly, give the build your team identifier:

```sh
TP_DEVELOPMENT_TEAM=<team-id> ./scripts/ios-build-app.sh device Debug
xcrun devicectl device install app --device <udid> \
  build/ios-app/device/DerivedData/Build/Products/Debug-iphoneos/TheftPad.app
```

## 3. Unsigned IPA

```sh
./scripts/package-ios.sh
```

Writes `dist/TheftPad-<version>-unsigned.ipa` and runs
`scripts/audit-ios-package.sh`, which rejects any GTA2 file type, save, log,
signing material, personal path or credential, and checks the architecture,
minimum OS, bundle identifier, reG2 revision and licence files. Re-sign the
app and both frameworks with your identity before installing
([`INSTALL_IPA.md`](INSTALL_IPA.md)).

### PadMint build

With [PadMint](https://github.com/chrissotraidis/padmint) on an Apple Silicon
Mac, choose **TheftPad** in the PadMint app and click **Make my copy**. To
build from a local TheftPad checkout instead:

```sh
game_checkout=/absolute/path/to/theftpad
/usr/bin/python3 -m padmint tools theftpad --target ios --repo "$game_checkout"
/usr/bin/python3 -m padmint build theftpad --target ios --repo "$game_checkout" \
  --revision "$(git -C "$game_checkout" rev-parse HEAD)"
```

The repository recipe builds and audits your personal unsigned IPA. Game data
is imported inside TheftPad after installation.

### Rehearse a PadMint release check

Run `scripts/prepare-padmint-recipe.sh` to stage `TheftPad-v<version>-padmint.json`
and `SHA256SUMS` in a fresh directory under `build/recipes/`. The reference
catalog entry is kept in `packaging/padmint/theftpad.json`.

Before tagging a release, test the checkout with PadMint's `scripts/player-check.sh`
using Apple's `/usr/bin/python3`, a fresh clone of the committed revision, and
an empty PadMint home:

```sh
/absolute/path/to/padmint/scripts/player-check.sh theftpad ios - "$PWD"
```

After publishing the GitHub release (recipe + `SHA256SUMS` only) and updating
PadMint's catalog, run the live check without a local checkout:

```sh
/absolute/path/to/padmint/scripts/player-check.sh theftpad ios -
```

See [Legal and provenance](LEGAL_AND_PROVENANCE.md#recipe-only-distribution)
for source and binary distribution rules.

### Prepare a source snapshot for review

Verify the exported patches against the pinned engine, then archive the
committed TheftPad tree. The archive includes the app, patches and build
instructions. Git history, the upstream checkout and imported game data stay
outside it.

```sh
. ./scripts/pins.sh
git -C build/upstream/reG2 diff --exit-code "$REG2_COMMIT" HEAD -- Source
git apply --numstat patches/reG2/*.patch
mkdir -p build/source-review
revision=$(git rev-parse --short HEAD)
git archive --format=tar.gz --prefix=TheftPad/ \
  -o "build/source-review/TheftPad-$revision.tar.gz" HEAD
```

Inspect the paths printed by `git apply`; the current reG2 patches all
target its licensed `port/` directory. A review of this snapshot covers
only this revision. Older commits retain the previous display patch.

## 4. Game data

On the Mac, check a copy and optionally send it to a device or Simulator:

```sh
./scripts/prepare-game-data.sh "~/Library/Application Support/Steam/steamapps/common/Grand Theft Auto 2"
./scripts/prepare-game-data.sh "<GTA2 folder>" --device <udid or name>
./scripts/prepare-game-data.sh "<GTA2 folder>" --simulator "TheftPad iPad Pro 13"
```

`--device` copies `data/` into Files › TheftPad › Import on the device;
then choose **Import from TheftPad Folder** in TheftPad.

## 5. Simulator tests

```sh
xcrun simctl create "TheftPad iPad Pro 13" "iPad Pro 13-inch (M5)"
./scripts/ios-build-app.sh simulator Debug
xcrun simctl install "TheftPad iPad Pro 13" \
  build/ios-app/simulator/DerivedData/Build/Products/Debug-iphonesimulator/TheftPad.app
./scripts/sim-seed-game-data.sh "<GTA2 folder>"
./scripts/ios-uitest.sh                      # or one test: testMenusAndSettings
```

The UI tests rotate to landscape and play through the touch controls; the
screenshots land in `build/uitest/<run>/`. The Simulator renders OpenGL ES on
the CPU, a few frames a second, so the tests are slow and judge function,
never performance. reG2's unattended options reach the app as
`TEST_RUNNER_GTA2_*` (UI tests) or `SIMCTL_CHILD_GTA2_*` (`simctl launch`),
for example `SIMCTL_CHILD_GTA2GL_CAPTURE=<dir>,600` to capture frames.

## Changing reG2

Edit `build/upstream/reG2`, commit on its `theftpad` branch, then:

```sh
./scripts/export-patches.sh
```

## macOS reference build

reG2's own scripts build the desktop reference used to compare behaviour:

```sh
cd build/upstream/reG2/port/packaging
sh fetch.sh ../../../../downloads
sh deps.sh macos ../../../../downloads /tmp/reg2-prefix /tmp/reg2-deps
sh build.sh macos /tmp/reg2-prefix /tmp/reg2-build
GTA2_DIR="<GTA2 folder>" /tmp/reg2-build/reg2.app/Contents/MacOS/reg2
```

`deps.sh` stops at its final `lipo -verify_arch` check with current Xcode
(an upstream script issue); the libraries are complete by then, so create
`/tmp/reg2-prefix/.complete` and continue with `build.sh`.

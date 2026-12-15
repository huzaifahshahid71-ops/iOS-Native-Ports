# Build and data guide

The release target is ARM64 iOS. The project also provides Windows desktop QA and a macOS development target. Game data, translation payloads, signing material and native build outputs belong outside the source distribution.

## Manual game file import

For ZIP and Wi-Fi setup, see [Install the game files](README.md#install-the-game-files). For manual file sharing, copy the prepared `Wa2Res` (Main Game) or `Wa2SC` (Special Contents) folder into **WHITE ALBUM2**, then choose **Check files** in Game Setup. Keep `IC` inside `Wa2Res`. [Finder File Sharing](https://support.apple.com/en-us/119585) · [Apple Devices for Windows](https://support.apple.com/en-us/120402)

## Compile and run local checks

Install the .NET SDK pinned in [global.json](global.json), Python 3.10 or newer, and Godot 4.5.1-stable .NET. From the project root run the following commands.

```sh
python3 -m pip install -r tools/requirements.txt
python3 tools/check_local.py --dotnet dotnet
```

These commands validate ExportRelease and run the platform-independent tests without game files. For optional rendered tests, prepare the WMV extension for your host, import the project with the Godot .NET editor, then add `--godot /path/to/Godot` to the check command. Isolate any test saves. [Native build guide](addons/wmv_video/BUILDING.md)

## Reproduce the iOS package

On Apple Silicon use full Xcode with the iOS SDK, Godot 4.5.1-stable .NET for macOS and its matching official .NET export-templates `.tpz`. Install the SDK from `global.json`, Python, SCons 4 and `make`. Select full Xcode as the active developer directory. Obtain clean copies of pinned dependency sources. [FFmpeg 7.1.5](https://ffmpeg.org/releases/ffmpeg-7.1.5.tar.xz) · [godot-cpp e83fd0904c13356ed1d4c3d09f8bb9132bdc6b77](https://github.com/godotengine/godot-cpp/tree/e83fd0904c13356ed1d4c3d09f8bb9132bdc6b77)

```sh
export GODOT="/Applications/Godot_mono.app/Contents/MacOS/Godot"
python3 tools/prepare_ci_ios.py --templates "/path/to/Godot_v4.5.1-stable_mono_export_templates.tpz"
python3 tools/build_ios_ffmpeg.py "/path/to/ffmpeg-7.1.5"
python3 addons/wmv_video/tools/build.py --platform ios --target both \
  --godot-cpp-root "/path/to/pinned/godot-cpp"
python3 tools/make_notices.py
dotnet build --configuration Debug
"$GODOT" --headless --editor --path . --import
mkdir -p build/ios
"$GODOT" --headless --path . --export-release iOS build/ios/WA2.ipa
python3 tools/prepare_ios_project.py build/ios
xcodebuild -project build/ios/WA2.xcodeproj -scheme WA2 -configuration Release \
  -sdk iphoneos -destination 'generic/platform=iOS' -derivedDataPath build/ios-derived \
  CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO DEVELOPMENT_TEAM= build
python3 tools/package_ipa.py \
  build/ios-derived/Build/Products/Release-iphoneos/WA2.app build/WA2-Mobile.ipa
```

The export step generates an Xcode project. The last command validates and packages the unsigned device app. It checks the mobile version and build in `tools/mobile_release.json`, bundle ID `org.wa2player.english`, supported iOS device families, minimum OS 15.0, and Documents file sharing. `LOCAL00000` is an export placeholder. Keep the same bundle ID and compatible signing identity to install over an earlier build.

For a joint release, check out the same committed revision of shared `main` as the Android build. Prepare the Apple templates and playback libraries as above. Then use the common build entry point to run the existing Xcode export and record its inputs.

```sh
python3 tools/mobile_release.py ios --revision "$REVISION" --godot "$GODOT" \
  --ffmpeg-source "$FFMPEG_SOURCE" --chapter-index "$CHAPTER_INDEX" --output build/mobile/ios
```

`CHAPTER_INDEX` points to the same gzip used by Android. Keep the result’s `release-inputs.json` with the IPA when transferring it to the release host. The receipt stays with the build inputs. [Assemble the mobile downloads](ANDROID_PORT.md#shared-mobile-releases)

Build 60 was exported with Godot 4.5.1 and compiled for ARM64 devices using Xcode 16.4 and the iOS 18.5 SDK. The IPA was packaged unsigned. A signed update over an installed iOS build still requires device verification.

### FFmpeg and relinking

The iOS IPA links FFmpeg 7.1.5 statically under the GNU LGPL version 2.1 or later. The release includes the corresponding FFmpeg source tarball. The device library flags are the ones in `tools/build_ios_ffmpeg.py`.

To relink against a modified FFmpeg, extract that tarball into a writable source directory and make the desired source changes. Pass the modified directory to `tools/build_ios_ffmpeg.py` in the commands above, then rebuild the WMV plugin, export the Xcode project, and build and package the app. Use a fresh checkout or a new Xcode derived-data directory for the relink. The build script keys its native dependency cache by source and compiler inputs. Sign the resulting IPA using the installation instructions in [README.md](README.md#installation). [Third-party notices](THIRD_PARTY_NOTICES.md) · [Build flags](addons/wmv_video/BUILDING.md)

### macOS development

Build the plugin with `--platform macos --arch arm64` and the pinned godot-cpp revision. Supply the shared FFmpeg SDK, then run `python3 tools/prepare_macos_template.py /path/to/official/macos.zip` and use the macOS preset. It has a separate bundle identity. [Native build guide](addons/wmv_video/BUILDING.md) · [Apple TV development](APPLE_TV.md)

## Optional chapter progress

The release IPA includes a compact table of numeric passage identifiers and progress estimates for supported archives. The source distribution omits generated game indexes. To enable the same feature in a source build, generate an index locally for **Mobile → Reading → Progress Indicator** with Python 3.10+, Node 24 and a local copy of the reference route walker at revision `5376eed48a6d`. [Reference route walker](https://github.com/naczo5/white-album2-web)

```sh
python3 tools/index_chapter_progress.py \
  --game "/path/to/WHITE ALBUM2" --web "/path/to/white-album2-web" \
  --patch "/path/to/en.pak" --output build/chapter-progress.json
```

For an embedded table in a source build, gzip the generated JSON to `assets/metadata/chapter-addresses.json.gz` before compiling. Alternatively, the app can load the uncompressed JSON from the game folder.

Omit `--patch` for Japanese-only use. Pass `--chapter-progress build/chapter-progress.json` to `prepare_game_data.py` or place the generated index beside `script.pak` in `Wa2Res`, then relaunch. Existing save formats are unchanged. Chapter Completion requires full chapter coverage in the index. A per-save playthrough estimate requires a verified narrative address.

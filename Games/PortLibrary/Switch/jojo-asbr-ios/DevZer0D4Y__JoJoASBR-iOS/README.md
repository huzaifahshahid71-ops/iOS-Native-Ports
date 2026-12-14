# JoJo's Bizarre Adventure: All-Star Battle R for iPhone

The Switch version of **All-Star Battle R** (`010017A0128C4000`) running natively on iPhone and iPad, built on [nxnative](https://github.com/seedds/nxnative). It is not an emulator: the game's own code runs on the Apple chip, and its graphics run on Metal.

**Bring your own game.** This repository has no game files and no keys. The app is built on your Mac from your own copy.

## Features

- **60 fps** (the Switch runs at 30)
- **Resolution slider**, 50 % to 100 % of 1080p
- **Fewer stutters**: effects are prepared before you play
- **JoJo touch controls** with a fighting-game layout, plus controller support
- **Controls editor**: move any button, set the opacity; every change saves by itself
- **Themed launcher**
- **Your files, when you want**: import the game, the 2.3.3 update and DLC on the phone

## Status

Tested on an M1 Mac: steady 60 fps at 1080p over 23 minutes of Arcade and All-Star Battle. **Not tested on an iPhone yet.**

## You need

- iPhone with an A17 Pro chip or newer, or iPad with M1 or newer, on iOS 26 or later
- About 5 GB free on the device, besides the dumps
- An Apple silicon Mac with macOS 26.6 or later and Xcode 27.2 with its iOS platform
- Your own dump of the game and its 2.3.3 update (`.nsp`, `.nsz`, `.xci` or `.xcz`), and your console's `prod.keys`

## Build

Install the tools once:

```
xcodebuild -downloadComponent MetalToolchain
brew install xcodegen zstd glslang
git clone https://github.com/DevZer0D4Y/JoJoASBR-iOS.git && cd JoJoASBR-iOS
python3 -m pip install lz4 "capstone>=5,<6" fonttools nsz zbic "backports.zstd; python_version < '3.14'"
```

Put the base game and the 2.3.3 update in one folder, then:

```
python3 scripts/build_ipa_from_nsp.py ~/Games/JoJo -k ~/keys/prod.keys --romfs separate --keep-extracted --app-name "JoJo ASBR" --bundle-id com.devz.jojoasbr
```

The IPA is saved in that folder. It contains code from your copy of the game, so keep it to yourself.

## Install and play

1. Sideload the IPA with ESign, AltStore, SideStore, Sideloadly or similar. Keep **Increased Memory Limit** on.
2. Copy your dumps and `prod.keys` to the phone's Files app.
3. Open the app. Under **Game files**, pick the base game, the 2.3.3 update and `prod.keys` together. Keep the app open until it says it is ready.
4. Tap **Play**. DLC can be added later the same way.

To move the controls, tap the gear in-game, then **Edit touch controls**. Pause the match first.

Installing a newer build over the old one keeps your game files and saves. Deleting the app removes them.

## Credits

[nxnative](https://github.com/seedds/nxnative) by seedds and contributors (MIT, see [LICENSE](LICENSE)); this repository starts from its commit `da369ef9`. [zstd](dm/third_party/zstd/README.md) by Meta.

A fan project, not affiliated with Nintendo, Bandai Namco, CyberConnect2 or the owners of JoJo's Bizarre Adventure.

# Build & Sideloading Guide — Def Jam: Fight for NY (iOS & iPadOS)

## 1. Prerequisites
- macOS 13.0+ with Xcode 15+ and iOS SDK (`xcode-select --install`).
- Homebrew packages: `brew install cmake ninja gh extract-xiso`.
- Legal Original Xbox disc image (`.iso` / `.xiso`) of *Def Jam: Fight for NY*.

## 2. Extract Game Files
```bash
mkdir -p game
extract-xiso -d game /path/to/DefJamFFNY.iso
```

## 3. Build Unsigned IPA
```bash
gh repo clone Wahadinho/Def-Jam-Fight-For-New-York-iOS-Native-Port
cd Def-Jam-Fight-For-New-York-iOS-Native-Port
chmod +x scripts/build_ios_ipa.sh && ./scripts/build_ios_ipa.sh
```

## 4. Install & Copy Files on iOS / iPadOS
1. Sideload `DefJamFFNY-iOS-Lite.ipa` from your Desktop using **SideStore**, **AltStore**, **FlairStore**, **Feather**, **TrollStore**, or **LiveContainer**.
2. Open the app once so iOS creates its `Documents` folder, then close it.
3. In Apple's **Files** app, copy your extracted `game/` folder (containing `default.xbe`) into **On My iPad / iPhone -> Def Jam FFNY**.

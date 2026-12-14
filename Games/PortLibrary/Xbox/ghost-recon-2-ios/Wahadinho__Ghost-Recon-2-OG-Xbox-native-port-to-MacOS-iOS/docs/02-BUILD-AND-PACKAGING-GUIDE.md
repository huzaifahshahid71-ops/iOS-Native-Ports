# Part 2: Complete Step-by-Step Build & Packaging Guide

This guide explains how anyone can reproduce the **Universal iOS & iPadOS (`arm64`)** build of *Tom Clancy's Ghost Recon 2* from source on macOS.

---

## 1. Prerequisites (macOS Host)

1. **Xcode** (with iOS SDK 15.0+ / 26+) and Command Line Tools:
   ```bash
   xcode-select --install
   ```
2. **Legal Game Dump**:
   - Extract your Original Xbox *Tom Clancy's Ghost Recon 2* disc/ISO into a `game/` folder containing `default.xbe`, `sound/`, `video/`, `shell/`, `map/`, `RendererData/`, `textures/`, etc.

---

## 2. Automatic Dependency Setup (`setup_ios_deps.sh`)

You **do not** need to download or compile SDL2, MoltenVK, or shader libraries manually. Run the included bootstrap script to automatically install Homebrew tools (`cmake`, `ninja`, `python3`), cross-compile **SDL 2.30.9** for iOS `arm64`, download **MoltenVK**, and clone `glslang`, `volk`, `vulkan_headers`, `imgui`, `smaa`, and `fsr1`:

```bash
mkdir -p ~/XboxRecompProject/scripts
cp /path/to/GhostRecon2-iOS-GitHub-Release/scripts/setup_ios_deps.sh ~/XboxRecompProject/scripts/
chmod +x ~/XboxRecompProject/scripts/setup_ios_deps.sh
~/XboxRecompProject/scripts/setup_ios_deps.sh
```

---

## 3. Applying the iOS & iPadOS Port Patches

Clone the upstream `xboxrecomp` and `ghostrecon2` repositories into `~/XboxRecompProject/`, apply the patches, and copy `LiquidGlassGamepad/`:

```bash
cd ~/XboxRecompProject/xboxrecomp
git apply /path/to/GhostRecon2-iOS-GitHub-Release/patches/xboxrecomp-ios.patch

cd ~/XboxRecompProject/ghostrecon2
git apply /path/to/GhostRecon2-iOS-GitHub-Release/patches/ghostrecon2-ios.patch
cp -R /path/to/GhostRecon2-iOS-GitHub-Release/LiquidGlassGamepad ~/XboxRecompProject/ghostrecon2/

cp /path/to/GhostRecon2-iOS-GitHub-Release/scripts/build_ios_ipa.sh ~/XboxRecompProject/scripts/
chmod +x ~/XboxRecompProject/scripts/build_ios_ipa.sh
```

---

## 4. Configuring & Compiling the Universal Binary

```bash
cd ~/XboxRecompProject/ghostrecon2
rm -rf build-ios

cmake -S . -B build-ios -G Ninja \
  -DCMAKE_SYSTEM_NAME=iOS \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 \
  -DCMAKE_BUILD_TYPE=Release \
  -DFETCHCONTENT_FULLY_DISCONNECTED=ON \
  -DFETCHCONTENT_SOURCE_DIR_GLSLANG="\$HOME/XboxRecompProject/deps/glslang" \
  -DFETCHCONTENT_SOURCE_DIR_SMAA="\$HOME/XboxRecompProject/deps/smaa" \
  -DFETCHCONTENT_SOURCE_DIR_FSR1="\$HOME/XboxRecompProject/deps/fsr1" \
  -DFETCHCONTENT_SOURCE_DIR_IMGUI="\$HOME/XboxRecompProject/deps/imgui" \
  -DFETCHCONTENT_SOURCE_DIR_VOLK="\$HOME/XboxRecompProject/deps/volk" \
  -DFETCHCONTENT_SOURCE_DIR_VULKAN_HEADERS="\$HOME/XboxRecompProject/deps/vulkan_headers" \
  -DSDL2_DIR="\$HOME/XboxRecompProject/deps-ios/SDL2-build-ios"

cmake --build build-ios -j"\$(sysctl -n hw.ncpu)"
```

---

## 5. Packaging the `.ipa` (`Lite` vs. `Full`)

- **Lite `.ipa`** (~35 MB — copy `game/` to `Documents/game/` on device via the Apple **Files** app):
  ```bash
  ~/XboxRecompProject/scripts/build_ios_ipa.sh lite
  ```
- **Full `.ipa`** (~2.8 GB — embeds `game/` inside the `.ipa` bundle):
  ```bash
  ~/XboxRecompProject/scripts/build_ios_ipa.sh full
  ```

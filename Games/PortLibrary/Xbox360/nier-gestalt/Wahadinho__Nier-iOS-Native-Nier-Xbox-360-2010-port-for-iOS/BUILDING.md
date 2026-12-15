# Building NieR Gestalt for iOS / iPadOS from Scratch

This guide walks through building the native **iOS / iPadOS (ARM64)** `.ipa` package completely from scratch on **macOS** using the GitHub CLI (`gh`) and your own legally dumped Xbox 360 copy of *NieR Gestalt*.

---

## 1. Prerequisites

1. **Xcode & iOS SDK:**
   Install **Xcode** (with **iOS SDK 16.0+**) from the Mac App Store, open it once to accept the license agreement, and ensure Command Line Tools point to Xcode:
   ```bash
   sudo xcode-select -s /Applications/Xcode.app/Contents/Developer
   ```

2. **Homebrew Build Tools & GitHub CLI:**
   ```bash
   brew install cmake ninja python git gh
   ```

3. **Authenticate GitHub CLI:**
   ```bash
   gh auth login
   ```

---

## 2. Step-by-Step Build from Scratch

### Step 1: Clone the iOS Port Repository
```bash
gh repo clone Wahadinho/Nier-iOS-Native-Nier-Xbox-360-2010-port-for-iOS ~/Desktop/NieR-Gestalt-iOS-Port
```

### Step 2: Clone Upstream & Pin the Exact Base Commit
```bash
gh repo clone KijenP/nier-gestalt-port ~/nier-gestalt-port -- --recursive
cd ~/nier-gestalt-port
git checkout 8158334687403e8aa65dcebadb593f8bad73d966
git submodule update --init --recursive
```

### Step 3: Apply the iOS Port Patch & Icon
```bash
cd ~/nier-gestalt-port
git apply ~/Desktop/NieR-Gestalt-iOS-Port/patches/nier-ios-port.patch
cp ~/Desktop/NieR-Gestalt-iOS-Port/icon.png ~/nier-gestalt-port/icon.png
```

### Step 4: Download & Install `MoltenVK.xcframework` for iOS
```bash
mkdir -p ~/nier-gestalt-port/thirdparty/moltenvk-ios /tmp/mvk_dl
curl -L "https://github.com" -o /tmp/mvk_dl/MoltenVK-all.tar
tar -xf /tmp/mvk_dl/MoltenVK-all.tar -C /tmp/mvk_dl
cp -R /tmp/mvk_dl/Package/Release/MoltenVK/MoltenVK.xcframework ~/nier-gestalt-port/thirdparty/moltenvk-ios/
rm -rf /tmp/mvk_dl
```

### Step 5: Provide Your Legal Xbox 360 `default.xex`
Place your dumped `default.xex` into `~/nier-gestalt-port/game/` so `ReXGlue` can statically recompile the PowerPC executable into C++ sources during configuration:
```bash
mkdir -p ~/nier-gestalt-port/game
cp /path/to/your/dumped/default.xex ~/nier-gestalt-port/game/default.xex
```

### Step 6: Configure CMake for iOS (`arm64`)
```bash
cd ~/nier-gestalt-port
cmake -B out/build/ios-arm64 \
  -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=cmake/ios.toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release
```

### Step 7: Build, Sign & Package `Nier_Gestalt_Lite.ipa`
```bash
cd ~/nier-gestalt-port
./scripts/build-ios.sh
```
When finished, your signed iOS package is ready at:
```text
~/nier-gestalt-port/out/Nier_Gestalt_Lite.ipa
```

---

## 3. Exporting Updated Patches (For Contributors)

If you make changes to the C++ or CMake source files inside `~/nier-gestalt-port` and want to regenerate `patches/nier-ios-port.patch`:

```bash
cd ~/nier-gestalt-port
./scripts/export-ios-patch.sh
cp ~/nier-gestalt-port/patches/nier-ios-port.patch ~/Desktop/NieR-Gestalt-iOS-Port/patches/
```

---

## 4. Installing on iPad & Adding Game Data

1. **Sideload the `.ipa`:**
   * **SideStore / AltStore:** AirDrop or copy `Nier_Gestalt_Lite.ipa` to your iPad and install it via the `+` button.
   * **Sideloadly:** Connect your iPad via USB/Wi-Fi, drag `Nier_Gestalt_Lite.ipa` into Sideloadly, and click **Start**.
   * **Xcode:** Open **Window → Devices and Simulators**, select your iPad, and drag `Nier_Gestalt_Lite.ipa` into **Installed Apps**.

2. **Copy Game Data via the iPadOS Files App:**
   * Open the **Files** app on your iPad → **On My iPad → NieR**.
   * Copy your legally dumped *NieR Gestalt* game data folders (`MEDIA/`, `SOUND/`, etc.) into the **NieR** folder.

3. **First Launch & Pipeline Pre-Warming:**
   * Launch **NieR** once so the renderer records encountered Vulkan pipelines to `Documents/pipeline_list.bin` and compiles any runtime shaders to `Documents/shader_runtime_cache_v40/`.
   * Restart the app once after your initial session so all recorded pipelines pre-warm at startup for smooth 60 FPS gameplay.

---

## 5. Troubleshooting

* **`xcrun: error: SDK "iphoneos" cannot be located`:**  
  Run `sudo xcode-select -s /Applications/Xcode.app/Contents/Developer` so active developer tools point to full Xcode rather than standalone Command Line Tools.
* **Runtime Logs on iPad:**  
  Check **Files → On My iPad → NieR → nier.log** (truncated fresh on every launch). Look for `[live-shader] Compiled & loaded` and `Renderer: Vulkan on Apple ... GPU`.

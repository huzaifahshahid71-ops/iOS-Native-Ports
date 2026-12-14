# Build & Packaging Guide — Psi-Ops: The Mindgate Conspiracy ReComp (macOS Apple Silicon)

## 1. Prerequisites

Install the required build tools and native libraries via Homebrew on Apple Silicon (`arm64`):

```bash
brew install cmake ninja sdl3 vulkan-headers vulkan-loader molten-vk zstd
```

Ensure Xcode Command Line Tools are installed:

```bash
xcode-select --install
```

---

## 2. Configure Project (CMake + Ninja)

From the repository root directory:

```bash
cmake --preset macos-release
```

Manual configuration without preset:

```bash
cmake -S . -B out/build/macos-release -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_PREFIX_PATH="/opt/homebrew"
```

---

## 3. Build Runtime, Recompiler & Game Library

Compile `xbe_recomp`, the host runtime (`PsiOps`), and the recompiled game library (`libPsiOps.dylib`):

```bash
cmake --build --preset macos-release -j$(sysctl -n hw.ncpu)
```

Direct Ninja invocation inside the build directory:

```bash
ninja -C out/build/macos-release -j$(sysctl -n hw.ncpu)
```

Build outputs:
- `out/build/macos-release/PsiOps` — Native macOS host executable (SDL3 + Vulkan/MoltenVK + Xbox kernel runtime).
- `out/build/macos-release/libPsiOps.dylib` — Recompiled C++ game module (`generated/game/*.cpp`).
- `out/build/macos-release/compiler/xbe_recomp` — Static XBE-to-C++ recompiler tool.

---

## 4. Recompile `default.xbe` to C++ (When Updating XBE or `config/game.toml`)

If `generated/game/*.cpp` needs to be regenerated from a decrypted retail `default.xbe` (`SHA1: 42dd95fa444039b82f843ff02a31833da97d41cf`):

```bash
./out/build/macos-release/compiler/xbe_recomp \
  assets/default.xbe \
  config/game.toml \
  generated/game

cmake --build --preset macos-release -j$(sysctl -n hw.ncpu)
```

---

## 5. Run Directly from Build Directory (Development)

```bash
ICD=$(find /opt/homebrew -name "MoltenVK_icd.json" | head -n 1)
cd out/build/macos-release
MVK_CONFIG_FULL_IMAGE_VIEW_SWIZZLE=1 \
VK_ICD_FILENAMES="$ICD" \
DYLD_FALLBACK_LIBRARY_PATH="/opt/homebrew/lib" \
./PsiOps
```

Optional flags:
- `--skip-launcher` — Bypass the SDL3 launcher window and boot directly into the game.
- `--launcher` — Force open the launcher window even if `skip_launcher = true` is set in `settings.toml`.

---

## 6. Package Standalone `/Applications/Psi-Ops.app`

Create a self-contained macOS `.app` bundle with embedded `libvulkan.1.dylib`, `libMoltenVK.dylib`, `libSDL3.0.dylib`, `libzstd.1.dylib`, precompiled `libPsiOps.dylib`, Retina `.icns` icon, and AOT shader cache:

```bash
python3 scripts/package_macos_app.py
```

User runtime data (saves, `settings.toml`, `cache/`, `logs/`) is stored in:
```text
~/Library/Application Support/PsiOps
```

---

## 7. Clean Shader Cache & Rebuild Commands

Rebuild only the main executable and game library:
```bash
ninja -C out/build/macos-release PsiOps PsiOpsGame -j\$(sysctl -n hw.ncpu)
```

Clear AOT shader/PSO cache (required after modifying `shaders.cpp` or `vulkan.cpp`):
```bash
rm -rf out/build/macos-release/cache "\$HOME/Library/Application Support/PsiOps/cache"
```

Full clean rebuild and repackage:
```bash
rm -rf out/build/macos-release
cmake --preset macos-release
cmake --build --preset macos-release -j\$(sysctl -n hw.ncpu)
python3 scripts/package_macos_app.py
```

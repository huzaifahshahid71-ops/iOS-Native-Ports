<div align="center">

# God of War — Native iOS Port

An unofficial native ARM64 iOS port of *God of War* (PS2, NTSC-U `SCUS-97399`) powered by static MIPS R5900 → C++ recompilation and an Apple Metal renderer.

![Platform](https://img.shields.io/badge/platform-iOS%2015%2B%20ARM64-007AFF)
![Renderer](https://img.shields.io/badge/renderer-Apple%20Metal-orange)
![No JIT](https://img.shields.io/badge/JIT-Not%20Required-brightgreen)
![License](https://img.shields.io/badge/license-GPL--3.0-blue)

</div>

> [!IMPORTANT]
> **No game files are included.** This repository distributes only original iOS host code, Metal shaders, build scripts, and runtime patches. You must supply your own legally obtained *God of War* (USA, `SCUS-97399`) `.iso` disc image. No disc assets, extracted executables, recompiled game C++, or recorded VU1/IOP code are stored here.

> [!WARNING]
> **Experimental work in progress.** Performance, visual effects, and full-game stability are still being actively tuned across scenes and devices.

---

## Highlights (`v0.1.28`)

- **True Native ARM64 Execution (No JIT Required):** Statically recompiled Emotion Engine code (`PS2Recomp`) + ahead-of-time VU1/IOP modules run natively on iOS with standard sideloading (no TrollStore JIT or AltJIT needed).
- **Hardware Metal GS Renderer (`HwGs`):** Translates PS2 GS draws, CLUT palette lookups, dual-source alpha blending, framebuffer reinterpretation, and depth texturing directly to Apple Metal, with a Software/Compute Metal fallback toggleable from the in-app menu.
- **Live Internal Resolution Switching:** Switch between **1×**, **2×**, and **3×** internal resolution live from **Menu → Internal Resolution** without closing the app.
- **Post-Processing & Upscaling Filters:** Supports **MetalFX Spatial** (at 1× on iOS 16+), **Sharp (CAS)**, **Smooth Bicubic**, **Crisp Nearest**, **FXAA**, **CRT**, and **Bilinear**, plus toggleable **2× Anisotropic Filtering**.
- **60 Hz Frame Pacing & Auto-Pause:** Locks `CADisplayLink` to 60 Hz with triple-buffered `CAMetalLayer` presentation and pauses CPU/Audio execution automatically when minimized or inside menus.
- **Controller + Touch Controls:** Supports MFi / Xbox / PlayStation controllers via `GameController` alongside a full virtual DualShock 2 touch layout and rumble/haptics.
- **PCSX2 Memory Card Compatibility:** Reads/writes raw PCSX2 `.ps2` memory card images (`Mcd001.ps2`, `Mcd002.ps2`).

---

## Using Prebuilt Releases (`.ipa`)

1. Download the `.ipa` from [Releases](../../releases) and sideload it onto an iPhone/iPad running **iOS 15.0+** (AltStore, SideStore, Sideloadly, TrollStore, etc.).
2. Place your legally dumped *God of War* (USA, `SCUS-97399`) `.iso` inside `On My iPhone → God of War` using the iOS **Files** app (or pick it on first launch from the in-app file browser).
3. Launch the game.

### Importing Saves from PC PCSX2

- This port uses **raw 8 MB PCSX2 `.ps2` memory card images** (`Mcd001.ps2`), **not** PCSX2 "Folder Memory Card" directories (`BASCUS-97399...`).
- If your PC PCSX2 setup uses Folder Memory Cards, convert/copy your save onto a standard 8 MB `.ps2` card file using PCSX2's **Memory Card Manager**.
- Copy your `Mcd001.ps2` file into `On My iPhone → God of War` (or `On My iPhone → God of War → mc0`) in the **Files** app, then launch the game.

### Diagnostic Logs

Both `boot.log` and `Performance.log` are written inside `On My iPhone → God of War` and can be shared for bug reports.

---

## Building from Source (Windows Cross-Compile)

The iOS `.ipa` is cross-compiled on Windows using LLVM/Clang + `ld64.lld`, Apple's Metal Developer Tools for Windows (`metal.exe` / `metallib.exe`), an `iPhoneOS.sdk` sysroot, and the prepared *God of War* static recompilation tree from [`Vnnc1/gow-native-pc`](https://github.com/Vnnc1/gow-native-pc).

1. Follow [`Vnnc1/gow-native-pc`](https://github.com/Vnnc1/gow-native-pc) to fetch [`YYOzcan/Tobiichi-Port`](https://github.com/YYOzcan/Tobiichi-Port) (patched into `engine/runtime/PS2Recomp`), prepare your `SCUS-97399` `.iso` (generating `ps2xRuntime/src/runner`, `ps2xIOP/src/native`, and `vu1_generado` / `vu1n_generado`), and verify a desktop build.
2. Place that tree at `references/GOW-Optimized/` (or update `RT_ROOT`, `VU1_GEN_DIR`, and `VU1N_GEN_DIR` in [`ios/build_ios.py`](ios/build_ios.py)).
3. Apply the iOS runtime patch to `references/GOW-Optimized/engine/runtime/`:
   ```sh
   git -C references/GOW-Optimized/engine/runtime apply --whitespace=nowarn ../../../patches/ps2recomp-ios.patch
   ```
4. Build the ARM64 IPA:
   ```sh
   python ios/build_ios.py --sdk <path-to-iPhoneOS.sdk> --llvm-bin <path-to-llvm-bin> --metal-bin <path-to-metal-tools-bin>
   ```
   Output IPA will be written to `builds/GodOfWar-iOS-v0.1.<build>.ipa`.

---

## Repository Layout

```text
├── ios/                      # iOS UIKit/MetalKit host, Metal Hardware & Software GS renderers, shaders, icons, build_ios.py
│   ├── shaders/              # Metal shaders (HwGs.metal, Gs*.metal, Present.metal, MetalRaster.metal)
│   ├── include/              # Shared GS packing/primitive headers for ARM64/NEON
│   ├── Artwork/              # App icons
│   └── thirdparty/sse2neon/  # Vendored SSE -> NEON translation header (MIT)
├── patches/
│   └── ps2recomp-ios.patch   # PS2_IOS adaptations for PS2Recomp / ps2xRuntime
├── CREDITS.md                # Upstream attribution
└── LICENSE                   # GNU General Public License v3.0
```

---

## Credits & License

Built on top of [`ran-j/PS2Recomp`](https://github.com/ran-j/PS2Recomp), [`Waffle565/God-Of-War-Native-Port`](https://github.com/Waffle565/God-Of-War-Native-Port), [`KIexster/god-of-war-recomp`](https://github.com/KIexster/god-of-war-recomp), [`YYOzcan/Tobiichi-Port`](https://github.com/YYOzcan/Tobiichi-Port), [`Vnnc1/gow-native-pc`](https://github.com/Vnnc1/gow-native-pc), [`DLTcollab/sse2neon`](https://github.com/DLTcollab/sse2neon), and contributors. See [`CREDITS.md`](CREDITS.md) for details.

Licensed under the **GNU General Public License v3.0** — see [`LICENSE`](LICENSE).

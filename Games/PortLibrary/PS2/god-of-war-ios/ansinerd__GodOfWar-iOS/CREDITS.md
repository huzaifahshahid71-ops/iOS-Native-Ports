# Credits

This project builds directly on upstream PS2 static recompilation and *God of War* native PC port work under the **GNU General Public License v3.0** (`LICENSE`).

| Project | Author(s) | Contribution Used | License |
|---|---|---|---|
| [PS2Recomp](https://github.com/ran-j/PS2Recomp) | ran-j and contributors | MIPS R5900 → C++ static recompiler (`ps2xRecomp`), `ps2xRuntime`, and `ps2xIOP` | GPL-3.0 |
| [God-Of-War-Native-Port](https://github.com/Waffle565/God-Of-War-Native-Port) | Waffle565 | *God of War* native GS, AOT VU1/IOP integration, sound, pad, memory card, and game overrides | GPL-3.0 |
| [god-of-war-recomp](https://github.com/KIexster/god-of-war-recomp) | KIexster | Initial *God of War* (USA) recompilation configuration, function map, and VU1 capture fixes | See upstream |
| [Tobiichi-Port](https://github.com/YYOzcan/Tobiichi-Port) | YYOzcan | Extended runtime fork used by the native port | GPL-3.0 |
| [gow-native-pc](https://github.com/Vnnc1/gow-native-pc) | RatOne (`Vnnc1`) | Runtime patch stack, GS/VU1 optimizations, and build/preparation pipeline | GPL-3.0 |
| [GoW2-nativo-PS2](https://github.com/cxldsakeb/GoW2-nativo-PS2) / [DaniSBR1/PS2Recomp](https://github.com/DaniSBR1/PS2Recomp) | cxldsakeb, DaniSBR1, Alejrr2 | Hardware GS upscaling and runtime fixes upstreamed via `gow-native-pc` | GPL-3.0 |
| [sse2neon](https://github.com/DLTcollab/sse2neon) | DLTcollab and contributors | x86 SSE → ARM64 NEON intrinsics translation header (`ios/thirdparty/sse2neon/`) | MIT |

## iOS Port Additions

- Native Apple **Metal Hardware GS** and **Metal Compute/Software GS** backends (`ios/MetalHwGs.mm`, `ios/MetalGs.mm`, `ios/shaders/`)
- iOS UIKit / MetalKit host, 60 Hz triple-buffered display sync, MetalFX / CAS / FXAA / CRT / Bicubic presentation, `AudioQueue` audio output, and `GCController` + virtual DualShock 2 touch controls (`ios/GowApp.mm`)
- iOS host bootstrap, crash logging, ISO boot extraction, and PCSX2 `.ps2` memory card discovery (`ios/gow_ios_entry.cpp`)
- `PS2_IOS` runtime adaptations (`patches/ps2recomp-ios.patch`) and Windows→iOS cross-build script (`ios/build_ios.py`)

# iOS & iPadOS Technical Port Notes — Def Jam: Fight for NY

## 1. Vulkan / MoltenVK Static Linking & SDL3 UIKit
- Built SDL3 statically for iOS (`arm64`) with `-DSDL_VULKAN=ON -DSDL_METAL=ON` and linked `MoltenVK.xcframework`, `shaderc_combined`, `SPIRV-Cross`, and Apple frameworks (`Metal`, `QuartzCore`, `IOSurface`, `GameController`, `CoreHaptics`).

## 2. Unlocking Full 60 FPS (Eliminating the 30 FPS Swapchain Stall)
- **Problem:** Profiling showed GPU rendering took ~1.5 ms (`batch = 1.56 ms`), but `vkQueuePresentKHR` stalled for `29.91 ms` on `CAMetalLayer`, locking gameplay to 30 FPS.
- **Solution:** Changed `d3d8_vk.c` swapchain `minImageCount` to `3` (Triple Buffering) on iOS, set `CAMetalLayer.maximumDrawableCount = 3`, disabled background frame readback (`RECOMP_RECORD_FPS=0`), preserved single-core cooperative Xbox guest scheduling, and compiled with `-O3 -ffast-math`.

## 3. Shaped Liquid Glass Controls & Layout Editor
- Replaced heavy `UIVisualEffectView` blur layers with zero-overhead `CAShapeLayer` + `CAGradientLayer` action silhouettes (`Y` Punch, `X` Kick, `A` Grab, `B` Run, `RT` Block, `LT` Strong), grouped Left D-Pad and Right Analog Pad, explicit `SDL_AddGamepadMapping`, and persistent `hud_layout_v5.plist` storage.


## 6. Custom Fighter Packs & Native iOS Launcher Integration
- **In-Memory Manifest & Sandbox Path Normalization (`src/hooks/pc_mods.cpp`):** Rewrites desktop `__IOS_DATA__/`, `/game/`, `/mod-manager/`, and `/mods/` prefixes to the active iOS `Documents` sandbox directory at load time and bypasses desktop `mtime`/runtime version checks and `/var` -> `/private/var` `weakly_canonical` symlink mismatches for Fighter UI texture packs.
- **Native iOS Launcher URLs, Apple Files & Document Picker (`ios/host_ios.m`, `src/hooks/pc_ui_actions.cpp`):** Routes external links (`Check for updates`, `Open the Thunderstore community`) to `UIApplication openURL:`, folder shortcuts to `shareddocuments://`, and `Browse for ZIP...` to `UIDocumentPickerViewController` with built-in `zlib` `.zip` extraction.

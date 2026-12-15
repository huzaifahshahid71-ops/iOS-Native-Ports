# Psi-Ops: The Mindgate Conspiracy — iOS & iPadOS Port Post-Mortem & Troubleshooting Guide

This document provides a complete, chronological engineering post-mortem of porting **Psi-Ops: The Mindgate Conspiracy** (static Xbox `default.xbe` recompilation on top of `XboxXBERecomp`, SDL3, and Vulkan/MoltenVK) to **iOS and iPadOS (`arm64`)**. Every major runtime crash, GPU assertion, UIKit threading issue, and display scaling anomaly encountered during bring-up is documented below with its root cause and exact fix.

---

## 1. Vulkan Instance Creation & Static MoltenVK Linking (`VK_ERROR_INCOMPATIBLE_DRIVER`)

### Symptom
On launch, `VulkanBackend::Init` failed immediately during `vkCreateInstance` with `VK_ERROR_INCOMPATIBLE_DRIVER` (`-9`), even though MoltenVK was statically linked into the `PsiOps` binary.

### Root Cause
On macOS, the Vulkan Loader (`libvulkan.dylib`) enumerates MoltenVK as a portability ICD and requires `VK_KHR_portability_enumeration` along with `VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR`. On iOS, the binary links directly against **static `libMoltenVK.a`** without the desktop Vulkan Loader. Passing `VK_KHR_portability_enumeration` directly to MoltenVK's `vkCreateInstance` caused instance creation to reject the extension list.

### Fix (`XboxXBERecomp/runtime/gpu/vulkan.cpp`)
Guarded the portability enumeration extension and flag so they are only enabled on macOS (`__APPLE__ && !TARGET_OS_IPHONE`):
```cpp
#if defined(__APPLE__) && !TARGET_OS_IPHONE
    inst_exts.push_back("VK_KHR_portability_enumeration");
#endif
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
#if defined(__APPLE__) && !TARGET_OS_IPHONE
    ici.flags |= 0x00000001u; // VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR
#endif
```

---

## 2. Off-Main-Thread UIKit Surface Creation (`NSInternalInconsistencyException`)

### Symptom
Immediately after `vkCreateInstance` succeeded, the app crashed with an uncaught Objective-C exception:
```text
*** Terminating app due to uncaught exception 'NSInternalInconsistencyException',
reason: 'These UI changes are not supported off the main thread.'
-[SDL_uikitview setSDLWindow:] -> UIKit_Metal_CreateView -> UIKit_Vulkan_CreateSurface -> VulkanBackend::Init
```

### Root Cause
`d3d::SetFrameBuffers` initializes `VulkanBackend::Init` on a dedicated background GPU worker thread. Calling `SDL_Vulkan_CreateSurface` from that worker thread triggers `UIKit_Metal_CreateView` and `CAMetalLayer` attachment on UIKit views, which iOS strictly forbids outside the main UI thread.

### Fix (`src/port/ios/ios_virtual_pad.mm` & `XboxXBERecomp/runtime/gpu/vulkan.cpp`)
Created a synchronous main-queue bridge `ios_create_vulkan_surface(...)` that marshals `SDL_Vulkan_CreateSurface` onto `dispatch_get_main_queue()` (if not already on the main thread) and attaches the virtual gamepad overlay to the newly created `UIWindow` in the same main-thread pass:
```objc
extern "C" bool ios_create_vulkan_surface(void *win_ptr, void *inst_ptr, void *surf_ptr) {
    __block bool ok = false;
    void (^blk)(void) = ^{
        SDL_Window *win = (SDL_Window *)win_ptr;
        ok = SDL_Vulkan_CreateSurface(win, (VkInstance)inst_ptr, nullptr, (VkSurfaceKHR *)surf_ptr);
        if (ok) {
            ios_vpad_attach_to_window(win);
        }
    };
    if ([NSThread isMainThread]) blk();
    else dispatch_sync(dispatch_get_main_queue(), blk);
    return ok;
}
```

---

## 3. Unsupported DXT / S3TC Block-Compressed Textures on Apple A-Series GPUs

### Symptom
The game booted past the intro FMVs and crashed right before entering the Main Menu with:
```text
[mvk-error] VK_ERROR_FORMAT_NOT_SUPPORTED: VkFormat VK_FORMAT_BC1_RGBA_UNORM_BLOCK is not supported on this device.
-[MTLTextureDescriptorInternal validateWithDevice:]: failed assertion 'MTLTextureDescriptor has invalid pixelFormat (0).'
```

### Root Cause
Desktop Apple Silicon GPUs (M1–M4) support hardware S3TC/DXT (`BC1` / `BC2` / `BC3`) texture decompression, whereas **iOS / iPadOS Apple A-series GPUs** do not support desktop BC1–BC3 formats in Metal (`pixelFormat = 0`).

### Fix (`XboxXBERecomp/runtime/gpu/vulkan.cpp`)
1. Mapped `Host::BC1`, `Host::BC2`, and `Host::BC3` to `VK_FORMAT_B8G8R8A8_UNORM` in `HostVkFormat()` when building for `TARGET_OS_IPHONE`.
2. Stored the original guest `Host` format on each `Tex` instance (`tx.host = fi.host`).
3. Implemented a self-contained CPU `DecodeBCToBGRA8()` block decompressor (supporting DXT1 1-bit alpha cutouts, DXT3 explicit 4-bit alpha, and DXT5 interpolated 8-entry alpha palettes) inside `VulkanBackend::UploadTextureLevel()`, expanding 4x4 BC blocks directly into the `BGRA8` staging upload buffer before `vkCmdCopyBufferToImage`.

---

## 4. iOS App Sandbox Storage, Apple *Files* Integration & Pre-Bundled AOT Shader Cache

### Symptom
1. On iOS, the game executable resides inside a read-only signed `.app` bundle (`Bundle/Application/.../PsiOps.app`), so writing `settings.toml`, `vk_shaders.bin`, save files, or debug logs next to the executable failed or could not be accessed by the user.
2. Runtime SPIR-V -> MSL compilation of 4,170+ pipeline state objects (PSOs) on mobile caused severe startup stalls.

### Fix (`XboxXBERecomp/runtime/app/main_linux.cpp`, `resources/ios/Info.plist`, `scripts/package_ios_ipa.py`)
1. **Writable `~/Documents` Root:** Redirected `AppDir()` / storage paths on `TARGET_OS_IPHONE` to `~/Documents` (`NSDocumentDirectory`) and enabled `UIFileSharingEnabled = true` and `LSSupportsOpeningDocumentsInPlace = true` in `Info.plist`. Users can drop their retail `.xiso.iso` image directly into **Files -> On My iPad / On My iPhone -> Psi-Ops** and inspect `psiops_ios_debug.log` at any time.
2. **Automatic `.iso` Discovery:** Added automatic scanning of `~/Documents` for `.iso` / `.xiso.iso` images when `iso_path` is not explicitly configured.
3. **Pre-Built AOT Shader Cache (`vk_shaders.bin`):** Bundled the precompiled `vk_shaders.bin` inside `PsiOps.app` and copied it to `~/Documents/vk_shaders.bin` on first launch so all 4,170 PSOs load in `< 0.5s` (`aot_cached=true`).

---

## 5. Native `LiquidGlassGamepad` Touch Overlay & ImGui Coexistence

### Symptom
1. Touch controls needed to sit above the Metal rendering surface while still allowing touches on the `OPT` button (and inside the open ImGui settings menu) to pass through to ImGui without triggering underlying gamepad buttons.
2. Reopening the `OPT` menu or returning from background could leave virtual buttons stuck in a pressed state.

### Fix (`src/port/ios/ios_virtual_pad.mm`)
1. Built a native UIKit overlay (`LiquidGlassGamepad`) using iOS 26 `UIGlassEffect` with automatic `UIBlurEffect` (`UIBlurEffectStyleSystemUltraThinMaterialDark`) fallback for iOS 16–18.
2. Implemented custom `hitTest:withEvent:` routing: touches outside active controls pass straight through to `SDL_uikitview` / ImGui, and while the ImGui settings overlay is open (`ios_vpad_set_ui_open(true)`), touch pass-through lets the user tap and drag all ImGui sliders and checkboxes directly.
3. Connected `UIApplicationWillResignActiveNotification` and `UIApplicationDidEnterBackgroundNotification` to zero out `g_buttons`, `g_lt`, `g_rt`, and analog stick axes (`g_lx/ly/rx/ry`) so inputs never stick.

---

## 6. Background/Foreground Freeze (`vkAcquireNextImageKHR` Deadlock) & System Game Mode

### Symptom
1. Minimizing the game to the Home Screen and returning caused the video to freeze permanently while background audio continued playing.
2. iOS did not classify the sideloaded `.ipa` as a game, preventing **Apple Game Mode** from activating.

### Root Cause
1. In `VulkanBackend::Present()`, `vkAcquireNextImageKHR` was called with `UINT64_MAX` timeout. When the app entered the background, Metal stopped vending `CAMetalLayer` drawables, leaving the GPU thread blocked indefinitely inside `vkAcquireNextImageKHR` or submitting work while backgrounded.
2. `package_ios_ipa.py` needed to inject `GCSupportsGameMode` and `LSApplicationCategoryType` directly into the final `PsiOps.app/Info.plist`.

### Fix (`src/port/ios/ios_virtual_pad.mm`, `XboxXBERecomp/runtime/gpu/vulkan.cpp`, `scripts/package_ios_ipa.py`)
1. **Background Pause & Bounded Acquire Timeout:** Added `ios_is_in_background()` backed by `UIApplicationDidEnterBackgroundNotification` / `UIApplicationDidBecomeActiveNotification`. While backgrounded, `Present()` sleeps cleanly for 16 ms instead of issuing Metal work, and `vkAcquireNextImageKHR` uses a `100 ms` (`100000000ULL`) timeout on iOS so it never deadlocks across transitions.
2. **Apple Game Mode & Full-Screen Declaration:** Configured `scripts/package_ios_ipa.py` to write `GCSupportsGameMode = true`, `LSApplicationCategoryType = "public.app-category.action-games"`, `UIRequiresFullScreen = true`, and Landscape-only orientations directly into `PsiOps.app/Info.plist`.

---

## 7. iPadOS Screenshot / Focus Bug (1/4 Screen Shrink) & 64 MiB Guest RAM Stability

### Symptom
1. Taking a system screenshot on iPadOS (or triggering a system overlay such as Control Center) caused the 3D game image to shrink into the bottom-left quarter of the screen (`1/4` area).
2. Using our custom per-frame diagnostic logger (`psiops_render_trace.log`), we captured the exact state transition during `WillResignActive` / `UserDidTakeScreenshot`:
   ```text
   [VIEW d=0] class=UIWindow frame=(0,0 1180x820) bounds=(0,0 1180x820)
   [METAL-LAYER d=3] view=SDL_uikitmetalview frame=(0,0 820x1180) bounds=(0,0 820x1180) pos=(410,590) scale=2.0 draw=1640x2360 grav=resize
   ```
3. Additionally, forcing internal guest render targets to full `2360x1640` exceeded the emulated 64 MiB Xbox UMA RAM budget during gameplay transitions, triggering `SIGBUS (guest=0x00000024)`.

### Root Cause
1. During iPadOS screenshot preview transitions, UIKit temporarily rotates `SDL_uikitmetalview` into portrait bounds (`820x1180` / `1640x2360`) and emits `VK_SUBOPTIMAL_KHR`, which caused `VulkanBackend::ResizeSwap()` to repeatedly tear down and recreate the swapchain with mismatched layer bounds.
2. Full `2360x1640` RGBA/depth render targets exhausted the 64 MiB Xbox guest memory pool when allocating scene buffers.

### Fix (`src/port/ios/ios_virtual_pad.mm` & `XboxXBERecomp/runtime/gpu/vulkan.cpp`)
1. **Landscape `SDL_uikitmetalview` Watchdog & `kCAGravityResize`:** Added `ios_enforce_landscape_metal_view()` (triggered on lifecycle events and a lightweight 0.2s main-runloop watchdog) that locks `SDL_uikitmetalview` to landscape `UIScreen.mainScreen.bounds`, `nativeScale` (`2.0x` on iPad, `3.0x` on iPhone), `contentsGravity = kCAGravityResize`, and `drawableSize = (width * scale, height * scale)`.
2. **Prevented `VK_SUBOPTIMAL_KHR` Rebuild Loops:** Ignored `VK_SUBOPTIMAL_KHR` as a swapchain-dirty trigger on iOS and locked `ResizeSwap()` once the initial landscape swapchain (`2360x1640`) is created.
3. **64 MiB-Safe Internal Render Resolution:** Set iOS internal render resolution to `80%` of the proportional viewport (`~1750x1312` on iPad) scaled cleanly to the full Retina display, keeping peak guest memory well within 64 MiB with zero `SIGBUS` crashes.

---

## 8. Zero-Stretch Aspect Ratio on Both iPad (4:3) and iPhone (16:9 / 19.5:9)

### Symptom
Forcing `app::Widescreen() = true` and custom projection pixel-aspect overrides on iPad's `1.44:1` (`2360x1640`) display caused the game's internal 16:9 projection tables to misalign (`SIGBUS guest=0x00000024`), whereas stretching a 4:3 frame across the full width made characters look horizontally squashed.

### Fix (`XboxXBERecomp/runtime/app/settings.cpp`, `src/common/game_info.cpp`, `XboxXBERecomp/runtime/gpu/vulkan.cpp`)
Restored `app::Widescreen()` to compare landscape dimensions (`w * 2 >= h * 3`):
- **On iPad (`2360x1640`, `1.44:1`):** `Widescreen()` evaluates to `false`, rendering the game in its native, unstretched **4:3** projection (`2187x1640` centered inside `2360x1640` with thin 86 px side pillars and full 100% vertical height).
- **On iPhone (`2556x1179` / `2796x1290`, `2.17:1`):** `Widescreen()` evaluates to `true`, enabling the game's native **16:9 widescreen** FOV with zero horizontal stretching.

---

## 9. 1:1 Raw Touch Look (`5.0x` Sensitivity) & Simultaneous Multi-Touch Movement/Aiming

### Symptom
1. Routing touch-drag camera deltas into the emulated Xbox right analog stick (`out.rx` / `out.ry`) subjected camera movement to the game's built-in ~24% analog deadzone, S-curve acceleration, and turn-rate cap.
2. When `AddRawTouchDelta` switched `active_device` to `ActiveDevice::Mkb`, `PollGameplayInput` bypassed analog left-stick movement from `input::Pad`, preventing simultaneous walking and aiming, while `multipleTouchEnabled` defaulted to `NO` on UIKit touch zones.

### Fix (`src/common/mkb_input.h`, `src/common/mkb_input.cpp`, `src/port/ios/ios_vpad_bridge.cpp`, `src/port/ios/ios_virtual_pad.mm`)
1. Added `mkb::AddRawTouchDelta(int64_t dx, int64_t dy)` writing directly into `st.raw_dx` / `st.raw_dy` with sub-pixel remainder accumulation and a **`5.0x`** base sensitivity multiplier at `1.0x`, feeding the engine's zero-deadzone, dt-independent `ConsumeCameraMouseDelta` pipeline.
2. Kept `active_device` in hybrid mode on `TARGET_OS_IPHONE` so `ConsumeCameraMouseDelta` consumes raw touch look deltas while `input::Pad` simultaneously drives left-stick movement and action buttons.
3. Enabled `multipleTouchEnabled = YES` across `PassthroughContainer`, `FloatingStickZone`, and `TouchDragCameraZone` so left-thumb movement, right-thumb raw aiming, and trigger presses work simultaneously.

---

## 10. iOS / iPadOS Home Screen Icons & Bundle Identifier Packaging (`scripts/package_ios_ipa.py`)

### Symptom
Sideload installers displayed the `.ipa` preview icon, but iOS SpringBoard rendered a blank white icon on the Home Screen because `CFBundleIcons` / `CFBundleIcons~ipad` icon entries were missing from `PsiOps.app/Info.plist`.

### Fix (`scripts/package_ios_ipa.py`)
1. Generated all required iPhone and iPad icon sizes (`120x120`, `180x180`, `152x152`, `167x167`, `1024x1024`) from `resources/psiops.png` using macOS `sips` directly into `PsiOps.app/`.
2. Registered `CFBundleIconFile`, `CFBundleIcons`, `CFBundleIcons~ipad`, and `CFBundleIdentifier = "://vrkutak.com.psi"` inside `PsiOps.app/Info.plist` prior to packaging `Psi-Ops-iOS-arm64.ipa`.

### Twin-Stick Fixed Right Analog & Stray-Touch Blocker
* Kept the left movement thumbstick floating (`floating:YES`) across the left half of the screen while keeping the right camera stick fixed (`floating:NO`) in Twin-Stick layout, driven by a 60 Hz continuous zero-deadzone raw look timer (`mkb_add_touch_look`).
* Added a transparent `multiTouchEnabled` touch-absorber view underneath the right-hand controls in Twin-Stick mode and disabled `SDL_HINT_TOUCH_MOUSE_EVENTS` so stray taps on the right side never trigger synthetic `LMB` mouse clicks.

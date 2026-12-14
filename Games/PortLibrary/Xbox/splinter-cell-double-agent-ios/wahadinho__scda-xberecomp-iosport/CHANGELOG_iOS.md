# Splinter Cell: Double Agent (Xbox) — iOS Port Technical Changelog

## 1. Background & Lifecycle Stability
* **Synchronous Background Event Watch (`src/app/main.cpp`, `src/gpu/backend.h`):** Added an atomic `gpu::g_in_background` state flag driven synchronously by `SDL_AddEventWatch` on `SDL_EVENT_WILL_ENTER_BACKGROUND` / `DID_ENTER_BACKGROUND` and `WILL_ENTER_FOREGROUND` / `DID_ENTER_FOREGROUND`.
* **Safe Swapchain & Present Suspension (`src/gpu/vulkan/vulkan.cpp`):** Prevented `AcquireImage()`, `Present()`, and `vkQueuePresentKHR()` from executing against a suspended `CAMetalLayer` when minimizing to the Home Screen or opening Control Center, eliminating `VK_ERROR_OUT_OF_DATE_KHR` / `VK_SUBOPTIMAL_KHR` crashes.

## 2. Touch Controls & Camera Overhaul (`src/app/touch_controls.cpp`)
* **Dynamic Floating Thumbsticks:** Left movement thumbstick and right camera thumbstick (in Twin-Stick mode) spawn dynamically at the exact initial touch origin (`af.origin`).
* **Swipe-to-Look (Touch-Drag Camera) + Twin-Stick Toggle:**
  * Added a 1:1 touch-drag camera mode (`g_swipe_camera`) on the right half of the screen with an instant toggle between **Swipe-to-Look** and **Twin-Stick** inside both the **Touch Controls** settings tab and the floating **Edit Layout** toolbar.
  * Implemented an **exponential moving average (EMA) low-pass filter** (`sx`, `sy`) combined with **Xbox inner deadzone compensation** (`kDeadzone = 0.225f`) so slow, fine aiming glides smoothly without digitizer pixel-stepping stutter.
  * Added independent sensitivity sliders (**Swipe Camera Sensitivity** and **Stick Camera Sensitivity**) persisted to `touch_layout.cfg`.
* **Interactive Layout Editor:** Drag-and-drop repositioning, per-control scaling, global scale, and button opacity controls, plus quick-access top `MENU` and `HIDE` buttons.

## 3. Pre-Cached Shaders & Build Pipeline
* **Bundled Shader Cache Fallback (`src/gpu/vulkan/vulkan.cpp`, `CMakeLists.txt`):** Updated `LoadPipelineCache()` and `Module()` to fall back to bundled pre-compiled pipelines and SPIR-V modules inside `SCDA.app/cache/` on first launch, and automatically persist updated pipeline caches on `SDL_EVENT_WILL_ENTER_BACKGROUND`.
* **iOS GLSLang Integration (`CMakeLists.txt`):** Configured local `ios/glslang` include paths and post-build `cache/` bundle packaging for iOS `arm64` builds.

## 4. Retina Display Scaling, iOS Game Mode & Files Integration
* **Retina Resolution Presets (`src/app/settings.cpp`, `src/app/menu.cpp`):** Updated `Desktop()`, `Displays()`, and `Modes()` to query physical Retina pixel density (`dm->pixel_density`), defaulting to **Retina 2x (`pw/2 × ph/2`)** at `100%` render scale while exposing all 3 Retina tiers (`1x`, `2x`, `Full`) in the resolution selector.
* **iOS App Metadata & Icons (`ios/Info.plist`, `ios/Icons/`):**
  * Generated full iOS/iPadOS icon sets (`120×120`, `180×180`, `152×152`, `167×167`, `1024×1024`) and registered `CFBundleIcons` / `CFBundleIcons~ipad`.
  * Declared `LSApplicationCategoryType` (`public.app-category.games`) and `LSSupportsGameMode` (`true`) for native iOS/iPadOS **Game Mode** activation.
  * Enabled `UIFileSharingEnabled` (`true`) and `LSSupportsOpeningDocumentsInPlace` (`true`) so the **Splinter Cell DA** `Documents` directory is directly accessible in the iOS **Files** app for Lite `.ipa` asset transfers.

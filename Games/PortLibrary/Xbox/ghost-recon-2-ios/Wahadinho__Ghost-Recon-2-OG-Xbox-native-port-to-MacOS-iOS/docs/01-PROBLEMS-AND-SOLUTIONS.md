
---

## Issue 5: Unresponsive Dear ImGui OTP Port Options Menu on Touch

### Symptom
- Tapping `OPT` opened the Dear ImGui Port Options overlay (`port_menu.cpp`), but tapping checkboxes, sliders, or resolution dropdowns inside the menu had no effect.

### Root Cause
1. `PassthroughContainer` (`ios_virtual_pad.mm`) intercepted screen touches for the floating thumbsticks even while `pmenu_is_open()` was active.
2. SDL2 on iOS emits `SDL_FINGERDOWN` / `SDL_FINGERMOTION` / `SDL_FINGERUP` events, whereas `pmenu_event()` in `vk_window.c` expected desktop mouse events (`SDL_MOUSEMOTION`, `SDL_MOUSEBUTTONDOWN`, `SDL_MOUSEBUTTONUP`).

### Exact Solution
- Updated `PassthroughContainer`'s `hitTest:withEvent:` in `ios_virtual_pad.mm` to return `nil` for all non-`UIButton` touches whenever `pmenu_is_open()` returns `1`.
- Added a touch-to-mouse translator in `src/port/vk_window.c` inside the `SDL_PollEvent` loop when `pmenu_is_open()` is true, scaling normalized `ev.tfinger.x/y` coordinates by `SDL_GetWindowSize` and dispatching synthetic `SDL_MOUSEMOTION` and `SDL_MOUSEBUTTONDOWN`/`SDL_MOUSEBUTTONUP` events to `pmenu_event()`.

---

## Issue 6: Missing `LS` (Left Stick Click) & `RS` (Right Stick Click) Virtual Buttons

### Symptom
- Players could not crouch/prone (`LS` — `0x0040`) or toggle binoculars/zoom (`RS` — `0x0080`) using on-screen touch controls.

### Exact Solution
- Added two `LiquidGlassButton` controls (`ctrlId:@"bl3"` with `title:@"LS"`, `buttonMask = 0x0040`, and `ctrlId:@"br3"` with `title:@"RS"`, `buttonMask = 0x0080`) in `LiquidGlassGamepad/ios_virtual_pad.mm`, complete with full Edit Mode drag-and-scale persistence.

---

## Issue 7: Static Initializer & Objective-C Selector Crashes on Early iOS Launch

### Symptom
- Early iOS builds crashed before reaching `main()` or threw `NSInvalidArgumentException: unrecognized selector sent to instance` inside `UIWindow`.

### Root Cause
- Global C++ static initializers and missing `UIWindow` category selectors (`_setRotatableViewOrientation:...` / `setNeedsUpdateOfSupportedInterfaceOrientations` on older SDK paths) collided with iOS `dyld` startup.

### Exact Solution
- Guarded early startup in `gr2_paths.c` and ensured all UIKit window and `CAMetalLayer` operations execute safely on the main thread via `dispatch_sync` / main-thread checks in `ios_virtual_pad.mm`.

---

## Issue 8: iOS App Bundle Identity & Game Categorization

### Symptom
- Sideloading tools and iOS system services needed a dedicated reverse-DNS bundle identifier and explicit Games category metadata.

### Exact Solution
- Configured `scripts/build_ios_ipa.sh` to generate `Info.plist` with `<key>CFBundleIdentifier</key><string>://vrkutak.com.gr2</string>` and `<key>LSApplicationCategoryType</key><string>public.app-category.games</string>`.

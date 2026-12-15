# TheftPad status

The state a later session resumes from. Keep it short and current.

## Upstream

- reG2 `049db766aeafe257fe32656629dbeb3da4c54a9e` (main, 2026-12-01), checked out
  by `scripts/bootstrap-dependencies.sh` into `build/upstream/reG2` on a local
  `theftpad` branch with `patches/reG2/*.patch` applied.
- Change reG2 in that checkout, commit on `theftpad`, then
  `scripts/export-patches.sh`.

## Build

| Step | Command | State |
|---|---|---|
| Upstream and sources | `scripts/bootstrap-dependencies.sh` | works |
| iOS libraries | `scripts/ios-build-deps.sh [device\|simulator]` | both built |
| Engine | `scripts/ios-build-engine.sh [device\|simulator]` | both built |
| App | `scripts/ios-build-app.sh [device\|simulator] [Debug\|Release]` | Simulator Debug, device Release (unsigned), device Debug (signed with local development team) |
| IPA | `scripts/package-ios.sh` | `dist/TheftPad-0.1.0-unsigned.ipa`, audit passes |
| Simulator UI tests | `scripts/ios-uitest.sh [test] [simulator]` | `testFirstLaunchScreen`, `testImportFromTheftPadFolder` (iPhone, empty app), `testMenusAndSettings` (iPad, seeded), `testTouchControlsPlayTheGame` (iPhone, seeded) pass |
| Clean build | fresh clone, the commands above | passes, audited IPA |
| macOS reference | reG2's `port/packaging/deps.sh macos` and `build.sh macos` | built universal `reg2.app`, arm64 slice played |

## Verified

| What | Where | Evidence |
|---|---|---|
| Steam folder import, Downtown at 2732×2048 in landscape, touch movement, action buttons and ••• pause/resume | Physical 12.9-inch iPad Pro M2, iPadOS 27.2.1 | Device log, XCUITest and local frame inspection in [Testing](TESTING.md) |
| reG2 builds and plays natively on arm64 macOS: intro, CHOOSE YOUR STYLE, start menu, Downtown gameplay, HUD, audio to file | MacBook Air M2, macOS 27.2 | headless run with `GTA2_INPUT`, frame captures |
| Engine loads in the app, enters the game folder, finds complete data (22/22 music) | iPad Pro 13-inch (M5) Simulator, iOS 27.2 | `TheftPad.log` |
| OpenGL ES 3.0 on SDL's view framebuffer, frames on screen | Simulator | `GTA2GL_CAPTURE` read-back, XCUITest screenshots |
| Intro movie with sound (CoreAudio) | Simulator | log, screenshots |
| First-launch import screen, iPhone landscape layout | iPhone 17 Pro Simulator, iOS 26.5 | `testFirstLaunchScreen` |
| Import from Files › TheftPad › Import through reG2's installer, then the engine starts | iPhone 17 Pro Simulator | `testImportFromTheftPadFolder`, log |
| Three-dot menu and Touch Control Settings panel over the running game | Simulator, landscape | `testMenusAndSettings` |
| OK presses alone start a new game and reach Downtown's first frame | iPad Simulator | log |
| Touch only: into Downtown, walk, fire, jump, weapons, pause from the menu, resume | iPhone Simulator | `testTouchControlsPlayTheGame` |
| All three districts load and play | iPhone Simulator | `sim-play-city.sh`, log, screenshots |
| Driving by touch, context controls switching | iPhone Simulator | `testDrivingByTouch` |
| Save (AUTOSAVE's SAVE AND QUIT) and load after relaunch, by touch | iPhone Simulator | `testSaveAndQuitByTouch`, `testLoadSavedGameByTouch` |
| Native resolution (window pixels), HUD inside the safe area | iPhone Simulator | log, screenshot |
| Background and return: drawing stops, process survives, game paused | iPhone Simulator | log |

## Not yet verified

Import through the document picker; a mission
completed and failed, respect and wanted levels (an attempt with the
get_all_weapons debug setting gave no weapon); church saves; sound heard on a
device (the radio's station streams switch with the car, by `lsof`); physical
controllers; simultaneous touches; performance (the Simulator renders OpenGL
ES in software, a few frames a second).

## Known defects and limits

- reG2's `deps.sh macos` ends with `lipo -verify_arch` taking two files, which
  this Xcode's `lipo` rejects (upstream, harmless: the libraries are built).
- OpenAL Soft (3D SOUND) loads on iOS; its sound is unheard on a device so far.
- Reimporting or removing data from the three-dot menu closes the app (the engine
  is loaded once from the game folder).
- Build 25 passed the floating-stick gameplay walkthrough on the M2 iPad Pro. Physical TV output and Xbox
  play remain on the hands-on checklist.

## Decisions

- **Engine:** reG2 over gta2_re directly: it is gta2_re plus a complete SDL3 and
  OpenGL ES 3.0 port with 64-bit support checked step for step against i686.
- **Renderer:** reG2's OpenGL ES 3.0 renderer on SDL's EAGL view (no Metal
  rewrite). Two patches make it present on iOS: the view's framebuffer instead
  of 0, and its renderbuffer bound before the swap.
- **Loading:** `reg2.framework` is loaded with `dlopen` after the import, so
  reG2's start-up (game folder, then the game's global constructors that read
  settings) runs unchanged with `GTA2_DIR` set.
- **Touch foundation:** SunPad's `SunPadGameOverlay` (also vendored by KartPad
  and BallPad): two sticks, buttons, the analog pressure trigger, layout
  editing, opacity and size, controller auto-hide and the three-dot `UIMenu`.
  GTA2's twin-stick on foot and analog driving map onto it directly.
  ETPad's GoldenPad overlay was the other candidate (SDL engine like reG2) but
  is smaller and Swift-only.
- **Input path:** the overlay drives an SDL virtual gamepad, which reG2 opens like
  a controller: no engine input changes, and twin stick, analog throttle,
  menus and rebinding work as they do with a pad.
- **Overlay placement:** inside SDL's root view controller's view (re-parented
  when SDL swaps in its GL view); outside a view controller UIKit does not
  present the button's menu.
- **Short presses:** a touch press reaches reG2 for at least 100 ms, since reG2
  reads pads once per step.
- **HUD on iPhone:** reG2's SAFE AREA margin is at least the screen's safe-area
  inset (patch 0002).
- **Resolution:** the game resolution is the window's pixel size, as reG2's web
  build does (patch 0003); SDL's iOS display modes are in points.
- **Background:** SDL 3.4 sends lifecycle events only to event watchers, so a
  watch sets a flag and reG2's message loop waits on it (patch 0003).
- **Screenshots:** the repository keeps only TheftPad's own interface, icon and
  README backdrop; game frames from test runs stay in ignored `build/uitest`.

## Next objective

## Interface review (docs/TOUCH-AND-MENU-GOAL-LOOP.md)

Compared with MeleePad's `MeleePadGameOverlay.mm` and SunPad's overlay, 1 Dec 2026.

| Item | MeleePad / SunPad | TheftPad now | Deliberate difference |
|---|---|---|---|
| Menu button | `UIButtonConfiguration`, capsule, dark 0.72 fill, 1 pt light stroke, bold `ellipsis`, fixed configuration | Same | — |
| Menu | Titled `MeleePad · <version>`, grouped submenus with SF Symbols | `TheftPad · <version>`: Resume Game, Controls, Game Data & Saves, Help & About | No Display, cheats or online groups: reG2's own OPTIONS menu holds GTA2's display, sound and game settings |
| Buttons | Round discs, family palette, 2 pt border, 0.92 pressed scale | MeleePad's slots, sizes, colours and default positions (A/B/X/Y, L/R/START pills, sticks), with SF Symbols instead of letters | GTA2 has no lettered buttons, so symbols name the actions. On iPhone, L and START move from the top left (GTA2's respect bars) to above the move stick. MeleePad's Z slot is unused on foot; in a vehicle the brake and accelerator sit at the bottom right |
| Move stick | Floating by default | Floating by default, switchable | — |
| Second stick | C-stick always shown | Aim stick hidden unless TWIN STICK or Aim Stick is on | GTA2's CLASSIC controls never use it |
| Pressure trigger | Analog R slider | Accelerator slider, only while driving | — |
| Settings panel | Header, close, rows, Move controls, Reset | Same rows for TheftPad's settings, beside the menu button | Render and C-stick rows removed; floating stick, aim stick, driving-only and left-handed rows added |
| Layout editor | Drag, tap to resize, Done | Same, all controls shown while editing, left-handed mirror | — |
| Haptics | Detent on the pressure trigger | Detent, and a light tap on every press | — |

The owner's hands-on iPad test (`docs/TESTING.md`, iPad checklist).
- **Pausing:** pause and resume hold Start until reG2's pause state changes
  (`setGamePaused:`), so the press lands at any frame rate.

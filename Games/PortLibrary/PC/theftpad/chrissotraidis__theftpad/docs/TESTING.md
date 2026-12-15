# Testing

Last updated: 2026-12-09

## Principles

- A build, a launch or a menu screenshot is not gameplay.
- Record the target, OS, build, revision, commands and evidence of each check.
- Simulator results prove function. Only a device says anything about speed.

## Game under test

Grand Theft Auto 2, Steam release (app 12180), the author's copy in the
ignored `ref/` folder: 24 of 24 essential files, 22 of 22 music tracks,
intro movie, English and Spanish (`scripts/prepare-game-data.sh`).

## macOS reference (2026-12-01)

MacBook Air (M2, 24 GB), macOS 27.2.1, Xcode 27.2. reG2 `049db766` built
universal with its own `deps.sh`/`build.sh macos`; the arm64 slice run with
`arch -arm64`, `GTA2_DIR` at a copy of the data, SDL's disk audio driver and
`GTA2_INPUT=100:Return,…`.

| Check | Result |
|---|---|
| Universal `reg2.app` builds (arm64 + x86_64) | Pass |
| OpenGL 4.1 (Metal) context | Pass |
| Intro movie, CHOOSE YOUR STYLE, start menu | Pass (frame captures) |
| Downtown (wil) loads, HUD and pedestrians draw | Pass (frames 1000 and 1400) |
| Audio written (18 MB F32 stereo in 1500 steps) | Pass |

## iOS Simulator (2026-12-01)

Debug Simulator builds of revision `8bc869e` and later; arm64 Simulator,
OpenGL ES 3.0 "Apple Software Renderer".

| Check | Device | Result | Evidence |
|---|---|---|---|
| App installs and launches | iPad Pro 13-inch (M5), iOS 27.2 | Pass | `simctl launch` |
| First-launch import screen, landscape layout, empty Import folder message | iPhone 17 Pro, iOS 26.5 | Pass | `testFirstLaunchScreen` |
| Engine loads with `dlopen` after the data is present, enters `GTA2_DIR`, finds complete data | iPad | Pass | `TheftPad.log` |
| OpenGL ES 3.0 on SDL's view framebuffer and renderbuffer, frames on screen | iPad | Pass | XCUITest screenshots, `GTA2GL_CAPTURE` |
| Intro movie with CoreAudio sound | iPad | Pass | log, screenshots |
| Touch overlay attaches, frontend labels (OK, BACK) | iPad | Pass | screenshots, accessibility tree |
| Three-dot menu opens over the running game | iPad | Pass | `testMenusAndSettings` |
| Touch Control Settings panel | iPad | Pass | `testMenusAndSettings` |
| OK presses alone: intro → start menu → new game → Downtown's first frame | iPad | Pass | log: "Retry: a new game", "First game frame presented" |
| Game resolution is the screen's pixels (2622×1206 on iPhone 17 Pro), edge to edge; HUD inside the safe area | iPhone 17 Pro, iOS 26.5 | Pass | log "Vid_SetMode 9: 2622x1206", screenshot |
| Background (Settings opened) and return: no drawing while away, same process, pause menu open on return | iPhone 17 Pro | Pass | log "iOS: in the background", "iOS: in the foreground" |
| Import from Files › TheftPad › Import, then the game starts | iPhone 17 Pro | Pass | `testImportFromTheftPadFolder` |
| In-game touch (walk, fire, weapons) | iPad | Not measurable | each accessibility snapshot takes ~50 s at software-rendered frame rates |
| Touch only, start to finish: OK through the intro and start menu into Downtown, the movement stick walks the player into the next block, FIRE, JUMP, WPN ▶, the three-dot menu pauses the game (reG2's pause menu behind it), Resume Game closes it | iPhone 17 Pro, iOS 26.5 | Pass | `testTouchControlsPlayTheGame` screenshots |
| 3D SOUND loads OpenAL Soft | iPhone 17 Pro | Pass | log "3D sound: OpenAL Soft" |
| Three-dot menu actions: About (version, reG2 revision, data summary), Back Up Saves to Files (dated folder in Files › TheftPad › Save Backups), Share Diagnostic Log (share sheet) | iPhone 17 Pro | Pass | `testMenuActions` |
| Residential (ste) and Industrial (bil) load and play, with their arrival messages | iPhone 17 Pro | Pass | `scripts/sim-play-city.sh ste\|bil`, log "First game frame presented", screenshots |
| Driving by touch: ENTER into a parked car, EXIT/H-BRAKE/GAS/BRAKE take over, full GAS drives several blocks, steering, BRAKE, H-BRAKE, EXIT back on foot with the driving controls hidden | iPhone 17 Pro | Pass | `testDrivingByTouch` |
| Saving by touch: PAUSE, QUIT GAME tapped on the screen (menu items take taps), SAVE AND QUIT with AUTOSAVE on | iPhone 17 Pro | Pass | `testSaveAndQuitByTouch`, `player/plyslot0_auto_downtown.svg`, log "Autosave: save and quit" |
| Loading by touch after a relaunch: PLAY, LOAD GAME, the Downtown autosave, back in the city | iPhone 17 Pro | Pass | `testLoadSavedGameByTouch` |
| Music and radio: on foot in Residential the game streams `GTAudio/12.wav`; in the car it switches to the station `GTAudio/3.wav`, and back on foot to `12.wav` | iPhone 17 Pro | Pass (files opened; not listened to) | `lsof` on the app process during `testDrivingByTouch` |

## Device builds (2026-12-01)

| Check | Result |
|---|---|
| `reg2.framework`, `SDL3.framework` for arm64 iOS 16 | Pass (`vtool`) |
| Unsigned Release app → `dist/TheftPad-0.1.0-unsigned.ipa`, audit | Pass |
| Development-signed Debug app (local development team, wildcard profile), `codesign --verify --deep --strict` | Pass |
| Clean clone → `bootstrap-dependencies.sh`, `ios-build-deps.sh all`, `ios-build-engine.sh device`, `ios-build-app.sh device Release`, `package-ios.sh` | Pass (audited IPA; not byte-identical to another build) |
| Install and play on the iPad Pro 12.9-inch (M2) | Not run: no device connected |

On 3 December 2026 at `f310b9a`:

| Check | Result |
|---|---|
| Fresh clone from GitHub → `bootstrap-dependencies.sh`, `ios-build-deps.sh all`, `ios-build-engine.sh device`, `ios-build-app.sh device Release` | Pass |
| `dist/TheftPad-0.1.0-unsigned.ipa` rebuilt, `audit-ios-package.sh` | Pass, SHA-256 `5862c40f5f2cce9504310518f81e0efc9808084fb9bc3b0598977b1f45896144` |
| Whole UI suite (`scripts/ios-uitest-suite.sh`), iPhone 17 Pro Simulator, iOS 26.5 | 13 of 13 pass |
| Install and play on an iPad | Not run: no device connected |

## Physical iPad and landscape repair (3–4 December 2026)

12.9-inch iPad Pro (6th generation, M2), iPadOS 27.2.1 (24B156).
The Steam copy in `ref/` supplied all 24 essential files and 22 music tracks.

| Build and scenario | Result |
|---|---|
| 0.1.0 (21), first install and `testImportFromTheftPadFolder` | Passed on the iPad. The import completed and reG2 presented its frontend on the Apple M2 GPU with CoreAudio initialized. |
| 0.1.0 (22), start Downtown in landscape | Reproduced the cropped frame. The engine selected 2048×2732 for a 2732×2048 display. Jump was below the visible window. |
| 0.1.0 (23), revision `0fd938f`, same iPad and same gameplay test | The engine selected 2732×2048. The captured city fills the frame, the action buttons fit and ••• is at the upper right. `testTouchControlsPlayTheGame` passed through movement, fire, jump, weapon cycling, menu and resume. |
| Build 23 with a local input probe on the same iPad | Apple's virtual extended controller hid the move stick, SDL read its A press, and ••• passed hit testing. Disconnect restored the stick. Both touch triggers reported 0, 16383 and 32767 at release, half and full pressure. The regular signed build was reinstalled and launched afterward. |
| iPad Air 11-inch (M4) Simulator, iPadOS 27.0, ••• and touch controls after rotation | `testIPadWindowRotationKeepsControlsAndMenu` passed in portrait and landscape. The physical iPad returned to landscape immediately during the separate forced-portrait attempt. |
| Simulator TVOut | The same game process survived cycling the virtual 720×480 output off and on. The secondary framebuffer was black with the game on the iPad screen. Moving gameplay to a physical display, its picture, and cable reconnection remain unverified. |
| 0.1.0 (25), revision `6f69343`, on the same M2 iPad | Installed in place. The touch walkthrough passed with a drag starting 38% across and 72% down the screen, followed by fire, jump, weapon cycling, ••• and resume. The iPad Air 11-inch Simulator also passed this walkthrough. |
| PadMint main `2462aee`, private checkout at `6f69343` | Apple Python 3.9.6, a fresh PadMint home and existing engine build files produced a personal IPA that passed the package audit. The public player check stopped at the missing catalog entry. |
| iPad Air 11-inch (M4) Simulator, iPadOS 27.0, floating move stick | `TPFloatingStickTests` reproduced the missed pickup outside the old stick frame. The revised overlay passed pickup at the thumb, half travel, full travel, relayout while held, release, cancellation, mirrored and fixed modes, and pause-menu pass-through. |
| Clean PadMint player rehearsal, TheftPad `6028af1`, PadMint `2462aee` | Passed on Apple Silicon with Apple's Python 3.9.6. PadMint's player check used a fresh source clone and empty PadMint home. Its only staged change was the proposed catalog entry. Dependencies, engine, app and package built from scratch without `ref/`, and the IPA passed the package audit. PadMint read the versioned recipe through its checksum verifier and its catalog audit found zero problems using local release assets and README. The live catalog preflight still reports that TheftPad is absent. |
| Private PadMint checkout build, Apple Python 3.9.6 | PadMint main `f9d222d` built and audited a personal iOS package from the repository recipe. The release player check stopped at the catalog preflight because TheftPad has no public catalog entry. |

The XCTest results and gameplay frames remain in the ignored `build/uitest/`
directory. Physical Xbox buttons, sticks and triggers, HDMI, sound quality,
two-thumb driving and sustained frame rate still need hands-on testing.

## Remaining acceptance checks

### Interface (2026-12-01)

| Check | Devices | Result | Evidence |
|---|---|---|---|
| Three-dot menu: MeleePad's button, titled root, Controls / Game Data & Saves / Help & About, Aim Stick toggling the stick | iPhone 17 Pro | Pass | `testThreeDotMenuStructure` |
| Every control at once (layout editor), right- and left-handed: ≥ 44 pt, inside the window, clear of reG2's HUD, no overlaps | iPad Pro 13-inch, iPhone 17 Pro, iPhone 17e | Pass | `testAllControlsLayout` |
| On-foot and driving layouts in Residential, aim stick and pedals hidden on foot | iPhone 17 Pro, iPhone 17e | Pass | `testInterfaceLayout` |
| Settings panel, layout editor, select and resize, left-handed mirror | iPhone 17 Pro | Pass | `testLayoutEditorAndLeftHanded` |
| Whole suite (`scripts/ios-uitest-suite.sh`) | iPhone 17 Pro | see `build/uitest/suite-*.txt` | |

Suite run of 1 Dec 2026 at `83e9b78`, iPhone 17 Pro: 11 of 12 passed;
`testLayoutEditorAndLeftHanded` failed on a swallowed tap in the test, was
fixed (press and wait for the editor) and passed alone afterwards.

Suite runs of 1 Dec 2026 at `6045afd` (13 tests, `testTwinStickShowsAimStick`
added: reG2's TWIN STICK shows the aim stick):

| Simulator | Result |
|---|---|
| iPhone 17e (small iPhone) | 13 of 13 pass |
| iPad Pro 13-inch | 11 of 13; `testThreeDotMenuStructure` and `testLayoutEditorAndLeftHanded` lost taps to the software renderer's slow frames at iPad resolution. With retries in the tests (`choose`, a longer press on the switch) both pass alone |
| iPhone 17 Pro | 13 of 13 pass at `9a90d3a` |

The README's pictures in `docs/readme/` come from `testReadmeImages` through
`scripts/readme-images.sh docs/readme/city-backdrop.jpg <simulator>` on the
iPad Pro 13-inch and iPhone 17 Pro Simulators. TheftPad draws
`city-backdrop.jpg`, original artwork, over the game for that run, so they
show its controls and menus without any GTA2 frame.

Screenshots are in `build/uitest/<test>-<time>/` (ignored: they show game
frames). The `testInterfaceLayout` run on the iPad Pro 13-inch Simulator times
out in a city: its software renderer is too slow at that resolution for
accessibility queries, so the iPad's in-city layout is covered by
`testAllControlsLayout` (every control placed, from the start menu).

### Display patch and private release checks (5 December 2026)

- **Build 29, revision `5cdf657`.** The 12.9-inch M2 iPad Pro on iPadOS
  27.2.1 received the signed build in place. Launching with scripted input
  reached a first city frame at 2732×2048 on the integrated display. The
  app was then relaunched normally. Two physical UI test attempts timed out
  enabling Xcode automation before the walkthrough started.
- **iPad Air 11-inch Simulator, iPadOS 27.0.** In Residential, the engine
  logged 1640×2360 after rotation to portrait, then 2360×1640 in landscape.
  `testIPadWindowRotationKeepsControlsAndMenu` and
  `testTouchControlsPlayTheGame` both passed.
- **PadMint `7618cb2`.** Its player check with the local catalog candidate
  built revision `5cdf657` in a fresh clone and empty PadMint home using
  Apple Python 3.9. The IPA passed its package audit. The staged versioned
  recipe passed checksum verification and the local catalog audit. The stock
  public catalog still has no TheftPad entry.

### Public v0.1.0 recipe release checks (9 December 2026)

- **Pre-tag PadMint player check, revision `ba9cc33`.** Built from a fresh clone
  and empty PadMint home using Apple Python 3.9.6 against PadMint `origin/main`
  with `packaging/padmint/theftpad.json` staged in `catalog/`. Dependencies,
  engine (`reg2.framework`), app (`TheftPad.app`) and package completed in
  114.5 s and passed `scripts/audit-ios-package.sh`.
- **Release asset audits.** `TheftPad-v0.1.0-padmint.json` and `SHA256SUMS`
  passed `python3 -m padmint audit` and the release gate (`address-named
  functions: 0`). PadMint's catalog unit tests (42 tests) passed with
  `theftpad.json`.
- **Commit credits CI.** Passed on `main` (`ba9cc33`).

### iPad hands-on checklist

For the owner, on the iPad Pro 12.9-inch (M2), with the signed build:

1. Install: `xcrun devicectl device install app --device <udid> build/ios-app/device/DerivedData/Build/Products/Debug-iphoneos/TheftPad.app`.
2. Import: **Choose GTA2 Folder or File…** with the Steam folder (or a `.zip`), or
   `./scripts/prepare-game-data.sh "ref/Grand Theft Auto 2" --device <udid>` and
   **Import from TheftPad Folder**.
3. Three-dot menu: opens over the game and pauses it; Resume Game; each submenu.
4. On foot: floating move stick, fire, jump, weapons, horn, enter a car.
5. Driving: accelerator slider pressure, brake and reverse, handbrake, steering
   while holding the accelerator (two thumbs), exit.
6. Aim stick: ••• › Controls › Aim Stick, and TWIN STICK in the game's OPTIONS ›
   CONTROLS.
7. Touch Control Settings: opacity, size, Move controls, left-handed, reset.
8. Saves: SAVE AND QUIT, relaunch, LOAD GAME; a church save.
9. Connect an Xbox controller, check that only ••• remains, drive with the sticks and triggers, then disconnect and resume by touch.
10. Home screen and back, Control Center, a 20-minute session for speed and heat.

On the iPad Pro 12.9-inch (M2), then an iPhone:

1. Import from Files (folder, `.zip`) and from the Import folder.
2. Intro, CHOOSE YOUR STYLE, start menu by touch and by tapping menu items.
3. Each city: Downtown, Residential, Industrial.
4. On foot: walk, run, jump, fire, cycle weapons, TWIN STICK and CLASSIC.
5. Driving: enter, GAS pressure, BRAKE and reverse, H-BRAKE, steering, exit,
   horn, radio stations.
6. A job: phone, completion and failure; respect; wanted levels.
7. Church save, quit, relaunch, load; AUTOSAVE.
8. Pause from the menu, Control Center, the app switcher, background and
   return; relaunch.
9. A Bluetooth controller: connect and disconnect mid-game, overlay hiding.
10. Frame rate and temperature over a 20-minute session.

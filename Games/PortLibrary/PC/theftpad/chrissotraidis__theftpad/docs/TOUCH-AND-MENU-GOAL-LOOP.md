# TheftPad touch, menu and README goal loop

Operating loop for finishing TheftPad's interface before the owner's iPad test.
Written 1 Dec 2026, after the owner's review of the first build: the touch
controls and the three-dot menu do not look or behave like the family of ports
they should belong to, and the README is hard to navigate. The engine,
import, saves, lifecycle and packaging work stays as it is unless a goal
below needs it changed.

The reference implementations are the owner's own apps:

- **MeleePad** (`chrissotraidis/meleepad`, `apple/ios/MeleePadGameOverlay.mm`):
  the current three-dot menu button (`UIButtonConfiguration`, capsule,
  dark translucent background with a thin light stroke, white bold
  `ellipsis` symbol, `automaticallyUpdatesConfiguration = NO` so the
  selected state never turns rectangular), the menu titled
  `MeleePad · <version>` and grouped into submenus with SF Symbols
  (Controls, Display, Game Data & Saves, Help & About), and compact
  round controller buttons with one or two characters each.
- **SunPad** (`apple/ios/SunPadGameOverlay.mm`): the sticks, the pressure
  trigger, the settings panel and the layout editor TheftPad already adapts.

Clone or update both under `/tmp` (never modify them) and read the code before
changing TheftPad's.

## The goal stack

Work the lowest unmet goal. A goal is met only when its evidence is recorded in
`docs/TESTING.md` (dated, with the commands and the screenshots' locations).
A regression reopens the goal it breaks.

- **T0. References read.** MeleePad's and SunPad's overlay, menu, settings panel
  and README are read; the differences from TheftPad are listed in
  `docs/STATUS.md` under "Interface review", item by item.
- **T1. Three-dot menu matches MeleePad.** The button is MeleePad's
  configuration exactly (size, capsule, colours, stroke, symbol weight,
  inset from the safe area's top right). The menu is titled
  `TheftPad · <version>` and grouped like MeleePad's, holding only what
  applies to GTA2: Resume Game (in a game), Controls (Touch Controls…,
  Aim Stick on or off, Left-Handed Layout, Hide Touch Controls With a
  Controller), Game Data & Saves (Import or Reimport, Import from TheftPad
  Folder, Back Up Saves to Files, Remove Stored Game Data), Help & About
  (Share Diagnostic Log…, About TheftPad). Every item and submenu has an SF
  Symbol. No item duplicates a reG2 in-game option. Opening it pauses a game
  in progress; Resume resumes it.
- **T2. Touch controls look like the family.** Buttons are round discs (pills
  only for the weapon shoulders and the GAS slider), in the MeleePad/SunPad
  palette, with the same border, pressed scale and opacity handling. **No
  words inside the controls.** Each action shows an SF Symbol (fire, jump,
  enter or exit a vehicle, horn, previous and next weapon, pause, brake,
  accelerator) chosen so the action reads at a glance; VoiceOver labels keep
  the words. A light haptic confirms a press. Labels that change with the
  context (H-BRAKE, EXIT) change their symbol instead.
- **T3. The aiming stick is off by default.** GTA2's CLASSIC controls (reG2's
  default) never use it. It appears only when the player turns on reG2's
  TWIN STICK controls or the Aim Stick option in the three-dot menu, and in a
  vehicle with a roof gun when twin stick is on. reG2 reports twin stick to
  the app through `reg2_GameState` (a reG2 patch if needed). Hidden, it takes
  no touches and leaves its space to the buttons.
- **T4. Layout fits both device classes.** Separate default layouts for iPhone
  and iPad, thumb-reachable arcs around each stick, every control at least
  44 pt, nothing over reG2's HUD (respect bars top left, money, multiplier and
  lives top right, arrows and text in the centre) or the safe area, no two
  controls overlapping. On foot, driving and menu layouts each read clearly.
  A UI test asserts the frames: inside the safe area, no overlaps, clear of
  the HUD rectangles reG2 draws at that screen size.
- **T5. Settings panel and layout editor match.** The Touch Controls panel
  matches SunPad/MeleePad's panel (header, close button, rows, reset), holds
  only TheftPad's settings, and the layout editor's drag, resize, reset and
  left-handed mirror work for every control including the hidden aim stick.
- **T6. Virtual acceptance.** On the iPad Pro 13-inch and iPhone 17 Pro
  Simulators, plus one small iPhone (iPhone SE class): the whole UI test
  suite passes (first launch, import, menus, menu actions, touch play, driving,
  save and load), plus new tests for T1–T5. Screenshots of every state
  (start menu, on foot, driving, three-dot menu and each submenu, Touch
  Controls panel, layout editor, left-handed) are reviewed side by side with
  MeleePad's equivalents, and every difference is either fixed or written
  down as deliberate in `docs/STATUS.md`.
- **T7. README reorganised.** The README follows MeleePad's order and tone:
  title and one-line summary, icon, short badges, a hero image, Get TheftPad
  (build and install), First launch, Touch controls (with an image of the
  layout captured from TheftPad without game artwork, such as the layout
  editor over the launch background), Current status, a short FAQ pointer,
  Build and contribute, Credits, Legal. Long answers move to `docs/FAQ.md`,
  grouped by topic (game data, install and signing, controls, saves,
  compatibility, legal). No section repeats another; every claim matches the
  testing ledger.
- **T8. Handoff build.** A development-signed device build (local development
  team) and the audited unsigned IPA are rebuilt from the final
  commit, `main` is pushed to the GitHub repository, and
  `docs/TESTING.md` holds a short hands-on checklist for the owner's iPad:
  install, import, the three-dot menu, the touch layout on foot and driving,
  the aim stick toggle, saves, a controller, background and return.

## The loop

1. Read `docs/STATUS.md` and this file; pick the lowest unmet goal.
2. Read the reference code for that goal.
3. Change one coherent thing.
4. Build for the Simulator (`scripts/ios-build-app.sh simulator Debug`), install,
   seed data (`scripts/sim-seed-game-data.sh`, `scripts/sim-play-city.sh`).
5. Run the relevant UI tests (`scripts/ios-uitest.sh <test> <simulator>`) and look
   at every screenshot. A passing test with a bad-looking screenshot is a
   failure.
6. Fix, rebuild, retest. Commit when the goal's evidence holds. Update
   `docs/STATUS.md` and `docs/TESTING.md`.
7. Go to step 1.

## Rules

- Game frames from tests stay in the ignored `build/` folder; images committed
  to the repository show TheftPad's own interface without game artwork.
- No proprietary GTA2 file enters the repository or a build.
- Keep compiled IPAs personal and unpublished. Push only `main`.
- Simulator results prove layout and function. Feel, speed and simultaneous
  touches are the owner's iPad test (T8 checklist).
- The goal is done when T0–T8 hold. Then stop and hand over for the iPad test.

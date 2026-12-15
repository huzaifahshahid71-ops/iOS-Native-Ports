# The second screen's Start menu

The second screen (Android with a second built-in display, such as the AYN
Thor; on the desktop only for tests) shows the game's own pause menu, drawn by
the game's own code, live and navigable while the game plays on the main
screen.

## How it works

One frame of the second screen's menu runs once per game frame, after the
game's frame is out and the next one has begun (`VIWaitForRetrace`, end, in
`port/src/aurora/vi_aurora.c` -> `portCompanionMenuFrame`,
`port/src/aurora/companion_menu_aurora.c`), when:

- a presenter shows the second screen (`portCompanionShowing`), the
  readback works, and `$TTYD_COMPANION_MENU` isn't `0`;
- the game is in the field (`SEQ_GAME`, no map change), Mario himself
  (`characterId 0`), and the game's own Start menu is closed (its
  `wp->menuState == 0`) and has been for 2 frames. Otherwise the second
  screen keeps its last picture.

The frame (`enter` / `leave`) leaves the game exactly as it found it:

| What | How |
|---|---|
| The game's data and bss | the save states' sections (`portSnapSection`, about 1.3 MB + 0.5 MB) copied before, put back after |
| The Start menu's own statics (`src/window/win_*.c`) | in a block of their own (`port/include/port/companion_section.h`, `PORT_SECTION_MENU`): swapped for the second screen's copy (which starts as the image's data, copied by a constructor before `main`) |
| What the decoders know (`anim_pc.c`, `tpl_pc.c`, `gx_arrays_pc.c`, `PORT_SECTION_KEEP`) | kept through the copy back: the second screen's own files stay decoded and known (`PORT_GX_BLOB_REGISTRY` raised to 128 for room) |
| Allocations (`__memAlloc`, `_mapAlloc`, `smartAlloc` and frees) | host memory (`port/src/common/companion_menu_pc.c`), type 3 smart blocks let go at the end of its frame |
| Files (`fileAlloc`, `fileAsync`, `fileFree`) | read at once from the disc with Aurora's `DVDOpen`/`DVDReadPrio` (not the game's DVD manager), decoded, kept for the run |
| Effects (`effEntry`, `effDelete`; the Journal's Crystal Stars) | entries of its own, never in `effMain`; the menu draws them itself |
| Animation poses (Mario, the partners) | an `AnimationWork` of its own (`portAnimWorkInit`, `portAnimSwapWork`, `animdrv.c`) |
| Window manager (the item target windows) | a `WinMgrWork` of its own (`winmgr.c`), run by `winMgrMain` in its frame |
| The draw list | its own `pDispWork`/`pSortWork` (put back with the bss) |
| `winGetPtr()` | its own `WindowWork` (`portWinSetPtr`, in its copy of the statics) |
| Sound | `pmario_sound.c`: SFX/BGM/ENV on and off, flags, do nothing |
| The pad (`keyGet*`) | `system.c`: its own input |
| The mouse (`portMenuPoint`) | its own taps (`menu_tap_pc.c`) |
| Random numbers | `portRandState` saved and put back |
| The audio thread | held (`salPcLock`) through the frame |
| Writes the audit found in the heaps | the pouch (its getters cache the boots' and hammer's levels, which battles read) and the message windows' `wakuTexObj` (GXLoadTexObj notes the texture map): copied before, put back after (`keep`) |

`$TTYD_COMPANION_AUDIT=1` (Windows, `interp_audit.c`): the game's heaps are
read-only during each of its frames (each writing instruction listed with two
callers) and the executable's writable sections compared before and after
(changed globals listed). Expected entries: Aurora's own state, this
feature's own statics, the decoders' (`sLive*`, `sBlobs`, `sRanges`), and
`keptBack`'s memmove (putting the kept heap objects back).

What the menu would change is left out or becomes a tap of the second
screen (`port/include/port/companion.h`), which the game acts on as input:

- an item chosen for Mario or a partner: `PORT_COMPANION_TAP_ITEM_ON` (slot,
  partner id), used by `portCompanionFieldItem` at the point the Start menu
  could open (win_main.c): Mario and the partner out as the existing tap; any
  other partner at once, as the item list does (`companionItemOn`). In its
  frame, `win_item.c` state 300 always closes on a target (the second
  screen then sends the tap when `winRootMain` returns -3).
- a partner switch: `PORT_COMPANION_TAP_PARTNER` when it returns -2 with a
  switch asked.
- a badge worn or taken off: `PORT_COMPANION_TAP_BADGE` (its place in the
  badge list, the whole byte), from A in either badge list (`win_badge.c`;
  the equipped list's mark changes at once); `portCompanionFieldBadge`
  wears it or takes it off as the list does (BP checked), at the same point
  as the item.
- a sort: `pouchSortItem` in its frame also sends `PORT_COMPANION_TAP_SORT`
  (the mode), and the game sorts the same way; the menu's own lists are
  sorted at once. Z is the presenters' Z button (`PORT_COMPANION_BUTTON_Z`).
- the Settings tab and the Wardrobe are the same code with their own state
  (the features' forms are registered outside the menu's block,
  `pause_forms_aurora.c`, so its copy has them too). A form's row that
  would change the game (a loadout worn or stored, a Fast travel hub, a
  jukebox track played, a mode, puzzle, chapter, dojo, quiz, raid, card
  duel, boss fight, Tower, Pit or Trophy Room started or stopped, a
  coin hint bought, a leaderboard run recorded or watched, the daily
  seed, a hardcore recording) calls `portPauseSecondScreenAct` instead:
  `PORT_COMPANION_TAP_FORM` (the form, the row, left/right/A, over
  several taps: `portCompanionTapValue`) and "Sent to the game" in its
  help box. The game calls the same act (`portPauseFormTapped`) at the
  item's point, so its rules are the Start menu's (online, replays, a mode
  running); its answer, a refusal above all, is said over the picture.
  The rest is the same way:
  - the Journal's fast travel: `PORT_COMPANION_TAP_TRAVEL` (way in), done
    with `portTravelRequest` and its refusals;
  - "Leave <mode>" (A twice) and Back to the launcher (its question, A):
    `PORT_COMPANION_TAP_ASK` (`LEAVE`, `LAUNCHER`), done as the Start menu
    does (`portModeLeaveAsk`, `portLauncherBackSecondScreen`);
  - a party game picked on the Online tab: `PORT_COMPANION_TAP_PICK`
    (`portTogetherChoose`: online, the host picks);
  - Yoshi's colour on the Wardrobe: `PORT_COMPANION_TAP_YOSHI`
    (`portWardrobeYoshiSet`: the pouch and the field Yoshi's model; before,
    the second screen's frame set them itself, and the copy back undid it);
  - the dojo's attacks while it runs: a form tap of their own.

  A key or button asked for on the Bindings
  page plays nothing in the game meanwhile
  (`portBindingsAskedFromSecondScreen`, `input_pc.c`). Its four cells a row
  and its profile rows are the Start menu's; a profile's name is typed on
  the text page there, over the Bindings page, and a profile loaded there
  is player 1's, as in the Start menu.
- mail: a letter read sends `PORT_COMPANION_TAP_MAIL` (its id) when it is
  unread or the first ever read, and the game marks it (`pouchOpenMail`,
  `swSet(GSWF_MAIL_OPENED_ONCE)`); the item list's opening asks for the
  Mailbox SP (`PORT_COMPANION_ASK_MAILBOX`) when the pouch has none, and
  the game adds it as its own opening would (a refusal is never said: the
  next opening asks again).
- the Ragged Diary (A on it, the menu's -3): `PORT_COMPANION_ASK_DIARY`;
  the game opens its Start menu's set-up and reads it (`win_main.c`, states
  300-301), as its own item list does.
- B on the tab row does nothing (the second screen's menu never closes).
- After a -2/-3 close the menu opens again at the same tab.

Drawing: `draw()` queues `winRootDisp(CAMERA_2D, &sWork)` and runs the
window manager into its own list, sorts it, draws a plain background
(a quad, CAMERA_2D's view) and each camera with entries as `camDraw` does
(no widescreen: the picture is 4:3), then `GXCopyTex` 640x480 RGBA8 with
clear (the frame buffer as the frame began) and
`AuroraReadbackCaptureCopies`, every frame under a new key; `collect()`
takes the newest copy come back (two or three frames later; the stream keeps
only its latest packet) and untiles it into the picture
(`portCompanionMenuPicture`). Several copies are on their way at once, so a
picture comes every game frame (until 0.7.0 one was in flight at a time: a
picture every two or three frames). `$TTYD_COMPANION_DUMP` logs
`[companion] menu fps` every 300 frames the menu runs;
`$TTYD_COMPANION_ONE_IN_FLIGHT=1` is the old way, for comparison. The
desktop window draws each new picture as it comes (30 a second when idle);
Android's looks for one at every frame of the display (`Choreographer`).

Presenting: the desktop window (`port/settings/features/companion.cpp`,
only with `$TTYD_COMPANION_WINDOW=1`: no setting, note or translation) shows
the picture (streaming texture, 4:3 letterboxed) with buttons under it (L,
the arrows, R; Z, X, Y, B and A). A tap on the picture is the game's own mouse
handling in the menu (`portMenuPoint`): a tab or row tapped is selected, a
tap on the selected one is A. Without a picture yet (or no readback) it
shows the old panels.

Android: see "Android" below.

Tests: input script commands `companion tap NX NY`, `companion button
a|b|x|y|z|up|down|left|right|l|r`, `companion shot NAME` (the next picture as
NAME.png in `$TTYD_SHOT_DIR`); `$TTYD_COMPANION_TAB=<index>` the tab it opens
at. Pictures lag the input by many frames under `TTYD_FAST` (the GPU behind
the unpaced game): wait ~150 frames before a shot.

## The dashboard

The second screen's other view (`port/include/port/companion_dash.h`,
`port/src/aurora/companion_dash_aurora.c`): a page of its own, run in the
same frame as the menu (`enter`/`leave`: the game put back exactly as
above), drawn only with the game's own code and art:

| Part | From |
|---|---|
| Boxes, plates, text, the hand | the Start menu's `winKirinukiGX`, `winNameGX` (types 0 and 1), `winFontSet*`, win.tpl's texture 0 (its own win.tpl, loaded in its frame) |
| HP, partner HP, FP, Star Power, Star Points and coins | the HUD's rows (`statuswindow.c`'s banners, faces, numbers `iconNumberDispGx` and gauge), at the HUD's own offsets, those Mario has spread down the box |
| Level, BP, Star Points to the next level | the Mario page's icons and words (`msg_menu_mario_level`, `msg_menu_mario_num_sp`), at its size |
| Tab and button labels | the HUD's D-pad hint labels (Party, Gear, Badges, Journal) and its control pad (`ICON_212`, on Tattle log and Settings: the game's font has no D-pad icon); `{L}` `{R}` `{Z}` `{X}` `{Y}` `{A}` `{B}` as the font's button icons |
| Items, badges | their icons (`winIconSet`; an item it can't use now in grey, `winIconGrayInit`) |
| This area | the area's rooms and exits (`port/include/port/area_maps.h`, made again on a room change) in the Journal map's big dots (0xBA), its frame line (0xBF) and arrows (0xBB-0xBE), scaled to fill the panel; dark where the file hasn't been; each room's number beside its dot (the game names areas, not rooms); Mario's HUD face in his room |
| World | the Journal's map (`winGetMapTplName`'s map0-7.tpl), its places' dots (`portLogAreaDot`), the chapter's goal icon at the story's next place (`portJournalNextStep`), Mario's face at his |
| The story's next step | the Journal's hint (`portJournalHintMsg("pc_menu_hint")`) on the top plate |
| Battle | the enemies (as the snapshot's: tattled or Peekaboo for their HP), each its Tattle Log picture's model (its `TattleEntry` model and pose, a Super Paper Mario enemy's own; poses in the frame's own animation work, let go after the battle; none for a Paper Mario 64 enemy), the battle's own HP bar textures (`BattleDrawEnemyHPBar`'s), the turn order, the Tattle Log's text wrapped to the box |

Field page: the map on the left (This area / World, `{Z}`), the values on
the right, the Party / Items / Badges tabs (`{L}` `{R}`), and Journal,
Tattle log, Settings and Menu along the bottom. The tabs' grids are as big
as their count lets them be (84 units a cell down to 40). Battle page (by
itself in a battle: `SEQ_BATTLE`, whoever plays): the turn and its order on
top, the enemies' cards filling the left column (one across for up to
three, two across for more), the values and the chosen card's Tattle Log
text on the right.

Its shape: the page is drawn on its own canvas, 620 x 540 units (1.15:1,
the Thor's lower screen, 1240 x 1080: a unit is two of its pixels) on the
frame buffer's top left 552 x 480 (`PORT_COMPANION_DASH_*`), copied at that
size (`$TTYD_COMPANION_DASH_SCALE=2`: twice it). The presenters show each
picture at its own size and shape (`portCompanionMenuPictureEx`): the
dashboard fills the screen with no buttons under it (its page has its own);
the Start menu stays 640 x 480. Targets are 40 units (80 pixels) or more.

The Party tab: every member who has joined and is allowed, with the faces
the Partner wheel draws (TTYD's seven as the battle menu's partner icons,
Paper Mario 64's partners from the ROM, `portPm64MenuFace`, the Pixls from
the linked disc, `portSpmPixlFace`, Luigi's partners over their engine's
icon); the HUD's own faces follow Play as and what is worn by themselves.

What it does goes to the game as the menu's taps: a partner's face is
`PORT_COMPANION_TAP_PARTNER` with its Partner wheel id (TTYD 1-7, Paper
Mario 64 8+, Pixls 17+; Luigi's partners are past what a tap can name: the
page says to use the wheel); an item it can use picks it, then Mario's or
the partner's face is `PORT_COMPANION_TAP_ITEM_ON`; a worn badge chosen, then
tapped again, is `PORT_COMPANION_TAP_BADGE` (its place in the badge list).
With badge loadouts on, the Badges tab lists the four loadouts instead: one
chosen, then tapped again (or A), wears it as the Start menu's Settings row
does (`PORT_COMPANION_TAP_FORM`: the Badge loadouts form's Wear row).
Menu, Journal and Settings show the Start menu, opened on that tab
(`portCompanionDashTakePage`, as a D-pad shortcut opens it); Tattle log opens
the Journal and then its Tattle Log entry (A on it, as the player would). On
the Start menu a "{B} Dashboard" plate over its top left, and the
presenter's B on its tab row, go back. Buttons: L/R the tabs, the arrows the
hand (down past a tab's last row to the bottom row, where A presses the
button the hand is on: Tattle log and Settings carry the HUD's control pad,
the hand's {A} on them), A, B (an item's target let go), Z the map, X Menu,
Y Journal; in a battle the arrows choose a card.

Which view: Android's Second screen setting (Off, Dashboard (the default),
Menu, Menu with buttons: `second_screen_view` 0/1 with `second_screen` and
`second_screen_buttons`); the Menu button and the Start menu's {B} Dashboard plate write it back, so the last view is kept; the desktop's test window, the dashboard too
(the Start menu's rows set `$TTYD_COMPANION_VIEW=menu`).
Tests: `$TTYD_COMPANION_VIEW=dash` (or `menu`), `$TTYD_COMPANION_DASH_SCENE=
field|battle` (that page whatever the game is in), `$TTYD_COMPANION_DASH_TAB=
0|1|2`, `$TTYD_COMPANION_DASH_MAP=area|world`; with `$TTYD_COMPANION_DUMP`
its taps and pages in the log (`[companion] dash ...`). Rows
`companion_dash_field`, `companion_dash_battle`, `companion_dash_loadouts`.

Not yet: Save here; items in a battle and the action command's hint;
switching to Luigi's partners by tap (their wheel ids are past a tap's 31);
storing or renaming a loadout (the Start menu's Settings row does).

## Controller and touch ("second_screen_controls")

- Start (or a D-pad shortcut) in the field, with the second screen's menu
  live (`portCompanionFocusWanted`), doesn't open the game's own Start
  menu: `win_main.c` freezes the field as its opening does and waits in
  state `PORT_WIN_SECOND_SCREEN` (50, under 100: online it counts as the
  Start menu up), drawing nothing on the main screen. Each frame there
  `portCompanionFocusFrame` (`companion_pc.c`) hands controller 1's
  buttons (winMain's, the D-pad as directions) to the second screen's
  menu, whose frame merges them with the presenter's input
  (`portCompanionFocusKeys`). A D-pad shortcut opens that page there.
- Given back by Start, by B on its tab row, and by a choice that closes
  the Start menu (`closed`: an item used, a partner chosen). State 50
  does the pouch's taps itself (items, badges, sorts, letters) and a
  partner switch goes to state 100 as the menu's own -2; the taps the game
  does only in the field (a warp, a trip, a form's row, the launcher, the
  diary...) give the controller back and are held in the queue until the
  game's menu state is 0 again (`heldWhileFocused`).
- Touch: the presenters send a finger's down, moves and lift
  (`portCompanionMenuTouch`; input script `companion down|move|up NX NY`).
  A lift without a drag is a tap; a drag up or down steps through the list
  (34 units a step, the list following the finger), across turns the page
  (L/R), the tabs, or the partners' wheel. A tap on the page below the tab
  row enters it (A) and is carried in for 20 frames as a move at its place
  (`portCompanionMenuCarrying`): a row selects, never confirms; a page that
  goes a level in for it (the item and badge pages' lists,
  `portWinMouseIn`) carries it on. A tap on the tabs from a page backs out
  (B) and selects the tab. The partners' wheel (`winPartyMouse`), the sort
  menu's rows and the "{Z} Sort" hint take clicks and taps too (the
  desktop's mouse as well).
- The buttons under the picture are hidden (the picture fills the second
  screen) unless `second_screen_buttons` (Android: Display > Picture shape > Second screen
  buttons) shows them. On the desktop window a right click is B and the
  wheel steps.
- Tests: `companion_controls_pad`, `companion_controls_touch`.

## Settings

- Windows, macOS, Linux, iOS: no setting, no window (only
  `$TTYD_COMPANION_WINDOW=1` for tests). The old Display > Picture shape > Second screen
  setting and its desktop note are gone.
- Android: `second_screen` (on by default; one choice with the view, "The
  dashboard" above), shown on the settings page and
  the Start menu's Settings tab only while the device reports a second
  display of its own (`portSettingsSetShown`, `portCompanionDualScreen`).
- `second_screen_bg` (Second screen background, in Second screen's panel):
  Purple (the default) or Black, behind the menu's picture and every
  presenter's page (`portCompanionBlackBackground`). Any platform reads it
  (`$TTYD_SET_second_screen_bg=1` for tests: `companion_background_black_67`).

## Android

`TtydCompanion.java`: a `Presentation` on the second display. "Dual-screen
device" means a display other than the default one, in
`DISPLAY_CATEGORY_PRESENTATION`, that is built in: `Display.getType()`
(hidden API, read by reflection) is `TYPE_INTERNAL` (1). Where reflection
fails: not `FLAG_PRIVATE` and not named like HDMI, USB, Wi-Fi, wireless,
cast, overlay or virtual. An external monitor or a cast screen therefore
gets nothing, and the setting stays hidden (`setDualScreen` ->
`portCompanionDualScreen` -> `portSettingsSetShown("second_screen")`).
**Untried on a real device** (no AYN Thor here): only built.

The page shows the menu's picture (`menuPicture`, ARGB into a Bitmap,
refreshed every 33 ms while it shows) with the same buttons as the desktop;
taps on the picture go to `menuTap`, buttons to `menuButton`. Until the
first picture, the old panels.

- Never on the game's own display: a dual-screen device can start the game
  on either screen, and the menu would cover it there (then no second screen).
- Android cancels a `Presentation` itself when its display's metrics change
  (rotated, resized, a new density) or the display goes away; the companion
  notices (`isShowing()`, on `onDisplayChanged` and its 200 ms tick) and
  puts a new one up when the display is still there.
- The activity leaving the front (`onPause`) takes the second screen down;
  `onResume` brings it back.
- Tests: `$TTYD_COMPANION_ANY_DISPLAY=1` (env.txt) takes any second display
  that takes a presentation, such as the emulator's;
  `tools/port/android_dualscreen_test.py` ([TESTING.md](TESTING.md)) checks
  it all in the emulator with a second display.

## Left out, and why

- Battles, Bowser and Peach: the menu is the field's and Mario's; the
  second screen keeps its last picture (the dashboard has a battle page).
- Everything that changes the game goes to it as a tap (see above): items,
  partners, badges, sorting, mail, the Mailbox SP, the Ragged Diary, the
  Settings tab's rows, fast travel, the jukebox, loadouts,
  Yoshi's colour, a mode left, a party game picked, Back to the launcher.
  Still not from the second screen:
  - Versus battle and the Map editor (hidden there): their pages set up a
    match or an editor over the game while they're open, which a menu that
    puts the game back after each frame can't hold.
  - "Leave <the mode running> and start this?" (a start refused because
    another mode runs): the second screen can't know the game's answer
    before the game gives it, so it only sends the start; the game's
    refusal is said, and its "Leave <mode>" row (now there too) comes first.
  - A refusal is said over the game's picture, not in the second screen's
    help box (which says "Sent to the game").
- The background is a plain gradient (the game's capture of the field isn't
  taken for the second screen).

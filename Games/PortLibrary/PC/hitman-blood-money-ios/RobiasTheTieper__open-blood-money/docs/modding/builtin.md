# Built-in mods

The port ships mods of its own in a `builtin_mods/` folder: beside the executable on Linux and Windows, in `OpenBloodMoney.app/Contents/Resources/` on macOS, and in `port/builtin_mods/` for a build run from the source tree. `OPENBLOOD_BUILTIN_MODS_DIR` names another folder.

It also ships ordinary mods in a `bundled_mods/` folder, found the same way (`port/bundled_mods/` from the source tree, `OPENBLOOD_BUNDLED_MODS_DIR` for another folder). They are installed mods in every respect: listed on the MODS screen, off until the player enables them, with their settings on their own page, and a mod of the same id that the player installed replaces one. It is **Mission stats** (`openblood.mission_stats`): a panel with the current rating, Suit Only, the mission's in-game time (`obm.mission.game_time()`) and the end-of-mission statistics as they stand, each statistic with its own switch.

A release lists the mods in each of these folders in its `shipped.txt` (one folder name a line), and the game loads only those. Unpacking a release over an older one leaves the folders the older one had, and without the list one of them could load in place of what the release ships: 0.1.5's `builtin_mods/randomiser`, the old Randomiser gamemode, took the id of 0.1.6's `bundled_mods/randomiser`, which a later release moved back to `builtin_mods/randomiser`. A folder left out is named in the log. A build run from the source tree has no list and loads every folder.

| Folder | Id | What it does | Setting / activation |
| --- | --- | --- | --- |
| `rating` | `openblood.rating` | The live rating band at the top centre, with its reasons | Configuration keys `show` and `details` under `mods.configs.openblood.rating` |
| `fps_counter` | `openblood.fps_counter` | A small frame rate counter in the top left corner, in menus too: the frames of the last half second, green within 5% of the frame rate limit (`obm.time.frame_limit()`), yellow within 20%, red below that. The launcher, which runs no mods, draws the same counter itself while the setting is on (`DrawFpsCounter`, `launchersdl.cpp`), against the display's refresh rate, as it presents with vertical sync | FPS counter (Display), `show`, off by default |
| `cheats` | `openblood.cheats` | The PC version's cheat menu as a **Cheats** tab of the F10 or Shift+F1 overlay, opened by the game's own cheat-menu key (C) | Press C during play |
| `photo_mode` | `openblood.photo_mode` | Pauses, hides the OSD and flies the camera | PHOTO MODE (Gameplay); binding PHOTO MODE (F8) |
| `instinct` | `openblood.instinct` | Reprisal's Instinct: time slows to 0.7, the picture fades grey over half a second, the music and the highs of the sound drop, and within 10 m targets (and VIPs) show red, guards dark grey with a light outline, and Reprisal's tracked objects (anything with an action, cameras, explosives, bomb places, and the climbable parts of Reprisal's `InstinctObjectOverrides.json`) pale gold. `scripts/instinct_state.lua` is its switch and fade | INSTINCT (Gameplay); binding INSTINCT (HOLD) (Left Alt, touchpad) |
| `interaction` | `openblood.interaction` | Reprisal's gaze interaction (the action offered is for the object the camera looks at) and its white highlight of that object and the pickup menu's choice, and a ring on the prompt's object | Gameplay, `gaze`, `outline` and `reticle` |
| `reprisal_aim` | `openblood.reprisal_aim` | Modern controller layout, modern keyboard and mouse layout, Reprisal's camera, aim assist for the mouse and for a controller or touch (None, Classic: the game's auto-aim, or Lock-on: Reprisal's, in the shoulder view), controller gyro input and Reprisal's rumble | Controls, `modern` and `modern_kbm` (hidden: the Buttons tab's **Reset to defaults** sets them), `mouse_aim_assist`, `controller_aim_assist`, `shoulder` (**Camera mode**, Classic or Modern), `gyro`, `vibration` (**Rumble**, Classic or Reprisal) and `vibration_strength` |
| `reprisal_weapons` | `openblood.reprisal_weapons` | Manual reload, inventory on empty, simplified strangle, the scaled last stand and Reprisal's movement | Gameplay, `manual_reload`, `hot_swap`, `simple_wire`, `last_stand` and `handling` (**Movement style**, Classic or Reprisal) |
| `reprisal_graphics` | `openblood.reprisal_graphics` | Reprisal's Show Blood, Colour Correction and PIP Cam switches | Gameplay, `show_blood` and `pip_cam`; Graphics, `colour_correction` (all on by default) |
| `freelancer` | `openblood.freelancer.run` | [Freelancer](../guide/launcher.md) runs two syndicates across seven missions. Its [Lua launcher pages](manifest.md#lua-launcher-pages) and mission script share a run in mod storage. | FREELANCER on the main menu, dossier (Tab), intel (I) |
| `contracts` | `openblood.contracts.lua` | [Shared contract modules](#shared-lua-modules) | Imported by a mod through `entry.library` |
| `workbench` | `openblood.workbench` | [Mod workbench](#mod-workbench) | F10 or Shift+F1 |
| `randomiser` | `openblood.randomiser` | [The Randomiser](randomiser.md), a gamemode with `"main_menu": true`: it runs only in a game started from its **RANDOMISER** entry on the launcher's main menu, whose page holds its settings and the missions | The RANDOMISER page; binding RANDOMISER DOSSIER (Tab) |
| `hud_style` | `openblood.hud_style` | The **Reprisal** in-game HUD (minimap ring with tension and health arcs, alert banners, the compass and bars without the minimap and a view reticle; the hidden `reprisal_rating` adds the live rating beside the map) | HUD style (`Original`, `Reprisal`), style-specific toggles (Gameplay), and two hidden actions, `pc_defaults` and `reprisal_defaults`, which the launcher's Choose default settings picker presses |

They differ from user mods in these ways:

- They are not listed on the MODS screen and cannot be enabled, disabled or reordered there. They load before every user mod.
- Their settings (`tab` in the manifest) appear on the launcher's Settings tabs like the port's own, and their bindings on the Buttons tab.
- A built-in feature mod is active while its `toggle` setting is on (a bool that is true, or a choice whose index is greater than `0`, such as HUD style set to `Reprisal`), also in safe mode. With the toggle off the mod is not loaded at all, and its other settings are shown greyed out (or hidden if gated with `"requires": "key=Value"`).
- A built-in mod's `"action"` setting is a button (APPLY) with a `"preset"`: the values it sets in built-in mods, its own included (`{ "openblood.instinct": { "enabled": true } }`). Pressing it applies them once; the player can change each afterwards. An action works while its own mod's toggle is off. HUD style has two, hidden (`"hidden": true`) and pressed by the launcher's Choose default settings picker: `pc_defaults` (Classic) sets the Original HUD and turns the Reprisal controls, aiming, Instinct, interaction highlight and weapon handling off, and `reprisal_defaults` (Modern) sets the Reprisal HUD and those settings as Reprisal has them (the modern controller and keyboard and mouse layouts, the Modern camera, Lock-on aim assist for the controller (Classic for the mouse), Instinct, gaze interactions and the white highlight, hot-swap, simplified strangle, scaled last stand and the Reprisal movement style on, manual reload off). `HUD STYLE` itself changes only the HUD. User mods' actions do nothing.
- A built-in gamemode mod (one with a `gamemode` block) is always available in the Gamemode selector beside Campaign on Quick Play and MODS, and loads only while selected as the active gamemode (never in Campaign or safe mode). Its settings appear on Quick Play and on the MODS screen while it is selected.
- Their settings and bindings are stored under `mods.configs.<mod id>` in `obm.config.json` and can be overridden with `--set` or `OPENBLOOD_SETTINGS` (for example `OPENBLOOD_SETTINGS="mods.configs.openblood.photo_mode.enabled=true;mods.configs.openblood.instinct._bindings.instinct.key=K"`).

## Mod workbench

Open **F10 → Workbench** during a mission. Placement and equipment tests change the current scene. Use a test save if another mod tracks your progress.

| Panel | What to try |
| --- | --- |
| People | Filter by name or room. Read the selected person's outfit, animation names, held items and AI state. Capture a portrait when the face is in view. |
| Items | Select a loaded template, see its silhouette when available, check which maps contain it, give it to the player or place it nearby. |
| Map and rooms | Browse room bounds, map labels, icons and exits. |
| Placements | Record a spawn, interaction, patrol point or meeting at the player's feet. Move or remove points, change the radius or wait, and test the interaction or patrol. For meetings, select a partner under People and then select the other person. |
| Events | Start recording, perform an action, then inspect the last 40 events and their arguments. The recorder skips frame and draw events. |
| Seed tests | Check 1,024 seeded contracts against a snapshot of the current level. Copy a failing code into Randomiser to reproduce it. Changes already made by other mods appear in the snapshot. |

**Save** stores placements under `mod_saves/openblood.workbench/points_<scene>.json`. **Copy JSON** exports the list for your own mod. **Export scene** stores a dump with the live templates and actors. Regenerate the shared catalogue from one dump per mission by running this from the repository root.

```sh
python3 tools/port/mod_catalogue.py /path/to/mod_saves/openblood.workbench/dump_*.json --output port/builtin_mods/contracts/scripts/catalogue.lua
```

Open the F12 console to inspect saves. Use `return obm.dev.mod_save("openblood.freelancer.run")` for keys or `return obm.dev.mod_save("openblood.freelancer.run", "run")` for the first campaign. Ordinary Lua mods can only read their own saves.

### Shared Lua modules

Set `entry.library` to `openblood.contracts.lua` in the manifest. The same modules run in the calling mod's environment. Keep game calls out of launcher scripts.

- `require("equipment").resolve(level, names)` checks the catalogue. In a mission, pass a live template lookup as the third argument. Use `export(item)` to save a portable item description, then `import(saved, snapshot.template_set)` to create a compatible copy. Template name, type and class must match. A level cannot use a foreign scene's geometry references. `summary(inventory)` groups quantities and provides a condition fraction for items with a capacity.
- `require("equipment").modify(player.ref, "lockpick_time", 0.5)` scales the current property. The other supported modifier is `falling_damage`.
- `require("schedule").add(plans, ref, steps, now)` repeats a list of positions or animation names with a `delay` in seconds. Use `meet(plans, first, second, spot, now, interval)` to send two people to a meeting. Call `update(plans, now)` during the mission. Scene scripts can interrupt movement.
- `require("photos").capture(ref, id)` crops a visible portrait without changing the camera. Check `obm.hud.image_ready` before drawing it. The briefing uses a temporary render pose for remote portraits.
- `require("generate").snapshot()` captures the live scene. `require("validate").seed(level, snapshot, seed)` returns a contract code and an optional failure reason.

### Preview a launcher

For a rendered preview, start the port with `--launcher mode:openblood.freelancer --launcher-capture menu.png`. For a text preview, the Lua tool walks a list of actions with in-memory storage. It runs trusted local scripts in the host Lua interpreter. It never starts a mission. Set `OBM_PREVIEW_SEED` to reproduce a particular board.

```sh
lua tools/port/launcher_preview.lua port/builtin_mods/freelancer/scripts port/builtin_mods/contracts/scripts choose:1 shop
```

# The Lua Runtime

When the port runs a mod's scripts, what a script may do, and what happens when it fails.

## Lifecycle and event order

`obm.on(event, fn)` registers a listener, and `obm.off(event, fn)` removes it. Use `obm.on("*", fn)` to receive the event name followed by its usual arguments. This includes per-frame events.

| Event | Arguments | When |
| --- | --- | --- |
| `init` | none | After every active mod's entry file has run, at startup and after each reload |
| `shutdown` | none | Before the Lua state is closed, at exit and at the start of each reload |
| `hot_reload` | scene name | After a reload (F6, `obm.reload()` or the console button), when a scene is loaded, before `scene_loaded` |
| `scene_loaded` | scene name | The first frame a scene is loaded: menus, the Hideout and missions alike |
| `inventory_ready` | scene name | Once the mission player has an inventory |
| `mission_ready` | scene name, people on map | After inventory setup and the first map update with people. After four seconds without people, the second argument is false. |
| `mission_restarting` | scene name | A reload of the same mission was requested |
| `mission_leaving` | reason, scene name | Before scene cleanup or shutdown. Reasons are `restart`, `transition` and `quit`. A Lua hot reload skips this event. A forced process exit cannot send it. |
| `scene_unload` | scene name | When the loaded scene goes away or changes, before the next `scene_loaded` |
| `frame` | `dt` | Every frame while a scene is loaded, before the engine updates the world |
| `hud_draw` | none | Every frame while the HUD is drawn; the only time `obm.hud` drawing functions draw |
| `ui_draw` | none | Every frame while `obm.ui.set_visible(true)` is in effect; the only time `obm.ui` widgets work |
| `actor_killed` | actor table, or the ref when the object is not an actor; and the kill (below), or `nil` | When the level control records a death |
| `weapon_fired` | weapon ref | When 47 fires |
| `mission_outcome` | `"complete"` or `"fail"`, the failure's locale key (`""` for a completion) | When the level control ends the mission (`MissionCompleted` or `MissionFailed`) or `obm.mission.complete_all` does, before custom mission rules can suppress it |
| `cheat_menu` | none | When the player presses the game's cheat-menu key (C in the PC layout), which opened the PC version's cheat menu |
| `player_damaged` | damage, the ref of who caused it or `nil` | When 47 takes damage: shots, explosions, blows, bites and falls. `damage` is what the game takes off his hitpoints, also in god mode. The cause is known for shots and explosions. |
| `actor_damaged` | actor table (or ref), damage, the ref of who caused it or `nil` | When a person is hurt by a shot, a blow, poison or a sedative, with the damage the game works out for the hit. A stun gun and an explosion that kills outright do not fire it. |
| `body_found` | actor table (or ref) of the body, the ref of the person who found it or `nil` | When a person's script reports a body it found, the report the rating's bodies found count comes from (an accident's victim fires it too, though the rating does not count it) |
| `alert_changed` | level, previous level | When the suspicion level of the HUD's suspicion meter changes: `"neutral"`, `"strange"`, `"suspicious"`, `"threatening"` or `"dangerous"`, the highest level any person has towards 47 |
| `disguise_changed` | outfit table, as `obm.player.outfit()` | When 47 changes outfit, his own suit included |
| `item_picked_up` | item table, as in `obm.player.inventory()` | When an item comes into 47's inventory: picked up, taken from a body or container, or given |
| `item_dropped` | item table, or `{ ref }` when the item no longer exists | When an item leaves 47's inventory: dropped, thrown, placed, put away in a container or used up |
| `door_changed` | door table, as `obm.world.door()`; `"open"`, `"close"`, `"lock"` or `"unlock"` | When a door starts to open, is shut again, or is locked or unlocked |
| `objective_changed` | objective number (1 to 6), `"open"`, `"completed"` or `"hidden"` | When an objective of the briefing is completed, hidden, shown again or added |
| `pause_menu` | `open` | When the in-game pause menu opens (`true`) or closes (`false`) |
| `movie_start` | movie name, `is_intro` | When a movie is about to play: the file's base name without extension (`"Eidos"`, `"M00_Intro"`), and whether it is one of the logo movies before the main menu. `obm.movies.skip()` here skips it. |
| `game_saved` | slot: `"quick"` or the slot number | After a save is written: a quick save, the pause menu's Save or `obm.save.save` |
| `game_loaded` | slot: `"quick"` or the slot number | The first frame after a loaded save's scene is in place, after its `scene_loaded`. `obm.save.get_data()` already returns the save's values. |
| `room_changed` | room table, as `obm.world.room_at`; the previous room's table or `nil` | When 47 moves into another room |
| `trespass_changed` | `trespassing` | When 47 enters (`true`) or leaves (`false`) a restricted area, as `obm.world.player().trespassing` |
| `recorded_changed` | `recorded` | When security footage of 47 comes to exist (`true`) or is destroyed (`false`), as `obm.world.player().recorded` |
| `spotted` | actor table | When a person starts to see 47 |
| `lost_sight` | actor table | When a person who saw 47 no longer does |
| `actor_knocked_out` | actor table | When a person is knocked out or sedated |
| `actor_woke` | actor table | When a knocked-out or sedated person comes to |
| `frisk_started` | actor table (or ref) of the guard | When a guard starts to frisk 47 |
| `frisk_ended` | actor table (or ref) of the guard, `found` | When the frisk ends; `found` is true when the guard found a weapon on 47 |
| `player_killed` | the ref of who last hurt 47, or `nil` | When 47's death sequence starts or he dies, once per death |
| `action_performed` | action name (`"pickup"`, `"change_clothes"`, `"door"`, `"strangle"`, `"push"`, `"human_shield"`, `"release"`, `"drag_body"`, `"drop_body"`, `"hide"`, `"keyhole"`, `"grab"`, `"place"`, `"retrieve"`, `"climb_window"`, `"cancel"` or `"other"`), the ref of the object or `nil` | When 47 starts an action from the action menu or with the action key |
| `menu_changed` | the open window (`window`, `subwindow`, `dialog`, `depth`, as in `obm.menu.current()`), or `nil` when the last menu closes | When a menu window opens, closes or changes its top sub-window, scene or not |
| `cutscene_start`, `cutscene_end` | none | When an in-engine cutscene starts and ends |
| `movie_end` | movie name, as for `movie_start` | When a movie stops, played to the end or skipped |
| `actor_fired` | actor table of the shooter, weapon ref | When anyone but 47 fires a round; 47's shots fire `weapon_fired` |
| `explosion` | `x`, `y`, `z`, radius, the ref of what exploded or `nil` | When a bomb, a rigged object or an explosive barrel goes off, and for `obm.world.explode` (with `nil`) |

The kill table of `actor_killed` says how the person died, from what the game itself records (`ZHM3LevelControl::WeaponUsed`, the victim's last damaging weapon and its accident flag):

| Field | Meaning |
| --- | --- |
| `cause` | `"accident"`, the weapon's item class (`fiber_wire`, `poison`, `pistol`, `smg`, `shotgun`, `rifle`, `sniper`, `melee`, `explosive`, `sedative`...; see [Item classes](api.md#item-classes)), or `"unknown"` when nothing was credited |
| `weapon`, `weapon_class` | The weapon's template name and class, or `""` |
| `accident` | The game counts the death as an accident (a push, a fall, a rigged object) |
| `by_47` | 47 caused it (his weapon, or an accident) |
| `headshot` | The killing shot hit the head |
| `disguise`, `disguise_suit` | The outfit 47 wore at that moment (`obm.player.outfit().name`), and whether it was his own suit |

Scene names are base names, such as `"M05_Main"` or `"Hideout_Main"`. `dt` is the engine's frame time in seconds: 0 while the game is paused, and at most 0.25.

Listeners of one event run in the order they were registered, which is the load order of the mods. `obm.off` removes a listener of the calling mod, so a listener can remove itself.

`player_damaged`, `actor_damaged`, `body_found`, `action_performed` and `explosion` are recorded while the engine updates the world and fire at the start of the next frame, with tables read then. `actor_fired` and `movie_end` fire at once, while the engine updates the world. `menu_changed`, `cutscene_start` and `cutscene_end` fire at the very start of a frame, also with no scene loaded. The other events compare the game's state with the last frame's: none of them fires for what is already so when a scene loads, such as 47's starting outfit and inventory, the room he starts in or the people who already see him.

### Intercepts

Events only report. An intercept lets a mod change what the game is about to do: `obm.intercept(name, fn)` registers `fn`, the game calls it at that moment and does what it answers, and `obm.unintercept(name, fn)` removes it. Interceptors of one name run in the mods' load order; each is passed the answer of the one before it in place of the game's value, and a `false` answer ends the round. They run only once a scene has loaded (after `scene_loaded`), and an intercept nothing registers for costs nothing.

| Name | Arguments | Answer |
| --- | --- | --- |
| `damage` | actor table, damage, the ref of who caused it or `nil`, kind | A number (0 or more) is the damage to take instead; `false` cancels it, so the person loses no health, though they still react to the hit. A head shot's damage is the 1000 the game uses to kill outright. |
| `player_damage` | damage, the ref of who caused it or `nil`, kind | The same, for 47 |
| `suspicion` | actor table, amount | A person watching 47 sees through his disguise by `amount` (0 to 1 of the disguise) every tenth of a second; a number is the amount instead, `false` makes it 0 |
| `pickup` | the item's ref, its name | `false` keeps 47 from picking the item up |
| `disguise` | the outfit's name (as `obm.player.outfit().name`), the body's actor table or the clothes bundle's ref | `false` keeps 47 from changing into it |
| `kill` | actor table, credit: `"player"`, `"accident"` or `"other"` | A credit counts the kill against 47, as an accident or against someone else instead; it changes the rating's statistics and the `by_47` and `accident` of `actor_killed`'s kill table |

The kinds of damage are `"bullet"`, `"explosion"`, `"unarmed"`, `"melee"`, `"edged"`, `"blunt"`, `"large_blunt"`, `"pushed"`, `"fall"`, `"poison"`, `"chloroform"`, `"anaesthetic"`, `"strangle"`, `"cut_throat"`, `"laxative"`, `"aphrodisiac"` and `"unknown"`. The fibre wire, the poison syringe, a cut throat and an explosion that kills outright take no damage: they kill without asking `damage`, though `kill` still decides the credit.

```lua
-- Guards shrug off half of every shot; 47 is spared falls.
obm.intercept("damage", function(actor, damage, source, kind)
    if actor.role == "guard" and kind == "bullet" then return damage * 0.5 end
end)
obm.intercept("player_damage", function(damage, source, kind)
    if kind == "fall" then return false end
end)
```

An interceptor that raises an error is skipped, and like any callback it is switched off after repeated errors. `obm.ai.set_invulnerable(ref, true)` makes one person ignore damage without an interceptor.

### Startup

1. The mod manager scans the mods folders and reads the `mods` section of `obm.config.json` (before the launcher opens).
2. When the game starts, the runtime creates the Lua state and runs the entry file of each active mod, in load order. Code at the top level of an entry file runs here, before any scene exists: `obm.world` functions return nothing useful yet.
3. `init` fires.

### Each frame

1. `menu_changed`, `cutscene_start` and `cutscene_end` fire for what changed since the last frame. Then a reload requested by `obm.reload()` or the console's button happens.
2. Key states are read; `obm.input.just_pressed` is true for this frame for keys that went down since the last frame. Binding and gamepad button states are read, and the highlights of the last frame are cleared.
3. If no scene is loaded: if one was, `scene_unload` fires and the scene state is reset (below). Nothing else runs this frame.
4. If the scene is new: `scene_unload` for the old one if there was one, then `scene_loaded`.
5. The runtime systems update: solid props push 47 out, ghost recording and playback, actions (an action's callback runs here when its key is pressed), projectiles (their `on_hit` callbacks run here), allies and enforcers, dynamic lights and patrols.
6. `player_damaged`, `actor_damaged`, `body_found`, `action_performed` and `explosion` from the last frame fire, in the order they happened, then `alert_changed`, `disguise_changed`, `pause_menu`, `objective_changed`, `item_dropped`, `item_picked_up`, `door_changed`, `room_changed`, `trespass_changed`, `recorded_changed`, `spotted`, `lost_sight`, `actor_knocked_out`, `actor_woke`, `frisk_ended`, `frisk_started` and `player_killed` for what changed since then.
7. Tasks (`obm.task`) whose wait is over resume, in the order of their slots. A task started during this step first resumes in the next frame's.
8. `frame` fires.
9. The engine updates the world. During this step, replaced scripts resume; `obm.scripts.on_message` and `obm.scripts.hook_api` handlers run as the `.c` scripts send messages and call interfaces; `actor_killed`, `weapon_fired`, `actor_fired` and `movie_end` fire; and intercepts run.
10. While the frame is drawn: `hud_draw`, then `ui_draw`.

### When a scene goes away

`scene_unload` fires first. Then the runtime resets, for every mod: tasks, custom mission rules, a pause from `obm.time.pause`, the time and look scales, the FOV scale, camera shake and the camera override, the light tint, blackout and flashlight, weather, the dialogue line, actions, ghosts and the ghost recording, patrols, the atmosphere grade, the shader, model replacements, props, projectiles, `draw3d` shapes, dynamic lights, enforcer and ally tags, invulnerability (`obm.ai.set_invulnerable`), `obm.ai.play_anim` locks, sound emitters attached with `obm.audio.attach`, `obm.music.prevent_action` (the level's own setting comes back), the pause map's icons and labels (`obm.map`), and added objectives (`obm.mission.add_objective`). The coroutines of replaced scripts, the `obm.scripts.list()` records and the copies of strings passed to `obm.api` go when the scene's script module unloads, which the engine does before the next scene's scripts load.

These stay until the mod changes them or the mods reload: difficulty overrides, hidden vanilla HUD elements, `obm.ui` visibility, audio voices, music layers and the pitch, the network socket, the active contract, disabled-script entries, script replacements, message and API hooks, and every listener and interceptor.

### Reloading

F6 reloads at once: `shutdown` fires, the Lua state is closed, the mods folders are scanned again, every active mod's entry file runs in a new state, `init` fires, and, if a scene is loaded, `hot_reload` and then `scene_loaded` fire with its name. `scene_unload` does not fire. `obm.scripts.list()` still lists the loaded scene's scripts, but a script replacement only takes effect when a script loads, so it applies from the next scene. Lua values do not survive; keep what must survive in `obm.storage`.

`obm.reload()` and the console's Hot-Reload All Mods button do the same at the start of the next frame.

### Level missions

A custom level's `mission` (in its `levels` entry) is a Lua file that runs only while that level is played. The runtime loads it with the first script of the level's scene, when the active custom level (`obm.level.active()`) has a mission and the scene loading is its `base_scene`, so the mission is in place before `scene_loaded` and before the scene's scripts start, and an `obm.scripts.replace` it makes applies to them. A level mod needs no `entry` for this.

- It runs in an environment of its own: its globals are its own, and reading a name it has not set falls back to the mod's environment (`obm`, `require`, the mod's own globals).
- Everything it registers, and everything its callbacks register later (listeners, `obm.scripts.on_message` and `hook_api` hooks, script replacements, disabled scripts), belongs to the mission. When the level's scene goes (after its `scene_unload`), or another scene's scripts load, the runtime removes all of it and logs `mods: level mission <file> of '<level>' unloaded (N registrations removed)`.
- A restart loads it afresh. A hot reload (F6) runs it again in the new state, before `hot_reload` and `scene_loaded` fire; as for any replacement, a script it replaces stays the original until the scene loads again.
- `require` from a mission loads the module into the mod's environment, where it stays cached: register listeners in the mission file or in functions it calls, not at a module's top level.

The mission library (`obm.mission.define`) is written for these files; [Mission scripting](levels/mission-script.md) is its reference.

## The Lua environment

Mods run in Lua 5.5.1, in one Lua state shared by all mods, created at game start and kept across scene loads (it is not part of the game heap).

Each mod has its own global environment: its own `_G`, its own copies of the standard library tables and its own `obm` table. A mod cannot read or change another mod's globals or replace another mod's functions, and there is no supported way to pass Lua values between mods. Mods can still affect each other through shared game state (two mods setting the time scale, or the difficulty overrides, see below).

Libraries:

| Library | Available |
| --- | --- |
| base | Yes, without `dofile` and `loadfile`. `load` takes text chunks only; a binary chunk is refused. `print` writes to the SDL log and the F12 console, tagged with the mod id; `warn` shows in the console. `collectgarbage` accepts only `"collect"`, `"count"`, `"step"` and `"isrunning"`, since the heap is shared. `setmetatable` rejects metatables that have a `__gc` field. |
| `coroutine`, `table`, `utf8`, `math` | Yes |
| `string` | Yes, without `string.dump`. The string metatable is locked: `getmetatable("")` returns `false`. |
| `io`, `os`, `package`, `debug` | No |

Entry files and required files must be Lua source; precompiled files are refused.

`require(name)` loads a module from the calling mod's own package. Dots in the name become `/` and `.lua` is added; the file is looked up as `scripts/<path>.lua` first and then `<path>.lua`, both relative to the folder that holds `mod.json`. `require("ai.patrols")` loads `scripts/ai/patrols.lua`. A name containing `..` is refused. If both paths miss and [`entry.library`](manifest.md#lua-launcher-pages) names a built-in mod, the runtime also tries that package’s `scripts/<path>.lua`. The module's result is cached per mod, so a second `require` of the same name returns the same value.

### Instruction budget

Each call from the engine into Lua gets 500,000 Lua VM instructions. A call from the engine is one event listener, script message or API hook, action callback, projectile `on_hit`, resume of a replaced script or of a task, replaced script's message handler, or console line, and the budget covers everything it calls. The first part of a task, which `obm.task.run` runs at once, shares the budget of the code that called it. Callbacks that run inside it (an engine hook the callback triggers) share the same budget.

When the budget runs out, the callback is aborted with the error `instruction limit exceeded`. `pcall` cannot catch it and continue: every further instruction raises the error again until control is back in the engine. A long job should be split over frames, for example in a coroutine resumed from `frame`.

Lua disables debug hooks while running `__gc` finalizers, so the instruction budget cannot interrupt a loop inside one. For that reason, `setmetatable` refuses any metatable that has a `__gc` field.

The budget counts Lua VM instructions. A library function written in C runs whole once called and counts as one instruction. `string.find`, `match`, `gmatch` and `gsub` with a pattern that backtracks heavily (`(".-"):rep(10) .. "x"` against a long string without an `x`) take time that grows with the string's length to the power of the number of `.-` and `.*` items, and can hold the frame for minutes.

### Memory

All mods share one Lua heap of at most 256 MB. An allocation beyond it raises `not enough memory` in the mod that asked for it.

## Error behaviour

- A syntax error in an entry file stops that mod's file from running; other mods load normally.
- An error while an entry file runs stops the rest of that file. Listeners it registered before the error stay registered.
- An error in a callback ends that call. The error is logged with the mod id and the context (the event name, `action`, `hook_api` and so on): the SDL log gets the message with a stack traceback, the F12 console its first line. The next call runs normally.
- A listener, hook, action or coroutine that raises 5 errors is switched off until the next reload, with a message in the console. Other callbacks of the same mod keep running.
- A replaced script whose coroutine raises an error, or returns, stays stopped for the rest of the scene; the original script does not run in its place.
- A task (`obm.task.run`) that raises an error ends. The error is logged with the context `task <id>`.
- An API function called with arguments of the wrong type raises an error (`bad argument #2 to 'set_pos'`), and so do an `obm.api` call with wrong arguments, `obm.scripts.hook_api` with an unknown interface name, and `obm.storage.write` with a value larger than 1 MB as JSON. Functions that look something up return `nil` or `false` when it is not there (an unknown ref, no player in the menu); they do not raise.
- A message hook that raises an error does not block the message.

## Limits

| What | Limit |
| --- | --- |
| Mods listed | 64 |
| Entries scanned per mods folder | 256 |
| File in a package | 256 MB unpacked |
| Archive entries | Compression ratio at most 1032; Zip64 and encrypted entries are rejected |
| JSON files (`mod.json`, contracts, layouts, storage values) | 1 MB, nesting depth 64, 1,024 members per object, 131,072 values in all |
| Settings per mod | 32 |
| Bindings per mod | 8, each with 2 keys and 1 gamepad button |
| Debug overlay tabs | 16, all mods together |
| Choices per choice setting | 8 |
| Levels per mod | 8 |
| Dependencies, conflicts per mod | 8 each |
| Mod id, string setting | 63 characters |
| `.glb` model | 65,535 vertices, 1,048,576 indices, 256 primitives, textures up to 4096 x 4096 |
| `obm.api` strings | 256 different strings per scene, 4,096 bytes each |
| Event listeners and interceptors | 256, all mods together |
| Script message hooks | 64 |
| Script API hooks | 64 |
| Replaced scripts | 64 |
| Disabled-script entries | 64 |
| Replaced-script coroutines in a scene | 128 |
| Tasks (`obm.task`) | 32 per mod, 128 in all |
| HUD images | 32, each at most 4096 x 4096 |
| Actions | 32 |
| `obm.ui` windows, popups and disabled blocks open at once | 32 |
| Ghosts | 16, each up to 3,600 frames (6 minutes at the 0.1 s recording rate) |
| Patrols | 32, each up to 12 points; 32 more with `pathfind` |
| People locked by `obm.ai.play_anim` | 64 |
| Names `obm.ai.anims` returns | 4,096 |
| Sound emitters attached with `obm.audio.attach` | 16 |
| Pause map icons and labels (`obm.map`) | 64 in all, ids up to 47 bytes; the map shows 256 icons and as many labels as the level has map texts |
| Objectives (`obm.mission.add_objective`) | 6 per mission, the level's own included |
| Dynamic lights | 16 |
| Enforcer and ally tags | 64 |
| Invulnerable actors | 64 |
| Projectiles | 32 |
| Props | 128 |
| Model replacement prims | 256 |
| `obm.draw3d` shapes per frame | 2,048 lines and 4,096 triangles |
| Instructions per call from the engine | 500,000 |
| Lua heap | 256 MB |
| UDP sockets | one per mod, 8 in all |
| UDP payload | 1,400 bytes |
| Contract targets | 4 |

Functions that would go over a limit return `false` (`obm.props.spawn`, `obm.lights.add_point`, `obm.actions.register`, `obm.projectiles.spawn`, `obm.ghost.play`) or raise an error (`obm.on`, `obm.intercept`, `obm.task.run`, `obm.scripts.on_message`, `hook_api`, `replace`, `disable`).

## API versioning

`schema_version` in `mod.json` says which manifest format and API the mod was written for. The current version is 1, and a mod without the field is treated as version 1. A mod with a higher version than the port knows still loads, with a warning on its card, since it may use fields or functions this build does not have.

There is no version number to query from Lua. A mod that wants to run on builds with and without a function can test for it: `if obm.ui.same_line then ... end`.

## Security model

What a mod can do:

- Read and change the running game through `obm`, including any of the 716 script interfaces through `obm.api`. A mod can kill characters, change money on the profile, end missions, and block the mission scripts' messages and calls. Install mods you trust.
- Read files of active mods (its own and others') through the API functions that take a path.
- Write files only through `obm.storage`, into `mod_saves/<its id>/`, and its settings through `obm.config.set`. The key becomes a file name, so it is limited to letters, digits, `_`, `-` and `.`, with no `..`.

What a mod cannot do:

- Open, list or write other files: `io`, `os`, `package`, `debug`, `dofile` and `loadfile` are missing, `load` takes only text, and paths given to the API are looked up inside mod packages only.
- Run bytecode, which could bypass the VM's checks.
- Change another mod's Lua state, or the string metatable.
- Pass raw memory addresses to the engine: `obm.api` only calls interfaces whose parameters are integers, floats and strings, and a ref given to `obm.world`, `obm.ai` and the other tables is looked up in the game's object table before it is used.
- Freeze the game with a Lua loop (the instruction budget; a C library function such as pattern matching is not covered, see [Instruction budget](#instruction-budget)) or use unbounded memory (the 256 MB heap).
- Use the network unless the player allows it.

`obm.api` is the exception to the checks above: it calls the script interfaces as the compiled mission scripts do, and they trust their arguments. An integer that an interface takes as an object ref is not checked against the object's class, and an index is not checked against the table it indexes, so a wrong call can crash the game or corrupt its state (`obm.api.Silevelcontrol__Settargetnum(ref, 100000)` writes past the level's target table). Use the `obm` tables where they cover what you need.

Networking is off by default. Set `game.allow_mod_networking` to true in the configuration or set `OPENBLOOD_ALLOW_NET=1` for a run to enable UDP. Even then, each mod has at most one UDP socket; `obm.net.send` accepts only numeric IPv4 addresses or `localhost`, and only loopback (127.0.0.0/8), private (10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16) and link-local (169.254.0.0/16) destinations; packets from other sources, and packets longer than 1,400 bytes, are dropped; there is no DNS. Mods can reach machines on the local network only.

Safe mode (`--no-mods` or `OPENBLOOD_NO_MODS=1`) does not scan the mods folders, so a broken mod cannot affect a run started that way. Only the built-in mods shipped with the port run.

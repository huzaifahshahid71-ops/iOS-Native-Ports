# API reference

[`port/modsdk/obm.lua`](../../port/modsdk/obm.lua) declares everything on this page for the Lua language server; [Editor support](README.md#editor-support) sets it up.

Conventions:

- Positions and distances are in world units, which are centimetres; Y is up. Speeds are units per second, accelerations units per second squared.
- Times are in seconds.
- Angles are in degrees, except `obm.draw3d.avatar`'s yaw, which is in radians.
- Refs are integers that name game objects (`ZGEOM` refs). `0` is no object.
- HUD, `draw3d`, ghost and projectile colours are integers `0xRRGGBB`, such as `0xc81822`. Light colours (`obm.lights.set_global`, `add_point`, `add_spot`) and atmosphere tints are three numbers r, g, b, with 1.0 as full or neutral. Alpha is a number from 0 to 1.
- HUD coordinates are pixels from the top-left corner of the game picture; `obm.hud.size()` gives its size.
- Optional arguments are in brackets, with their defaults.

## Core

| Function | Description |
| --- | --- |
| `obm.log(text)` | Writes `[mod:<id>] text` to the SDL log |
| `obm.warn(text)` | The same as a warning |
| `obm.on(event, fn)` | Registers a listener (see [Lifecycle and event order](lua.md#lifecycle-and-event-order)) |
| `obm.off(event, fn)` | Removes a listener this mod registered with that event and function; `true` when one was found |
| `obm.intercept(name, fn)` | Asks `fn` before the game applies damage (`"damage"`, `"player_damage"`), lets a person see through 47's disguise (`"suspicion"`), picks up (`"pickup"`), changes clothes (`"disguise"`) or credits a kill (`"kill"`), and does what it answers; see [Intercepts](lua.md#intercepts) |
| `obm.unintercept(name, fn)` | Removes an interceptor this mod registered; `true` when one was found |
| `obm.reload()` | Reloads all mods at the start of the next frame |
| `require(name)` | Loads a module from the mod's package (see [The Lua environment](lua.md#the-lua-environment)) |

## obm.scene, obm.gamemode, obm.level

| Function | Returns and description |
| --- | --- |
| `obm.scene.name()` | The scene's base name, such as `"M05_Main"`, or `""` |
| `obm.scene.is_gameplay()` | `true` when a scene is loaded and its name contains `_main` and not `hideout` |
| `obm.scene.load(path)` | Starts loading a scene, such as `"M05/M05_Main"` or `"Hideout/Hideout_Main"`. A path of 260 bytes or more raises an error. |
| `obm.scene.loading()` | `true` while a scene is being unloaded or loaded, with the base name of the scene being loaded when it has one; `false` once it is loaded. A load runs inside one frame, so Lua sees it from the request to the first frame of the new scene. |
| `obm.scene.menu_open()` | `true` while one of the game's menus is open: the pause menu, the inventory and map screens, briefings |
| `obm.gamemode.active()` | The active gamemode's id, or `nil` for the campaign |
| `obm.gamemode.quit_to_launcher()` | Ends the game at the end of the frame. Returns to the originating gamemode page, including [Lua launcher pages](manifest.md#lua-launcher-pages), or to the main menu for other games. |
| `obm.level.active()` | The id of the custom level being played, or `nil` |
| `obm.level.info()` | `{ id, title, base_scene, briefing, mod_id, mission }` of that level, or `nil`; `mission` is the level's mission file or `""` |
| `obm.level.load_json(path)` | A JSON file from the mods, as a Lua value, or `nil` |

## obm.config, obm.storage

| Function | Returns and description |
| --- | --- |
| `obm.config.get(key [, default])` | The setting's current value: boolean, integer, number, or string for choice and string settings. `default` (or `nil`) when the mod declares no such setting. |
| `obm.config.set(key, value)` | `true` when the value was stored and saved under `mods.configs.<id>` in `obm.config.json`. The type must match: a boolean for bool, a number for int and float (clamped), a string for string settings, one of the choices for choice. |
| `obm.storage.read(key)` | The saved value. If the primary file fails, returns the backup value and `"recovered"`, or `nil` and `"missing"` or `"invalid"`. |
| `obm.storage.write(key, value)` | `true` when written to `mod_saves/<id>/<key>.json`. A flushed temporary file replaces the old one. The last readable version stays in `.json.bak`. Use distinct keys for save slots. `key`: 1 to 63 characters of letters, digits, `_`, `-`, `.`, no `..`. Raises an error when the value is larger than 1 MB as JSON, holds more than 131,072 values in all (a table that contains itself counts once per path to it), or has a table with more than 1,024 string keys: the limits `obm.storage.read` can read back. |
| `obm.storage.delete(key)` | `true` when the stored value and backup were removed |
| `obm.storage.keys()` | The keys this mod has stored, sorted |

`obm.config` and `obm.storage` always act for the mod whose environment they belong to, whichever mod's callback is running. Storage converts values to JSON: a table whose keys are 1..n is an array, any other table an object with its string keys (other keys are dropped), to a depth of 32. Functions and other non-JSON values become `null`. Whole numbers read back as integers.

## obm.task

A task is a function that runs across frames: it can wait for game time, real time or frames, then carry on where it stopped. Tasks resume once a frame, just before `frame` fires, while a scene is loaded. Each resume gets its own instruction budget, as an event listener does.

| Function | Returns and description |
| --- | --- |
| `obm.task.run(fn, ...)` | The new task's id. Calls `fn(...)` as a task at once; the call returns when the task first waits or ends. A mod has at most 32 tasks and all mods 128; past that it raises an error. |
| `obm.task.wait([seconds=0])` | Inside a task: waits for that much game time. Game time stops while the game is paused and follows the time scale, as the `frame` event's `dt` does. `wait()` waits for the next frame. |
| `obm.task.wait_real([seconds=0])` | Inside a task: waits for that much real time |
| `obm.task.wait_frames([n=1])` | Inside a task: waits for `n` frames, counting frames while the game is paused |
| `obm.task.cancel(id)` | `true` when one of this mod's tasks had that id and is now stopped. A task cannot cancel itself; it returns instead. |
| `obm.task.list()` | Array of `{ id, running, wait, left }` for this mod's tasks: `wait` is `"seconds"`, `"real_seconds"`, `"frames"` or `"none"`, and `left` the seconds or frames until it resumes |

The wait functions raise an error outside a task, and in a coroutine that a task starts itself. A bare `coroutine.yield()` in a task waits one frame. Tasks end when the scene goes away and when the mods reload.

```lua
obm.on("scene_loaded", function()
  obm.task.run(function()
    obm.task.wait(5)
    obm.mission.show_info("Five seconds in")
  end)
end)
```

## obm.json, obm.locale

| Function | Returns and description |
| --- | --- |
| `obm.json.encode(value [, pretty=false])` | `value` as JSON text, indented when `pretty` is true. A table whose keys are 1 to n is an array, any other table an object with its string keys (other keys are left out); an empty table is `{}`. Functions, userdata, NaN and infinities become `null`, and so do tables nested deeper than 32. More than 131,072 values, or a table with more than 1,024 string keys, raises an error. |
| `obm.json.decode(text)` | The value, or `nil, message` for text that is not JSON, is larger than 1 MB or goes past the [JSON limits](lua.md#limits). `null` becomes `nil`, so it leaves a hole in an array; whole numbers become integers. |
| `obm.locale.get(key)` | The loaded scene's text for a key such as `"AllLevels/Interface/Buttons/Yes"`, as stored, or `nil` when the scene has no such string. Keys match without regard to case. Folders and keys longer than 255 bytes give `nil`. |
| `obm.locale.language()` | `"en"`: the game's text is English only, on the disc and on the PC |

## obm.world

| Function | Returns and description |
| --- | --- |
| `obm.world.player()` | `nil` without a player, or `{ ref, x, y, z, fx, fz, alive, health, health_frac, tension, tension_level, suspicion_level, trespassing, recorded, weapon, firearm, weapon_detectable, weapon_disallowed, ammo_mag, ammo_reserve, ammo_capacity, suit_only, outfit, money, difficulty, room }`. `fx, fz` is the ground direction 47 faces (a unit vector, as the pause map draws him); `health_frac` (0 to 1) and `tension` (0 to 100) are the game's health bar and suspicion meter as drawn; `tension_level` is the highest interest level a watching actor holds (0 to 5) and `suspicion_level` its name: `neutral`, `interesting`, `strange`, `suspicious`, `threatening` or `dangerous`; `trespassing` is true in a restricted area (the test the level scripts' `Ishitmantrespassing` makes); `recorded` is true while security footage of 47 exists; `weapon` is the right-hand item's template name or `""`; `firearm` is true when that item fires projectiles; `weapon_detectable` is true when a search would find it; `weapon_disallowed` is true when guards who see it in hand take 47 as armed, because his outfit allows no weapons (the fibre wire counts); `ammo_mag` and `ammo_reserve` are the rounds in the magazine and carried besides, and `ammo_capacity` a full magazine (0 without a firearm); `outfit` is the name of the outfit 47 wears (`HitmanTemplate` for his suit); `suit_only` is false once a disguise was used; `difficulty` is the profile's difficulty level; `room` is the name of the room 47 is in, or `""`. |
| `obm.world.actors()` | Array of actor tables for every actor except 47 |
| `obm.world.map_icons()` | Pass `{ animals = true }` to include `animal` and `dead_animal` markers. The pause map's live icons, as the map shows them on the current difficulty (47 and the map legend's sample icons left out): an array of `{ kind, role, type_id, ref, x, y, z, fx, fz, current }`. `type_id` is the resolved numeric `CMapObject` type used for draw order. `kind` is `person`, `dead`, `target`, `point_of_interest` or `exit`. `obm.world.map_icons({ navigation = true })` adds the map's navigation symbols: `stairs`, `stairs_up`, `stairs_down`, `ladder`, `elevator`, `sewer`, `power_switch`, `vehicle`, `helicopter`, `pickup`, `guard_quarters` and `ica` (the agency's places); `role`, for people and bodies, `guard`, `police`, `civilian`, `vip`, `target` or `optional_target` (`""` otherwise); `ref` is the icon's object, or the person carrying an item the map marks; `fx, fz` the ground direction that object faces; `current` is true for the icons on the map (floor) 47 is on, the only ones the pause map shows with it. |
| `obm.world.map_labels()` | The pause map's room and area names, as the map shows them in the current language: an array of `{ text, x, y, z, current }` in world coordinates; `current` is `true` for the labels of the map 47 is on (his floor) |
| `obm.world.actor(ref)` | The actor table, or `nil`. Fields: `ref, name, x, y, z, alive, dead, sedated, health, role, species, room, outfit, weapon, weapon_class`. `role` is `target`, `optional_target`, `guard`, `police`, `vip`, `civilian` or `other`; `species` is `human`, `dog`, `rat`, `corpse`, `wheelchair` or `other`; `room` is the current room's name or `""`; `outfit` is the outfit they wear (`""` for ordinary clothes 47 cannot take); `weapon` and `weapon_class` are their gun's template and class, or `""`. |
| `obm.world.set_actor_role(ref, role)` | `true` on success. Roles as above (`enemy` means `guard`); the map icon and the level's target table are updated. |
| `obm.world.set_actor_hp(ref, hp)` | `true` on success; sets the actor's hitpoints |
| `obm.world.items()` | Array of `{ ref, name, template, type, class, x, y, z, is_weapon, owned, state }` for every item outside containers; `type` is the game's item type number and `class` its [item class](#item-classes) |
| `obm.world.item_templates()` | Array of `{ ref, name, type, class, is_weapon }` for every item template the scene loads: its level items and its weapons, equipment and ammunition groups |
| `obm.world.spawn_item(template, x, y, z [, yaw=0])` | The new item's ref, or `nil` when the scene has no such template. The item lies at `(x, y, z)` turned `yaw` degrees, as if placed in the level. |
| `obm.world.outfits()` | Array of `{ ref, name, group, quality, suit }` for every outfit the scene defines, 47's suit included (`suit` true). `group` is the disguise group (guards of one group recognise each other); `quality` is the dress quality, 4 for 47's suit. |
| `obm.world.set_actor_weapon(ref, template)` | `true` when the person now carries a gun of that template; works before and after they have drawn one |
| `obm.world.swap_items(ref_a, ref_b)` | `true` when both are items no one carries; swaps their positions |
| `obm.world.ref(name_or_path)` | The ref of the object with exactly that name (case-insensitive, the first one found), or, for a name with a `\`, of the object at that scene path (`"ROOT\Level\Exit"`, as the scene's properties name objects); `nil` when there is none |
| `obm.world.find_geom(pattern)` | The ref of the first object whose name contains `pattern` (case-insensitive), `0` if that object has no game object, or `nil` |
| `obm.world.light_links(ref)` | Current scene lighting links as an array of `{ ref, name }`. A mesh lists its lights and a light lists the geometry it affects. An unknown ref returns `nil`. |
| `obm.world.nearby_geoms([max_dist=1500])` | Up to 64 `{ name, dist, x, y, z }` for named objects with a mesh within `max_dist` of 47 |
| `obm.world.interactables([max_dist=1000])` | The objects with an action 47 could use, wherever he stands, within `max_dist` of him: an array of `{ ref, x, y, z, dist, pickup }`. Doors, switches, elevator panels, the places to put a bomb or an item, items to pick up (`pickup` true) and the like; people, 47 and items someone carries are left out. `x, y, z` is the object's centre. |
| `obm.world.traversal_guides()` | The active climbable windows and drainpipes: an array of `{ kind, x, y, z, corners, models }`, `kind` `"window"` or `"drainpipe"`, `x, y, z` the centre, `corners` the four world-space corners of the face 47 climbs, and `models` the refs of the drainpipe's or window's own meshes (pipe; frame, glass and shutters), for `obm.fx.highlight_overlay`; empty where the level draws the window as part of a wall. A window's face and models are its opening, above the guide's box (which is the wall under the sill). |
| `obm.world.get_pos(ref)` | `x, y, z`, or nothing for an unknown ref |
| `obm.world.set_pos(ref, x, y, z [, yaw])` | `true` when the object exists; moves it. A NaN or infinite coordinate raises an error. Actors and 47 are moved with their path-following state, as the game's own teleports do, so they stay where they are put. With `yaw`, 47 or a person is also turned, as `set_yaw` does. |
| `obm.world.set_yaw(ref, degrees)` | `true` when 47 or the person was turned; `false` for other objects. The yaw is the ground direction they face, in degrees: 0 faces +Z, 90 faces +X, so they face `(sin yaw, cos yaw)` as `fx, fz`. A person's own script may turn them again. |
| `obm.world.set_actor_outfit(ref, outfit)` | `true` when the person's model changed, or `false` and a message. `outfit` is an outfit's ref or name (`obm.world.outfits()`) or another person's ref. Only the model changes: the person's role, disguise group and behaviour stay. An outfit is 47's disguise model, so the person also gets 47's head; another person's ref copies that person's whole look, their head included. A body in a bag is refused. |
| `obm.world.give_actor_item(ref, template)` | The new item's ref, or `nil`. Puts an item of a template the scene loads (`obm.world.item_templates()`) in the person's inventory. |
| `obm.world.take_actor_item(ref, item)` | `true` when the person carried the item; it leaves them and lies at their feet. Their gun is taken as `obm.ai.drop_weapon` takes it. |
| `obm.world.actor_items(ref)` | `nil` for anything but a person (47 is not one), else an array of `{ ref, name, template, type, class, weapon }`: the gun first (`weapon` true) when they still own it, then their inventory |
| `obm.world.explode(x, y, z [, radius=450, damage=120, force=35])` | Number of actors hit. Damage falls off to 0 at `radius`; an actor whose hitpoints it exceeds dies and is thrown with `force`. Shakes the camera. |
| `obm.world.distract(x, y, z [, radius=800])` | Number of living actors within `radius` sent the `Investigate` message |
| `obm.world.raycast(x1, y1, z1, x2, y2, z2)` | `nil`, or `{ hit = true, x, y, z, nx, ny, nz, dist, ref, name, is_actor }` for the nearest hit against sight collision, actors (a 42-unit capsule around each) and props (`name` is `"prop:<id>"`, `ref` is 0) |
| `obm.world.doors()` | All doors with their reference, name, position, lock state, open state and signed swing fraction (`openness`). |
| `obm.world.door(ref)` | Current state of one door. Returns nil for other objects. |
| `obm.world.set_door(ref, action[, operator])` | `true` on success. `"open"` unlocks and opens, `"close"`, `"lock"` closes and locks, `"unlock"`. On open, the optional operator supplies the side of approach. It defaults to the player. |
| `obm.world.cameras()` | Array of `{ ref, name, x, y, z, online, range }` for security cameras |
| `obm.world.set_camera_disabled(ref, disabled)` | `true` on success; switches the camera off or on |
| `obm.world.trigger_alarm(on)` | Number of objects named `*alarm*` or `*siren*` sent `FireAlarmOn` or `FireAlarmOff` |
| `obm.world.object(ref)` | `nil` for an unknown ref, or `{ ref, name, class, parent, path, x, y, z, matrix, local_pos, local_matrix, bounds, radius, hidden, active, dynamic, static, collision, has_object, group }`. `class` is the game's class name (`"ZHM3Actor"`, `"CDoor"`), absent for level geometry without a game object. `x, y, z` and `matrix` (9 numbers, the forward axis last) are in world space, `local_pos` and `local_matrix` relative to `parent`. `bounds` is `{ min = { x, y, z }, max = { x, y, z } }` in world space. `collision` is the low byte of the collision mask. |
| `obm.world.root()` | The ref of the scene's root group, or `nil` without a scene |
| `obm.world.children([ref=0])` | Array of the refs directly inside the group `ref` (the root for 0); empty for an object that is not a group, `nil` for an unknown ref |
| `obm.world.scene_path(ref)` | The object's path from the root (`"ROOT\Level\Exit"`), the form `obm.world.ref` accepts |
| `obm.world.props(ref)` | The game object's properties as an array of `{ name, class, type, value, writable }`, most derived class first, or `nil` for an unknown ref or level geometry. These are the fields the level files and saved games store. `class` is the class that declares the property and `type` its C++ type. `value` is absent where the type is not supported or the game has no way to read the property (its getter is a stub that stops the game), and `writable` is false where its setter is such a stub. |
| `obm.world.get_prop(ref, name)` | The property's value, or `nil, message`. Names are matched without regard to case; the most derived class's property wins. |
| `obm.world.set_prop(ref, name, value)` | `true`, or `false, message`. See below for the types that can be set. |
| `obm.world.path(x1, y1, z1, x2, y2, z2)` | `points, cost` from the game's pathfinder, or `nil` when either end is off the walkable graph or no route joins them. `points` is an array of `{ x, y, z }`. Reservations by other actors are ignored. |
| `obm.world.rooms()` | Array of `{ ref, name, outside, bounds }` for every room except backdrops. `bounds` is `{ x, y, z, hx, hy, hz }`: the centre of the room's geometry in world space and its half size along the room's own axes. |
| `obm.world.room_at(x, y, z)` | The room table for the room holding the point, the one the game picks for an actor standing there, or `nil` |
| `obm.world.ground_height(x, z [, y_from=100000])` | `y, ref` of the first floor below `y_from`, using the line test that bullets fired into the ground use, or `nil` |
| `obm.world.actors_near(x, y, z, radius)` | Array of actor refs, 47 left out, within `radius` of the point, nearest first; at most 256 |

Property names are the decompiled game's member names: `m_szKeyCard` for a field (`CDoor`'s key card), and `Position` or `Visible` for a property the game reads and writes through a get and set function (`ZGEOM`'s `Position`, `CDoor`'s `AutoClose`). Values convert as follows:

| C++ type | Lua value | Can be set |
| --- | --- | --- |
| `float`, `TIMETYPE` | number (`TIMETYPE` in seconds) | yes |
| `int`, `unsigned int`, `char`, `short` and unsigned forms, `ZCOLOR` | integer, checked against the type's range | yes |
| `bool` | boolean | yes |
| `ZRTString` | string | yes |
| `ZFILENAME`, `ZANIM` | string | no |
| `ZGEOMREF` | ref, 0 for none | yes |
| `float[N]`, `int[N]`, `unsigned int[N]`, `ZGEOMREF[N]` | array of N values | yes, as a table of exactly N values |
| enum | the value's name, or the number when it has none | yes, by name or by a number the enum defines |
| `REFTAB`, `REFTAB32` | array of refs | no |
| pointers to objects (`ZGEOM *`, `ZHM3Actor *`, `ZROOM *` and similar) | ref | no |
| `ZAUDIOREF`, `ZMsg` | integer | no |
| get and set properties of type `bool`, `float`, `ZCOLOR`, `float[3]`, `float[4]`, `float[9]` | as above | yes, through the game's set function |
| get and set properties of type `int`, `unsigned int`, `ZGEOMREF`, strings | as above | no |

Setting a ref property checks that the new ref names an object of the same class as the current one, or a class derived from it. A ref property that holds no object can only be set to 0, since the kind of object it takes is not known. A field changes in place and the game sees the new value the next time it reads it; many fields are read only when the level loads, so setting them later changes nothing. `tools/port/property_names.py` builds the table of names from `src/hitman3/hitman3/hm3properties.cpp`.

## obm.map

Icons and labels a mod adds to the pause map. The map draws them after its own, on the map (floor) their object is on. Each has an id; adding under an id in use replaces that entry. A mod's entries end when the scene unloads, and saved games do not keep them.

| Function | Returns and description |
| --- | --- |
| `obm.map.add_icon(id, ref, kind [, override])` | Pass `true` to replace an existing icon on the pause map and in `world.map_icons` while keeping the actor’s role. Removing the entry restores the original icon. Returns `true`, or `false` and a message. The map's icon `kind` at the object, which it follows. `kind` is one of `guard`, `police`, `civilian`, `vip`, `target`, `optional_target`, `animal`, `dead_guard`, `dead_police`, `dead_civilian`, `dead_vip`, `dead_target`, `dead_optional_target`, `dead_animal`, `point_of_interest`, `exit`, `stairs`, `stairs_up`, `stairs_down`, `ladder`, `elevator`, `sewer`, `power_switch`, `vehicle`, `helicopter`, `pickup`, `guard_quarters` or `ica`; another raises an error. |
| `obm.map.add_label(id, ref_or_xyz, text [, color=0xffffff])` | `true`, or `false` and a message. `text` drawn at the object, or at `{ x, y, z }` (also `{ [1], [2], [3] }`), centred, in the style of the level's map texts; only its first 126 bytes are used. A point must lie in a room. The level gives the map a fixed number of text slots and its own labels come first, so a label that finds none left is not drawn. |
| `obm.map.remove(id)` | `true` when an entry had that id |
| `obm.map.clear()` | Removes every entry |

## Item classes

`class` sorts items by what they do: `fiber_wire`, `poison` (poison syringes and poisons), `sedative` (sedative syringes, chloroform, ether, the stun gun and tranquiliser rifle), `explosive` (remote mines, exploding flasks), `detonator`, `pistol`, `smg`, `shotgun`, `rifle`, `sniper`, `melee` (knives, hammers, bats and the other close-combat weapons), `lockpick`, `key` (keys and keycards), `ammo`, `equipment` (vests, binoculars, painkillers, adrenaline), `coin`, `food`, `container`, `mission` (a level's own story items), `other` and `none`.

## obm.player

| Function | Returns and description |
| --- | --- |
| `obm.player.get()` | The same as `obm.world.player()` |
| `obm.player.get_health()` | 47's hitpoints, or 0 without a player |
| `obm.player.set_health(hp)` | `true` on success |
| `obm.player.heal([amount=100])` | `true` on success; heals like the game's medkits |
| `obm.player.give_money(delta)` | The new balance (0 without a profile); `delta` may be negative |
| `obm.player.give_item(template)` | `true` when the request was queued. The item is added a moment later if the scene loads an item template with that exact name (case-insensitive), such as `"Custom_Pistol"`, `"Equip_LockPick_01"` or `"CC_Syringe_Poison_01"` (`obm.world.item_templates()` lists them); otherwise nothing happens (the F10 or Shift+F1 debug overlay shows why). |
| `obm.player.grant_item(template [, remaining])` | Adds a loaded template now. Returns its item ref or `nil` and `no_inventory`, `unavailable`, `refused` or `unsupported`. Only syringes accept `remaining` (0–2). The level tracks doses per type, so copies share a count. |
| `obm.player.inventory()` | Each entry has `ref, name, template, type, class, state, quantity`. The quantity is 1 per object or the amount in an ammunition stack. Items with a magazine or syringe counter also report `remaining` and `capacity`. |
| `obm.player.remove_item(ref)` | `true` when 47 carried the item; it leaves his inventory |
| `obm.player.set_ammo(magazine [, reserve])` | `true` when 47 holds a firearm. Sets the rounds in its magazine, at most a full one (dual pistols get both), and with `reserve` the rounds he carries for it besides; the HUD shows the new counts. |
| `obm.player.outfit()` | `{ ref, name, group, quality, suit }` of the outfit 47 wears (as `obm.world.outfits()`), or `nil` |
| `obm.player.get_forward()` | `fx, fy, fz`, 47's facing as a unit vector (the way he looks, as `obm.world.player()`'s `fx, fz`), or `nil` |
| `obm.player.set_disguise(ref_or_name)` | `true` when 47 now wears the outfit: an outfit's ref or name (`obm.world.outfits()`), or a person's ref for the outfit they wear. The change is instant, without the animation, and counts for the guards as any change of clothes does. |
| `obm.player.give_default_weapons()` | Gives 47 the mission's default weapons; `true` when there is a player |
| `obm.player.aim_target()` | The ref of the living person under the crosshair while 47 aims, or `nil` |
| `obm.player.weapon_state()` | `nil` unless 47's right hand holds a firearm, else `{ magazine, capacity, spare, reloading, auto_reload }`: the rounds in its magazine and a full magazine, `spare` true when he carries rounds for it (or ammunition is infinite), `reloading` true while he reloads, and `auto_reload` false when the Reprisal weapons mod's **Manual reload only** keeps an empty magazine from reloading by itself |
| `obm.player.ammo_warning()` | Reprisal's ammunition warning for the weapon in 47's right hand, `"RELOADING"`, `"RELOAD"`, `"NO AMMO"` or `"LOW AMMO"`, and whether it pulses; `nil` when there is none |
| `obm.player.last_stand()` | `nil` unless the Reprisal weapons mod's **Scaled last stand** is running, else `{ elapsed, duration, needed, kills, skip_shown, skip_key }`: seconds of game time since it began and in all, the head shots that end it and those made, whether the skip prompt shows (716 ms after the start) and its key (`"START"` or `"ESC"`) |
| `obm.player.walk_to(x, y, z [, run=false])` | `true, waypoints`, or `false, message` when 47 cannot be controlled. Walks 47 to the point along a route from the game's pathfinder (the one the guards use), as the left stick would: a pushed stick walks, a full one runs where running is allowed. It opens unlocked closed doors on the route as it reaches them. Without a route (a point off the pathfinder's floor) it heads straight there. The walk ends at the point, at a locked door, when 47 makes no progress for 2 seconds after 8 new routes, or when 47 loses control (a cut sequence, death); `state().last_result` says which: `"arrived"`, `"door_locked"`, `"stuck"`, `"interrupted"` or `"stopped"`. While it walks, the game reads 47's controls from the pad, and the player's left stick is ignored. |
| `obm.player.stop()` | Ends `walk_to`, `face` and `aim_at` |
| `obm.player.is_walking()` | `true` while a `walk_to` runs |
| `obm.player.face(ref)`, `obm.player.face(x, y, z)` | `true` when started: turns 47 on the spot toward the object or point with a slight push of the stick, for up to 90 frames |
| `obm.player.aim_at(ref)`, `obm.player.aim_at(x, y, z)` | `true` when started: turns the third-person camera, and so the crosshair, until it points at the point (a person's chest for a person's ref), for up to 60 frames. `false, message` in other cameras. |
| `obm.player.actions()` | The entries of the game's action list and pickup list now, cancel left out: an array of `{ index, kind, action, text, ref }`, `kind` `"action"` or `"pickup"`, `action` named as in `obm.hud.actions`, `ref` the object it acts on (0 for none) |
| `obm.player.interaction_targets()` | The refs of the objects in the game's action list and pickup list now, the action list first: what 47 could act on from where he stands |
| `obm.player.do_action(index)` | `true` when queued: carries out entry `index` of `obm.player.actions()` as the action button does, during the game's next menu update |
| `obm.player.use(ref)` | `true` when queued: carries out the first entry of the action or pickup list for that object; `false, message` when the lists have none for it (47 is too far, or facing away) |
| `obm.player.equip(ref)` | `true` when queued: takes the item from 47's inventory into his hand, as choosing it in the inventory does |
| `obm.player.holster()` | `true` when queued: puts away what 47 holds, as the holster button does |
| `obm.player.crouch(on)` | `true` on success. Holds the crouch control down (`true`) or lets it go (`false`) until changed or the scene unloads. `false, message` when 47 cannot be controlled. |
| `obm.player.fire()` | `true` when queued: presses the fire control for one game frame, as a tap of the trigger does. `false, message` when 47 holds no firearm. |
| `obm.player.state()` | `nil` without 47, else `{ stance, moving, walking, running, crouching, turning, dragging, aiming, firing, on_ladder, climbing, on_guide, busy, cutscene, controls, dead, movement, vx, vy, vz, speed, right_hand, left_hand, command, aim_command, last_result, request }`. `stance` is `"standing"` or `"crouching"`; `busy` is true during a climb, a ledge walk, a window, a ladder or another linked action; `controls` is false while the game holds his controls. `movement` names the game's current movement: `"base"`, `"stand"`, `"animation"`, `"guide"`, `"fall"`, `"human_shield"`, `"climb_wall"`, `"wall_hug"`, `"climb_onto"`, `"pass_obstacle"`, `"climb_window"`, `"pull_up"`, `"carry_body"`, `"ladder"`, `"drainpipe"`, `"dead"`, `"kill_lineup"`, `"cut_sequence"`, `"dialog"`, `"jump_balcony"`, `"m13_table"` or `"other"`. `vx, vy, vz` and `speed` (horizontal) are in units per second of game time, measured over the last frame. `right_hand` and `left_hand` are `{ ref, name, template, type, class }` or absent. `command` is `"walk"`, `"face"` or `""`, with `waypoint`, `waypoints` and `pathfinding` during a walk; `last_result` is how the last command ended (also `"facing"`, `"aimed"`, `"timeout"`, `"lost_target"` or `"camera"`); `request` is `"pending"` while a queued `use`, `do_action`, `equip` or `holster` waits, then `"done"`, `"refused"` or `"expired"` (not carried out within 30 frames, for example while a menu is open or 47 is climbing). |

The control functions drive 47 through his own controls, so the game decides what he does with them: a route can be blocked by people or furniture, and an action can be refused. They need a mission with 47 in control, and act from the start of the next frame.

## obm.mission, obm.rating, obm.difficulty

| Function | Returns and description |
| --- | --- |
| `obm.mission.set_custom_rules(on)` | While on, the stock mission completion and failure are suppressed (the level's scripts and the engine can no longer end the mission), so the mod must end it with `complete` or `fail`. Reset to off at every scene unload; call it in `scene_loaded`. |
| `obm.mission.complete()` | Completes the mission, even with custom rules on |
| `obm.mission.complete_all()` | Completes every open objective and then the mission, as the PC version's cheat does; `true` in a mission |
| `obm.mission.hold([opts])` | Holds the mission: from the next frame drawn, black covers the gameplay scene, under what the mods draw on the HUD (so a mod can show its own card over it), and 47's controls are locked as the game's dialogues lock them, while the game runs on. Use it to set a mission up unseen: teleport 47, change his outfit or loadout, move the camera. The hold outlasts a scene load, so a mod can hold before `restart` or `obm.scene.load`, or in `init` for the first mission of a gamemode's game (a scene can draw its first frame before `scene_loaded`); it covers only gameplay scenes, not menus or the loading screen, and the fade-out when a held scene changes goes straight to black. It steps aside while a movie plays in the mission (such as A Dance with the Devil's opening), and its timeout waits for the movie. It ends with `release`, when the mods stop, or after `opts.timeout` seconds in a gameplay scene (default 15, at most 120). Calling it again starts the timeout over. Pair it with `obm.time.pause` to stop the game too. |
| `obm.mission.release([fade=0.35])` | Ends a hold: 47's controls come back, and the black fades out over `fade` seconds (0 at once) |
| `obm.mission.held()` | `true` while a hold is on |
| `obm.mission.restart()` | Loads the current scene again, as the pause menu's Restart does, after any pause the mods hold lets go; `true` when queued |
| `obm.mission.fail([reason="Mission Failed"])` | Fails the mission, even with custom rules on. `reason` is a locale key or the text itself; only its first 199 bytes are used. |
| `obm.mission.level_time()` | Seconds since `scene_loaded`, the sum of the frame `dt` values |
| `obm.mission.game_time()` | The mission's game clock in seconds as the end-of-mission screen shows it: the game's frame time, which stops while the game is paused, read in its ticks of 1/1024 s as milliseconds, as that screen reads them (so it runs about 2.4 % ahead of real time) |
| `obm.mission.set_objective_text(index, text)` | Changes the text of objective `index`, 1 to 6 (a locale key or the text itself); only its first 127 bytes are used. Another index raises an error. |
| `obm.mission.complete_objective(index [, tick=true])` | Marks objective `index`, 1 to 6, complete; another index raises an error |
| `obm.mission.add_objective(text [, target=false])` | The new objective's number, or `nil` when the mission has 6 already. The objective takes the first free number after the level's own and shows in the objective lists with `text`. With `target`, it is a target objective, which the game counts among the mission's targets. Added objectives end when the scene unloads; saved games do not keep them. |
| `obm.mission.show_info(text [, exclusive=false])` | Shows an info line on the OSD |
| `obm.mission.show_warning(text [, exclusive=false])` | Shows a warning line on the OSD |
| `obm.mission.define(def)` | The mission library: a mission from a table of targets, exits, objectives and events. Returns the mission. [Mission scripting](levels/mission-script.md) describes it. |
| `obm.mission.actor(name)`, `obm.mission.object(name)` | The ref of an actor by the name `obm.world.actors()` gives it, or of an object by name or scene path; `nil` when not found |
| `obm.mission.outcome()` | `nil`, or `{ result, reason, mission, screen, window }` once the mission has been completed or failed: `result` is `"complete"` or `"fail"`, `reason` the failure's locale key (`""` for a completion), `mission` the mission's scene, `screen` the scene now loaded and `window` the open menu window, such as `"MissionFailedMenu"`. A failure's outcome ends when its scene unloads (a retry or a return to the menu); a completion's lasts through the scene after the mission (the rating, breakdown and bribe screens) and ends when that one unloads, before the newspaper. An outcome a mod suppressed with custom rules does not count. |
| `obm.mission.dir()` | The folder of the running level's mission file, such as `"levels/contract"`, or `""` |
| `obm.mission.play(sound)`, `obm.mission.say(text [, kind="info", seconds])` | Plays a WAV (relative to the level mission's folder, then the mod; `{ file, at = object, pos, range, volume, loop }`) or a scene sound (`{ scene = index, at = object }`); shows text as `"info"`, `"warning"` or `"subtitle"` |
| `obm.rating.live()` | `nil` outside a mission, or `{ rating, silent_assassin, suit_lost, targets_killed, enemies_killed, innocents_killed, police_killed, accident_kills, fiberwire_kills, witnesses, bodies_found, target_bodies_found, sedated_bodies_found, caught_on_tape, cover_blown, alarms, disguises_used, shots_fired, notoriety, enemies_wounded, enemies_sedated, police_wounded, innocents_wounded, targets_wounded, frisk_failed, items_left, suit_left, headshots, bodies_hidden, reasons }`. `items_left` is the custom weapons left on the level; `suit_left` is `true` while 47 is not in his own suit. `rating` is the current rating's name or `"N/A"`; `reasons` is an array of `{ name, count }` for what is costing the rating. |
| `obm.rating.display()` | `show, details`: the settings of the built-in rating mod (`openblood.rating`), for a mod that hides that band (`obm.hud.set_vanilla_visible("rating", false)`) and draws the rating itself |
| `obm.difficulty.get()` | `nil` without a profile, or the difficulty settings in effect: `level` and `hitman_hp`, `guard_hp`, `civilian_hp`, `target_hp`, `accuracy_modifier`, `rof_multiplier`, `aim_speed`, `relaxed_vision_range`, `alert_vision_range`, `relaxed_fov`, `alert_fov`, `shot_hearing_range`, `scream_hearing_range`, `footsteps_behind_range`, `run_suspicious_range`, `see_through_disguise_distance`, `see_through_disguise_speed`, `stand_down_time`, `lockpick_time_multiplier`, `money_multiplier`, `headshots_against_hitman`. Values are in the units of the game's `DifficultySettings.xml`. |
| `obm.difficulty.set(patch)` | Overrides the fields present in `patch` (same names, except `level`) |
| `obm.difficulty.reset()` | Removes all overrides |

The difficulty overrides are one set shared by all mods and kept across scenes: `reset` also removes other mods' overrides.

## obm.weapons

| Function | Returns and description |
| --- | --- |
| `obm.weapons.list()` | Array of `{ ref, name, damage, impact, spread, shot_time, range }` for the weapon templates in the scene |
| `obm.weapons.set_stats(ref_or_name, patch)` | `true` when a template was found and patched. `ref_or_name` is a template ref, a weapon item ref, or part of a template name. `patch` fields: `damage` (damage multiplier), `impact`, `spread` (precision in degrees), `shot_time` (seconds between shots), `near_range`, `range` (far range), `velocity` (muzzle velocity). |

## obm.ai, obm.dialogue

| Function | Returns and description |
| --- | --- |
| `obm.ai.teleport(ref, x, y, z)` | `true` when the object exists; the same as `obm.world.set_pos` |
| `obm.ai.set_patrol(ref, points [, speed=140, opts])` | `true` when the patrol was set. `points` is an array of 2 to 12 `{ x, y, z [, wait=1.5] }`. The runtime moves the actor straight between points at `speed`, waits `wait` seconds at each and loops; there is no path finding. The patrol ends when the actor dies. With `opts.pathfind = true` the person walks (`opts.run = true`: runs) to each point with the pathfinder instead, by the call `go_to` makes, and `speed` is not used. A point counts as reached within 60 units. When the person stands still away from the point, the patrol sends them again, at most every 2 seconds. The person's own script can hold them or send them elsewhere; `obm.scripts.disable` stops it. |
| `obm.ai.clear_patrol(ref)` | Removes the actor's patrol |
| `obm.ai.play_anim(ref, name [, opts])` | `true`, or `false` and a message. Plays the person's animation `name` (`obm.ai.anims` lists them). `opts`: `upper_body` plays it on the upper body only, over what the legs do (only animations made for it); `loop`; `mirror`; `speed` (1 is normal); `from` and `to`, the frames to play (default the whole animation); `lock` keeps the person in place and pauses their own script until `obm.ai.release`. Without `lock`, the person's script can start another animation at once. |
| `obm.ai.release(ref)` | `true` when the person was locked by `play_anim` or plays a looping upper-body animation; ends both |
| `obm.ai.anims(ref [, filter])` | `nil` for anything but a person, else an array of the animation names that person can play, such as `/UpperBody/Yawn` or `/AI/Surrender`. With `filter`, only names that contain it (case-insensitive). |
| `obm.ai.drop_weapon(ref)` | `true` when the person dropped something. What they hold falls, and their holstered gun drops at their feet. They no longer own the gun, as after 47 disarms them, so their script does not draw it or make another. |
| `obm.ai.set_enforcer(ref, on)` | Marks an actor as an enforcer: a dot above its head, white, amber above 0.15 suspicion and red above 0.65. Suspicion rises by 0.42 per second while 47 is within 850 units in front of it and falls by 0.25 per second otherwise. It is the port's meter only; the actor's own AI is unchanged. |
| `obm.ai.is_enforcer(ref)` | Boolean |
| `obm.ai.make_ally(ref, on)` | Marks an actor as an ally: an ICA ALLY label, and the runtime moves it after 47 (up to 195 units per second) while it is between 165 and 2,400 units away. Clears the enforcer mark. |
| `obm.ai.is_ally(ref)` | Boolean |
| `obm.ai.set_suspicion(ref, value)` | Sets the enforcer meter, clamped to 0..1 |
| `obm.ai.get_suspicion(ref)` | The meter, 0 for an untagged actor |
| `obm.ai.set_invulnerable(ref, on)` | The person takes no damage while on (the fibre wire, the syringe and a cut throat still kill); cleared when the scene unloads. `true` if `ref` is a person and, turning it on, there was room (64) |
| `obm.ai.is_invulnerable(ref)` | Whether `set_invulnerable` turned it on |
| `obm.ai.get_forward(ref)` | `fx, fy, fz`, the object's facing as a unit vector (the way a person looks; the object's -Z axis), or `nil` |
| `obm.ai.observe(ref)` | A person's current `mesh`, `variant`, `outfit`, `clothed`, `sitting`, optional `left_hand` and `right_hand` item refs, and `animations` array. The engine may skip animation updates for distant people. Mesh ids belong to this scene. |
| `obm.ai.state(ref)` | Table or `nil` for anything that is not an actor. Fields: `behaviour`, `state`, `awareness`, `suspicion_level`, `sees_47`, `searching`, `scared`, `weapon_drawn`, `target`, `look_at`, `moving`, `speed`, `script`, and `dest_x`, `dest_y`, `dest_z` while moving. See below. |
| `obm.ai.can_see(ref, target_ref)` | Boolean from the game's vision check, `nil` for unknown refs. For 47 it is the actor's own "sees 47" flag. Objects the vision system does not track give `false`. |
| `obm.ai.go_to(ref, x, y, z [, run=false])` | `true` when the actor got a path. Uses the call scene scripts make for WalkToPosition and RunToPosition, keeping the actor's move set. The point is moved onto the nearest walkable spot. The actor's own script can send it elsewhere. |
| `obm.ai.stop(ref)` | `true` when the actor had a path; cancels it on the actor's next step |
| `obm.ai.alert(ref, level)` | `true` when sent. `level` is `"strange"` or `"suspicious"` (47 seen in a suspected disguise) or `"threatening"` or `"dangerous"` (cover blown). The actor gets the perception the game sends at 47's position and reacts through its own script. |
| `obm.ai.knock_out(ref)` | `true` when sent; the actor gets the unconscious command a sedative syringe sends. Dead, sleeping or unconscious actors give `false`. |
| `obm.dialogue.say(speaker, text [, wav_path="", duration=4.5])` | Shows `SPEAKER:  text` as a subtitle bar for `duration` seconds (3 when below 0.2) and plays `wav_path` if given |

Tags and patrols end when the actor dies or the scene unloads.

`obm.ai.state` reads the actor's engine state. The names of scene-script states are not kept at run time, so `behaviour` is worked out from that state, first match wins: `dead`, `unconscious`, `sleeping`, `combat` (weapon drawn and awareness 60 or more), `investigating` (searching), `alerted` (awareness 30 or more), `moving`, `idle`. Patrolling and fleeing show up as `moving`; `scared` tells fleeing apart. `awareness` is the actor's tension, 0 to 100, which the game raises to 30 for strange, 60 for suspicious and 100 for threatening; `suspicion_level` names that band. `script` is the scene script attached to the actor.

## obm.time, obm.physics, obm.camera

| Function | Returns and description |
| --- | --- |
| `obm.time.set_scale(scale [, follow_pitch=true])` | Sets this mod's game time scale, clamped to 0.02..4. Each mod has its own; the game runs at their product (at most 10). Below 0.98, and until `obm.audio.set_pitch` is called, the audio pitch follows the product of the scales set with `follow_pitch` (0.48 + 0.52 × scale, at least 0.45); pass `false` for a slowdown that should not deepen the sound. `set_scale(1)` takes this mod's scale back. |
| `obm.time.set_scale_cap([scale=1])` | Sets a ceiling on the game time scale, clamped to 0.02..1: the game runs at the lower of it and the product of the scales, so a slow-motion mod slower still is not slowed further. The audio pitch does not follow it. `set_scale_cap(1)` takes it back; it also ends at scene unload. |
| `obm.time.get_scale()` | The scale in effect, every mod's together |
| `obm.time.pause(on)` | Pauses the game and its sound without the pause menu, or releases this pause (the game stays paused if it already was). Released at scene unload. |
| `obm.time.is_paused()` | `true` while the game is paused, by a mod or by the game |
| `obm.time.real_dt()` | Seconds since the last frame in real time, at most 0.25: unlike `dt`, it runs while the game is paused or slowed |
| `obm.time.now()` | Seconds since the port started, in real time |
| `obm.time.frame_limit()` | The frame limiter's rate in frames a second: the launcher's Frame rate limit, or the display's refresh rate for Match display |
| `obm.physics.ragdoll(ref [, fx=0, fy=1, fz=0, force=25])` | `true` for an actor. Kills it, credited to 47, and throws it along `(fx, fy, fz)`. |
| `obm.camera.set_fov(scale)` | Scales the field of view, clamped to 0.5..1.75 |
| `obm.camera.shake(intensity [, duration=0.35])` | Shakes the camera |
| `obm.camera.get_pose()` | `nil` before the first frame is drawn, or `{ x, y, z, fx, fy, fz, rx, ry, rz }`: the camera position, its forward unit vector and the picture's right as a unit vector, from the projection the last frame was drawn with |
| `obm.camera.set_override(px, py, pz, tx, ty, tz [, fov_scale=1.0, opts])` | With `opts.render_only = true` the renderer uses the new pose for visibility and drawing, then restores the gameplay camera before simulation resumes. The override stays active until cleared. Puts the camera at `(px, py, pz)` looking at `(tx, ty, tz)` until cleared. `opts.horizontal_fov` sets the horizontal field of view in degrees (5–150). With `opts.move_camera`, the game's own camera moves there too, so the rooms drawn and the visibility follow it: a free camera that can leave 47's room, as photo mode does. Without it, the picture is drawn from there with what 47's camera sees. |
| `obm.camera.clear_override()` | Gives the camera back to the game |

## obm.lights, obm.fx, obm.atmosphere, obm.shader

| Function | Returns and description |
| --- | --- |
| `obm.lights.set_global(r, g, b)` | Multiplies the world lighting by `(r, g, b)`; `1, 1, 1` is unchanged |
| `obm.lights.set_blackout(on)` | Multiplies the world lighting by `(0.16, 0.19, 0.28)` |
| `obm.lights.set_flashlight(on [, intensity=0.85])` | A glow at the centre of the screen, drawn only during a blackout |
| `obm.lights.add_point(id, x, y, z [, r=1.0, g=0.92, b=0.75, radius=650, intensity=2.2, surface=false])` | `true` when placed or updated. Lights world geometry within `radius` (at least 20). Pass `surface=true` for per-pixel lighting of static strips without a source marker. |
| `obm.lights.add_spot(id, x, y, z, dx, dy, dz [, r=1.0, g=0.95, b=0.85, radius=1100, angle=32, intensity=3.0, surface=false])` | `true` when placed or updated. A cone along `(dx, dy, dz)`; `angle` is the half-angle in degrees, clamped to 5..85; `radius` at least 40. Pass `surface=true` for per-pixel lighting of static strips without a source marker. |
| `obm.lights.remove(id)` | Removes a dynamic light |
| `obm.lights.clear()` | Removes all dynamic lights |
| `obm.lights.reset()` | Ends the tint, blackout and flashlight; dynamic lights stay |
| `obm.fx.highlight(ref, rgb [, opts])` | Outlines and tints a character this frame; call it from `frame` every frame. `opts`: `through_walls` (draw the outline over geometry), `outline_only` (no tint), `fill` (tint the visible parts with the colour over their own shading, inside a solid outline). `true` when the object has a model. |
| `obm.fx.set_highlight_style(opts)` | For this frame: `dim` (0..1, darkens everything that is not highlighted), `vignette` (0..1), `pulse` (0..1, the outline's brightness), `occluder` (a ref, usually 47, whose model hides the outlines behind it), `saturation` (0..1, the colour left in the scene; the highlights, drawn after it, keep theirs), `fill` (0..1, default 1, how strongly `fill` highlights show, tint and outline: fade them with it rather than with a darker colour) |
| `obm.fx.highlight_overlay(ref, fill, outline [, subobjects])` | Highlights a character or object this frame as Reprisal does; call it from `frame` every frame. `fill` and `outline` are `{ r, g, b, a }` from 0 to 1 (alpha 1 when left out): the fill is blended over the parts 47's camera sees, and the outline over the shape's edge, 2 pixels wide at 1080 lines. Nothing shows through walls. `subobjects`, an array of numbers from 0 to 31, keeps only those meshes of the object itself (the n-th prim of its mesh, as Reprisal's overrides file numbers them) and none of the objects below it. Up to 8 different colour pairs a frame. `true` when the highlight was added. |
| `obm.fx.set_weather(kind [, intensity=1.0])` | `"rain"`, `"snow"` or `"ash"` draws screen-space particles; anything else, such as `"none"`, stops them. `intensity` is clamped to 0..2; 0.1 to 1 sets the particle count. |
| `obm.atmosphere.set(opts)` | Colour grade. `opts` fields, each optional and kept from the last call: `r`, `g`, `b` (tint, default 1), `brightness` (offset, default 0), `contrast` (default 1), `saturation` (default 1), `bloom` (extra bloom, default 0), `noise` (film grain, default 0) |
| `obm.atmosphere.reset()` | Ends the grade |
| `obm.shader.set_preset(name [, params])` | A built-in post-process shader: `"thermal"`, `"nightvision"` (or `"nvg"`), `"sincity"`, `"crt"`, `"sonar"`, `"comic"`; any other name ends the shader. `params` is an array of up to 4 numbers. |
| `obm.shader.load_custom(spv_path, msl_path [, params])` | A fragment shader from the mods: the SPIR-V file on Vulkan, the MSL file on Metal (entry point `PSMain`). It samples the frame, depth and a noise texture; `params` reach it as a 4-component uniform. Other GPU back ends do not load custom shaders. |
| `obm.shader.clear()` | Ends the preset or custom shader |

## obm.audio

| Function | Returns and description |
| --- | --- |
| `obm.audio.play(wav_path [, volume=0.85, loop=false, emitter])` | `true` when the file was found and started |
| `obm.audio.play_3d(wav_path, x, y, z [, range=1200, volume=1.0, loop=false, emitter])` | `true` when started. Panned and attenuated against the listener; silent beyond `range`. |
| `obm.audio.emitter_gain(emitter, volume [, fade_seconds=0])` | Changes the named voice’s gain over the specified time. Returns true while the voice exists. Passing an emitter name (up to 63 bytes) to either play call replaces that voice. Named voices end when the scene unloads. |
| `obm.audio.stop_emitter(emitter [, fade_seconds=0])` | Stops one named voice, optionally fading it out first. Returns true if the voice existed. |
| `obm.audio.attach(emitter, ref)` | `true` when the named voice now follows the object each frame; `ref` 0 detaches it. A voice started with `play` becomes positional, with a range of 1200. It ends when the voice or the object goes. |
| `obm.audio.detach(emitter)` | `true` when the voice was attached; it stays where it is |
| `obm.audio.set_pitch([scale=1])` | Pitch of game and mod audio, clamped to 0.25..2.5. Stops the pitch from following the time scale. |
| `obm.audio.set_music_layer(name [, wav_path="", volume=1.0, fade=1.5])` | `true` on success. Starts a looping layer, or with `wav_path` `""` fades an existing layer to `volume` over `fade` seconds. |
| `obm.audio.stop_all()` | Stops all mod voices and layers and resets the pitch |
| `obm.audio.duck_music([music=1, emitters=music])` | Scales the volume of the level's music by `music` and of the music its emitters play (a club's or a radio's) by `emitters`, 0..1, on top of the game's own fades. It lasts until called again, but music that starts later plays at full volume: call it every frame while it is lowered, and once with `1` to end it. `true` when the level has music. |
| `obm.audio.set_high_gain(gain)` | Lowers the highs of the game's sounds (not mod sounds) above about 5 kHz to `gain`, 0..1, easing there over 0.05 s, as an OpenAL low-pass filter's high-frequency gain; `1` ends it. It lasts until called again. |

## obm.music

The level's music controller. Tracks are named as the game's music list names them, such as `Exploration`, `AmbientLight`, `Hunter`, `Action1` or `MainTheme` (case-insensitive), or given by number, 0 to 62.

| Function | Returns and description |
| --- | --- |
| `obm.music.state()` | `nil` outside a level, else `{ track, id, mode, playing, action }`: the track's name and number, `mode` `location`, `action`, `event` or `idle`, whether music plays, and `action`, whether the action music may start (false while the level or `prevent_action` holds it off) |
| `obm.music.play(track)` | `true`, or `false` and a message. Plays the track as the level's event music does. A track the level did not load gives `false`. |
| `obm.music.stop([fade=2])` | Stops the music, fading over `fade` seconds; `true` in a level |
| `obm.music.prevent_action(on)` | `true` in a level. While on, the action music does not start and playing action music stops at once. The level's own setting comes back when it is turned off or the scene unloads. |

## obm.instinct, obm.gaze

Reprisal's Instinct tracker and gaze interaction, for the built-in `instinct` and `interaction` mods ([Instinct, Highlights and Gaze](../development/reprisal-differences/instinct-and-highlights.md)).

| Function | Returns and description |
| --- | --- |
| `obm.instinct.objects([range=1000])` | The objects Reprisal's Instinct shows now, nearest first: an array of `{ ref, category, dist, subobjects }`, `category` `"object"` or `"climbable"`, `subobjects` the meshes of the object to highlight when the overrides file names some (`nil` for the whole object; pass it to `obm.fx.highlight_overlay`). These are the geoms with an action, security cameras, explosion controllers and bomb places, corrected by Reprisal's `InstinctObjectOverrides.json`, within `range` of 47 measured between the origins. Characters are not included. |
| `obm.instinct.state()` | What refuses Instinct, or `nil` without 47: `{ cut_sequence, camera, map, pickup, injecting, touch, input }`. `camera` is a camera mode other than third or first person; `injecting` the syringe used on an item; `input` whether 47's input control takes input. |
| `obm.instinct.sound(on)` | Stops the OSD sound and plays Reprisal's Instinct sound for turning on (OSD sound 16) or off (17) |
| `obm.instinct.duck_emitters(entries [, music=1, emitters=music])` | After `obm.audio.duck_music(music, emitters)`, scales the level's sound objects named in `entries`, an array of `{ name, volume = v [, all = true] }`, by `v` on top: the first object of each name, or with `all` every one. `v` 1 restores them. |
| `obm.gaze.target()` | With the `interaction` mod's gaze option on, the object the camera gazes at, the geom its highlight goes on (`nil` for 47's own items) and that geom's meshes to highlight when the overrides file names some (`nil` for all), or `nil` |
| `obm.gaze.pickup()` | The pickup menu's selected object (its first entry while closed) and whether the menu is open, or `nil` |

## obm.models, obm.props, obm.draw3d, obm.projectiles

| Function | Returns and description |
| --- | --- |
| `obm.models.replace(ref_or_pattern, glb_path)` | Number of meshes now drawn with the `.glb`: those of the object `ref`, or of every object whose name contains `pattern` |
| `obm.models.clear()` | Ends all replacements |
| `obm.models.stats()` | `{ registered, overridden }` |
| `obm.props.spawn(id, glb_path, x, y, z [, rx=0, ry=0, rz=0, scale=1, solid=true])` | `true` when placed (or updated, for an existing `id`). Rotations in degrees. |
| `obm.props.set_transform(id, x, y, z [, rx=0, ry=0, rz=0, scale=1, solid=true])` | `true` for an existing prop. Omitted values take the defaults, not the prop's old ones. |
| `obm.props.remove(id)` | `true` when removed |
| `obm.props.list()` | Array of `{ id, glb, x, y, z, rx, ry, rz, scale, solid }` for every prop in the scene: all mods' props, and projectiles drawn with a model |
| `obm.draw3d.line(x1, y1, z1, x2, y2, z2 [, rgb=0xff3030, alpha=1.0, xray=false])` | Draws a line this frame. With `xray`, it is drawn over geometry. |
| `obm.draw3d.box(cx, cy, cz, hx, hy, hz [, rgb=0x38d0ff, alpha=0.75, xray=false])` | A box with half-extents `hx, hy, hz` |
| `obm.draw3d.sphere(cx, cy, cz, radius [, rgb=0xffaa20, alpha=0.85, xray=false])` | A sphere |
| `obm.draw3d.cone(x, y, z, dx, dy, dz, length [, half_angle=35, rgb=0x38e070, alpha=0.55, xray=false])` | A flat fan on the ground plane along the horizontal part of `(dx, dy, dz)`, like a vision cone |
| `obm.draw3d.circle(cx, cy, cz, radius [, rgb=0x38d0ff, alpha=0.9, xray=false])` | A horizontal ring |
| `obm.draw3d.avatar(x, y, z [, yaw=0, stride=0, suit_rgb=0x1c1e24, tie_rgb=0xc81822, gun=false])` | A simple 175-unit figure; `yaw` in radians, `stride` is the walk phase |
| `obm.projectiles.spawn(opts)` | `true` when spawned. `opts`: `id` (`"proj"`), `glb` (model, else a sphere), `x, y, z`, `vx, vy, vz` (0), `gravity` (-680), `bounce` (0.35, clamped to 0..0.95), `radius` (14), `life` (5 s), `color` (0xffaa20), `on_hit`. On each hit `on_hit({ id, x, y, z, ref, name, is_actor })` runs; the projectile bounces off geometry and ends on an actor or when `bounce` is near 0. |
| `obm.projectiles.clear()` | Removes all projectiles |

`draw3d` shapes last one frame; draw them from `frame`.

## obm.actions, obm.input

| Function | Returns and description |
| --- | --- |
| `obm.actions.register(id, opts, fn)` | Registers or replaces this mod's action. Use `label`, `x, y, z` or `geom_ref`, `radius` (220), `binding` (manifest binding id) or `key` (E), `priority` (0), `hold` (game seconds, 0) and `enabled` (true). The highest priority wins, then shortest distance. Calls `fn(id)` once per press or completed hold while the game HUD is visible. The game still sees the input. |
| `obm.actions.set_enabled(id, on)` | Toggles this mod's action and resets hold progress. Returns false for an unknown id. |
| `obm.actions.unregister(id)` | Removes this mod's action |
| `obm.actions.clear()` | Removes all actions owned by this mod |
| `obm.input.is_down(key)` | `true` while the key is held |
| `obm.input.just_pressed(key)` | `true` during the frame the key went down |
| `obm.input.binding_down(id [, mod_id])` | `true` while any key or the button of the binding is held. Without `mod_id`, the calling mod's binding; another mod's id reads that mod's. Bindings of inactive mods are never down. |
| `obm.input.binding_pressed(id [, mod_id])`, `binding_released(id [, mod_id])` | `true` during the frame the binding went down or came up |
| `obm.input.binding_info(id [, mod_id])` | `{ id, label, keys, pad }` with the player's current keys (an array of key names) and button name, or `nil`; use it to name the key in a hint |
| `obm.input.mouse_delta()` | `dx, dy`: the mouse movement this frame, 0 while the debug overlay or the mod UI takes the mouse |
| `obm.input.pad_connected()` | `true` when a gamepad is connected |
| `obm.input.pad_axis(name)` | An SDL gamepad axis (`"leftx"`, `"lefty"`, `"rightx"`, `"righty"`, `"lefttrigger"`, `"righttrigger"`), -1..1 for the sticks with the launcher's dead zone applied, 0..1 for the triggers; 0 without a gamepad |
| `obm.input.pad_down(button)`, `pad_pressed(button)` | An SDL gamepad button (`"a"`, `"leftshoulder"`, `"touchpad"`): held, or went down this frame |
| `obm.input.fast_descend_prompt()` | While the modern controller layout drives 47 from the pad, the modern keyboard and mouse layout from the keyboard, or the Reprisal touch layout drives him, on a ladder, drainpipe or climbing wall, where holding the right stick, the layout's Crouch (Ctrl by default) or the crouch button drops him (Reprisal's JUMP DOWN prompt), the label of that button (`"RS"`, `"R3"`, the key or mouse button Crouch is bound to such as `"CTRL"`, or `"crouch"` on touch) and, second, `true` when it is a key; else nil |
| `obm.input.pointer_down()` | `true` while the left mouse button is held, or a finger is on a touch screen (SDL presses the mouse for it) |
| `obm.input.set_look_scale(scale)` | Scales 47's look and aim speed from the mouse and right stick, 0..4; each mod has its own and they multiply. Reset at scene unload. |

Prefer a [binding](manifest.md#bindings) to a fixed key: the player can then move it off a key they use for something else.

Key names are SDL scancode names: `"F7"`, `"H"`, `"9"`, `"Space"`, `"Left Shift"`, `"Home"`, `"["`, `"Keypad 1"`. They name physical positions (US layout), whatever the keyboard layout. An unknown name is never down. Input is read whether or not the game or a Dear ImGui window also uses the key. See [Hotkey map](tools.md#hotkey-map) for keys to avoid.

## obm.hud

The drawing functions draw only inside `hud_draw`; elsewhere they do nothing.

| Function | Returns and description |
| --- | --- |
| `obm.hud.size()` | `{ w, h, scale }` of the game picture, with `pixel`, one screen pixel in HUD units (0.5 on a 2x display), `dp`, one Android density-independent pixel in HUD units (the display's scale over its pixel density), and `touch` and `left_handed`. When touch controls are active, `touch_tablet` is true for the tablet layout and false for the phone layout. |
| `obm.hud.rect(x, y, w, h, rgb [, alpha=1])` | Filled rectangle |
| `obm.hud.rect_outline(x, y, w, h, rgb [, alpha=1, thickness=1.5])` | Rectangle outline |
| `obm.hud.band(x, y, w, h [, alpha=1])` | The game's dark band with red rules |
| `obm.hud.text(x, y, size, rgb, alpha, text [, font=true, shadow=true])` | Text, `size` in pixels, with a one-pixel black shadow unless `shadow` is false. `font` is `true` or `"condensed"` for the condensed HUD font (Barlow Condensed SemiBold), `false` or `"body"` for the body font (Barlow Medium), or `"heavy"` for Reprisal's lettering (Barlow Condensed Bold at nine tenths of its width) |
| `obm.hud.text_size(size, text [, font=true])` | `w, h` of the text in pixels, `font` as for `text` (works anywhere) |
| `obm.hud.line(x1, y1, x2, y2, rgb [, alpha=1, thickness=1.5])` | Line |
| `obm.hud.circle(cx, cy, radius, rgb [, alpha=1, filled=true, thickness=1.5, segments=0])` | Circle; `segments` 0 lets the renderer choose from the radius |
| `obm.hud.arc(cx, cy, radius, from, to, rgb [, alpha=1, thickness=1.5, segments=32])` | Stroked arc; angles in degrees, 0 to the right, growing clockwise |
| `obm.hud.polygon(points, rgb [, alpha=1, filled=true, thickness=1.5])` | `points` is `{ x1, y1, x2, y2, ... }`, 3 to 64 points. Filled takes any simple polygon, convex or not, in either winding; an outline is closed and stroked inside the shape |
| `obm.hud.gradient_rect(x, y, w, h, rgb, left_alpha, right_alpha)` | Rectangle whose opacity runs from left to right |
| `obm.hud.radial_gradient(cx, cy, inner, outer, rgb, inner_alpha, outer_alpha [, segments=64])` | Ring between two radii whose opacity runs from the inner edge to the outer one; `inner` 0 fills the disc. Use it for glows and vignettes |
| `obm.hud.push_clip(x, y, w, h)`, `obm.hud.pop_clip()` | Later drawing shows only inside the rectangle, and inside any clip already pushed, until `pop_clip`. The edges snap to the nearest screen pixel, so clips that meet leave no gap. Clips still pushed when `hud_draw` returns are removed |
| `obm.hud.icon(name, x, y, size [, options])` | One of the port's HUD icons centred on `x, y`, `size` its half-size: `point_of_interest`, `exit`, `target`, `person`, `hitman`, `alert`, `trespass` or `health`. `options`: `alpha`, `color` (`person` and the glyphs `alert`, `trespass`, `health`), `angle` (`person` and `hitman`, degrees clockwise from up), `hollow` (`person`) |
| `obm.hud.progress_bar(x, y, w, h, frac [, fg=0xc81822, bg=0x18181b, alpha=0.9])` | Bar filled to `frac` (0..1) |
| `obm.hud.weapon_icon(x, y, w, h [, template, alpha=1])` | The game's inventory sprite of the item in 47's right hand, or of the item template `template`, fitted to the box and centred in it (the sprite's transparent margins are left out). `true` when drawn; nothing for an item with no sprite |
| `obm.hud.floorplan(x, y, radius, range, rgb [, alpha=1, offset_x=0, offset_y=0, use_map=false])` | Draws the walkable floor around 47 as a radar disc of `radius` pixels (1 to 512) centred on `x, y`, turned with the camera so its up is the way the camera looks. `range` is the world distance from 47 to the rim. By default this draws pathfinding geometry within 150 units of 47's height in `rgb`. With `use_map=true` it uses the current pause map geometry and its material colours when available. Both modes respect `alpha`. `offset_x, offset_y` place 47 off the centre, for a radar that looks ahead |
| `obm.hud.item_silhouette(x, y, w, h [, template, alpha=1])` | A white side view of the held item's own 3D model, centred on `x, y` and fitted to the box: its longest side across, a weapon with the muzzle right and the grip down, anything else showing the side that fills the box best, with its handle or thicker end left and a blade's back up. With `template`, that item's, once 47 has held it. `true, width, height` when drawn, the size of the picture drawn |
| `obm.hud.load_image(png_path)` | `{ id, w, h }` or `nil` (also for a PNG larger than 4096 x 4096, and past 32 images); loading the same path again returns the same image (works anywhere) |
| `obm.hud.image(id, x, y, w, h [, alpha=1])` | Draws a loaded image |
| `obm.hud.image_region(id, x, y, w, h, sx, sy, sw, sh [, angle=0, alpha=1, rgb=0xffffff])` | Draws the rectangle at `sx, sy` of size `sw, sh` in source pixels. The destination rotates clockwise by `angle` degrees around its centre. `rgb` tints the image. |
| `obm.hud.snapshot(name, x, y, w, h [, opts])` | Copies a part of the game picture (HUD pixels) into an image, `{ id, w, h }` or `nil` past 32 images: the scene without the HUD and mod drawings. `opts`: `max_w`, `max_h` scale the copy down to fit; `levels` brightens a dark copy (up to 2.5 times) and sets its black point, as a photographer's levels would. The copy is taken from the picture the coming frame draws, so a camera set this frame (`obm.camera.set_override`) is in it; draw it with `image` once `image_ready(id)` is true. Taking the same name again (names are per mod) replaces that image's picture and keeps its id (works anywhere) |
| `obm.hud.image_ready(id)` | `true` once an image has a picture: a loaded PNG, or a snapshot that has been taken (works anywhere) |
| `obm.hud.icon_target(x, y, size [, alpha=1])` | The game's target icon |
| `obm.hud.world_to_screen(x, y, z)` | `sx, sy, true` for a point on screen, `nil, nil, false` otherwise (works anywhere) |
| `obm.hud.logical_to_screen(x, y)` | `sx, sy`: a point of the game's 512 x 448 logical screen, the coordinates of the PS2 HUD, in HUD pixels; use it to line drawings up with the game's own HUD. In widescreen the logical screen runs past 0 and 512 (works anywhere) |
| `obm.hud.place(w, h [, corner="top_right"])` | `x, y` for a box of `w` x `h` so that mods' boxes do not overlap each other or the game's corner HUD. Each corner (`"top_left"`, `"top_right"`, `"bottom_left"`, `"bottom_right"`) keeps a stack that starts clear of the game's HUD there (under the action hints, under the compass, over the health display, over the weapon display, moving out with the widescreen HUD setting) and grows away from the corner; each call in `hud_draw` takes the next place, in the order the mods draw (their load order), so call it every frame the box shows, after measuring it. The stacks start empty each frame. |
| `obm.hud.edge_shift()` | How far, in logical pixels, the game's corner HUD elements move out with the launcher's widescreen HUD anchoring; 0 when it is off (works anywhere) |
| `obm.hud.game_hud_shown()` | `true` while the game draws its own HUD: not in menus, the pause map, cutscenes or the pause, and with 47 in the scene. HUD additions that belong to play should draw only then (works anywhere) |
| `obm.hud.suspicion_meter()` | The game's suspicion bar, 0 to 100, as its health and suspicion display fills it: it jumps up with the tension (`obm.world.player().tension`) and falls back half a point each game frame; 0 without the overlay (works anywhere) |
| `obm.hud.crosshair_shown()` | `true` while the game shows its crosshair (works anywhere) |
| `obm.hud.weapon_display()` | `enabled, shown`: whether the game draws its weapon display, and whether that shows an item now (works anywhere) |
| `obm.hud.view_reticle()` | `true` when Reprisal's VIEW RETICLE would show: no weapon crosshair, the crosshair option on and not forced off, and 47 alive and not reloading (works anywhere) |
| `obm.hud.osd_sound(id)` | Stops the HUD's sound and plays sound `id` (0 to 21) of the game's OSD sound set once, as the game's HUD does. The set's looped sounds (20 and 21, the binoculars' zoom) also play once |
| `obm.hud.preview()` | `true` when the port runs with `OPENBLOOD_HUD_PREVIEW=1` for test captures, when HUD mods should show their warnings whatever the game state (works anywhere) |
| `obm.hud.set_vanilla_visible(element, visible)` | Hides or shows a stock HUD element: `health` (the health and suspicion display), `weapon`, `compass`, `crosshair`, `info`, `actions`, `rating` (the band of the built-in rating mod) or `all` (works anywhere) |
| `obm.hud.actions([all_drops])` | The current custom prompt has `kind = "mod"`, its id in `action`, and `text`, `hold`, and `key` or `button`. The game's interaction prompts now, read without changing them: the action list (its first entry, every entry while it is held open, or with a modern layout one entry per button or key), the pickup list, the open container list, and the drop prompt while 47 drags a body or holds a human shield (`all_drops` adds the held item's). Each `{ text, kind, action, selected, open, more, key, pad, button, hold, x, y, z, person }`: `kind` is `action`, `pickup`, `drop` or `container`; `action` names what it does (`door`, `strangle`, `drag_body`, `change_clothes`, `place`, `retrieve`, `exit_keyhole`, ...); `key` is the key with keyboard and mouse prompts (the modern keyboard and mouse layout's own: `E`, `SPACE`, `F`, `R`, `G`, `MIDDLE CLICK`), `pad` the PS2 button and `button` the controller's own label (nil for a PlayStation symbol); `hold` is true when a modern layout performs it on a held button or key; `x, y, z` place the person or item the prompt is about. Hide the game's own prompts with `set_vanilla_visible("actions", false)` |
| `obm.hud.vanilla_visible(element)` | `false` when a mod has hidden the element (works anywhere) |
| `obm.hud.set_osd_visible(on)`, `obm.hud.osd_visible()` | The game's whole on-screen display, as the cheat menu's Show OSD switches it (works anywhere) |

## obm.ui

Dear ImGui windows. The widgets work only inside `ui_draw` and in [debug overlay tabs](#obmdebug); `ui_draw` fires only while the mod UI is visible. While it is visible, the mouse cursor is free and Dear ImGui takes keyboard and mouse input.

| Function | Returns and description |
| --- | --- |
| `obm.ui.set_visible(on)` | Shows or hides the mod UI (one switch for all mods) |
| `obm.ui.is_visible()` | Boolean |
| `obm.ui.begin_window(title [, x=32, y=32, w=380, h=420])` | `true` when the window is open and not collapsed. Position and size apply the first time the window appears. A window left open is closed at the end of the callback. Returns `false` outside `ui_draw`. |
| `obm.ui.end_window()` | Ends the window, and the disabled blocks begun inside it; a call when the innermost open window or popup is not a window is ignored. Call it whatever `begin_window` returned. |
| `obm.ui.text(text)` | A line of text |
| `obm.ui.separator()` | A horizontal line |
| `obm.ui.text_disabled(text)`, `obm.ui.text_wrapped(text)` | A greyed line; text wrapped to the window |
| `obm.ui.same_line([offset=0, spacing=-1])` | Puts the next widget on the same line, at `offset` pixels from the window's left edge when not 0 |
| `obm.ui.button(label)`, `obm.ui.small_button(label)` | `true` the frame it is clicked |
| `obm.ui.checkbox(label, value)` | `new_value, changed` |
| `obm.ui.slider_float(label, value, min, max [, format="%.3f"])` | `new_value, changed`. `format` holds one float conversion (`%[flags][width][.precision]` and `f`, `e` or `g`) with any text around it and `%%` for a percent sign; any other format is replaced by `"%.3f"`. |
| `obm.ui.slider_int(label, value, min, max)` | `new_value, changed` |
| `obm.ui.combo(label, index, items)` | `new_index, changed`; `items` is an array of strings (other values show as empty items) and `index` is 1-based |
| `obm.ui.set_next_item_width(pixels)` | Width of the next widget |
| `obm.ui.collapsing_header(label [, open=false])` | `true` while the section is expanded; `open` is its first state |
| `obm.ui.open_popup(id)`, `begin_popup(id)`, `end_popup()`, `close_popup()` | A popup: open it from a button, then draw it between `begin_popup` (when it returns `true`) and `end_popup`; `close_popup` closes it from inside. A popup left open is ended at the end of the callback. |
| `obm.ui.begin_disabled([disabled=true])`, `end_disabled()` | Greys out and blocks the widgets in between. An `end_disabled` that does not close the innermost thing begun is ignored. Windows, popups and disabled blocks open at once are limited to 32 together; one more raises an error. |
| `obm.ui.input_text(label, text [, max_length=63])` | `new_text, changed`: a text field |
| `obm.ui.copy_to_clipboard(text)` | `true` when the text is on the system clipboard (works anywhere) |

Dear ImGui identifies widgets by label, so two widgets with the same label in one window need a `##` suffix: `"Delete##3"`.

## obm.menu, obm.cutscene

The game's menus: the front end, briefings and loadout, the pause menu and its submenus, and the mission failure screen. These work in the front end as well as in missions. The pause map and the in-game action and pickup menus are not menu windows.

| Function | Returns and description |
| --- | --- |
| `obm.menu.current()` | `nil` when no menu window is open, else `{ window, subwindow, dialog, depth, buttons }`. `window` is the window's name in the menu XML (`"MainMenu"`, `"IngameMenu"`, `"MissionFailedMenu"`), `subwindow` the open page of a window with pages, `dialog` whether it is a dialog over another window, `depth` the number of windows on the stack. `buttons` is an array of `{ index, name, label, enabled, focused }` for the window's visible controls, in the menu's order: `name` is the element's name in the XML, the same in every language, and `label` the text it shows. |
| `obm.menu.select(button)` | `true`, or `false, message`. Moves the focus to the button, as the pad does, and presses Select on it, as Cross or a click does. `button` is an index from `current()`, an element `name`, a `label`, or a part of a label. The press is released two frames later; the menu acts on it during the next frame. |
| `obm.menu.back()` | `true`, or `false, message`. Presses Back in the open menu. The pause menu itself does not close on Back; `resume()` closes it. |
| `obm.menu.pause()` | `true`, or `false, message`. Opens the pause menu as Start does, in a mission where the game would allow it: no menu open, no cut sequence playing. |
| `obm.menu.resume()` | `true`, or `false, message`. Closes the pause menu, and any page opened from it, as Start does, and lets the game run. |
| `obm.cutscene.playing()` | `playing, skippable`: whether an in-engine cut sequence plays (movies are `obm.movies`), and whether the player could skip it |
| `obm.cutscene.skip()` | `true`, or `false, message`. Skips the cut sequences that the player could skip, as pressing and releasing the skip button does. The game ends them during its next frame. |

```lua
local menu = obm.menu.current()
if menu then
  for _, button in ipairs(menu.buttons) do
    obm.log(button.index .. " " .. button.name .. " " .. button.label)
  end
  obm.menu.select(1)
end
```

## obm.debug

Tabs in the F10 or Shift+F1 debug overlay. The overlay works with the debug UI setting on; a tab's widgets are the `obm.ui` ones above, and work inside the tab's function whether or not the mod UI is visible.

| Function | Returns and description |
| --- | --- |
| `obm.debug.add_tab(title, fn)` | Adds a tab, before the Mods tab, whose contents `fn()` draws each frame it is shown. The same title from the same mod replaces the function. At most 16 tabs. |
| `obm.debug.open([title])` | Opens the overlay, on the mod tab named `title` if given |
| `obm.debug.close()`, `obm.debug.is_open()` | Closes the overlay; whether it is open, which is also true while the launcher's settings are open over the game (the game takes no input then) |

## obm.dev

Tools for testing the game from a script. `obm.dev` exists only in the F12 console and the [debug server](../development/port/debug-server.md)'s `/lua`; mods do not get it. With `--debug-server` the Lua state starts even with `--no-mods`, so the console and `/lua` work there too.

A task is a coroutine that the game resumes at the start of each frame. Inside a task, `wait` and `step` hold the script until the frame they name and then carry on. Each `/lua` request runs as a task, and so does a function passed to `obm.dev.run`. Errors in a background task go to the log as `[mod:console] task <id>: ...`.

| Function | Returns and description |
| --- | --- |
| `obm.dev.frame()` | The number of frames the game has completed |
| `obm.dev.wait([n=1])` | Inside a task: waits until `n` more frames have completed. `wait(0)` waits for the start of the next frame, and also works while paused. |
| `obm.dev.wait_until(fn [, max_frames=600])` | Inside a task: calls `fn()` now and then at the start of each frame until it returns a truthy first value, and returns what it returned. `nil` when `max_frames` frames pass first. `fn` cannot wait itself. |
| `obm.dev.run(fn, ...)` | Starts `fn(...)` as a background task and returns its id. It runs up to its first wait at once. At most 64 tasks. |
| `obm.dev.tasks()` | Array of `{ id, wake_frame, running, source }` for the unfinished tasks; `source` is `"eval"` for a `/lua` request and `"run"` for `obm.dev.run` |
| `obm.dev.cancel(id)` | `true` when a task with that id was stopped. A task cannot cancel itself. |
| `obm.dev.pause()`, `obm.dev.resume()`, `obm.dev.is_paused()` | Holds the game at the start of its next frame, or lets it run; whether it is held. Tasks and server requests keep running while it is held. Needs `--debug-server`. |
| `obm.dev.step([n=1])` | Pauses and lets `n` frames run. Inside a task it waits until they have run; elsewhere it returns the frame the steps end on. Needs `--debug-server`. |
| `obm.dev.press(name [, frames=1 [, value=1]])` | Holds the input `name` (a name from the [test hooks](../development/port/debug-ui.md#test-hooks)) for `frames` ticks from now. Returns the number of lines added. |
| `obm.dev.key(name)` | Presses and releases the key `name` (an SDL key name such as `"Escape"`, `"Return"` or `"Down"`) through SDL's event queue, as a keyboard would. It drives the screens that read SDL events: the launcher's settings over the game and the F12 console. The game's own controls read the keyboard state, which this does not change; use `obm.dev.press` for those. |
| `obm.dev.input(lines)` | Adds input script lines, `FROM TO NAME [VALUE [PERIOD PULSE]]` with ticks counted from now, and returns how many. An error when none is valid or the 128-line script is full. |
| `obm.dev.clear_input()`, `obm.dev.input_tick()` | Drops the queued input lines; the input script's current tick |
| `obm.dev.screenshot([path])` | Writes the last presented frame as a PNG (by default `debugserver/screenshot.png` in the user folder; a relative `path` is from the game's working directory) and returns the path, or `nil, message`. Call it from a task: a call from the F12 console comes mid-frame. |
| `obm.dev.pixel(x, y)` | `r, g, b` (0 to 255) of a pixel of the last presented frame, `x, y` counted from its top-left corner in the picture's pixels, or `nil, message` (the message gives the picture's size when the point is outside it). The picture is read back once a frame. Call it from a task, as `screenshot`. |
| `obm.dev.compare(png_a, png_b)` | `{ mean, max, differing, width, height }` for two PNGs of the same size: the mean and the largest difference of a colour channel (0 to 255) and the number of pixels that differ at all; `nil, message` when a file cannot be read or the sizes differ |
| `obm.dev.log([opts])` | `{ lines, next }` from the captured log. `opts`: `since`, `tail`, `limit` (1000) and `contains`, as for `/log`. |
| `obm.dev.mod_save(mod_id [, key])` | Console only. Lists a mod's save keys or reads one key with the same recovery status as `storage.read`. |
| `obm.dev.stats([frames=60])` | Frame-time average and worst, and the last frame's timings and draw counts |
| `obm.dev.status()` | The table `/status` returns |
| `obm.dev.states()` | The debug save states |
| `obm.dev.save_state(name)`, `obm.dev.load_state(name)`, `obm.dev.delete_state(name)` | Queues the save-state action for the start of the next frame; the log reports the result |
| `obm.dev.settings()` | The effective configuration as a table |
| `obm.dev.set_setting(path, value)` | `true` when the setting at `path` (such as `"display.window_width"`) took `value`. It applies now and is not saved. |
| `obm.dev.trace(name [, value=true])` | Switches an `OPENBLOOD_TRACE_*` log while the game runs: `name` with or without the prefix (`"modern"`, `"OPENBLOOD_TRACE_FOG"`), `value` `true`, `false`, or a level such as `30` for the traces that take one. Only the traces `obm.dev.traces()` lists switch at runtime; the others are read once. |
| `obm.dev.traces()` | Array of `{ name, env, value }` for the traces that switch at runtime; `value` is missing when the trace is off |
| `obm.dev.freeze_ai(on)` | Stops the frame update of every person but 47 and the crowd steering (the boids), so they hold still. Their scene scripts still run, and so does whatever the game updates elsewhere. Ends on scene unload. |
| `obm.dev.noclip(on)` | `true` when on. 47 goes where the movement keys take him, along the camera's view, through walls and in the air: W, S, A, D, Space or E up, Left Ctrl or Q down, Shift faster, or the left stick and the triggers. The port places him each frame as `obm.world.set_pos` does, so the game's own movement and fall do not apply while it is on; he falls from where he is when it ends. Ends on scene unload. |
| `obm.dev.freecam(on)` | `true` when on. Pauses the game and moves the camera with the same keys as `noclip`, turned with the mouse or the right stick; `false` before the first frame is drawn. Off gives back the camera, the override a mod had set, and the game's pause state. Ends on scene unload. |
| `obm.dev.restart_mission()` | `true` when a load of the current scene has started, as `obm.scene.load` with its name, so `obm.scene.loading()` is true from the call until the scene is back; `false` without a loaded scene |
| `obm.dev.seed(n)` | Seeds the game's random numbers (`ZSysInterface::SRand`, and the C library's `rand` that some effects use) with `n` now and again after each scene load, which reseeds them from the clock. `obm.dev.seed()` stops reseeding. With `--deterministic` and the same input, runs then pick the same numbers. |
| `obm.dev.memory()` | `{ lua, heap, pools }`: `lua` is `{ total, limit, runtime, mods }` in bytes with `mods` by mod id; `heap` is the engine heap's `{ total, free, largest_block }`; `pools` is an array of `{ name, allocated, size, peak }` for the engine's pool allocators |
| `obm.dev.dump(value)` | `value` as indented JSON text; functions and userdata appear as their `tostring` |
| `obm.dev.quit()` | Quits as closing the window does |

```lua
obm.dev.press("lefty", 60, -1)
obm.dev.wait(60)
return obm.world.get_pos(obm.world.player().ref)
```

## obm.cheats, obm.save, obm.movies

| Function | Returns and description |
| --- | --- |
| `obm.cheats.get()` | `{ god_mode, invisible, infinite_ammo, infinite_clip, time_multiplier }`: the engine's cheat switches |
| `obm.cheats.set(patch)` | Sets the fields present in `patch`; `time_multiplier` is clamped to 0.2..10. They are the game's own and stay until changed. |
| `obm.save.can_quick_save()` | `true` in a mission where the pause menu would allow a save |
| `obm.save.quick_save()`, `obm.save.quick_load()` | Saves to, or loads, the quick save slot at the start of the next frame, as the quick save/load bindings do; `true` when allowed |
| `obm.save.slots()` | `slots, saves_left`. `slots` is an array with one `{ slot, empty, loadable, level, mission, name, time }` per pause-menu save slot of the active profile (3), numbered from 1: `level` is the level number, `mission` its name such as `"M01"`, `name` the name given to `obm.save.save` (`""` for a save from the pause menu), `time` when it was saved as `"YYYY-MM-DD HH:MM:SS"` local time. An empty slot has only `slot`, `empty` and `loadable`. `loadable` is what the pause menu's Load would offer: a save of the current level from this campaign. `saves_left` is how many more saves the difficulty allows in this mission, `-1` for no limit. Empty outside a game. |
| `obm.save.save(slot [, name=""])` | Saves to the slot at the start of the next frame, as the pause menu's Save does: it counts against the difficulty's saves and in the mission's statistics. `name` (up to 63 bytes) is kept with the save. `true` when allowed: where `can_quick_save()` is `true`, with a profile and saves left. |
| `obm.save.load(slot)` | Loads the slot at the start of the next frame, as the pause menu's Load does; `true` when allowed: where `can_quick_save()` is `true` and the slot is `loadable`. |
| `obm.save.set_data(value)` | Keeps `value` for the calling mod and writes it into every game save made from then on, quick or slot, next to the game's own data. `nil` removes it. The value is converted as for `obm.storage.write`, and all mods' values together may take 1 MB as JSON. A value set inside a `game_saved` listener is not in that save. |
| `obm.save.get_data()` | The calling mod's value. Loading a save replaces every mod's value with the one in that save, or `nil` when the save has none, once the loaded scene is in place: after its `scene_loaded` and before `game_loaded`. Values stay across scenes and mod reloads until a load replaces them, the player starts another campaign or profile (which clears them), or the game quits. |
| `obm.movies.playing()` | `true` while a movie plays |
| `obm.movies.skip_intros(on)` | Skips the logo movies before the main menu (`true`), plays them (`false`), or with `nil` follows the launcher's Skip game intro movies setting. Takes effect for the next movie, so set it at the top of the entry file. |
| `obm.movies.skip()` | In a `movie_start` listener: skips that movie. `true` there, `false` elsewhere. |

## obm.ghost, obm.net

| Function | Returns and description |
| --- | --- |
| `obm.ghost.start_record()` | Starts recording 47's position every 0.1 s, up to 3,600 frames |
| `obm.ghost.stop_record()` | Stops and returns the array of `{ t, x, y, z }` frames (`t` in seconds from the start) |
| `obm.ghost.play(id, frames [, opts])` | `true` on success. Plays `frames` as a figure with a name plate. `opts`: `label` (default `id`), `color` (0x38d0ff), `loop` (true), `armed` (false: draws the figure holding a gun). Frames without `t` are 0.1 s apart. |
| `obm.ghost.set_pose(id, x, y, z [, label=id, rgb=0x38d0ff, armed=false])` | `true` on success. Places a figure; its facing and walk follow its movement between calls. |
| `obm.ghost.remove(id)` | Removes a figure |
| `obm.net.allowed()` | `true` when the player allowed mod networking |
| `obm.net.open([port=0])` | `true` when this mod's UDP socket is bound to `port` on all interfaces; 0 lets the system choose a free port. Opening again replaces the mod's socket. At most 8 mods can have a socket at once. |
| `obm.net.send(host, port, data)` | `true` when sent. `host` is a numeric IPv4 address or `"localhost"`, in the ranges in [Security model](lua.md#security-model); `data` is a string of at most 1,400 bytes. |
| `obm.net.poll()` | `data, host, port` for the next waiting packet, or `nil` when none is waiting. Call it in a loop until it returns `nil`. |
| `obm.net.close()` | Closes this mod's socket |

```lua
local data, host, port = obm.net.poll()
while data do
  handle(data, host, port)
  data, host, port = obm.net.poll()
end
```

## obm.contracts

| Function | Returns and description |
| --- | --- |
| `obm.contracts.list()` | Array of contract tables from `contracts/*.json` |
| `obm.contracts.active()` | The active contract, or `nil` |
| `obm.contracts.start(id)` | `true` when the contract exists; makes it active (its tracker is shown in missions) |
| `obm.contracts.clear()` | No active contract |
| `obm.contracts.save(contract)` | `true, id` when written to `contracts/<id>.json`, otherwise `false`. Without an `id`, one is made from the title; a given `id` must be a valid id (as for mods). |
| `obm.contracts.delete(id)` | `true` when deleted |

A contract table is `{ id, title, author, scene, briefing, kill_method, disguise, suit_only, targets }`, with `targets` an array of up to 4 names (see [Community contracts](tools.md#community-contracts)).

## obm.scripts, obm.api

These reach the compiled mission scripts (the `.c` scripts of each level, see [scene-scripts.md](../internals/scripts/scene-scripts.md)) and the 716 script interfaces they call.

| Function | Returns and description |
| --- | --- |
| `obm.scripts.list()` | Array of `{ ref, script, geom }` for the scripts loaded in the scene: the object's ref, the script name and the object's name |
| `obm.scripts.send(ref, msg [, sender=0])` | `true` when sent. Sends the message named `msg` to the object. A name the game does not know is registered for the rest of the session; the game's table holds 1,024 names, and once it is full a new name returns `false`. |
| `obm.scripts.on_message(msg, fn)` | Calls `fn(ev)` for each message named `msg` (case-insensitive; `"*"` for all) delivered to a script, with `ev = { target, script, msg, msg_id }`. Returning `false` blocks the message; later handlers are then not called. Script messages (ids from 1024, such as `M01_ExitPlane`) have no name in the engine's message table: a hook by name matches them by id, and a `"*"` hook sees `msg` as `""` with the id in `msg_id`. |
| `obm.scripts.hook_api(name [, { script = "..." }], fn)` | Calls `fn(call)` each time a scene script calls the interface `name` (only scripts named `script`, if given), with `call = { api, script, object, args }`. Calls a mod makes through `obm.api` are not offered to hooks. An unknown interface name raises an error. `args` holds the arguments: numbers for float parameters, strings for string parameters, unsigned 32-bit integers for integer and REF parameters, and addresses for the rest (an event gives its message number). Return `nil` to let the call run, `obm.scripts.BLOCK` to skip it with a result of 0, or a value to skip it and use the value as its result. The first handler that returns something wins. |
| `obm.scripts.disable(name_or_ref)` | Stops scripts with that name, or the script of that object: they no longer update or receive messages, until the mods reload |
| `obm.scripts.replace(name, def)` | Runs Lua in place of each script with that name loaded from now on. `def.run(self)` runs as a coroutine resumed at every script update; `self:wait(seconds)` pauses it for that much game time. `def.on_message` is a table of `MessageName = function(self, msg)` handlers. `self` is `{ ref, script, imports, wait }`, with `imports` the script's scene properties in order. Register at the top level of the entry file to catch the first scene's scripts. |
| `obm.scripts.signature(name)` | `letters, callable` for an interface, or `nil` for an unknown name. `letters` is the result type followed by one letter per parameter; `callable` says whether `obm.api` can call it. `Hm3Gui__Displaysubtitletimed` is `"vsf"`: no result, a string and a float. |
| `obm.api.<Name>(...)` | Calls a script interface directly. `nil` when no interface has that name or Lua cannot call it. |

Interface names are those of the script thunks in `port/engine/ScriptInterfaces/_sdl/scriptthunkssdl.cpp`, without the `ScriptThunk_` prefix: a class and a method joined by two underscores, each capitalised as one word, such as `Silevelcontrol__Missionfailed`, `Silevelcontrol__Getdifficulty`, `Hm3Gui__Displaysubtitletimed` or `Zhm3Actor__Gethitpoints`. Names are matched without regard to case. [script-thunks.md](../internals/scripts/script-thunks.md) describes the interfaces.

Signature letters:

| Letter | Meaning | `obm.api` argument |
| --- | --- | --- |
| `w` | integer, enum or ref | an integer or a boolean |
| `f` | float | a number |
| `s` | string | a string (copied to script memory) or `nil` |
| `p` | pointer to anything else, or a struct | cannot be called |
| `v` | void result; as a parameter, variable arguments | cannot be called when a parameter |
| `m` | struct result | cannot be called |

`obm.api` can call an interface whose parameters are only `w`, `f` and `s`, with at most 16 integer and string arguments, 8 float arguments and no struct result. There is no way to pass a raw address. Every argument must be given with the right type, or the call raises an error. The result is a number for `f`, an integer for `w` and `s`, and nothing for `v`.

```lua
local level = obm.api.Silevelcontrol__Getdifficulty()
obm.api.Hm3Gui__Displaysubtitletimed("The package is in the van.", 3.0)
```

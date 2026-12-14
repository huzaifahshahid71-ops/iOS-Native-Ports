# The map editor and map edits

A **map edit** puts new things into a room of the game, or changes what the room already has: a pipe to another room, a Save Block, a ? block with an item, a switch, a sign, an NPC who talks or keeps a shop, a loading zone, a collision wall taken away. Map edits live in a mod, as `maps/<room>.json`, and are made either by hand or with the **map editor** in the game. Everything placed is the game's own: its mobjs (pipes, blocks, switches, jump stands, signs), its field items and its NPC models from your disc. A map edit names them; nothing from the disc is ever copied into a mod.

The remake's map changes ([REMAKE_MAPS.md](REMAKE_MAPS.md)) are map edits too, a set built into Paper Cut.

## The map editor

**Tools → Editors → Map editor → Open the map editor** on the settings page, or the same row on the Start menu's Settings tab. It works in the field, in the room Mario is in, and not online or in a replay.

The game goes on, with Mario and the room's NPCs held still, and the camera flies free. The panel shows the room, the mod the room's things are saved to (**Mod**, a folder name in your mods folder; `my-maps` at first), what to place, and the room's things.

| Mouse and keyboard | |
|---|---|
| Left click | pick a thing by its marker, or place the chosen kind where the click meets the room's floor or walls |
| Left drag | move the picked thing over the floor |
| Right drag | look around |
| W A S D, Q / E | fly; Shift faster |
| Arrows, Page Up / Down | nudge the picked thing (Shift: by 1) |
| R | turn it (an NPC's facing) |
| F | put it down on the floor |
| Delete | take it away |
| Ctrl+Z, Ctrl+S | undo, save |
| Tab | test play, and back |
| Esc | close (changes are saved) |

| Controller | |
|---|---|
| Left stick, triggers | fly; down and up |
| Right stick | look around |
| A | place the chosen kind at the picture's middle (the small circle) |
| X | take away the picked thing |
| LB / RB | pick the previous / next thing |
| Y | the next kind to place |
| D-pad | nudge the picked thing |
| Back | test play, and back |
| B | close |

- **Placing.** Choose the kind in **Place**; for an NPC, its model (every character model the game has a name for). Things that change the room's own (hide a collision object, a model, take away a mobj, an NPC or an item, point an exit elsewhere) have no place: **Add the change**, then name what it changes.
- **The picked thing's panel.** Its place (drag the numbers), its links, its item, price, power or words, a shop's items, an id and whether it waits for a switch, and the story's step it appears from.
- **Links.** Pipes, zones, jump stands and exits lead to a room and an entrance there, picked from the area maps' rooms and their entrances (this room's own too). A new pipe or zone leads to this room's first entrance, so it works at once.
- **Test play** gives Mario back with the game's camera; the room's things are there to try, and a pipe or a zone takes him to the next room, where the editor goes on (its own things, saved with the rest).
- **Undo** goes back one change at a time (100). **Discard this room's changes** goes back to what was saved.
- **Save** writes `mods/<mod>/maps/<room>.json` for each room changed, and `mods/<mod>/mod.json` if the mod has none yet (id `local.mapedit.<mod>`), then reads the mods again: the mod manager lists it, and it can be turned off, ordered, zipped and shared as any mod. Closing the editor saves too.

What the editor shows while it is open is local: the room's things come from the saved files again once it closes.

### More tools

| Mouse and keyboard | Controller (LB held: the second layer) | Touch |
|---|---|---|
| the ghost under the pointer shows where the next thing goes, on the floor | the ghost at the picture's middle | the ghost at the middle |
| R turns the picked thing (nothing picked: the next one placed) | right stick pressed in; LB + D-pad left / right by 15 | Turn it |
| G the grid, Shift+G its size (10, 20, 40) | LB + D-pad up, LB + D-pad down | Grid on, Grid size |
| Ctrl+Z, Ctrl+Y (or Ctrl+Shift+Z) undo and redo | LB + B, LB + Y | Undo, Redo |
| Ctrl+C, Ctrl+V copy the picked thing, paste it at the ghost | LB + X, LB + A | Copy, Paste |
| T test play from the ghost's point (Mario put there, the room's things placed again); in test play T starts there again at once | Back held | Test from here, Start again |
| Ctrl+S save | LB + Start | Save |
| | Start: the panel by the controller (its lists and buttons), Start again back | a tap places or picks, a drag moves; the Camera window flies and looks |

LB tapped alone still picks the previous thing. The panel stays up in test play.

New kinds: a **coin**, an **enemy** (it fights one of the room's own battles, chosen in the panel by the enemies the game names; it looks like the battle's first enemy, as the game's own field enemies do), and changes to the room's own: **show** a hidden part or collision, **move** one of its objects or characters, its **music** (any of the game's) and its **light** (fogs and tints the game's own rooms use: night mist, white haze, dusk, alarm, deep red). A collision object can be picked by clicking the room (Pick in the room).

## Levels

**Tools → Editors → Your levels → New level here** makes a level in the room Mario stands in: the level editor opens (the map editor in its level mode), the level's start at his feet. A level is up to 8 rooms of the game with things in them, a start, a goal and the story's step it is played at (the file's when it was made):

- **Goals:** reach the goal spot, collect N coins, collect N of the level's items, beat every enemy, or last out a timer; any of them may have a time limit too.
- **Rooms:** a pipe or a door (a loading zone) to another room takes Mario there in test play, and what's placed there makes the room one of the level's.
- **Play from the start** saves it and plays it with its timer; the results card shows the time and the best one, with Play again, Edit and Leave. While it is played, **F4**, a controller's **Back held** or the timer's **Start again** start it again at once; the Start menu has **Leave the level**.
- **Your levels** lists them (with their best times): Play, Edit, Share, Remove. **Share** copies its code (`PCLEVEL1:...`); a level too big for a code is shared as its file, `levels/<id>.pclevel` in the user folder. The box below takes a code or a `.pclevel` file's path (or drop the file on the window): it is checked before it is added, and anything damaged, cut short, from a newer Paper Cut or naming something the game doesn't have is refused with a plain message.

A level only names the game's own: its rooms, mobjs, items, its rooms' own battles, a fixed list of friendly characters, its music and lights. A sign's or a character's words in a level are plain text (up to 120 bytes; the tags `<p>` and `<k>` only).

**Levels never touch your save.** From the moment one is edited or played until Mario is back where it began, the file's pouch, words and flags are kept aside and put back at the end; nothing saves meanwhile (a Save Block in a level saves nothing; autosave and quick resume wait). Levels are off online and in replays.

## Map edits by hand

```json
{
  "room": "gor_01",
  "things": [
    {"type": "pipe", "pos": [100, 0, 50], "to": "gor_02", "entrance": "w_bero"},
    {"type": "heart_block", "pos": [0, 60, 0], "price": 10, "when": {"story": 20}},
    {"type": "block", "pos": [-60, 60, 0], "item": "ITEM_MUSHROOM", "flag": {"gswf": 6000}},
    {"type": "switch", "pos": [150, 0, 0], "shows": ["secret"]},
    {"type": "pipe", "id": "secret", "hidden": true, "pos": [200, 0, 0], "to": "tik_01", "entrance": "dokan_1"},
    {"type": "npc", "model": "c_kinopio", "pos": [-100, 0, 80], "ry": 90, "say": "Welcome!<p>Have a look.", "shop": ["ITEM_MUSHROOM", "ITEM_HONEY_SYRUP"]},
    {"type": "hide_collision", "target": "a_kaidan_saku01"},
    {"type": "exit", "target": "e_bero", "to": "gor_03", "entrance": "w_bero"}
  ]
}
```

`"room"` may be left out when the file is named after it (`maps/gor_01.json`). Places are the room's own coordinates, as the game's scripts have them (the map editor shows them; blocks float 60 above the floor, as the game's do).

| type | what | fields |
|---|---|---|
| `pipe` | a green pipe; Mario goes down it by holding the stick down on it. `pos` is the floor under it: it stands 30 above it, as the rooms' own pipes | `to`, `entrance` |
| `save_block`, `heart_block` | the game's Save and Heart Blocks | `price` (Heart Block, coins) |
| `jump_stand` | a blue jump stand | `power` (130); `to`, `entrance`: it throws Mario over to another room |
| `block`, `badge_block` | a ? block, a badge block | `item`, `flag` |
| `brick`, `hidden_block` | a brick block (an item or none), a hidden ? block (a coin unless `item`) | `item`, `flag` |
| `switch` | a blue switch | `flag` (set when pressed), `shows` (ids placed at once when pressed) |
| `sign` | a signboard | `say` or `text` |
| `item` | an item on the floor | `item`, `flag` (set once taken: then it isn't placed again) |
| `npc` | a character, by its model's name (`c_kinopio`, `c_botta`...) | `model`, `ry`, `say` or `text`, `shop` (up to 8 items: the shop's window, at the items' prices) |
| `zone` | a loading zone: walking into it changes rooms | `radius` (40), `to`, `entrance` |
| `hide_collision`, `hide_model` | the room's collision object or model (and its children) off | `target` |
| `remove_mobj`, `remove_npc`, `remove_item` | the room's own mobj, NPC or item taken away | `target` |
| `exit` | the room's entrance (its hit name) leads elsewhere | `target`, `to`, `entrance` |
| `coin` | a coin on the floor | |
| `enemy` | a field enemy fighting the room's area's battle `battle` (its battle table's entry; `target` may name the entry instead, the same in every release) | `battle`, `ry` |
| `show_collision`, `show_model` | the room's collision object or model (and its children) on | `target` |
| `move` | the room's own mobj or NPC moved to `pos` | `target`, `pos` |
| `music` | the room's music: `target`, one of the game's (`BGM_STG1_HEI1`) | `target` |
| `light` | the room's light: 1 night mist, 2 white haze, 3 dusk, 4 alarm, 5 deep red | `light` |
| `start`, `goal` | a level's start and goal spot (levels only) | `radius` (goal) |

For every thing:

- `pos` `[x, y, z]` (placed things), `id` (a name of its own, for `shows` and Lua), `hidden` (true: only placed when a switch shows it).
- `when`: `story` (the story's progress, GSW 0, at least), `story_below` (less than), `gswf` / `gswf_off` (a saved flag set / not set), `gsw` with `gsw_min` (a saved byte at least). Things are placed as the room loads, by the save's state then.
- `uses`: `{"gsw": n, "value": v}`, a saved byte written when Mario goes down the pipe, through the zone or off the jump stand.
- `say`: the words, UTF-8, with the game's tags (`<p>` a new box after a wait for A, `<k>` wait for A; a `<k>` is added at the end), laid out in the game's lines of 30 columns (its font never wraps). `text` instead names a message tag, the mod's own (`messages/`, [MODDING.md](MODDING.md#messages-text)) or the game's, for words in more than one language.
- Numbers may be the game headers' names: items (`ITEM_MUSHROOM`), flags (`GSWF_...`), story steps (`STORY_...`).
- `flag`: `{"gswf": n}` or `{"lswf": n}`, as the game's scripts name saved flags. A block without one comes back each time the room loads. Pick flags the game doesn't use for your own.

Rooms take up to 128 things. A thing with a mistake (an unknown type, a missing field, a number out of range) is left out and the rest are used; the log says which file and thing, and the mod manager shows the first one. A target the room doesn't have is reported in the log when the room loads.

All mods' map edits add up, in the mods' order, with the built-in remake set's.

## Lua

`map.place{...}` puts a thing in the room now, with the same fields (`type`, `pos` or `x`/`y`/`z`, `to`, `say`, `item`, `flag_gswf`...), until the room changes; it returns true if it was placed. `map.remove(id)` takes away a placed thing by its id (a map edit's or map.place's). `map.edits()` counts the room's map edits. They change the game, so they do nothing while `ttyd.can_change()` is false ([LUA_MODDING.md](LUA_MODDING.md)).

```lua
ttyd.on("map_load", function(room)
  if room == "gor_01" and flags.gsw(0) >= 10 then
    map.place{type = "save_block", pos = {0, 60, 100}}
  end
end)
```

## Online and replays

A mod with map edits is one every player needs on, as any mod that changes the game; the online hello carries its maps' files' hash, so the same mod with other map edits doesn't play together. Placing follows from the files and the save's state alone, so both games place the same. The editor is off online and in replays.

## Not in this version

- The Enemy maker's battles for field enemies, chests and camera changes.
- Picking a room's models by clicking (they are chosen from the room's list; collision objects can be clicked).
- Levels played together online.

Code: `port/include/port/map_edits.h`, `port/src/common/map_edits_pc.c` (placing), `port/mods/map_edits.cpp` (the files), `port/settings/features/map_editor.cpp` (the editor); levels: `port/include/port/levels.h`, `port/src/aurora/levels_aurora.c` (the hold and the play), `port/settings/features/levels.cpp` (Your levels, the results), `port/settings/features/level_code.cpp` (codes and files).

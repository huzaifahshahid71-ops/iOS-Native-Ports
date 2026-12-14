# Making Blood maps with Map Studio: the guide for agents

You write a **map script**, a JSON file that describes rooms, doors, things and what triggers what.
Map Studio turns it into a Blood `.MAP`, checks that Caleb can walk it, and tells you in plain words
what to fix. You never write sectors, walls or channels yourself.

## The loop

1. Write `my_map.json` (start from an example: `msmap new estate -o my_map.json`).
2. `msmap build my_map.json --svg top.svg`
3. Read every `ERROR` and `WARNING`. Each one names the part of the script (`rooms[3]`, `door d1`,
   `use[2] (tower "t1")`) and most end with `fix:`. Fix them and build again.
4. Done when it prints `OK` and no `WARNING`s you didn't mean. `NOTE`s are information.

With the MCP server the same loop is `build_map` → read `errors`/`warnings` → change the script → `build_map`.

Exit code 0 means the map is fine. `--json` gives the result as JSON.

## Sizes (Build units). Make things BIG.

| what | number |
|---|---|
| Caleb's width / height / eye | 384 / 1082 / 907 |
| a door Caleb fits through | 1024 wide (512 at the very least), 1536+ tall |
| a corridor | 768–1536 wide |
| a small room / a big hall / an arena | 2048 / 4096–8192 / 12288+ |
| a normal ceiling | 2048 (the default) |
| one step Caleb walks up | up to 496 (use 256–384) |
| a ledge Caleb jumps onto | up to 1440 (use 1024 or less) |
| can't be jumped | 1536 and more |
| one storey | 2048–3072 |

x grows to the **east**, y grows to the **south** (as on the screen). Heights grow **up**.
A room's `rect` is `[x1, y1, x2, y2]`: north-west corner, then south-east corner.
Keep coordinates between −60000 and 60000.

## The smallest map

```json
{
  "name": "first",
  "mode": "single",
  "theme": "castle",
  "rooms": [
    { "id": "hall", "rect": [0, 0, 4096, 4096],
      "things": [ { "thing": "player start", "spot": "west", "facing": "east" },
                  { "thing": "shotgun", "spot": "center" } ] },
    { "id": "yard", "size": [6144, 6144], "east_of": "hall", "gap": 256, "sky": true,
      "things": [ { "thing": "axe zombie", "count": 3 } ] }
  ],
  "doors": [ { "id": "d1", "between": ["hall", "yard"] } ]
}
```

## The script

Top level:

| key | what |
|---|---|
| `name` | file name (8 letters are used) |
| `mode` | `"bloodbath"` (the default), `"single"`, `"coop"` |
| `theme` | the look of everything: `castle manor brick church crypt cave industrial hell garden snow warehouse tomb` |
| `light` | 0 bright … 30 dark (the default light for rooms) |
| `sky` | the sky picture (a texture name) |
| `room_height` | default height of rooms (2048) |
| `use` | templates to place (see Templates) |
| `rooms` | rooms; a room can hold `inside: [rooms]` |
| `doors` `openings` `windows` `corridors` `connections` | ways between rooms |
| `things` (also `monsters`, `weapons`, `items`, ...) | things not given inside a room |
| `switches` | switches and buttons on walls |
| `links` | what triggers what |
| `start` | where Caleb starts, if no `player start` thing: a room id or `[x, y]` |

### Rooms

Where it is (pick one):

- `"rect": [x1, y1, x2, y2]`
- `"at": [x, y], "size": [w, h]` (north-west corner) or `"center": [x, y], "size": [w, h]`
- `"size": [w, h], "east_of": "hall", "gap": 256` (also `west_of`, `north_of`, `south_of`;
  `"align": "start" | "center" | "end"`, `"offset": n`). `gap: 0` makes the rooms touch.
- inside another room: put it in that room's `"inside": [...]`, or give `"in": "hall"`. With
  `"in"` and no position, `"place": "ne"` (or `center`, `n`, `sw`, ...) and `"margin"` put it there.
- `"rects": [[...], [...]]` one room made of several rectangles (L shapes, rings)
- `"poly": [[x, y], ...]` any shape, `"circle": [cx, cy, r]`

A room inside another is cut out of it. Rooms that overlap: the later one wins.

Heights:

| key | what |
|---|---|
| `floor` | floor height (0 is ground level) |
| `raise` / `sink` | floor higher / lower than the room it is in |
| `height` or `ceiling` | ceiling as height above the floor, or as an absolute height |
| `sky` | `true`: open sky instead of a ceiling (rooms inside it are outdoors too, unless they have `walls`, `height` or `roof`) |
| `walls` | `128`: a solid wall this thick around the room (makes a building you can see from outside) |
| `solid` | `true`: a solid block (pillar, crate stack you can't enter) |

A raised room with `raise` > 1536 and no way up is treated as a block. To make a platform you can
climb, give it stairs, a ramp or a lift.

Look: `"theme"`, `"light"`, `"tex": {"wall": ..., "floor": ..., "ceiling": ..., "edge": ..., "outside": ...}`
(`"floor_tex"`, `"wall_tex"` also work). Find textures with `msmap textures stone` or the MCP
`list_textures`. A texture is a name like `"brick_red"` or a tile number.
`"flicker": "torch"` (`flicker torch candle strobe pulse blink fire storm search`).

Shape of the floor:

- `"slope": {"dir": "east", "rise": 512}` the floor rises 512 toward the east (a ramp).
  `"slope": {"floor": {...}, "ceiling": {...}}` for both.
- `"stairs": {"dir": "north", "rise": 1024, "count": 6}` the room becomes steps going up to the north.

What it does:

| key | example | what |
|---|---|---|
| `lift` | `{"to": 1024}` or `{"by": 1024, "wait": 3, "speed": 2}` | a lift: press use on it (or trigger it); it goes up, waits `wait` seconds, comes back |
| `lift` | `{"to": 1024, "use": false, "start": "down"}` | a lift only a link moves |
| `move` | `{"ceiling_to": 0, "crush": true}` | anything that moves (crushers) |
| `water` / `lava` | `true` | a pool (`"liquid": "blood"`, `"slime"`); `"depth": 1024` |
| `damage` | `{"type": "burn", "amount": 10}` | hurts (`burn bullet explode drown spirit tesla fall`) |
| `secret` | `true` | counts as a secret when Caleb walks in |
| `exit` | `true` or `"secret"` | walking in ends the level |
| `teleport` | `"room2"` or `{"to": "room2", "spot": "center", "facing": "east"}` | walking in teleports |
| `ambient` | `"rain"` or `{"sound": "crickets", "volume": 80, "far": 6000}` | a looping sound you hear in and around the room (see Sounds) |
| `things` | `[...]` | things in this room (no `"room"` needed) |

### Doors and other ways between rooms

```json
{ "id": "d1", "type": "door", "between": ["hall", "yard"] }
```

The two rooms must touch or have a gap between them (the door fills the gap). `type` is `door`,
`opening` (a doorless hole), `window`, `secret door` (looks like the wall) or `corridor` (a hallway
between rooms that are apart, straight or with one bend; it ramps if the floors differ).

| key | what |
|---|---|
| `width` / `height` | default 1024 wide (windows 512), as tall as the rooms allow |
| `align` `offset` `at` | where along the wall |
| `side` | for a room inside another: which wall of the inner room (`north` ...) |
| `key` | `skull eye fire dagger spider moon`: needs that key |
| `locked` | `true`: only a link can open it |
| `use` | `false`: pressing use does nothing (a link opens it) |
| `open` | `true`: starts open |
| `close_after` | seconds: closes again by itself |
| `speed` | seconds to open |
| `sound` | a preset: `stone`, `stone door`, `wood`, `creak`, `metal`, `lift`, `platform`, `hydraulic`, `slide`, `air`, `none`; or words `"creaking door"`; or `{"start": "creak", "stop": "door shut"}`; or four IDs `[starts opening, done opening, starts closing, done closing]` (lifts take the same) |
| `tex` | the door's picture |
| window: `sill`, `bars` | the height of the bottom, `true` for bars |

### Things

```json
{ "thing": "axe zombie", "room": "yard", "spot": "ne", "id": "boss" }
```

- `thing`: a name (`msmap things zombie`, MCP `list_things`). Weapons, ammo, keys, health, armor,
  power-ups, monsters, traps, decorations, lights, `player start`, `bloodbath start`.
- where: `room` + `spot` (`center north south east west ne nw se sw random`, default center) +
  `offset: [dx, dy]`, or an exact `at: [x, y]`. A spot that lands on a pillar or hedge moves to
  free floor.
- `count: 4` a small group; `facing: "east"` (monsters and starts face the middle of the room by default)
- monsters: `ambush`, `deaf`, `guard` (stays put), `health`
- `only: ["bloodbath"]`, `skill: 3` (appears from that skill up)
- `height: 512` above the floor, `on: "ceiling"`, `scale`, `pal`, `block`
- `id`: needed if a link uses it
- `on_death: {"do": "open", "target": "d2"}`, `on_pickup: {...}`: a link written on the thing
- spawner: `{"thing": "monster spawner", "spawns": "hell hound", "id": "sp1"}` makes the monster when triggered

### Switches

```json
{ "id": "s1", "room": "hall", "wall": "south", "look": "lever", "opens": "gate" }
```

- `kind`: `switch` (flips on/off each press), `button` (pops back), `once`
- `look`: `knob, two buttons, lever, lever box, light switch, button, red button, skull portrait, horned plaque, pull chain, dial`
- `wall`: which wall of the room it hangs on; `height` of its centre above the floor (907, Caleb's eye: the game's "use" is a straight line from the eye, so a much lower or higher switch can't be pressed)
- `sound`: the click when pressed (`"latch"`, an ID; default 203, a latch)
- `opens` (also `controls`, `targets`): a short way to write a link; `"action": "toggle"` changes what it does
- `key`, `locked`

### Links: what triggers what

```json
{ "when": "s1", "do": "open", "target": "gate" }
```

`when` (the cause):

| write | means |
|---|---|
| `"s1"` | the switch s1 is pressed (an id alone does the usual thing: a monster dies, an item is picked up, a room is entered) |
| `"press s1"`, `"s1 pressed"` | a switch or anything with an id is used |
| `"enter hall"` / `"leave hall"` | Caleb walks into or out of a room |
| `"boss dies"` / `"kill boss"` | a monster with that id dies |
| `"all of m1 m2 m3 die"` | the last of these monsters dies |
| `"pick up key1"` | an item is picked up |
| `"shoot t1"` | a thing is shot |
| `"d1 opens"` / `"d1 closes"`, `"lift1 goes up"` | a door or lift moves |
| `"level start"` | when the level begins |
| `"every 5 seconds"` | a timer |

`do` (the effect): `open`, `close`, `toggle`, `on`, `off`, `lock`, `unlock`, `spawn`, `wake`,
`explode`, `fire`, `exit`, `secret exit`, `secret`.
`target`: an id (door, lift room, spawner, trap, monster), or a list of ids.
`delay`: seconds. `once: true`: only the first time.

## Sounds

Every sound is an ID from Blood's `SOUNDS.RFF`. In a script you can write the ID, its name
(`"SLABMOVE"`) or words (`"rain"`, `"stone door"`, `"thunder"`): the best match of the right kind is
used. Look them up with `msmap sounds WORDS --kind KIND` (MCP `list_sounds`):

| kind | for | e.g. |
|---|---|---|
| `ambient` | a room's `"ambient"`, an `ambient sound` thing | `rain`, `wind`, `crickets`, `birds`, `drip`, `fire`, `waves` |
| `moving` / `stop` | doors and lifts (`"sound"`) | `stone`, `creak`, `elevator` / `door shut`, `clank` |
| `switch` | a switch's `"sound"` | `latch`, `lever` |
| `effect` | a `sound` thing that plays when a link turns it on | `thunder`, `scream`, `bell`, `explosion` |
| `voice` | a `player sound` thing: Caleb speaks | words he says, like `"I live again"` |

Sound things:

```json
{ "things": [
    { "sound": "thunder", "id": "boom", "room": "yard" },
    { "thing": "ambient sound", "sound": "crickets", "room": "yard", "spot": "ne", "volume": 70, "near": 1024, "far": 6000 },
    { "thing": "player sound", "sound": "I live again", "id": "line1" } ],
  "links": [ { "when": "enter yard", "do": "on", "target": "boom", "once": true } ] }
```

- A `sound` thing plays once each time a link turns it on; `"every": 5` repeats it every 5 seconds.
- An ambient sound is loud within `near`, fades out at `far`, `volume` up to 127. Rooms with
  `"ambient"` get one in the middle, sized to the room. `"off": true` makes it wait for a link.
- Sounds marked "no audio" in the list are left out of searches; an ID without audio gives a warning.

## Recipes

A button in one room opens a door far away:

```json
{
  "mode": "single",
  "rooms": [
    { "id": "a", "rect": [0, 0, 3072, 3072], "things": [ { "thing": "player start" } ] },
    { "id": "b", "size": [3072, 3072], "east_of": "a", "gap": 0 },
    { "id": "c", "size": [3072, 3072], "east_of": "b", "gap": 128, "things": [ { "thing": "tommy gun" } ] }
  ],
  "openings": [ { "id": "o1", "between": ["a", "b"] } ],
  "doors": [ { "id": "far", "between": ["b", "c"], "use": false } ],
  "switches": [ { "id": "btn", "room": "a", "wall": "north", "kind": "button", "look": "red button" } ],
  "links": [ { "when": "btn", "do": "open", "target": "far" } ]
}
```

A lift that a switch sends up (and nothing else moves it):

```json
{
  "mode": "single",
  "rooms": [
    { "id": "yard", "rect": [0, 0, 6144, 6144], "sky": true, "things": [ { "thing": "player start", "spot": "sw" } ],
      "inside": [
        { "id": "roof", "rect": [3072, 0, 6144, 2048], "raise": 2048, "things": [ { "thing": "life essence" } ] },
        { "id": "lift1", "rect": [3584, 2048, 4608, 3072], "lift": { "to": 2048, "use": false, "wait": 4 } }
      ] }
  ],
  "switches": [ { "id": "s1", "room": "yard", "wall": "west", "look": "lever" } ],
  "links": [ { "when": "s1", "do": "on", "target": "lift1" } ]
}
```

Kill everything in the room, then a door opens; a secret; the exit:

```json
{
  "mode": "single",
  "rooms": [
    { "id": "pen", "rect": [0, 0, 6144, 4096],
      "things": [ { "thing": "player start", "spot": "west" },
                  { "thing": "axe zombie", "id": "z1", "spot": "ne" },
                  { "thing": "axe zombie", "id": "z2", "spot": "se" } ] },
    { "id": "stash", "size": [2048, 2048], "north_of": "pen", "gap": 128, "secret": true,
      "things": [ { "thing": "doctors bag" } ] },
    { "id": "out", "size": [2048, 2048], "east_of": "pen", "gap": 128, "exit": true }
  ],
  "doors": [ { "id": "gate", "between": ["pen", "out"], "locked": true },
             { "id": "hidden", "type": "secret door", "between": ["pen", "stash"] } ],
  "links": [ { "when": "all of z1 z2 die", "do": "unlock", "target": "gate" },
             { "when": "all of z1 z2 die", "do": "open", "target": "gate" } ]
}
```

Monsters appear when Caleb walks in:

```json
{ "things": [ { "thing": "monster spawner", "spawns": "hell hound", "room": "arena", "id": "sp1", "count": 3 } ],
  "links": [ { "when": "enter arena", "do": "spawn", "target": "sp1", "once": true } ] }
```

(`count` makes 3 spawners; only the first gets the id. Give each its own id to spawn them all.)

## Templates: whole buildings in one line

A bloodbath map: a big yard with a manor, a tower, a garden and a house, ten starts and weapons.

```json
{
  "name": "towns",
  "mode": "bloodbath",
  "theme": "manor",
  "rooms": [ { "id": "yard", "rect": [0, 0, 24576, 16384], "sky": true } ],
  "use": [
    { "template": "manor", "id": "m", "in": "yard", "place": "nw", "outside": "yard" },
    { "template": "tower", "id": "t1", "in": "yard", "place": "ne", "facing": "west", "height": 3072, "loot": "tommy gun" },
    { "template": "garden", "id": "g", "in": "yard", "place": "s", "size": [12288, 6144] },
    { "template": "house", "id": "h1", "in": "yard", "place": "e", "facing": "west", "outside": "yard" },
    { "template": "bloodbath starts", "rooms": ["yard", "g", "m"], "count": 10 },
    { "template": "weapons", "rooms": ["yard", "g", "m", "h1"] }
  ]
}
```

`msmap templates` lists them (house, tower, manor, chapel, crypt, warehouse, courtyard, garden, hedge
maze, graveyard, arena, pool, bridge, stairs, ramp, platform, lift, pillars, cover, pit, corridor,
hall, secret room, teleporters, ambush, bloodbath starts, weapons, switch door, exit).
`msmap templates tower` shows a template's options.

- Place it with `at` (north-west corner), `center`, `east_of`/... with `gap`, or `in` + `place`.
- `facing` turns it: the door of a house faces south unless you say `"facing": "east"`.
- Buildings with a door take `"outside": "yard"`: the room the front door opens to.
- Its rooms get ids `<id>.<part>`: the main room is `<id>`; `msmap templates manor` lists the parts.
  Use these ids in your own doors and links: `{"between": ["yard", "h1"]}`.
- Templates can be inside your rooms and your rooms can be inside templates.
- `bloodbath starts`, `weapons` and `ambush` need no position: `{"template": "bloodbath starts", "rooms": ["g", "m"], "count": 12}`.

## Mistakes the checker catches (and you should avoid)

- A door narrower than 512 or lower than 1152, a ceiling lower than 1082: Caleb doesn't fit.
- A room with no door, opening, stairs or lift: "Caleb can't get here from the start".
- A key behind the door it opens.
- A pit or a high room with no way back out: "can't get back out" (fine for a death pit).
- Floors that differ by more than 496 at a door: add stairs, a ramp or a lift.
- A link to an id that doesn't exist (with a "did you mean").
- Bloodbath: fewer than 8 starts, starts close together, no weapons.

## Seeing it

- `msmap build my.json --svg top.svg`: a picture from above, floors shaded by height, arrows for links.
- `msmap shoot MY.MAP --game GAME_DIR --at 1024,2048,east --do "wait 800; shot hall"`: screenshots
  from the real game (needs the game files, a built `notblood`, Xvfb).
- The Map Studio app (`index.html`) shows the map in 3D and lets you walk it.

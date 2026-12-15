# Blood Map Studio

Make Blood maps by describing them. A **map script** (JSON) lists rooms, doors, lifts, switches,
things and what triggers what. Map Studio turns it into a `.MAP` that NotBlood (and Blood) loads, and
checks that Caleb can actually play it.

It's built for people and for AI agents, small local models included. The same scripts work in the
app, on the command line and through an MCP server.

## What it makes

- **Rooms by description:**
  - rectangles, L shapes, circles, any polygon;
  - rooms next to or inside other rooms;
  - floors, ceilings, open sky, slopes, stairs;
  - buildings with walls you can see from outside, pillars.
- **Ways between rooms:** doors, windows, openings, secret doors and corridors, all sized for Caleb.
- **Room effects:** lifts, crushers, water, lava, damage, secrets, exits, teleporters, flickering
  lights, ambience.
- **Links**, for example:
  - a switch opens a door across the map;
  - killing all of a group opens a gate;
  - entering a room spawns monsters;
  - a timer;
  - a lift that only a lever moves.

  Channels, relays and combination switches are worked out for you.
- **About 400 textures by name** (`brick_red`, `grass`, `metal_door`…).
- **Every Blood thing by name** (`tommy gun`, `axe zombie`, `skull key`, `pine tree`…).
- **588 map sounds by words:** `"ambient": "rain"`, a door that creaks and then shuts, a switch's
  click, thunder when you walk in, a line Caleb says.
  - Each sound has a plain description, from the sound reference in `data/blood_map_sounds.json`.
  - All 588 IDs and names match `SOUNDS.RFF`.
- **29 templates** you can place, turn and combine, with your own rooms inside them:
  - buildings: house, tower, manor, chapel, crypt, warehouse;
  - outdoors: courtyard, garden, hedge maze, graveyard, arena, pool;
  - pieces: bridge, stairs, ramp, platform, lift, pillars, cover, pit, corridor, hall;
  - gameplay: secret room, teleporters, ambush, bloodbath starts, weapons, switch door, exit.
- **A checker that speaks plainly**, with a `fix:` for each problem:
  - "the key is behind the door it opens";
  - "Caleb can't get here from the start";
  - "can't get back out of the pit";
  - "door only 384 wide";
  - "see-through texture on a floor".

  Its numbers were measured on Caleb in the real game: he steps up to 496 and jumps onto 1440.

## The app

Ways to open it:

- **On a NotBlood server:** `http://<server>/mapstudio`.
- **As one file:** run `node build.js`, then open `dist/MapStudio.html` in any browser.
- **While working on it:** serve `tools/` and open `mapstudio/app/index.html`.

What it does:

- **2D editing:**
  - select, move (drag), resize (drag a corner);
  - draw rooms (`R`);
  - doors between two rooms (`D`);
  - things (`T`) and switches (`S`);
  - templates (`P`);
  - links (`L`): click what triggers, then what it acts on.

  Every change goes into the script and rebuilds in milliseconds. Undo, copy and delete work on all
  of these.
- **Panels:**
  - *Selected:* every option of a room, door, thing, switch or template, plus "Edit as JSON" for the rest;
  - *Links:* the links, typed in plain words;
  - *Problems:* click one to go there;
  - *Script:* the whole map as text;
  - *Add:* templates and things;
  - *Textures:* names and pictures; every tile of the ART files; every animation (SEQ and QAV), playable;
    every map sound with its description, playable with `SOUNDS.RFF`.
- **Walk (`▶ Walk`):** a small game.
  - WASD to move; click to look with the mouse; click or Ctrl to shoot.
  - Doors, switches, lifts, keys, secrets and links work as wired, including combination switches,
    relays, delays and timers.
  - Monsters wake up, chase and fight; **`M` turns them on or off**. Killing a monster fires its links.
  - With your Blood files loaded:
    - real textures and sky;
    - monsters play their walk and death animations, facing the right way;
    - the shotgun is in Caleb's hands;
    - with `SOUNDS.RFF` too, you hear the ambience, doors and lifts, switches, sound triggers and the shotgun.
  - **Editing in 3D:** look at the floor, the ceiling or a wall of the room you stand in.
    - `PgUp`/`PgDn` raise or lower it;
    - `[` and `]` change its texture;
    - `T` says what it is.
- **3D:** the whole map from outside. Walls facing you are left out, so you see into the rooms.
- **In the game:** on a server, the map opens in the browser version of NotBlood. Elsewhere, download
  it and start it with the command shown.
- **Raw editor:** every field of every sector, wall and sprite, like XMAPEDIT. Its tools:
  - join two sectors, or split one between two corners;
  - align wall textures;
  - shade gradients;
  - find by type, tile or channel;
  - statistics;
  - repair.

  Changes made here don't go back into the script. `Open` with a `.MAP` file goes straight to it.
- **Game files:** pick `TILES000.ART`–`TILES017.ART`, `BLOOD.RFF` and `SOUNDS.RFF` from your Blood folder. They stay
  in your browser and are never uploaded.

## For agents: command line and MCP

```sh
node bin/msmap.js new estate -o my_map.json      # start from an example
node bin/msmap.js build my_map.json --svg top.svg  # -> MY_MAP.MAP, plus a picture from above
node bin/msmap.js check SOME.MAP                   # check any map
node bin/msmap.js fix SOME.MAP                     # repair links, sprite sectors, x-sprites
node bin/msmap.js templates tower                  # what a template does, its options and parts
node bin/msmap.js textures red brick               # find textures
node bin/msmap.js things shotgun                   # find things
node bin/msmap.js sounds rain --kind ambient       # find sounds (ambient, moving, stop, switch, effect, voice)
node bin/msmap.js guide                            # the whole guide
```

The guide for writing scripts is [AGENTS.md](AGENTS.md). Every whole example in it is built by the
tests.

`bin/msmap-mcp.js` is an MCP server. It uses stdio and needs no dependencies. Its tools are:

- `guide`;
- `build_map`, `check_map`, `fix_map`;
- `list_templates`, `describe_template`;
- `list_textures`, `list_things`, `list_sounds`, `list_themes`;
- `example`;
- `render_topview`.

To add it to Claude Code:

```sh
claude mcp add blood-maps -- node /path/to/NotBlood-Chosen/tools/mapstudio/bin/msmap-mcp.js
```

**From a NotBlood server, nothing to install:** every relay runs it at `/mcp` (see SERVER.md):
`claude mcp add --transport http blood-maps https://blood.pi-mole.com/mcp`. Over HTTP the tools take scripts and
maps in the request and answer with download links for the `.MAP` and its picture. `node bin/msmap-mcp.js --http 8091`
runs that mode yourself.

## In the real game, automatically (Linux)

`tools/gametest.js` runs NotBlood on a virtual screen. It loads a map, puts Caleb somewhere, presses
keys and takes screenshots:

```sh
node tools/gametest.js MAP.MAP --game GAME_DIR --at x,y,angle --do "wait 800; press e; shot view"
```

It needs Xvfb, ImageMagick, xdotool, a `notblood` built with `make blood`, and your own Blood files.
`tools/calibrate.js` measures how high Caleb can step and jump.

## Limits

- **The checker on Blood's own maps:**
  - It finds no errors in the 22 maps that ship in `notblood.pk3`.
  - It doesn't follow sliding, rotating or path sectors, or the markers of Blood's own teleporters.
    On those maps "Caleb can reach N sectors" counts low.
  - On maps from Map Studio it follows everything the compiler makes.
- **The walk** is close to the game, not the game:
  - monster health, speed and damage are approximate;
  - monsters walk but don't fly or swim;
  - sliding and rotating sectors don't move.

  "In the game" is the real thing.

## Files

| file | what |
|---|---|
| `lib/compile.js` | map script → map |
| `lib/templates.js` | the templates |
| `lib/check.js` | reachability, keys, traps, sizes; `fix()` repairs |
| `lib/validate.js` | structure checks (`strict` for maps Map Studio makes) |
| `lib/geometry.js` | rooms painted on a plane → sectors and walls |
| `lib/blood.js` | things, keys, sounds, Caleb's measurements |
| `lib/textures.js` `lib/tileinfo.js` | texture names and themes, tile sizes (numbers only) |
| `lib/sounds.js` | the map sounds, searchable (made by `tools/mksounds.js` from `data/blood_map_sounds.json`) |
| `lib/topview.js` | the picture from above |
| `lib/studio.js` | what the command line and MCP server share |
| `bin/msmap.js` `bin/msmap-mcp.js` | command line, MCP server |
| `app/` | the app: `app.js` editor, `play.js` the walk as a game, `audio.js` Blood's sounds, `examples.js` (made by `build.js`) |
| `build.js` | `dist/MapStudio.html` and the server's copy |
| `tests/` | `npm test` |

The app also uses the map maker's files in `../mapeditor`:

- `mapfile.js`: reads and writes `.MAP`;
- `mapgeo.js`: geometry, join, split, align;
- `view3d.js`: the 3D view and Blood's triggers;
- `gamefiles.js`: ART, RFF, SEQ, QAV and the sounds in `SOUNDS.RFF`;
- `fulleditor.js`: the raw editor.

Nothing of Blood is included: textures, sounds and animations come from your own game files.

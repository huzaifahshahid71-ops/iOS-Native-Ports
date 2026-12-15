Character packs
===============

A **character pack** is a new look for [Play as](PLAY_AS.md), made by players and the community and loaded from the [mods folder](MODDING.md). Paper Cut ships the format, the tools and an empty template, and **no character art**: Mario, Luigi, Peach and Bowser come from your own disc, and anything else is up to the pack's maker.

A pack is a look on top of one of the four built-in picks, its **base**. It plays exactly as that pick does (Mario's moves, scripts, damage and Action Commands, the base's hammer look and Bowser's fire breath, Peach's float, Luigi's jump); only the model, the animations it has, the name in the text, the faces, the pause tabs' lettering and the voice change. What a pack doesn't have is its base's.

## Using one

1. Put the pack's folder (or, in the full game, its `.zip`) in the mods folder, beside your mods: `mods/cutout/character.txt`, `mods/cutout/a/...`.
2. Start Paper Cut. Settings > Games and mods > Mods > **Use a character pack** lists the packs that loaded; **Character packs** below it lists every pack found, who made it, how many of Mario's animations it has of its own, or why it wasn't loaded.
3. Pick one. Play as changes to the pack's base (a pack made over Peach plays as Peach), and the pack shows while that pick is chosen. Picking another Play as hides it again; picking the base again shows it. Brothers mode and versus battles show the brothers as themselves, as they do for every pick.

The Wardrobe shows the pack's name, "n of 196 animations of its own", and the costumes. The base's colour rows aren't shown: they recolour the base's own model, and a pack has its own textures.

The choice is kept in `character_pack.txt` in the user folder, by the pack's id. The settings rows work by controller, keyboard, mouse and touch like every other row.

## Online, replays and saves

A pack is **look-only**. It never changes how the game plays, so it is not part of the online mods check, and other players don't need it:

- Online, only the base pick ever crosses (the Play as setting, `playable_luigi`, and each ghost's pick: always one of the four). Other players see your base pick, drawn from their own disc; the pack choice (`character_pack.txt`) stays on your device. When the room's pick is a pack's base, each player who has that pack chosen sees it on their own screen.
- Replays and save files record the base pick only; a replay plays the same with or without the pack.

This was chosen over putting packs in the mods hash: a hash would split rooms over a look, and anything a pack could carry into play (a model, timing) would have to be synced. Look-only keeps every rule and the wire protocol exactly as they are.

## What a pack holds

```
character.txt        the manifest (UTF-8, key=value lines, # comments)
a/<model>            the model and its animations, in the game's own format (AnimationPoseData)
a/<texture>-         its texture file (TPL), named by the model
a/<back model>       optional: a view from behind, with its own texture file
faces/hud.png        optional: the HP face (status bar, battle), head.png (pause menu), emblem.png (level row)
tabs/tex1_*.png      optional: the pause menu's tab lettering, under Dolphin's texture names
```

Zips may hold the pack in one top-level folder (zipping the folder does that); entries stored or deflated.

### character.txt

| Key | |
|---|---|
| `format` | required: `1` |
| `id` | required: lower-case letters, digits, `.`, `_`, `-` (reverse-DNS is a good habit) |
| `name` | required: its name, as the text says it (up to 20 letters the game's font has) |
| `name.de` `name.fr` `name.es` `name.it` | its name in that language (else `name`) |
| `name.ja` | its name in Japanese, in kana (up to 12); without it, Japanese text keeps Mario's name |
| `author`, `version`, `description` | shown on the settings page |
| `base` | required: `mario`, `luigi`, `peach` or `bowser`; or a partner (`goombella` ... [A partner's pack](#a-partners-pack)) |
| `model` | required: its model, `a/<model>` (up to 11 letters, digits, `_`, `-`) |
| `back` | optional: its back view's model; Mario's back-facing animations (`M_W_1R`...) play there |
| `front_only` | `1`: never from behind (Mario's back-facing animations play as the front ones) |
| `scale`, `menu_scale` | its size in Mario's place, and in the pause menu's figures (0.1 to 4) |
| `breath_up` | a `bowser` pack's Fire Breath: how high its mouth is over its feet in the field (1 to 200; the built-in's is 24); the battle flame moves with it |
| `pronouns` | `he` or `she` (Peach's grammar: "she", "her", the European languages' agreements); default the base's |
| `text` | `0`: the text keeps Mario's name |
| `standin.<Mario's animation>` | its own animation for one of Mario's that it has no animation of that name for; `,back` to play it on the back view |
| `plain.<kind>`, `plain_back.<kind>` | its plain moves (`idle stand walk run talk up down hurt attack`). With `plain.stand` set it never falls back to its base: every animation it lacks plays the nearest of these |
| `sound.<step_l step_r jump land hip_drop hip_drop2>` | a game sound's name for Mario's field sounds |
| `voice.<SFX_VOICE_MARIO_...>` | a game sound's name for that clip of Mario's voice, or `none` |
| `voice_pitch`, `voice_volume` | for those clips (-8192..8191, 0..256) |

Sounds are always the game's own, from the player's disc: a pack maps to them by name and carries no audio.

### Fallbacks

Each frame Paper Cut looks up Mario's animation for the pack, as it does for the built-in picks:

1. an animation of the same name in its model (`M_W_1`; in battle `M_W_1@b`, or the field one for the few that are the same in battle), or its back view's for Mario's back-facing names;
2. a stand-in it declares (`standin.M_H_1=Swing`);
3. its plain moves, when it has `plain.stand`;
4. otherwise its **base** stands in for that animation: the base's model plays it as it does for that pick (with base `mario`, Mario himself).

So a pack is playable from its first animation, and every animation added makes more of the game its own. The Wardrobe and the settings page show the count: **n of 196 animations of its own** (Mario's 111 field and 85 battle animations; `tools/port/anim_parity.py report` lists them with their lengths and loops).

## A partner's pack

The same pack, with the same tools and checks, can dress a partner instead: set `base` to `goombella`, `koops`, `flurrie`, `yoshi`, `vivian`, `bobbery` or `mowz`. A partner's pack is never a Play as pick: it is a [partner skin](COSTUMES.md#partner-skins) of that partner alone, worn from the partner's **Skin** row in the Wardrobe (Start menu, Mario or Party tab). While it's worn:

- it is drawn in the partner's place, at the partner's height times its `scale`;
- its `name` is the partner's in the menus' partner lists (the Party tab, battle's Change Partner), in the menu language (`name.de` ...; `name.ja` in Japanese, else the partner's own);
- its `faces/hud.png` is the partner's face on the status bar and the partner lists (else the partner's own).

It plays exactly as the partner does: the moves, the field ability, the dialogue's name in the story's text all stay the partner's. Look-only, like a Play as pack: it is a skin, so it's off in online co-op and replays (COSTUMES.md says why).

Its animations are named as the partner's (`anim_parity.py pnames` lists them: `PKR_W_1` for Goombella), with or without the prefix (`W_1`); a `standin.<the partner's animation>` names one of its own for one it lacks. Anything else plays the nearest it has: the same move's first (`W_1` for `W_2`), else standing (`S_1`). The settings page's **Character packs** shows "Dresses Goombella: n of 32 animations of its own".

Play as's own keys (`back`, `front_only`, `breath_up`, `pronouns`, `text`, `menu_scale`, `plain.*`, `plain_back.*`, `sound.*`, `voice*`) are refused in a partner's pack, with the line they're on. `char_pack.py template OUT --base goombella` writes a partner's template; `char_pack.py check` and `anim_parity.py pack` count it against the partner's animations.

## Tools

- `tools/port/char_pack.py template OUT [--base PARTNER]`: the empty template (below), written into OUT; with a partner, a partner's pack.
- `tools/port/char_pack.py check DIR`: the checks the game makes, with the same plain messages, then its animation count. Run it before sharing a pack.
- `tools/port/anim_parity.py pack DIR [--list] [--strict]`: for each of Mario's 196 animations, the pack's own, its stand-in or its base's. `--strict` fails unless all 196 are its own.
- `tools/port/char_pack.py zip DIR OUT.zip`: the pack zipped to share.
- `tools/port/character_tool.py` ([CHARACTERS.md](CHARACTERS.md)): a model into PNGs, JSON and a Blender scene and back. Use it on a model of your own making; name each animation after Mario's (`M_S_1`, `M_W_1`, ... and `<name>@b` for battle), at his length and loop.

## The template

[`examples/character_packs/cutout`](../examples/character_packs/cutout) is a plain paper cut-out: a card body and a round card head in cream with a red band, made from scratch by `char_pack.py template` (plain shapes and colours, nothing taken from any game). It has eight of Mario's animations (stand, idle, walk, run, jump up and down, talk, hurt) and two stand-ins, faces, and every line of `character.txt` explained. Its base is Mario, so everything else is Mario's own model: copy it, rename the id, and replace it piece by piece. [`cutout_goombella`](../examples/character_packs/cutout_goombella) is the same cut-out as a partner's pack (`char_pack.py template OUT --base goombella`): Goombella's stand, idle, walk, run, jump, talk and hurt under her names, and its HP face.

## How to test

1. `char_pack.py check DIR`; then copy the folder into the mods folder and start the game.
2. The log says `[charpack] <id> (...) loaded: plays as <base>, n of 196 animations of its own`, or `[charpack] <folder> refused: <why>`.
3. `TTYD_LUIGI_TRACE=1` logs each stand-in as it changes: `[play-as] field: Mario M_W_1 4 M_W_1` (the pick's number, then the animation drawn); for the base standing in, the base's number.
4. `TTYD_CHAR_PACK_FUZZ=<n>` checks each loaded pack's files mutated n times and logs `[charpack] fuzz: ... no crash`.

The scenarios `charpack_template`, `charpack_broken` and `charpack_builtins` (tests/port/testpass) load the template and pick it, refuse a broken pack, and play the four built-in picks unchanged.

## Safety

A pack is read once, at startup, and checked whole before the game sees a byte of it: the manifest's every line; the model's every table's place and size, every count, every index the drawing code follows (each vertex, normal, colour and texture coordinate of each drawing), the part tree (one tree, no loops), every texture and picture it names, and every animation (its tables, its keys in order, every change a key makes landing on something the model has, every texture slot it moves staying on a picture the model has); and the texture file's every picture, format, size and palette. Anything off and the pack is refused with a plain message in the log and on the settings page; none of it is used. A refused pack never stops the game, and the other packs still load.

## The legal line

**Packs must not contain Nintendo's assets or rips from other games**: no models, textures, sounds or text taken from Paper Mario or any other game, and no characters drawn or modelled from them. Paper Cut hosts and links **no** character packs, the template is our own placeholder art, and nothing in Paper Cut downloads packs. What you put in your own mods folder, and what you share, is your responsibility.

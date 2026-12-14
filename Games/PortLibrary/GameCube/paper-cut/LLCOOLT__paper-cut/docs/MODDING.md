Mods
====

Paper Cut loads mods from the **mods folder** in the user folder (next to `settings.txt` and the memory cards):

| Platform | Mods folder |
|---|---|
| Windows | `%APPDATA%\ttyd\mods` |
| macOS | `~/Library/Application Support/ttyd/mods` |
| Linux | `~/.local/share/ttyd/mods` |
| iOS | Files > TTYD > Saves > mods |
| Android | the app's internal storage: **Add a mod...** on the launcher's Mods tab installs a file from the phone |
| Portable mode | `User/mods` beside the program, when a `portable.txt` is there ([PORTABLE.md](PORTABLE.md)) |

On a computer, **Open the mods folder** (the launcher's Mods tab, or Settings > Games and mods > **Mods**) opens it, and the Mods page shows its path.

The easiest way in is the **mod manager** (below): drop a mod on Paper Cut's window. The order and switches are kept in `mods/mods.txt`.

## The mod manager

The launcher's **Mods** tab, and the settings page (F1) over the game at Games and mods > Mods (the Mods page), list every mod in the mods folder, in order, with its icon, name, version, author and what it holds (files, textures, text, data, scripts, Lua, code, a language pack).

- **Installing.** Drop a mod on the window, the launcher's or the game's: a `.ttydmod` or `.zip`, a mod's folder, a folder holding several mods, a language pack, a Dolphin texture pack (a folder or zip of `tex1_...` files: it becomes a mod of its own, so it can be turned off and ordered), a `.lua` file (it becomes a Lua mod), or a mod made for Dolphin as an extracted disc's files (a folder or zip with `root/` as GC Rebuilder makes it, `files/` or `DATA/files/` as Dolphin's Extract Entire Disc does, or the disc's own folders such as `a/`, `msg/US/` and `sound/`): it becomes a mod whose `overlay/` holds those files, so there is no disc to rebuild. Its `mod.json` is made for the release its `msg/` folders are for, and its details list any file your disc hasn't (added as a new file). It may be a few folders deep, with a readme around it; when a zip holds more than one tree (a main one and option folders beside it, such as a "Mario Fix" folder), the largest is the mod and each other becomes a mod of its own, off, listed above it so that it wins once turned on. A loose file the disc has by name (`global.txt`, `a_mario`) goes where the disc has it. A Riivolution pack installs its files; the memory patches in its XML aren't applied. **Add a mod...** and **Add a folder...** do the same with the system's dialog. A mod with the id of one already installed replaces it ("Updated Hello from 1.0 to 1.1"); the one replaced is moved to `mods_old` in the user folder, never deleted. On phones there is no drag and drop: on Android **Add a mod...** picks a file and **Add a folder...** a folder with Android's own folder picker (its files are copied in, six folders deep); on iOS **Add a mod...** and **Add a folder...** use the system's document picker (or put the mod in the Files app's Paper Cut folder, Saves > mods, and press **Reload**). Paper Cut only installs your own files: it never downloads mods.
- **On, off and the order.** Each mod's switch turns it on or off; drag a row up or down to change the order (or **Move up** / **Move down**, for a controller). The higher mod wins where two change the same thing; a mod that loses somewhere says "Overlaps another mod", and its page says where and which one wins (see [Order and conflicts](#order-and-conflicts)).
- **A mod in full.** Click a row: its description, what it changes, its conflicts, its code's and Lua's state, its own settings (`options`), and what online play asks of it. **Remove** moves it to `mods_old` (nothing is deleted); **Show its folder** opens it on desktop.
- **Safe mode.** When the game closed while starting last time with mods on (a crash, or a hang you closed), the next start offers to start with every mod off: the launcher asks over its stage, and a start that skips the launcher asks in a message box. The mods stay as they are in `mods.txt` and come back at the next start (or with **Restart with mods**). A start counts as done a minute into play, or when you quit. Language packs stay on in safe mode: the launcher shows them before the game starts.
- **The Start menu.** Settings > Games and mods > **Mods** in the Start menu lists the mods in the game's own windows: A turns one on or off, and **Mod manager...** opens the full page.

### Disc patches and modded discs

Many GameCube mods ship as a whole disc: a patch for your disc image (`.xdelta`, BPS, IPS, PPF) or an already patched image. Paper Cut runs its own build of the game's code, never a disc's `main.dol` or `rel/*.rel`. When such a mod is added as a mod (below), Paper Cut compares its `main.dol` and RELs with your own disc's, on your device, and brings across what it can: **data** the decomp's types describe (items and badges, attacks, enemies' HP, defenses and status chances, battle setups, drops, shop goods and prices, the areas' scripts' numbers), and a few known **code tweaks** (HP Plus's and FP Plus's amount, a level-up's HP, FP and BP), which set the matching numbers in Paper Cut's own code. Every other code change **doesn't run**; it's listed by the function it's in. Its other files play as they are: text, art, models, music and maps. A Riivolution pack's `<memory>` patches and a code list's plain Gecko writes go the same way. The mod's card says how much applies: **Applies fully**, or **Partly applies: N changes don't run**.

- **As a mod (best).** Drop the patch, or a modded plain `.iso`/`.gcm`, on the window (or **Add a mod...**). Paper Cut compares it with your own disc of the same release (on the Play tab) and keeps only the disc files it changes, as a disc-file mod you can turn off. Each change in `main.dol` or a `rel/*.rel` is matched to the decomp's symbols: a field it can name becomes a line of the mod's `patches/code_import.txt`, by name, with the mod's value (`itemDataTable[148].hp_restored = 10`, an area's as `hei/unit_kuriboo::unit_kuriboo.maxHp = 7`; text fields when the new text is plain, pointers only where the REL's own relocations say so), and a known code tweak becomes a code knob line (`portCodeKnobs.hpPlusHp = 10`). Everything else is listed in plain words in the mod's `not_imported.txt` and the install note: each changed function by name and its source file (`pouchAddCoin (mario/mario_pouch.c)`), other data, bytes the mod adds, and pointers that point elsewhere. No GameCube code ever runs. A compressed image (`.rvz`, `.ciso`...) must be converted to a plain `.iso` first (in Dolphin: right-click it, Convert File). `tools/port/codemod_measure.py` tells a modder how much of a mod is data and how much is code, by symbol.
- **On the Play tab.** A modded disc added there plays too. Paper Cut checks its `main.dol` and RELs against the original release's (SHA-1 hashes from the decomp's `config/<id>/build.sha1`, built into Paper Cut; no game data) and, once a disc (with Skip the launcher on too), says on a card that its code changes don't run while its text, art, music and maps play, with **Make it a mod** (the route above: its files kept as a mod for your own disc, which is chosen in its place, with its data changes and the code tweaks Paper Cut knows; what can't apply is listed on the mod's card), **Play anyway** (this disc's files only, not its code changes) and **Back**. The note stays under the disc's picture. The log says `[launcher] disc code <name> (<id>): N of M code files differ`; what was found and answered is kept in `disc_code.txt` in the user folder.

For the rest of a mod's code to run, it has to be converted from its source ([Converting a GameCube mod](#converting-a-gamecube-mod)); [MOD_COMPAT.md](MOD_COMPAT.md) lists the big ones. **Mods > Browse > Gameplay mods** lists them in the game too, each with what works in Paper Cut and **Open page**, which opens its maker's page in your web browser: download it there, and the Downloads-folder pickup installs it.

### Online

Online play needs the same mods on for every player, as far as they change the game:

- Texture packs and language packs only change the look: each player's own, they needn't match.
- Lua-only mods run when every player has the same Lua mods ([Lua mods](LUA_MODDING.md#online)); otherwise they're paused and the session goes on. The mod manager says which, in the lobby and while playing.
- Every other mod that is on must be on for every player, or the game won't start together. Mods turned off don't count.

This covers files, textures, messages, game data, code (including converting GameCube mods), scripts and [Archipelago](#archipelago). Mods in Lua, sandboxed and safe to share, are [Lua mods](LUA_MODDING.md).

Translations of Paper Cut's own menus are [language packs](LANGUAGE_PACKS.md): a `lang/` folder in a folder of the mods folder.

## A mod

A mod is a folder, or a `.ttydmod` (or `.zip`) file, holding:

```
mod.json     what it is
overlay/     disc files it replaces or adds
textures/    textures it replaces (Dolphin's names)
messages/    messages it adds or replaces
patches/     game data it changes (items, attacks, battle units)
evt/         scripts in the game's script language, and maps (see "Scripts")
lib/         its code, a library per platform (see "Code mods")
lua/         Lua scripts, main.lua first (see LUA_MODDING.md)
maps/        map edits: things placed in rooms, <room>.json (see MAP_EDITOR.md)
sounds/      sound effects it replaces, <SFX name>.wav (see "sounds/: sound packs")
creations/   levels, Troubles, battles and enemies made in Paper Cut (see below)
```

A zip may hold everything in one top-level folder (zipping the mod's folder does that). Zip entries must be stored or deflated (any zip tool's default), without encryption or zip64.

[`examples/mods/hello-text`](../examples/mods/hello-text) (messages), [`examples/mods/shroom-tweaks`](../examples/mods/shroom-tweaks) (data) and [`examples/mods/hello-room`](../examples/mods/hello-room) (scripts and a new map) are complete small mods. The in-game [map editor](MAP_EDITOR.md) makes a mod of map edits for you.

**New mod** (the Mods page's button, or the Start menu's Mods page) makes a working starter mod in the mods folder, `my-first-mod`, on at once: a text line (the Mushroom renamed), a Lua script (a line at the foot of the picture), a texture (the field's HP and FP bar, drawn green), a setting of its own and an empty `sounds/` folder, with a `README.txt` saying what each file does and where to go on.

**Bundle your creations** (the Mods page, or the Start menu's Mods page) puts everything made in Paper Cut's makers, the levels, Troubles, battles and enemies, into one mod folder with a name and, if you like, your newest photo as its picture, to share as one thing instead of many codes. It holds a `creations/` folder: `levels/*.pclevel`, and `troubles.txt`, `battles.txt` and `enemies.txt`, a code a line. Turned on in another player's game, a creations mod's levels, Troubles, battles and enemies join theirs once (the ones they have already left alone, each maker's limit kept) and a notice says so; they stay theirs if the mod is turned off later.

### mod.json

```json
{
  "id": "com.example.hello",
  "name": "Hello",
  "version": "1.0",
  "author": "You",
  "description": "Renames the Mushroom.",
  "games": ["G8ME01", "G8MJ01"]
}
```

| Field | |
|---|---|
| `id` | required; unique; reverse-DNS style is a good habit |
| `name`, `version`, `author`, `description` | shown in the mod manager |
| `icon` | a PNG in the mod shown beside its name (square, up to 128x128 is plenty); without it, the mod's `icon.png` if it has one, else its initial on a coloured tile |
| `games` | the versions it works on: `G8ME01` (US), `G8MP01` (Europe), `G8MJ01` (JP). Without it, every version. A mod for another version is listed with a note and not used. |
| `maps` | maps its scripts set up (see "Scripts") |
| `options` | settings for its code (see "Code mods": Options); a Lua mod reads them with `ttyd.option` |
| `lua` | `{"online": "hud"}`: its Lua only draws, so it may run online when the players' Lua mods differ ([Lua mods](LUA_MODDING.md#online)) |

### overlay/: disc files

A file at `overlay/<path>` replaces the disc's file at `/<path>`, or adds it if the disc has none. Most files change from the next room; a few the game reads only as it starts and keeps (Mario's models and their textures, `a/a_mario...`, `b_` to `e_mario`, the partners' field models and the main text, `msg/<language>/global.txt`): a mod that changes them, installed or turned on or off while playing, shows them after a restart, and its Mods page card and Start menu row say so, with **Restart with mods**. With **Remake characters** on (Settings > Graphics > Remake look and HD) the remake's models are drawn over the characters a mod changes (`overlay/a/...`): the game says so once a start, and the Mods card says so while it is on; switch it off to see the mod's. Paths are the disc's, case doesn't matter: `overlay/msg/US/global.txt` replaces the US English messages, `overlay/a/...` models, `overlay/rel/...` an area's data, `overlay/sound/...` sounds and music. For music there is also a simpler way that needs no mod: a WAV file (or OGG, MP3, FLAC where the build has their decoders) in the `music` folder in the user folder, named after the track it replaces (`music/tracks.txt` lists the names; Settings > Audio > Soundtrack > Soundtrack: Your music). It wins over an overlay's stream for that track. With your own Paper Mario 64 or Super Paper Mario linked, their songs and boss battles take files the same way (`PM64_JR_TROOPA_BATTLE.ogg`, `SPM_FRACKTAIL_BATTLE.ogg`; [SOUND.md](SOUND.md#paper-mario-64-and-super-paper-mario) lists every name).

The files are in the disc's own formats, as the game reads them. A file the game has already loaded stays until it loads it again: a map's files on the next room, a battle's on the next battle, `global.txt` at the next start.

**Characters** (a model and its animations, `a/<name>`, and its drawings, `a/<texture>-`) have their own tools: the Mods page's **Export characters** and `tools/port/character_tool.py` take one out of the game into PNGs, JSON and a Blender scene, and build the edited files back into such a mod. See [CHARACTERS.md](CHARACTERS.md).

**Character packs** are a kind of their own: a new look for Play as, a folder with a `character.txt` (no `mod.json`) in the mods folder, chosen on Settings > Games and mods > Mods > **Use a character pack**. Look-only, so they don't count for online play. See [CHARACTER_PACKS.md](CHARACTER_PACKS.md).

### textures/: texture packs

Replacement textures named as **Dolphin** names them: `tex1_{w}x{h}[_m]_{hash}[_{tlut hash}]_{format}.png` or `.dds`, with `_mip1`, `_mip2`... files for mipmaps (drawn, as in Dolphin, only for `_m` names: textures the game mipmaps; elsewhere a picture is drawn from its full size; and, as in Dolphin, a `_m` name and the same name without it are two textures, each replacing only its own) and `$` in place of a hash to match any. The hashes are Dolphin's (XXH64 of the GameCube texture data), so a **Dolphin texture pack for this game works as it is**: copy its files into a mod's `textures/` folder, or straight into the user folder's `textures/` folder (any folders inside are fine). Replacements can be larger than the original. DDS can be BC1–BC7 compressed.

To make a pack: turn on **Dump textures** (Mods page, Texture packs; it takes effect at once, while you play) or set `TTYD_DUMP_TEXTURES=1`, and play. Every texture drawn that has no replacement yet is saved under its replacement name, in `texture_dumps` in the cache folder (the user folder on desktop; "Open the dump folder" on the Mods page). Edit one, put it in `textures/`, press **Reload the packs**, and it shows at once.

The Texture packs section also shows a pack's **coverage**: how many textures the packs replace, and of the textures in the dump folder (each one the game drew while dumping was on, unreplaced then) how many a pack replaces now. Play a while with dumping on to see more of the game; the count follows as files are added.

A pack's textures load in the background as the game first draws them (the game's own texture shows until each is ready, or a small preview of a DDS's mipmaps), so a large pack doesn't stall the game. **Texture pack memory** (Games and mods > Mods) sets how much graphics memory they may take and how large they load: Low (512 MB, at most 1024 pixels a side), Medium (1 GB, 2048), High (2 GB) and Maximum (4 GB, full size); Auto is Low on phones and tablets, Medium on a Steam Deck and Maximum elsewhere. Past the budget the textures drawn longest ago are let go and load again when next needed; ones on screen are never let go. Larger textures load at a smaller mipmap, so give a DDS its mipmaps (a PNG is halved instead).

**Name collisions.** A name is the texture's size, format and a hash of its pixels (and palette), as Dolphin makes it, so two files with the same name replace the same texture and only one is used: between mods the one higher in the list, a mod's before the textures folder's, and inside one folder either of them (keep one). The section lists the names given by more than one file and the packs giving them. Textures with the same pixels share a name, so one file replaces every use of them; a name with `$` for a hash covers every texture it stands for.

Not every image can be replaced this way: pictures the game draws into itself (paper effects, captures) have no fixed texture.

### sounds/: sound packs

A WAV named as one of the game's sound effects replaces it, as a texture does a picture: `sounds/SFX_MARIO_JUMP1.wav` plays wherever the game plays `SFX_MARIO_JUMP1` (the names are the ones the randomizer's sound editor lists; any case; folders inside `sounds/` are fine, the file's own name is what counts). The game's own sound still runs, silent, so its timing and everything that waits on it stay the same; the file plays at the game's volume, pan and distance for that sound, under the **Sound effects** (or **Ambience**) volume. Where two mods replace one sound, the higher one in the list wins. A sound pack is heard only, so online each player keeps their own.

The files are checked the first time each plays: WAV, PCM 8, 16, 24 or 32 bits or 32-bit float, mono or stereo, any sample rate (made the mixer's 32 kHz), at most 30 seconds. A file whose peak is over -1 dB, or that is louder overall than the game's loud effects, is made quieter to fit (the log says by how much). A WAV with loop points (its `smpl` chunk) loops until the game stops the sound; any other plays once. A file that can't be played is named in the log and the game's own sound plays instead.

### messages/: text

Messages are added or replaced by **tag**, without replacing the whole message file:

```
Lines before the first tag are comments.

[in_kinoko]
Mushroom (modded)

[msg_kinoko]
A modded mushroom.
Replenishes 5 HP.
```

Each `[tag]` line starts a message; its text runs to the next tag (the last line break before it isn't part of it). The text uses the game's own control tags, e.g. `<p>` for a new box, `<k>` to wait for A.

- `messages/*.txt`: for every language.
- `messages/<LANG>/*.txt`: for one: `US`, `DE`, `FR`, `SP`, `IT` on the European build, and on the US build `US` (or, with General > Language > Text language set to a European language, that language's folder: `DE`, `FR`, `SP` or `IT`); `JP` and `EN` (its English mode) on the JP build.

Write the files in UTF-8. On the US and European builds, accented letters are converted to the game's encoding; characters it has no glyph for become `?`. On the JP build the text is used as it is, so Japanese text must be in Shift-JIS.

Numbers and names the game fills in (`%s`, `%d`, `%04d`...) are kept where the game's own message for that tag has them, in the same order and written the same way; any other `%` is shown as it is. A tag of the mod's own may have one `%s` or `%d`.

The game's message tags can be found in the disc's `msg/` files (tag and text alternate, separated by zero bytes), or all at once with General > Language > Game text packs, which writes every message of your disc into the mods folder as a template ([DELOCALIZATION.md](DELOCALIZATION.md): text packs, from start to sharing).

### patches/: game data

The game's own tables, changed by name, one change per line in `patches/*.txt`:

```
# Mushrooms heal 10 HP and cost 3 coins
itemDataTable[ITEM_MUSHROOM].hp_restored = 10
itemDataTable[ITEM_MUSHROOM].buy_price = 3

itemDataTable[*].sell_price = 1          # [*]: every element
unitdata_Mario.maxHp = 15                 # a battle unit
itemDataTable[ITEM_MUSHROOM].name = "in_ultra_kinoko"   # text fields take "text" (a message tag here)
```

- **Targets** are the decomp's names: a table, an index, then fields (`.field`, `[index]`), as far down as needed. Indexes are numbers or the decomp's constants (`ITEM_MUSHROOM`). [MOD_DATA.md](MOD_DATA.md) lists every table and field that can be changed: items and badges (`itemDataTable`), every item, badge and move attack (`ItemWeaponData_*`, `marioWeapon_*`, the partners' weapons), and Mario's and the partners' battle units.
- **Values** are whole numbers (`12`, `-3`, `0x1F`), numbers (`1.5`), constants, `true`/`false`, or `"text"` for text fields (message tags, sound names). A value that doesn't fit the field (300 in a one-byte field) is refused.
- Pointers other than text can't be changed.
- A line that can't be applied is skipped; the Mods page shows the first one, with its file and line.

Patches apply when the game starts and whenever the mods change; turning a mod off puts the original values back. A save state keeps the data as it was when it was made.

The data an area brings with it (its shops, its enemies' units) isn't in the tables: most of it is private to each area's code. A code mod reaches it where the game uses it: `onShop` and `onBattleStart` below.

## Scripts

Most of what happens in TTYD is the game's own script language (evt): a map's set-up, its people and what they say, doors, cutscenes, shops. A mod can ship scripts in `evt/*.evt`, written in the game's script macros exactly as the decomp's sources write them, so a script can be copied from any map's source (`rels/gor/src/gor_01.c`) and changed. They're assembled when the game starts (no compiler, on every platform including iOS).

```c
// evt/gor_99.evt
EVT_BEGIN(gor_99_init)
    CALL(evt_mod_log, STRING("entered gor_99"))
    CALL_CHILD(gor_01_init_evt)          // the game's own set-up of gor_01
    IF_INT_GREATER_OR_EQUAL(GSW(0), 10)
        SPAWN_EVENT(gor_99_hello)
    END_IF
    RETURN
EVT_END()

EVT_BEGIN(gor_99_hello)
    WAIT_MS(800)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, 0, STRING("hello_room"), 0, 0)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()
```

- **Commands** are the macros of [`include/evt/evt_cmd.h`](../include/evt/evt_cmd.h) (`SET_VALUE`, `IF_INT_EQUAL`, `CALL`, `LOOP`, `SPAWN_EVENT`...) and the opcodes by their own names (`SET`, `USER_FUNC`...), so ttyd-tools' names mostly work too. With no arguments the parentheses are optional (`RETURN`, `END_IF`).
- **Values:** numbers (`10`, `0x10`, `-1`), arithmetic, `LW(n)` `GW` `LF` `GF` `LSW` `GSW` `LSWF` `GSWF` `UW` `UF`, `FLOAT(1.5)`, strings (`STRING("...")` or plain `"..."`), the game headers' constants (`ITEM_MUSHROOM`, about 3,500 of them), the mod's own scripts by name, and any game function or variable by name: the game's (`evt_msg_print`, `gor_01_init_evt`) and a file's statics too. Where a static's name is in more than one file, write `file::name` (`gor_01::evt_door`).
- **Helpers:** `CALL(evt_mod_log, "text")` writes a line to the log.
- **Maps:** `mod.json`'s `"maps"` gives a map its init script, the script the game runs when the map is entered. A new map is named after an area (`gor_99` belongs to Rogueport, `gor`) and reads another map's files with `"files"`; a map of the game's gets the mod's script in place of its own (which the mod's can still run, `CALL_CHILD(gor_01_init_evt)`).

```json
"maps": {
  "gor_99": {"init": "gor_99_init", "files": "gor_01"},
  "gor_01": "my_gor_01_init"
}
```

The debug warp reaches a new map (`TTYD_MAP=gor_99`); in the game, a script of a map next to it can send Mario there (the game's `evt_bero` doors and `evt_seq` map changes).

A script that doesn't assemble, or a name that isn't found, is written to the log with its file and line, and on the Mods page. The tables come from the decomp's headers ([`tools/port/gen_evt_table.py`](../tools/port/gen_evt_table.py), `port/mods/evt_table_gen.h`); the assembler is [`port/mods/evt_asm.cpp`](../port/mods/evt_asm.cpp).

## Code mods

A mod can carry code. **New code mods use the mod SDK: [MOD_SDK.md](MOD_SDK.md).** It builds a native mod outside Paper Cut's source, on a stable API that keeps working from one release to the next, with one library for the JP, US and EU games. [`examples/mods/hello-native`](../examples/mods/hello-native) is one: it draws a coin counter, halves shop prices, multiplies Mario's damage, renames the Mushroom and the Fire Flower, and logs rooms, battles and items.

The rest of this section is the **old code-mod API** (`ttyd_mod/ttyd_mod.h`): C built against the game's own headers inside Paper Cut's build, so it sees the game exactly as the decomp names it (`pouchGetPtr()`, `BattleUnit`, `itemDataTable`), one library per game version. Such mods still load in this release, with a note on the Mods page, and stop loading in the next; MOD_SDK.md has a table for moving one over. The hook slots below stay: the SDK's advanced table and ported GameCube mods use them.

```c
#include "ttyd_mod/ttyd_mod.h"

static const TtydModApi* api;

static void damagePost(s32* result, BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part,
                       BattleWeapon* weapon, u32* flags, u32 unused) {
    if (attacker->mAlliance == 0) {          /* Mario's side */
        *result *= api->optionInt("damage", 2);
    }
}

TTYD_MOD_ENTRY(a) {
    api = a;
    api->hookPost(TTYD_HOOK_BattleCalculateDamage, (void*)damagePost);
    return 0;
}
```

### What the code gets

[`ttyd_mod/ttyd_mod.h`](../port/include/ttyd_mod/ttyd_mod.h) is the API, passed to the entry point once at start:

| | |
|---|---|
| `hookPre`, `hookPost`, `hookReplace`, `original` | hooks on 61 of the game's functions, the ones the GameCube mods hook most: each frame, sequences and maps, messages and menus, items, coins, badges and story flags, shops, battle set-up, units, damage, action commands, audience, rewards, music ([`ttyd_mod/hooks.h`](../port/include/ttyd_mod/hooks.h) lists them with their types). A pre hook gets pointers to the arguments and can skip the function; a post hook can change the result; one mod can replace a function and call the original. Several mods can hook one function, in the mods' order. |
| `onFrame`, `onFrameEnd` | each game frame (60 a second, also at 120 Hz), before and after the game's |
| `onDraw`, `drawText`, `drawRect` | drawing over the picture in the game's 640×480, every frame shown |
| `setMessage` | a message by tag, above every file's |
| `onArea` | an area's code linked or unlinked (`gor`, `hei`...) |
| `onShop` | a shop being set up: its goods, to change in place |
| `onBattleStart` | a battle starting, before its units are made: the encounter, to change |
| `optionInt` | the mod's options (below) |
| `find` | any game function or variable by name |
| `log`, `dataDir`, `gameId` | the log (with the mod's id), a folder for its files, the version |

Game functions are called directly. Game **variables** go through `api->find("name")` on Windows (a DLL can't import data); elsewhere they can be used directly too. In C++, [`ttyd_mod/vars.h`](../port/include/ttyd_mod/vars.h)'s `ttydGameVar<T>("name")` binds a reference once, when the library loads. A file's `static` variables and functions are exported too, as a pointer named `port_static__<path>__<name>` (`port_static__src_manager_cardmgr__wp` for `cardmgr.c`'s `wp`); a REL's symbols carry its prefix (`rel_tou__...`).

### Options

`mod.json` can declare options; the Mods page shows them under the mod, and the code reads them with `optionInt` whenever it needs them (they change while the game runs):

```json
"options": [
  {"key": "counter", "label": "Show the coin counter", "type": "bool", "default": true},
  {"key": "damage", "label": "Damage multiplier", "type": "int", "min": 1, "max": 4, "default": 2},
  {"key": "shops", "label": "Shop prices", "type": "choice", "choices": ["Original", "Half"], "default": 1}
]
```

Each option may also have a `"note"` (shown under it: what it does) and `"restart": true` (the code reads it only at the game's start, and the page says "From the next start"). The Mods tab shows a **Default** button beside an option that isn't at its default. They're kept in `mods/options.txt`. A mod's options also show as rows under its name on the Start menu's Mods page while it is on, so a controller, the keys, a click or a tap change them in the game: a switch with A, a number or a choice with left and right (A steps on). Lua mods declare theirs the same way and read them with `ttyd.option`.

### Building one

Code mods are built with Paper Cut's own build, which gives them the game's headers, flags and layout:

```bash
cmake -S . -B build-pc-us-aurora -DTTYD_LIBRARY_MODS=path/to/mymod
```

- **Building:** `ninja -C build-pc-us-aurora` builds `path/to/mymod/src/*.c` and `*.cpp` into `build-pc-us-aurora/mods/mymod.dll` (`.so` on Linux and macOS). A mod folder with its own `CMakeLists.txt` is added as a subdirectory instead, and calls `ttyd_add_mod(<target> <sources>)` itself.
- **Packaging:** put the library in the mod's `lib/<platform>/`: `windows-x64`, `windows-arm64`, `linux-x64`, `linux-arm64`, `macos` (a universal library, or the arm64 one alone for Apple silicon), `android-arm64`, `android-x64`.
- **Versions:** a library is built for one version (JP, US or EU), because the versions' structs differ. A mod for more than one ships a build per version (`lib/<platform>/<game ID>/`), or a mod per version.
- **Starting and stopping:** a mod's code starts when the game starts, and can't be unloaded. Turning a mod with code on or off on the Mods page takes effect at the next start, and the page says so.
- **Windows:** the game exports every function and variable, and the build writes the import library mods link against beside the game (`ttyd-us.lib`).

**iOS** can't load code at run time, so there mods are built into the app. `-DTTYD_BUILTIN_MODS=path/to/mymod;...` compiles them into the game (the entry point gets the mod's own name). A built-in mod is listed even without a folder in `mods/`; its `mod.json` comes with it. This works on every platform.

Not yet tested: libraries on Linux, macOS and Android (the code is there: `dlopen` and the game's exported symbols). Windows and built-in mods are tested.

### Things to know

- Hooks run inside the game's logic, at 60 Hz. With 120 Hz on, the frames in between draw the game without running it, so a hook or frame callback that changes the game's state doesn't run there. Only `onDraw` runs on every frame shown.
- A save state holds the game's memory, not a mod's own variables.
- The hook slots are part of the game's code (`include/port_hook.h`, `port/mods/hooks.spec`, `tools/port/gen_hooks.py`); see "Hook slots" below.

### Hook slots

[`ttyd_mod/hooks.h`](../port/include/ttyd_mod/hooks.h) has a slot, `TTYD_HOOK_<name>`, for each game function a mod can hook: about 1,600, generated from the decomp. [`port/mods/hooks.spec`](../port/mods/hooks.spec) lists them:

- **Hand-picked** names (the first 61): the functions the GameCube mods hook most and the ones Paper Cut's own services stand on. Each must be hookable, or the generator fails.
- **`@files` sets**: every function a mod can name defined in those sources: battles (`src/battle`, units, action commands, Special moves), the field (Mario, his motions, partners, NPCs, items, objects), events (the scripts' user functions, menus, sequences) and the data tables. "Can name" is: not `static` or `inline`, declared in a game header a C++ mod can include ([`ttyd_mod/game_all.h`](../port/include/ttyd_mod/game_all.h)), not variadic, and the same signature in all three versions. `python tools/port/gen_hooks.py --report` lists what a set leaves out, and why.
- **`-name`** leaves out a hot function. The cost of a slot is a load and a branch per call while nothing hooks it (and the function no longer inlines into its callers in its file); for the functions called many times every frame (the accessors `marioGetPtr`, `BattleAudienceGetPtr`, `BtlUnit_GetStatus`...) that buys nothing, so they're out. The animation, display-list and event-interpreter files (`animdrv`, `dispdrv`, `evtmgr_cmd`...) aren't in any set.

**Slot numbers never change.** [`port/mods/hook_slots.txt`](../port/mods/hook_slots.txt) gives each function its number once: new ones go at the end, and a function that leaves the list keeps its number unused (a hook on it is refused, with a line in the log). A mod built against an older list keeps hooking the same functions. Keep the file in the repository.

**Extending the list:** add an `@files` line (or a name) to `hooks.spec`, configure the three Aurora builds (`build-pc-jp-aurora`, `build-pc-us-aurora`, `build-pc-eu-aurora`: the generator reads their compile flags), run `python tools/port/gen_hooks.py --apply` (it marks the definitions `PORT_HOOKABLE`, unmarks the ones that left, and writes the dispatchers), and rebuild. `GEN_HOOKS_CACHE=<folder>` keeps clang's dumps between runs while editing the list. A function the sets can't take yet: one without a prototype in a mod-includable header (about 1,370 of them: declare it in its header first), one whose definition's first line isn't `type name(`, and the RELs' (`rels/`) functions, which load and unload with their area.

**Measuring:** configure a build with `-DCMAKE_C_FLAGS_RELWITHDEBINFO="-O2 -g -DNDEBUG -DPORT_HOOK_PROFILE=1"` (the same for `CMAKE_CXX_FLAGS_RELWITHDEBINFO`) and run it with `TTYD_HOOK_PROFILE=<file>`: every 600 frames the file gets each slot's calls per frame, the most first. Put what is called more than a few times a frame in the `-name` list.

## Converting a GameCube mod

GameCube mods (the [Practice Codes](https://github.com/Zephiles/TTYD-Practice-Codes), [Infinite Pit](https://github.com/jdaster64/ttyd-infinite-pit), most mods built on [ttyd-tools](https://github.com/PistonMiner/ttyd-tools)) are C++ written against the game's machine code: their own copies of the game's structs at GameCube offsets, functions found by address from a symbol list, hooks that patch instructions. Paper Cut's tools turn such a mod's source into a code mod for the PC build, with the mod's code itself mostly unchanged. The source stays wherever its license allows; nothing of it goes in this repository.

The steps, from a clean checkout of the mod (the Practice Codes need about a dozen hand edits; see the end):

1. **Fields.** [`tools/port/mod_fields.py`](../tools/port/mod_fields.py) lays out the mod's structs and the decomp's for the GameCube with clang and matches fields by offset and size, then renames every access in the mod's sources (from clang's AST, so `unk_8` in one struct is told from another): `player->playerPosition` becomes `player->position`. Where the decomp's field has another type (its `s16` for the mod's `ItemId`, `Vec` for `Vec3`), the access is wrapped so the mod still sees its own type: `ttydAs<ItemId[121]>(pouch->items)`. A word the mod split differently becomes `ttydPart<int32_t, 0>(item->timer)` (the GameCube was big-endian). Give `--alias ModStruct=DecompStruct` for structs named differently; `--report` lists the rest.
2. **Headers.** [`tools/port/mod_headers.py`](../tools/port/mod_headers.py) turns the mod's copies of the game's headers into shims over the decomp's: a struct the decomp has is the decomp's; a function or variable is found by its GameCube address (the mod's `.lst` against `config/<version>/symbols.txt`; a REL's by module, section and offset, with `--rel-dir` for the module ids) and named as the game exports it (`--exports` the build's `ttyd_exports.def`); a variable becomes a reference bound at load; the mod's enums map onto the decomp's by value; ttyd-tools' `EVT_DECLARE*` and its script macros (`--evt-header`) build the PC's 64-bit script words. The mod's sources get the same for their own `extern` lines: `extern int32_t evt_x[];` over a game script is the PC's script words, over a game function (its instructions, to patch) words of nowhere (`TTYD_GC_CODE`); a user function's argument array (`evt->args = args`) is script words too. With `--widen-pointer-casts`, pointer arithmetic done in `uint32_t` is done in `uintptr_t`, and a word's bytes passed as a color are put in the GameCube's order (`ttydBytesBE`). With `--gc-lowmem`, a fixed low-memory address (`0x80003220`, where patchers left settings and mailboxes) is Paper Cut's stand-in for that memory (`TTYD_GC_ADDR`); with `--gc-data`, a fixed address of the game's data is the same field on the PC (`TTYD_GC_DATA`, translated by [`tools/port/gc_offsets.py`](../tools/port/gc_offsets.py)). A namespace of the mod named like a game type (`namespace BattleUnitType` of constants) is renamed `_ns`. Size `static_assert`s go.
3. **Assembly.** [`tools/port/mod_asm_stubs.py`](../tools/port/mod_asm_stubs.py) gives each `.global` of the mod's PowerPC assembly a stub that logs if it runs: they're what the mod's instruction patches branched to, and Paper Cut skips those (below). A label over data (`.4byte`, `.rept`, strings) is that data instead, with twice the room for tables the C++ lays out with the PC's pointers.
4. **Build.** The mod's own `CMakeLists.txt` (added with `-DTTYD_LIBRARY_MODS=path`) calls `ttyd_add_mod` and force-includes [`ttyd_mod/game_loose.h`](../port/include/ttyd_mod/game_loose.h) (every game header, plus C's argument conversions: an `int` where the decomp has an enum, a pointer where it passes a small struct by value, and arguments in the PowerPC ABI's order, which passed floats apart from integers, so a mod's `iconDispGx(float scale, Vec* pos, ...)` reaches the game's `iconDispGx(Vec* pos, ..., f32 scale)`) and `ttyd_mod/vars.h`. Its `patch.h` is replaced by one on [`ttyd_mod/compat.h`](../port/include/ttyd_mod/compat.h): `hookFunction(fn, dest)` is `TTYD_HOOK_FUNCTION`, a hook slot's replacement that returns the game's own function as the trampoline did; `writeBranch`, `applyAssemblyPatch` and the like log and do nothing (a script word, which is data, is still written; a write to code or to a GameCube address the mod kept as a number is skipped).

What the tools can't port, and why:

| | |
|---|---|
| Instruction patches | The PC runs native code. A patch that changed what a function does needs a hook slot on that function (a line in `port/mods/hooks.spec`); the mod's function goes in its place with `hookFunction`. |
| Raw offsets | `*(int32_t *)(ptr + 0x23C)` is a GameCube offset; on the PC the struct may be laid out otherwise (8-byte pointers). Where no pointer comes before the field it's the same; otherwise use the decomp's field. |
| The GameCube's memory | The heaps' chunk lists (the PC's allocator is Aurora's), RAM ranges (`0x80000000`), the FIFO register, the EXI bus, REL module images: features built on them are left out on the PC. |
| Compiler literals | `@863`, `float_0p125_80420084`: the GameCube's constant pool, which a mod patched in place. A variable the game doesn't export is bound to zeroes and listed in the log at start. |
| Structs over low memory | A mod's struct laid over a mailbox (`reinterpret_cast<Settings *>(0x80003220)`) gets the PC's layout, so a pointer field in it moves the fields after it. Keep such a field a 32-bit GameCube address (`TTYD_GC_ADDR` reads it) and `static_assert` the offsets. |
| Its own RELs | Code the mod shipped only as binary RELs (no source) isn't there; what it declared from them binds to zeroes. |
| When it starts | A REL loader ran the mod once the game was set up; a library starts before the game's first frame. Code that calls the game at start (fonts, the disc) belongs in an `onFrame` callback that runs once. |

The Practice Codes as converted locally: the menu, its pages and the displays work; battles run with its hooks. The TTYD Archipelago mod (TTYDAP) as converted locally builds and runs a session (see [Archipelago](#archipelago)); its instruction patches and its hooks on functions without a slot are skipped (the log lists each), and its enemy and boss randomizers, which live in its binary `custom.rel`, are absent. Per mod, a small script of exact text edits after the tools (`port/manual.py` in the mod's checkout) holds the hand-ported pieces, so the conversion can be rerun from a clean checkout.

## Archipelago

Paper Cut can join an Archipelago room by itself, with no seed file and no mod: [ARCHIPELAGO.md](ARCHIPELAGO.md). This section is the older way, with the TTYD AP mod as a code mod, which still works and covers what the built-in game side doesn't.

[Archipelago](https://archipelago.gg) is a multiworld randomizer; TTYD's part is the [TTYD apworld](https://github.com/jamesbrq/ArchipelagoTTYD) (seeds, logic, the client) and the [TTYD AP mod](https://github.com/jamesbrq/TTYDAP) (the game side). On the GameCube its patcher writes a seed into a disc image and its client reads and writes Dolphin's memory. The US build does both itself (Windows, macOS, Linux, Android; iOS has no file chooser yet):

- **The seed** (the `.apttyd` file the apworld generates for a slot) is applied at the game's start, as the patcher applies it to a disc: each location's item goes into the script, table or shop that gives it (721 places; local CI checks the 629 in RELs against the disc), shop prices and sell prices, the seed's options in the low memory the mod reads, and its files (`enemies.bin`, `bosses.bin`, `tracker.bin`, `msg/US/desc.txt`) over the disc's. The mod's own messages (`msg/US/mod.txt`) come from the installed `ttyd.apworld`: `$TTYD_APWORLD_FILE`, beside the seed, or Archipelago's `custom_worlds` folder.
- **The server.** A built-in client (WebSocket, `ws://` and `wss://`: WinHTTP on Windows, Mbed TLS elsewhere; an address without either, such as `archipelago.gg:38281`, tries `wss://` first) connects to a room: items the slot receives go to the game, a location's check goes out when its flag is set, the goal and DeathLink both ways, and the current room for trackers.
- **The game side** is the TTYD AP mod, converted as a code mod ([above](#converting-a-gamecube-mod)): it gives the received items, shows who sent them and runs the seed's options. It's GPL, so it isn't part of this repository; build it from its source with the conversion tools and add it to the mods folder. Without it the client still connects, but nothing is sent or received; the Archipelago panel's status says so.
- **Places that aren't items in the game's own script.** The apworld points a few places at words the mod's reworked scenes read: the partners' joining scenes, troubles that pay coins, the black chests, Whacka and the Excess Express madam. In the game's own script those words are something else (in Goombella's scene, a camera curve), so a seed's item is written only where the word is an item; the others stay as the disc has them, and the log names each.

For a single-player game without a server, the built-in randomizer makes a seed itself and applies it through the same machinery ([RANDOMIZER.md](RANDOMIZER.md)).

Settings > Adventure > Randomizer > **Archipelago** chooses the seed (it applies at the next start) and holds the server's address, the slot (the seed's player by default) and the password, with Connect and Disconnect; they're kept in `archipelago.json` in the user folder, and the game connects at start once there's a server. `$TTYD_AP_SEED` and `$TTYD_AP_SERVER` override them for a run.

The data comes from the apworld: [`tools/port/gen_ttyd_ap.py`](../tools/port/gen_ttyd_ap.py) reads its location, item and tattle tables and writes `port/archipelago/ttyd_ap_data.h`, each location's places translated from GameCube file offsets to the PC build's symbols and fields by [`tools/port/gc_offsets.py`](../tools/port/gc_offsets.py) (`--check` with `$TTYD_APWORLD` in local CI keeps it current). `TTYD_AP_VERIFY=1` compares every place with the disc's REL at start. Local CI also plays a session against a stand-in server ([`tests/port/ap_mock_server.py`](../tests/port/ap_mock_server.py), with a seed from [`tests/port/ap_test_seed.py`](../tests/port/ap_test_seed.py)); `TTYD_AP_NO_MOD=1` lets a test run without the mod.

## Order and conflicts

The first mod in the list wins: where two mods replace the same disc file, texture, message or data field, the higher one's is used. Loose textures in the user folder's `textures/` are below every mod. Changes made on the Mods page apply at once: textures right away, files and messages the next time the game reads them.

The Mods page (also the launcher's Mods tab) shows, for each mod, **what it changes** (its files, textures, messages, data changes, the hook slots its code took, its maps) and **where another enabled mod changes the same thing**: "Also changed by B: 3 files (...). Those of B are used (it is higher in the list)." Two mods' pre and post hooks on one slot both run; of two replacements only the higher mod's does. Data changes meet where they write the same place, even under different names (`itemDataTable[*]` and `itemDataTable[ITEM_MUSHROOM]`).

`mods/mods.txt` (written by the Mods page) is one id per line, in order, with `-` in front of a mod that is off. Mods it doesn't name yet are added at the end, turned on. A language pack without a `mod.json` is named by its folder.

## Switches

| Variable | Effect |
|---|---|
| `TTYD_NO_MODS` | no mods and no loose textures (tests run the game as it is) |
| `TTYD_DUMP_TEXTURES` | dump textures (see above) |
| `TTYD_AP_SEED`, `TTYD_AP_SERVER` | an Archipelago seed and server for this run (see [Archipelago](#archipelago)) |
| `TTYD_APWORLD_FILE` | the `ttyd.apworld` to take the TTYD AP mod's messages from |
| `TTYD_AP_VERIFY` | check every place a seed's items go against the disc's RELs at start |
| `TTYD_AP_NO_MOD` | Archipelago without the TTYD AP mod (tests): a file is played whenever the game's sequence is one |

## How it works

`port/mods/mods.cpp`, started from `main_aurora.c` once the disc is open:

- Disc files: Aurora's DVD overlay (`aurora_dvd_overlay_files`), so every read the game makes, through any path, sees the mod's file.
- Textures: Aurora's texture replacement (`aurora::texture`), which implements Dolphin's names and hashes; folders load from disk, zips through virtual files.
- Messages: `msgSearch` (`src/driver/msgdrv.c`) asks `portModMsgSearch` first.
- Code: `port/mods/mod_api.cpp` (hook slots, the API, loading libraries), `port/src/aurora/mod_game_aurora.c` (the shop and battle services). Each hookable function's definition is renamed `name__body` (`PORT_HOOKABLE`, only with mods), and a generated dispatcher named `name` (`port/include/port/hooks/*.inc`, included at the end of its file) calls the hooks around it. There is no code patching, so it works on iOS. The GameCube build gets the plain name.
- Data: `port/mods/reflect.spec` lists the variables; `tools/port/gen_reflect.py` reads their types from the headers with clang and writes `port/src/aurora/reflect_gen.c` (addresses, fields by name with `offsetof`/`sizeof`, enum constants) and [MOD_DATA.md](MOD_DATA.md). Run it after changing the spec; local CI checks both are current.

- Scripts: `port/mods/evt_asm.cpp` assembles a mod's `evt/*.evt` when mods apply; names resolve through the executable's exports (`port/statics_<version>.txt` indexes the statics). A mod's map is a `MapData` of the host's, returned by a post hook on `mapDataPtr` (`port/src/aurora/mod_game_aurora.c`), and `DVDMgrOpen` (`src/manager/dvdmgr.c`) reads a new map's files from the map it names.
- Statics: [`tools/port/gen_statics.py`](../tools/port/gen_statics.py) lists each game source's file-scope statics (`port/statics_<version>.txt`, from clang's AST of the Aurora and the headless build: the statics both see, as both compile through it); the build compiles a source with statics through a wrapper that includes it and exports a pointer to each. Run it after adding or renaming a static; local CI checks the lists are current.

Only the Aurora backend has mods (`PORT_MODS`); the headless test build and the GameCube build are unchanged.

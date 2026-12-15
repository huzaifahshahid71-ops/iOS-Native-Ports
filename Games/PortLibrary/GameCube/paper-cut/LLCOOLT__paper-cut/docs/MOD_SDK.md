Native mods: the mod SDK
========================

A **native mod** is C or C++ code that Paper Cut loads when the game starts. The mod SDK in [`tools/mod_sdk`](../tools/mod_sdk) builds one without Paper Cut's source or build: a header, a CMake module, a template mod and a build script. Mods built with it keep working on later Paper Cut releases, and one library runs on the JP, US and EU games.

For mods without code (textures, text, data patches, scripts, Lua), see [MODDING.md](MODDING.md) and [LUA_MODDING.md](LUA_MODDING.md). Lua is the easier way for most ideas, and it runs on every platform, phones included; a native mod is for what Lua can't do or can't do fast enough.

## What's in the SDK

| | |
|---|---|
| `include/papercut_mod_api.h` | The API: one C header, nothing else to link against |
| `cmake/PaperCutMod.cmake` | `papercut_add_mod()`: builds the library and packages the mod |
| `template/` | A mod to start from: `mod.json`, `src/main.c`, `CMakeLists.txt` |
| `build.ps1`, `build.bat` | Build and package on Windows |
| `build.sh` | Build and package on macOS and Linux |

The SDK is only that folder: copy it anywhere. There is no import library or symbol list to fetch, because a mod on this API calls nothing of the game's directly: everything comes through tables the game hands the mod when it starts.

## Starting a mod

You need CMake 3.20 or newer and a C compiler: Visual Studio 2022 or its Build Tools ("Desktop development with C++") on Windows, Xcode's command line tools on a Mac, gcc or clang on Linux.

```
cd tools/mod_sdk
.\build.ps1 -New C:\mods\coin-rain -Id com.yourname.coin-rain     # Windows
./build.sh --new ~/mods/coin-rain com.yourname.coin-rain          # macOS, Linux
```

That copies the template, sets the mod's id and points the copy at the SDK. Then edit `src/main.c` and `mod.json` (the id must be unique: a reversed domain or your name works; the name, version, author and description show on the Mods page).

## Building

```
.\build.ps1 C:\mods\coin-rain          # Windows (or drag the folder onto build.bat)
./build.sh ~/mods/coin-rain            # macOS, Linux
```

The script configures, builds a release library and packages the mod: `build/<name>.zip` holds `mod.json`, the library in `lib/<platform>/` and anything else in the mod's folder (an `icon.png`, `messages/`, `lua/`...), but not its source or build. `-Debug` (`--debug`) builds with debug information; `-Arm64` builds for Windows on Arm. By hand it's the usual CMake:

```
cmake -S coin-rain -B coin-rain/build -DPAPERCUT_SDK=/path/to/tools/mod_sdk
cmake --build coin-rain/build --config Release --target mod_package
```

| Platform | `lib/` folder | Notes |
|---|---|---|
| Windows | `windows-x64`, `windows-arm64` | |
| macOS | `macos` | one universal library (Apple silicon and Intel) |
| Linux | `linux-x64`, `linux-arm64` | |
| Android | `android-arm64`, `android-x64` | limited: below |
| iOS | none | limited: below |

A mod for several platforms builds on each and merges the `lib/` folders: the package step keeps any `lib/<platform>/` already in the mod's folder, so build on one machine, copy its `lib/` into the folder, and build on the next.

## Testing

Put the zip (or the `build/package/<name>` folder) in Paper Cut's mods folder, or drop the zip on Paper Cut's window. The Mods page (Settings > Games and mods > **Mods**, or the launcher's Mods tab) shows the mod and **Code: running.** under it once the game has started; turning a mod's code on or off takes effect at the next start. The mod's `log` lines go to Paper Cut's log as `[mod id] text`, with the game's own lines about it (`mods: <id>: code running (mod API 2)`, or why not).

A refused mod says why on the Mods page, under its name:

- **needs a newer Paper Cut**: it was built with a newer SDK than this Paper Cut's. Update Paper Cut, or build the mod with the SDK of the Paper Cut you have.
- **its code failed to start**: the mod's init returned nonzero.
- **its code can't be loaded**: the library is for another platform or architecture, or is damaged.

While working on a mod, build it straight into the mods folder's copy: `cmake --build build --target mod_package`, then copy `build/package/<name>` over the folder in `mods/`, and start the game again.

## The API

```c
#include "papercut_mod_api.h"

static const PcModHost* host;

static void mapLoad(void* user, const char* map) {
    host->core->log(host, "entered %s with %d coins", map, host->game->stat(host, PCMOD_STAT_COINS));
}

PCMOD_ENTRY(h) {
    PcModEvents ev = {sizeof(PcModEvents)};
    host = h;
    ev.mapLoad = mapLoad;
    return host->core->setEvents(host, &ev);   /* nonzero: the mod failed to start */
}
```

`PCMOD_ENTRY` is the mod's start, called once. Every function takes the `host` it was given, so the game knows which mod is calling. All of it runs on the game's own thread.

**Events** (`PcModEvents`, each may be left out):

| | |
|---|---|
| `frame`, `frameEnd` | each game frame (60 a second), before and after the game's |
| `mapLoad`, `mapUnload` | a room entered (`gor_01`), and the one left |
| `area` | an area's code loaded or unloaded (`gor`) |
| `battleStart`, `battleEnd` | a battle starting (before its units are made) and ending |
| `damage` | each hit's damage: return the number to use |
| `messageLookup` | the game looking up a message by tag: return a text to use instead, or NULL |
| `itemGet` | an item, badge or key item put in the pouch |
| `shop` | a shop's goods being set up: change items and prices in place |
| `renderOverlay` | drawing over the picture, every frame shown |

**Tables** in the host:

| | |
|---|---|
| `core` | `log`, `setEvents`, `setMessage` (a message by tag, as a `messages/` file would) |
| `draw` | `text` and `rect` over the picture, in the game's 640x480 (from `renderOverlay`) |
| `game` | Mario's pouch (`stat`, `setStat`: coins, HP, FP, Star Pieces...), items (`itemId("ITEM_MUSHROOM")`, `itemCount`, `itemGive`, `itemTake`), the story (`story`, `setStory`), the save's flags and words by their names in the game's headers (`flagId("GSWF_...")`, `flag`, `setFlag`, `wordId`, `word`, `setWord`), Mario's `position`, the `map`, `area` and `inBattle` |
| `settings` | `addBool`, `addInt`, `addChoice`: settings shown on the Mods page under the mod (kept in `mods/options.txt`); `get` reads one |
| `advanced` | not stable: below |

The `game` table checks everything: before a file is being played a read gives -1 and a write is refused, out-of-range ids are refused, and the flags and words Paper Cut keeps for its own features (the randomizer, Archipelago, the postgame extras) can't be written. A mod can still change the game in ways nobody planned for; that's what mods are for, but test with a save you don't mind losing.

Settings can also be declared in `mod.json` (`options`: see [MODDING.md](MODDING.md), "Options"), with notes and "From the next start". A key in both is `mod.json`'s.

### Why it survives releases

- The mod's library carries the API it was built for (`PCMOD_API_VERSION`, exported by `PCMOD_ENTRY`). A Paper Cut with that API or a newer one loads it; an older one refuses it with the message above, instead of crashing.
- Tables only grow. A new function goes at the end of its table; nothing is moved or removed. Each table, and `PcModEvents`, starts with its size, so the game reads only what the mod knows about, and a mod can ask what the game has: `PCMOD_HAS(PcModGameApi, host->game, inBattle)`.
- Nothing crosses as the game's own structs: only numbers and text. The JP, US and EU games lay out their memory differently, and Paper Cut's own code changes between releases; neither reaches a mod.

A mod that wants to load on an older Paper Cut too sets `#define PCMOD_API_VERSION_WANTED <n>` before the include, and checks with `PCMOD_HAS` before using anything newer than `n`.

### The advanced table

`host->advanced` reaches the game itself: `find("pouchGetPtr")` gives any game function or variable by its name in the decomp, and `hookPre`, `hookPost`, `hookReplace` and `original` hook the game's functions by name (the hookable ones are listed in `port/mods/hooks.spec` in Paper Cut's source; `port/include/ttyd_mod/hooks.h` has each one's argument types). This is **not stable**: what those functions take are the game's structs, which differ between JP, US and EU and can change in any release. A mod using it is built per game version (`lib/<platform>/<game ID>/`, the game ID being `host->gameId`) against Paper Cut's own headers, and may need rebuilding with each release. If the stable tables are missing something a mod needs, ask for it: that's how they grow.

## Phones

- **Android** loads native mods like a computer: build with the Android NDK's CMake toolchain (`-DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26`), which puts the library in `lib/android-arm64/`. Not tested yet.
- **iOS** can't load code at run time, so a native mod there has to be built into the app: Paper Cut's own build takes `-DTTYD_BUILTIN_MODS=path/to/mod` and compiles the mod's `src/*.c` into the game (the entry point gets the mod's name: `PCMOD_ENTRY` does it). That means building Paper Cut for iOS yourself; a player can't add one.

## Online

A mod with code changes the game, so online play needs every player to have the same mods: Paper Cut compares the mods each player has on when they meet, and a room with different ones won't start (the Mods page says which mods count). Native mods are no exception.

## The old code-mod API

Before the SDK, code mods were built inside Paper Cut's own build against the game's headers (`ttyd_mod/ttyd_mod.h`, `TTYD_MOD_ENTRY`, one library per game version). Those still load in this release, and the Mods page says so under them; **the next release drops them.** Moving one over:

| `ttyd_mod.h` | `papercut_mod_api.h` |
|---|---|
| `TTYD_MOD_ENTRY(api)` | `PCMOD_ENTRY(host)` |
| `api->log(...)` | `host->core->log(host, ...)` |
| `api->onFrame(fn, user)`, `onFrameEnd`, `onDraw`, `onArea`, `onShop`, `onBattleStart` | the matching field in `PcModEvents` (`frame`, `frameEnd`, `renderOverlay`, `area`, `shop`, `battleStart`) |
| `api->drawText`, `drawRect` | `host->draw->text(host, ...)`, `rect` |
| `api->setMessage(tag, text)` | `host->core->setMessage(host, tag, text)` |
| `api->optionInt(key, fallback)` | `host->settings->get(host, key, fallback)` |
| `pouchGetPtr()->coins` and other game state | `host->game->stat(host, PCMOD_STAT_COINS)` and the rest of the `game` table |
| `api->hookPost(TTYD_HOOK_BattleCalculateDamage, fn)` | the `damage` event; other hooks: `host->advanced->hookPost(host, "BattleCalculateDamage", fn)` (not stable) |
| `api->find(name)` | `host->advanced->find(host, name)` (not stable) |

[`examples/mods/hello-native`](../examples/mods/hello-native) is the old example moved over this way.

GameCube mods ported with Paper Cut's porting tools ([MODDING.md](MODDING.md), "Porting a GameCube mod") are built per version against the game's headers by nature; they stay on the hook slots, which the advanced table reaches too.

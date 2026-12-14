#ifndef PORT_MOD_HOST_H
#define PORT_MOD_HOST_H

/* The code-mod host (port/mods/mod_api.cpp), between the mods list
 * (port/mods/mods.cpp), the game (port/src/aurora/mod_game_aurora.c) and the
 * frame loop (vi_aurora.c). Mods themselves see ttyd_mod/ttyd_mod.h. */

#ifdef __cplusplus
extern "C" {
#endif

/* Once at start, before any mod loads: the hook slots' game functions and
 * the host's own hooks (frames, shops, battles). */
void portModHostInit(void);
/* Starts a mod's code: a library (libPath) or, for a mod built into the game,
 * its entry point. NULL on success, else why it didn't start. */
const char* portModHostLoadLibrary(const char* modId, const char* libPath, const char* dataDir);
const char* portModHostStartBuiltin(const char* modId, const char* dataDir);
/* A mod built into the game with this id (TTYD_BUILTIN_MODS). */
int portModHostHasBuiltin(const char* modId);
const char* portModHostBuiltinId(int index); /* NULL past the last */
const char* portModHostBuiltinJson(int index); /* its mod.json */

/* Inside the frame's ImGui pass (vi_aurora.c): the mods' drawing. */
void portModsDraw(void);
/* A host feature's own drawing there, each frame of play (Crowd Control's
 * notices); callable from a static initializer. Text and rectangles in the
 * game's 640x480 coordinates, over the picture. */
void portModHostAddDraw(void (*fn)(void*), void* user);
void portModHostDrawText(float x, float y, float size, unsigned int rgba, const char* text);
void portModHostDrawRect(float x, float y, float w, float h, unsigned int rgba);
/* rel_pc.c: an area's code linked (entered 1) or about to be unlinked (0). */
void portModsAreaEvent(const char* area, int entered);
/* mod_game_aurora.c: a shop being set up, a battle starting. */
void portModsShopEvent(const char* map, void* items, int count);
void portModsBattleEvent(void* battleWork);
/* The hook slots the mods' code took, for the mod manager: the i-th use's mod
 * id (NULL past the last), its slot's function name and kind (0 pre, 1 post,
 * 2 replace). */
const char* portModHostHookUse(int i, const char** slotName, int* kind);
/* For mod_game_aurora.c: a host hook (before every mod's). kind 0 pre, 1 post. */
void portModHostAddHook(int kind, int slot, void* fn);

/* port/mods/mods.cpp: a mod's option, a message set by code. */
int portModsOptionInt(const char* modId, const char* key, int fallback);
/* Paper Cut's own message texts (the badge sets, PM64's moves, bosses...): outside the mods' budget and
 * tag limit, so a mod can never crowd them out. 0 (logged) only for a text past 64 KB. */
int portModsSetMessage(const char* tag, const char* text);
/* A text for portModsSetMessage (UTF-8, or already the game's encoding) as the game's font measures it once set:
 * a choice's widest row. FontGetMessageWidth on the UTF-8 itself read an accented letter as two Latin-1 ones
 * ("Donjon aux 1000 étages": Ã and a missing ©, lab_world_entrances_look_fr_169); tools/port/lint_game_font_utf8.py
 * fails a file that sets messages and measures with FontGetMessageWidth outside a drawn text's helper. */
unsigned portModsMessageWidth(const char* text);
/* A mod's (Lua's ttyd.message, the code API's setMessage): 0 when refused (the first few logged): a text
 * past 64 KB, past the 16 MB of mods' kept texts, or past 16384 tags made by mods. */
int portModsSetModMessage(const char* tag, const char* text);
/* A setting a mod's code adds (papercut_mod_api.h's PcModSettingsApi): type PORT_MOD_OPTION_* (port/mods.h);
 * listed under the mod on the Mods tab unless its mod.json has the key. 0, or -1 if refused (a key twice). */
int portModsAddCodeOption(const char* modId, const char* key, const char* label, int type, int min, int max,
                          int fallback, const char* const* choices, int count);
/* A mod's UTF-8 text in the game's encoding, as a message (setMessage's rules), kept while the game may
 * still hold it (the last 256): a message lookup's answer. */
const char* portModsGameText(const char* utf8);

/* mod_game_aurora.c (game side): host hooks on the shop and battle slots. */
void portModGameInit(void);

/* The stable mod API (tools/mod_sdk/include/papercut_mod_api.h): its game side,
 * mod_sdk_game_aurora.c, the reads and writes behind PcModGameApi (each
 * checked: -1 or 0 when refused, as the header says) and the hooks behind
 * its battle-end, damage and item events (portModSdkGameInit, from
 * portModGameInit). */
void portModSdkGameInit(void);
int portModGameReady(void);
int portModGameStat(int stat);
int portModGameSetStat(int stat, int value);
int portModGameItemCount(int item);
int portModGameItemGive(int item);
int portModGameItemTake(int item);
int portModGameFlag(int id);
int portModGameSetFlag(int id, int on);
int portModGameWord(int id);
int portModGameSetWord(int id, int value);
int portModGamePosition(float xyz[3]);
int portModGameSetPosition(float x, float y, float z);
const char* portModGameMap(void);
const char* portModGameArea(void);
int portModGameInBattle(void);
/* a shop's goods (portModsShopEvent's items): the i-th, read and written */
void portModGameShopGet(const void* items, int i, int* item, int* price);
void portModGameShopSet(void* items, int i, int item, int price);
/* mod_api.cpp: the events the game side sends to the stable API's mods. */
void portModsBattleEndEvent(void);
int portModsDamageEvent(int damage, int attackerSide, int targetSide);
void portModsItemEvent(int item);
/* The API a running mod's code was built for (0: none running; 1 the old
 * ttyd_mod.h, which still loads in this release; 2 and up papercut_mod_api.h). */
int portModHostApiOf(const char* modId);

#ifdef __cplusplus
}
#endif

#endif

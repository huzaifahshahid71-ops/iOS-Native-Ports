#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODMANAGER_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODMANAGER_H

#include "openblood/engine_types.h"
#include "engine/mods/_sdl/modzip.h"
#include "engine/system/_sdl/userfiles.h"
#include <SDL3/SDL_scancode.h>

enum {
    MOD_MAX_COUNT = 64,
    MOD_MAX_REFS = 8,
    MOD_MAX_SETTINGS = 32,
    MOD_MAX_SETTING_CHOICES = 8,
    MOD_MAX_LEVELS = 8,
    MOD_MAX_BINDINGS = 8,
    // Settings a built-in mod's "toggle" may name.
    MOD_MAX_TOGGLES = 4,
    // Keys per mod binding, as for the game's own actions.
    MOD_BINDING_KEYS = 2,
    // The mod.json format this build reads. A newer one still loads, with a
    // warning on the mod's card.
    MOD_SCHEMA_VERSION = 1,
    // Longest mod or contract id (ModIdIsValid) and longest string setting.
    MOD_ID_MAX_LENGTH = 63,
    MOD_SETTING_STRING_MAX = 63
};

enum EModCategory {
    MOD_CATEGORY_GAMEPLAY = 0,
    MOD_CATEGORY_GAMEMODE = 1,
    MOD_CATEGORY_UI = 2,
    MOD_CATEGORY_ASSETS = 3,
    MOD_CATEGORY_SCRIPTS = 4,
    MOD_CATEGORY_LEVEL = 5,
    MOD_CATEGORY_CAMERA = 6,
    MOD_CATEGORY_MULTIPLAYER = 7
};

enum EModSettingType {
    MOD_SETTING_BOOL = 0,
    MOD_SETTING_INT = 1,
    MOD_SETTING_FLOAT = 2,
    MOD_SETTING_CHOICE = 3,
    MOD_SETTING_STRING = 4,
    // A button with no value of its own: pressing it applies the setting's
    // "preset" (ModManagerSettingActivate).
    MOD_SETTING_ACTION = 5
};

struct SModSettingDef {
    char szKey[48];
    char szLabel[64];
    char szHelp[160];
    EModSettingType eType;
    bool bDefaultBool;
    bool bValueBool;
    double dDefaultNum;
    double dValueNum;
    double dMin;
    double dMax;
    double dStep;
    // MOD_SETTING_CHOICE: the choices. MOD_SETTING_BOOL: none, or the names of
    // off and on (lChoiceCount 2).
    char aszChoices[MOD_MAX_SETTING_CHOICES][48];
    int32 lChoiceCount;
    int32 lDefaultChoice;
    int32 lValueChoice;
    // MOD_SETTING_STRING: at most lMaxLength bytes of UTF-8 (1 to
    // MOD_SETTING_STRING_MAX, from "max_length").
    char szDefaultStr[MOD_SETTING_STRING_MAX + 1];
    char szValueStr[MOD_SETTING_STRING_MAX + 1];
    int32 lMaxLength;
    // "tab": the launcher's Settings tab that shows it too (display, graphics,
    // gameplay, controls or files), or ""; "group": the heading it sits under.
    char szTab[16];
    char szGroup[48];
    // "requires": a bool setting of the same mod ("enabled") or a value match
    // ("preset=Custom") that must hold for this setting to be active.
    char szRequires[48];
    // "hidden": never shown in the launcher (an action the port presses
    // itself, such as HUD style's defaults from the launcher's picker).
    bool bHidden;
};

// "bindings": an action of the mod's with its own key and gamepad button,
// which the player can change on the launcher's Buttons tab
// (obm.input.binding_down).
struct SModBindingDef {
    char szId[48];
    char szLabel[64];
    char szHelp[160];
    SDL_Scancode aDefaultKeys[MOD_BINDING_KEYS];
    // EGamepadBindSDL (settingssdl.h): a button, a trigger, or none.
    int32 lDefaultPad;
    SDL_Scancode aKeys[MOD_BINDING_KEYS];
    int32 lPad;
};

struct SModLevelDef {
    char szId[64];
    char szTitle[96];
    char szBaseScene[96];
    char szBriefing[256];
    char szModId[64];
    // The level's mission: a Lua file in the mod that runs only while the
    // level's scene is loaded (modluamission.cpp), or "".
    char szMission[160];
    // The level's own row in the level table ("scene_code", up to 5
    // characters): its scenes are SCENES/<code>/<code>_main, _premission,
    // _postmission and _News, and its text sits under <code>/ in their LOCs
    // (docs/modding/levels/front-end-scenes.md). "" keeps the campaign slot's row.
    char szSceneCode[8];
    int32 lMissionIndex;
};

struct SModInfo {
    char szId[64];
    char szName[96];
    char szVersion[32];
    char szAuthor[64];
    char szDescription[384];
    char szPath[USER_FILE_MAX_PATH];
    char szLuaEntry[160];
    char szLauncherEntry[160];
    char szLuaLibrary[64];
    char szIconPath[160];
    char szGamemodeId[64];
    char szGamemodeTitle[64];
    char szGamemodeSubtitle[160];
    char szGamemodeStartScene[96];
    char aszDependencies[MOD_MAX_REFS][64];
    int32 lDependencyCount;
    char aszConflicts[MOD_MAX_REFS][64];
    int32 lConflictCount;
    SModSettingDef aSettings[MOD_MAX_SETTINGS];
    int32 lSettingCount;
    SModLevelDef aLevels[MOD_MAX_LEVELS];
    int32 lLevelCount;
    SModBindingDef aBindings[MOD_MAX_BINDINGS];
    int32 lBindingCount;
    // What the mod's card shows: why it is not loaded or not active, or
    // otherwise szNotice.
    char szWarning[192];
    // Warnings from reading mod.json (unknown category, newer schema).
    char szNotice[192];
    int32 lSchemaVersion;
    EModCategory eCategory;
    bool bArchive;
    bool bEnabled;
    // From the built-in mods folder (ModManagerBuiltinFolder): part of the
    // port, never listed on the MODS page, its settings on the
    // Settings tabs. It runs while one of its "toggle" settings is on (always,
    // without one), also in safe mode.
    bool bBuiltin;
    // From the bundled mods folder (ModManagerBundledFolder): shipped with the
    // port but an ordinary installed mod, enabled on the MODS page.
    bool bBundled;
    char aszToggles[MOD_MAX_TOGGLES][48];
    int32 lToggleCount;
    bool bHasGamemode;
    bool bSeparateSave;
    // The gamemode's "main_menu": true. It has its own entry on the launcher's
    // main menu instead of a place among Quick Play's gamemodes, and runs only
    // for a game the launcher starts from there (ModManagerSetLaunchGamemode).
    bool bMenuGamemode;
    // True when mod.json sets "contracts": true, enabling the launcher's Contracts menu.
    bool bContracts;
    // The package could not be used (invalid id, duplicate id, bad mod.json):
    // it is listed with the reason in szWarning but never activated, and
    // pPackage is 0.
    bool bError;
    // Enabled, selected (gamemodes), loaded, and every dependency active with
    // no conflict. Maintained by the manager; read through ModManagerIsModActive.
    bool bActive;
    SModPackage *pPackage;
};

// A mod or contract id: 1 to MOD_ID_MAX_LENGTH characters of [a-z0-9_.-],
// starting with a letter or digit, with no "..". Ids name files and folders.
bool ModIdIsValid(const char *pszId);

void ModManagerInit(bool bNoMods);
// CLI overrides applied on top of obm.config.json during ModManagerRefresh.
void ModManagerClearCliOverrides();
void ModManagerSetCliModsDir(const char *pszDir);
void ModManagerSetCliOnlyMods(bool bOnly);
void ModManagerAddCliEnableMod(const char *pszId);
void ModManagerAddCliDisableMod(const char *pszId);
void ModManagerSetCliGamemode(const char *pszId);
// Rescans the mods folders. In safe mode (--no-mods or OPENBLOOD_NO_MODS=1)
// it opens and parses nothing and the list stays empty.
void ModManagerRefresh();
void ModManagerSave();
void ModManagerShutdown();

bool ModManagerSafeMode();
// Every mod, the built-in ones first.
int32 ModManagerCount();
const SModInfo *ModManagerGet(int32 lIndex);
int32 ModManagerActiveCount();
// The mods the player installed (the MODS page): all but the built-in ones.
int32 ModManagerUserCount();
int32 ModManagerUserActiveCount();
// True when an active mod declares "contracts": true in mod.json.
bool ModManagerContractsEnabled();
// Where the built-in mods are: OPENBLOOD_BUILTIN_MODS_DIR, builtin_mods next
// to the executable (in a macOS bundle, its Resources), or the source tree's
// port/builtin_mods in a development build. "" when there is none.
const char *ModManagerBuiltinFolder();
// Where the mods shipped for the MODS page are, found as the built-in ones:
// OPENBLOOD_BUNDLED_MODS_DIR, bundled_mods next to the executable, or the
// source tree's port/bundled_mods in a development build. "" when there is none.
const char *ModManagerBundledFolder();
bool ModManagerIsModActive(const SModInfo *pMod);
// The active mods in activation order: the user's list order, except that a
// mod always comes after the mods it depends on. Load scripts in this order.
int32 ModManagerActiveOrderCount();
const SModInfo *ModManagerActiveOrderGet(int32 lIndex);

// Toggles a mod on/off. Returns the new enabled state.
bool ModManagerToggle(int32 lIndex);
bool ModManagerMoveUp(int32 lIndex);
bool ModManagerMoveDown(int32 lIndex);
void ModManagerDisableAll();

const SModInfo *ModManagerLauncherMode(int32 lIndex);
const SModInfo *ModManagerMenuGamemode();
// The main-menu gamemode the next game runs (its gamemode id), or "" for none.
// Not saved: Play, Quick Play and Contracts start with "".
void ModManagerSetLaunchGamemode(const char *pszId);
const char *ModManagerLaunchGamemode();

// Mutually exclusive gamemode selector (index 0 is always "CAMPAIGN"). It
// leaves out the main-menu gamemodes.
int32 ModManagerGamemodeChoiceCount();
const char *ModManagerGamemodeChoiceTitle(int32 lChoice);
const char *ModManagerGamemodeChoiceId(int32 lChoice);
int32 ModManagerActiveGamemodeChoice();
void ModManagerSetActiveGamemodeChoice(int32 lChoice);
const char *ModManagerActiveGamemodeId();
const SModInfo *ModManagerActiveGamemodeMod();
// The folder, relative to the user folder and ending in '/', that holds
// memory-card and save-game files: "" normally, "mod_saves/<gamemode id>/"
// while an active gamemode mod declares "separate_save": true.
const char *ModManagerSaveFolder();

void ModManagerModsFolder(char *pszPath, size_t lSize);
const char *ModCategoryName(EModCategory eCategory);

// Mod VFS overlay lookups across active mods (the last in activation order wins).
bool ModVfsExists(const char *pszRelativePath);
bool ModVfsSize(const char *pszRelativePath, size_t *plSize);
void *ModVfsReadFile(const char *pszRelativePath, size_t *plSize);
// Copies up to lSize bytes from lOffset of the winning mod file into pDst and
// returns how many were copied (0 at or past the end), or -1 when no active
// mod has the file. The file last read this way stays unpacked in a
// one-entry cache, so streaming a file in pieces unpacks it once; the cache
// is dropped on refresh, on any change to the active set and on shutdown.
int64 ModVfsReadRange(const char *pszRelativePath, uint64 lOffset, void *pDst, size_t lSize);
// True when some active mod has files under the folder pszPrefix (for example
// "assets/textures/"). Cached until the active set changes.
bool ModVfsHasPrefix(const char *pszPrefix);

// Per-mod settings declared in mod.json and persisted in obm.config.json.
int32 ModManagerSettingCount(int32 lModIndex);
const SModSettingDef *ModManagerSettingGet(int32 lModIndex, int32 lSettingIndex);
bool ModManagerSettingSetBool(int32 lModIndex, int32 lSettingIndex, bool bValue);
bool ModManagerSettingSetNumber(int32 lModIndex, int32 lSettingIndex, double dValue);
bool ModManagerSettingSetChoice(int32 lModIndex, int32 lSettingIndex, int32 lChoice);
bool ModManagerSettingSetString(int32 lModIndex, int32 lSettingIndex, const char *pszValue);
// Presses an action setting: a built-in mod's action sets the values its
// "preset" gives other built-in mods' settings ({ mod id: { key: value } }).
bool ModManagerSettingActivate(int32 lModIndex, int32 lSettingIndex);
bool ModManagerActivateByKey(const char *pszModId, const char *pszKey);
const SModSettingDef *ModManagerFindSetting(const char *pszModId, const char *pszKey);
// The name of a choice setting's current choice; 0 for another kind of
// setting (or none) and for a choice out of range.
const char *ModManagerSettingChoiceText(const SModSettingDef *pDef);
// Whether a mod's choice setting is set to the choice pszChoice (ignoring case).
bool ModManagerSettingChoiceIs(const char *pszModId, const char *pszKey, const char *pszChoice);
// Whether a mod's setting can be changed now: its "requires" condition holds
// and, for a built-in mod, so is its toggle (unless it is the toggle).
bool BuiltinModOption(const char *modId, const char *key);
bool ModManagerSettingEnabled(int32 lModIndex, int32 lSettingIndex);
// Whether a mod's setting should be shown in the launcher: false when a
// value-gated "requires" ("key=Value", such as "preset=Custom") does not match.
bool ModManagerSettingVisible(int32 lModIndex, int32 lSettingIndex);
// lKind: 0 bool (bBoolVal), 1 int or float (dNumVal), 2 string or choice
// (pszStrVal; a choice must name one of its choices).
bool ModManagerSetSettingByKey(const char *pszModId, const char *pszKey, bool bBoolVal, double dNumVal, const char *pszStrVal, int32 lKind);

// Per-mod key bindings ("bindings" in mod.json), kept with the mod's settings
// in obm.config.json. A key or gamepad button belongs to one
// action at a time: binding it clears it from every other mod binding (the
// launcher clears the game's own actions).
int32 ModManagerBindingCount(int32 lModIndex);
const SModBindingDef *ModManagerBindingGet(int32 lModIndex, int32 lBindingIndex);
const SModBindingDef *ModManagerFindBinding(const char *pszModId, const char *pszBindingId);
void ModManagerBindingSetKey(int32 lModIndex, int32 lBindingIndex, int32 lSlot, SDL_Scancode Key);
void ModManagerBindingSetPad(int32 lModIndex, int32 lBindingIndex, int32 lPad);
// Removes a key or a gamepad binding from every mod binding.
void ModManagerBindingsClearKey(SDL_Scancode Key);
void ModManagerBindingsClearPad(int32 lPad);
// Every mod binding back to its default.
void ModManagerBindingsReset();

// Custom levels declared by active mods (listed in Launcher MISSIONS).
int32 ModManagerLevelCount();
const SModLevelDef *ModManagerLevelGet(int32 lIndex);
const SModLevelDef *ModManagerActiveCustomLevel();
void ModManagerSetActiveCustomLevel(const char *pszLevelId);

#endif

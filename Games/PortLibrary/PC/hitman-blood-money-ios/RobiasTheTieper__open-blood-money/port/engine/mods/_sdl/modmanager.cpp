#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/portstring.h"
#include "hitman3/levelcontrol/levellinking.h"
#include <SDL3/SDL.h>

enum {
    // Directory entries looked at per mods folder.
    MOD_SCAN_MAX_ENTRIES = 256,
    MOD_VFS_PREFIX_CACHE = 8,
    // Campaign slot used for a custom level whose base scene names no mission.
    MOD_LEVEL_DEFAULT_MISSION = 4
};

struct SModVfsPrefix {
    char szPrefix[64];
    bool bHas;
};

// The last file ModVfsReadRange unpacked.
struct SModVfsCache {
    char szPath[USER_FILE_MAX_PATH];
    void *pData;
    size_t lSize;
};

struct SModManagerState {
    bool bInitialized;
    bool bSafeMode;
    SModInfo aMods[MOD_MAX_COUNT];
    int32 lModCount;
    // The built-in mods come first in aMods: aMods[0] to aMods[lBuiltinCount - 1].
    int32 lBuiltinCount;
    // The built-in mods folder is being scanned (TryLoadCandidate).
    bool bScanningBuiltin;
    char szBuiltinFolder[USER_FILE_MAX_PATH];
    // The bundled mods folder is being scanned: its mods are installed mods,
    // and one whose id a mod the player installed already uses is skipped.
    bool bScanningBundled;
    char szBundledFolder[USER_FILE_MAX_PATH];
    // Indices into aMods of the active mods, dependencies first.
    int32 alActiveOrder[MOD_MAX_COUNT];
    int32 lActiveOrderCount;
    char szActiveGamemode[64];
    // The main-menu gamemode this game runs (ModManagerSetLaunchGamemode).
    char szLaunchGamemode[64];
    char szActiveCustomLevel[64];
    char szSaveFolder[96];
    SModVfsPrefix aPrefixes[MOD_VFS_PREFIX_CACHE];
    int32 lPrefixCount;
    SModVfsCache Cache;
    SDL_Mutex *pVfsLock;
};

struct SModCliOverrides {
    char szModsDir[USER_FILE_MAX_PATH];
    bool bOnlyMods;
    char aszEnable[MOD_MAX_COUNT][64];
    int32 lEnableCount;
    char aszDisable[MOD_MAX_COUNT][64];
    int32 lDisableCount;
    char szGamemode[64];
};

static SModManagerState s_Mods;
static SModCliOverrides s_ModCli;

void ModManagerClearCliOverrides()
{
    SDL_zero(s_ModCli);
}

void ModManagerSetCliModsDir(const char *pszDir)
{
    SDL_strlcpy(s_ModCli.szModsDir, pszDir ? pszDir : "", sizeof(s_ModCli.szModsDir));
}

void ModManagerSetCliOnlyMods(bool bOnly)
{
    s_ModCli.bOnlyMods = bOnly;
}

void ModManagerAddCliEnableMod(const char *pszId)
{
    if (!pszId || !pszId[0] || s_ModCli.lEnableCount >= MOD_MAX_COUNT)
        return;
    SDL_strlcpy(s_ModCli.aszEnable[s_ModCli.lEnableCount++], pszId, sizeof(s_ModCli.aszEnable[0]));
}

void ModManagerAddCliDisableMod(const char *pszId)
{
    if (!pszId || !pszId[0] || s_ModCli.lDisableCount >= MOD_MAX_COUNT)
        return;
    SDL_strlcpy(s_ModCli.aszDisable[s_ModCli.lDisableCount++], pszId, sizeof(s_ModCli.aszDisable[0]));
}

void ModManagerSetCliGamemode(const char *pszId)
{
    SDL_strlcpy(s_ModCli.szGamemode, pszId ? pszId : "", sizeof(s_ModCli.szGamemode));
}

bool ModIdIsValid(const char *pszId)
{
    if (!pszId || !pszId[0])
        return false;
    size_t lLength = 0;
    for (const char *p = pszId; *p; p++, lLength++) {
        const char c = *p;
        const bool bAlnum = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if (lLength == 0 && !bAlnum)
            return false;
        if (!bAlnum && c != '_' && c != '.' && c != '-')
            return false;
        // No "..", and no trailing '.': Windows drops trailing dots from
        // folder names, so "victim." would share mod_saves/victim/.
        if (c == '.' && (p[1] == '.' || p[1] == 0))
            return false;
        if (lLength >= MOD_ID_MAX_LENGTH)
            return false;
    }
    return true;
}

const char *ModCategoryName(EModCategory eCategory)
{
    switch (eCategory) {
    case MOD_CATEGORY_GAMEMODE:
        return "GAMEMODE";
    case MOD_CATEGORY_UI:
        return "UI";
    case MOD_CATEGORY_ASSETS:
        return "ASSETS";
    case MOD_CATEGORY_SCRIPTS:
        return "SCRIPTS";
    case MOD_CATEGORY_LEVEL:
        return "LEVEL";
    case MOD_CATEGORY_CAMERA:
        return "CAMERA";
    case MOD_CATEGORY_MULTIPLAYER:
        return "MULTIPLAYER";
    default:
        return "GAMEPLAY";
    }
}

static void AppendNotice(SModInfo *pMod, const char *pszFormat, const char *pszArg)
{
    char szText[160];
    SDL_snprintf(szText, sizeof(szText), pszFormat, pszArg);
    if (pMod->szNotice[0])
        SDL_strlcat(pMod->szNotice, "; ", sizeof(pMod->szNotice));
    SDL_strlcat(pMod->szNotice, szText, sizeof(pMod->szNotice));
}

static EModCategory ParseCategory(const char *pszCategory, bool bHasGamemode, SModInfo *pMod)
{
    if (pszCategory && pszCategory[0]) {
        static const struct {
            const char *pszName;
            EModCategory eCategory;
        } s_aNames[] = {
            { "gameplay", MOD_CATEGORY_GAMEPLAY },
            { "gamemode", MOD_CATEGORY_GAMEMODE },
            { "ui", MOD_CATEGORY_UI },
            { "assets", MOD_CATEGORY_ASSETS },
            { "scripts", MOD_CATEGORY_SCRIPTS },
            { "level", MOD_CATEGORY_LEVEL },
            { "camera", MOD_CATEGORY_CAMERA },
            { "multiplayer", MOD_CATEGORY_MULTIPLAYER }
        };
        for (size_t i = 0; i < SDL_arraysize(s_aNames); i++) {
            if (SDL_strcasecmp(pszCategory, s_aNames[i].pszName) == 0)
                return s_aNames[i].eCategory;
        }
        AppendNotice(pMod, "Unknown category \"%.40s\", shown as gameplay", pszCategory);
        return MOD_CATEGORY_GAMEPLAY;
    }
    return bHasGamemode ? MOD_CATEGORY_GAMEMODE : MOD_CATEGORY_GAMEPLAY;
}

void ModManagerModsFolder(char *pszPath, size_t lSize)
{
    char szUser[USER_FILE_MAX_PATH];
    UserExternalPath("mods", szUser);
    SDL_strlcpy(pszPath, szUser, lSize);
    SDL_CreateDirectory(pszPath);
}

// The usable mod with this id (error entries never match).
static int32 FindModIndex(const char *pszId)
{
    if (!pszId || !pszId[0])
        return -1;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (!s_Mods.aMods[i].bError && SDL_strcasecmp(s_Mods.aMods[i].szId, pszId) == 0)
            return i;
    }
    return -1;
}

// Copies at most lMaxBytes bytes of pszIn without splitting a UTF-8 sequence
// and without control characters.
static void CopySettingString(char *pszOut, size_t lOutSize, const char *pszIn, int32 lMaxBytes)
{
    size_t lLimit = static_cast<size_t>(lMaxBytes);
    if (lLimit + 1 > lOutSize)
        lLimit = lOutSize - 1;
    size_t lOut = 0;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(pszIn ? pszIn : ""); *p;) {
        size_t lSeq = 1;
        if (*p >= 0xf0)
            lSeq = 4;
        else if (*p >= 0xe0)
            lSeq = 3;
        else if (*p >= 0xc0)
            lSeq = 2;
        bool bComplete = true;
        for (size_t k = 1; k < lSeq; k++) {
            if ((p[k] & 0xc0) != 0x80) {
                bComplete = false;
                break;
            }
        }
        if (!bComplete || (*p >= 0x80 && *p < 0xc0)) {
            p++;
            continue;
        }
        if (*p < 0x20 || *p == 0x7f) {
            p++;
            continue;
        }
        if (lOut + lSeq > lLimit)
            break;
        SDL_memcpy(pszOut + lOut, p, lSeq);
        lOut += lSeq;
        p += lSeq;
    }
    pszOut[lOut] = 0;
}

// The launcher's Settings tabs a setting may name ("tab").
static const char *const s_apszSettingTabs[] = { "display", "graphics", "audio", "gameplay", "controls", "files" };

static void ParseSetting(const SModJson *pItem, SModSettingDef &Def, const char *pszKey, SModInfo *pMod)
{
    SDL_zero(Def);
    SDL_strlcpy(Def.szKey, pszKey, sizeof(Def.szKey));
    SDL_strlcpy(Def.szLabel, ModJsonString(pItem, "label", pszKey), sizeof(Def.szLabel));
    SDL_strlcpy(Def.szHelp, ModJsonString(pItem, "help", ""), sizeof(Def.szHelp));
    const char *pszTab = ModJsonString(pItem, "tab", "");
    if (pszTab[0]) {
        for (size_t t = 0; t < SDL_arraysize(s_apszSettingTabs); t++) {
            if (SDL_strcasecmp(pszTab, s_apszSettingTabs[t]) == 0)
                SDL_strlcpy(Def.szTab, s_apszSettingTabs[t], sizeof(Def.szTab));
        }
        if (!Def.szTab[0])
            AppendNotice(pMod, "Unknown settings tab \"%s\"; the setting stays on the mod's card", pszTab);
    }
    SDL_strlcpy(Def.szGroup, ModJsonString(pItem, "group", ""), sizeof(Def.szGroup));
    SDL_strlcpy(Def.szRequires, ModJsonString(pItem, "requires", ""), sizeof(Def.szRequires));
    Def.bHidden = ModJsonBool(pItem, "hidden", false);
    const char *pszType = ModJsonString(pItem, "type", "bool");
    if (SDL_strcasecmp(pszType, "int") == 0) {
        Def.eType = MOD_SETTING_INT;
        Def.dDefaultNum = ModJsonNumber(pItem, "default", 0.0);
        Def.dMin = ModJsonNumber(pItem, "min", 0.0);
        Def.dMax = ModJsonNumber(pItem, "max", 100.0);
        Def.dStep = ModJsonNumber(pItem, "step", 1.0);
    } else if (SDL_strcasecmp(pszType, "float") == 0) {
        Def.eType = MOD_SETTING_FLOAT;
        Def.dDefaultNum = ModJsonNumber(pItem, "default", 1.0);
        Def.dMin = ModJsonNumber(pItem, "min", 0.0);
        Def.dMax = ModJsonNumber(pItem, "max", 10.0);
        Def.dStep = ModJsonNumber(pItem, "step", 0.1);
    } else if (SDL_strcasecmp(pszType, "choice") == 0) {
        Def.eType = MOD_SETTING_CHOICE;
        const SModJson *pChoices = ModJsonGet(pItem, "choices");
        if (pChoices && pChoices->eType == MOD_JSON_ARRAY) {
            for (uint32 c = 0; c < pChoices->lCount && Def.lChoiceCount < MOD_MAX_SETTING_CHOICES; c++) {
                if (pChoices->ppItems[c]->eType == MOD_JSON_STRING && pChoices->ppItems[c]->pszValue)
                    SDL_strlcpy(Def.aszChoices[Def.lChoiceCount++], pChoices->ppItems[c]->pszValue, sizeof(Def.aszChoices[0]));
            }
        }
        const char *pszDefChoice = ModJsonString(pItem, "default", "");
        Def.lDefaultChoice = 0;
        for (int32 c = 0; c < Def.lChoiceCount; c++) {
            if (SDL_strcasecmp(Def.aszChoices[c], pszDefChoice) == 0) {
                Def.lDefaultChoice = c;
                break;
            }
        }
        Def.lValueChoice = Def.lDefaultChoice;
    } else if (SDL_strcasecmp(pszType, "string") == 0) {
        Def.eType = MOD_SETTING_STRING;
        const double dMaxLength = ModJsonNumber(pItem, "max_length", MOD_SETTING_STRING_MAX);
        Def.lMaxLength = MOD_SETTING_STRING_MAX;
        if (dMaxLength >= 1.0 && dMaxLength < MOD_SETTING_STRING_MAX)
            Def.lMaxLength = static_cast<int32>(dMaxLength);
        CopySettingString(Def.szDefaultStr, sizeof(Def.szDefaultStr), ModJsonString(pItem, "default", ""), Def.lMaxLength);
        SDL_strlcpy(Def.szValueStr, Def.szDefaultStr, sizeof(Def.szValueStr));
    } else if (SDL_strcasecmp(pszType, "action") == 0) {
        Def.eType = MOD_SETTING_ACTION;
    } else {
        Def.eType = MOD_SETTING_BOOL;
        Def.bDefaultBool = ModJsonBool(pItem, "default", false);
        Def.bValueBool = Def.bDefaultBool;
        // "choices" on a bool: the names of off and on, which the launcher
        // shows as a choice ("Classic", "Modern") instead of a toggle.
        const SModJson *pNames = ModJsonGet(pItem, "choices");
        if (pNames && pNames->eType == MOD_JSON_ARRAY && pNames->lCount == 2 && pNames->ppItems[0]->eType == MOD_JSON_STRING &&
            pNames->ppItems[1]->eType == MOD_JSON_STRING && pNames->ppItems[0]->pszValue && pNames->ppItems[1]->pszValue) {
            for (int32 c = 0; c < 2; c++)
                SDL_strlcpy(Def.aszChoices[c], pNames->ppItems[c]->pszValue, sizeof(Def.aszChoices[0]));
            Def.lChoiceCount = 2;
        }
    }
    if (Def.eType == MOD_SETTING_INT || Def.eType == MOD_SETTING_FLOAT) {
        if (!(Def.dMin <= Def.dMax)) {
            Def.dMin = 0.0;
            Def.dMax = 0.0;
        }
        Def.dDefaultNum = SDL_clamp(Def.dDefaultNum, Def.dMin, Def.dMax);
        if (!(Def.dDefaultNum == Def.dDefaultNum))
            Def.dDefaultNum = Def.dMin;
        Def.dValueNum = Def.dDefaultNum;
    }
}

// The campaign slot of a base scene such as "M02/M02_Main": the row of the
// game's level table whose mission folder it names (the campaign plays the
// missions out of folder order, so M02 is slot 6).
static int32 MissionIndexFromScene(const char *pszBase)
{
    const int32 lRows = static_cast<int32>(SDL_arraysize(ZLevelLinking::s_asLevelname));
    for (int32 i = 0; i < lRows; i++) {
        const char *pszFolder = ZLevelLinking::s_asLevelname[i][0];
        const size_t lLen = SDL_strlen(pszFolder);
        if (lLen && SDL_strncasecmp(pszBase, pszFolder, lLen) == 0 && (pszBase[lLen] == '/' || pszBase[lLen] == 0))
            return i;
    }
    return MOD_LEVEL_DEFAULT_MISSION;
}

static SDL_Scancode ParseKeyName(const char *pszName)
{
    if (!pszName || !pszName[0] || SDL_strcasecmp(pszName, "none") == 0)
        return SDL_SCANCODE_UNKNOWN;
    return SDL_GetScancodeFromName(pszName);
}

// "bindings": [ { "id", "label", "help", "key", "key2", "pad" } ].
static void ParseBindings(const SModJson *pBindings, SModInfo *pOut)
{
    if (!pBindings || pBindings->eType != MOD_JSON_ARRAY)
        return;
    for (uint32 i = 0; i < pBindings->lCount && pOut->lBindingCount < MOD_MAX_BINDINGS; i++) {
        const SModJson *pItem = pBindings->ppItems[i];
        if (!pItem || pItem->eType != MOD_JSON_OBJECT)
            continue;
        const char *pszId = ModJsonString(pItem, "id", "");
        if (!ModIdIsValid(pszId)) {
            AppendNotice(pOut, "A binding's id \"%s\" is not valid (use a-z 0-9 _ . -); it is left out", pszId);
            continue;
        }
        SModBindingDef &Def = pOut->aBindings[pOut->lBindingCount++];
        SDL_zero(Def);
        SDL_strlcpy(Def.szId, pszId, sizeof(Def.szId));
        SDL_strlcpy(Def.szLabel, ModJsonString(pItem, "label", pszId), sizeof(Def.szLabel));
        SDL_strlcpy(Def.szHelp, ModJsonString(pItem, "help", ""), sizeof(Def.szHelp));
        Def.aDefaultKeys[0] = ParseKeyName(ModJsonString(pItem, "key", ""));
        Def.aDefaultKeys[1] = ParseKeyName(ModJsonString(pItem, "key2", ""));
        Def.lDefaultPad = SettingsParseGamepadBind(ModJsonString(pItem, "pad", "none"), GAMEPAD_BIND_NONE);
        for (int32 k = 0; k < MOD_BINDING_KEYS; k++)
            Def.aKeys[k] = Def.aDefaultKeys[k];
        Def.lPad = Def.lDefaultPad;
    }
}

// Reads mod.json. Returns false with the reason in pszError when the package
// cannot be used; pOut then still holds what could be read for the card.
static bool ParseManifest(SModPackage *pPackage, SModInfo *pOut, char *pszError, size_t lErrorSize)
{
    SDL_zero(*pOut);
    SDL_strlcpy(pOut->szPath, ModPackageRootPath(pPackage), sizeof(pOut->szPath));
    pOut->bArchive = ModPackageIsArchive(pPackage);
    pOut->lSchemaVersion = MOD_SCHEMA_VERSION;
    size_t lSize = 0;
    if (!ModPackageFileSize(pPackage, "mod.json", &lSize)) {
        SDL_strlcpy(pszError, "No mod.json", lErrorSize);
        return false;
    }
    if (lSize > static_cast<size_t>(MOD_JSON_MAX_FILE_SIZE)) {
        SDL_strlcpy(pszError, "mod.json is larger than 1 MB", lErrorSize);
        return false;
    }
    void *pData = ModPackageReadFile(pPackage, "mod.json", &lSize);
    if (!pData) {
        SDL_strlcpy(pszError, "mod.json could not be read", lErrorSize);
        return false;
    }
    SModJson *pRoot = ModJsonParse(static_cast<const char *>(pData), lSize);
    SDL_free(pData);
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT) {
        ModJsonFree(pRoot);
        SDL_strlcpy(pszError, "mod.json is not a valid JSON object", lErrorSize);
        return false;
    }
    const char *pszId = ModJsonString(pRoot, "id", "");
    const char *pszName = ModJsonString(pRoot, "name", "");
    SDL_strlcpy(pOut->szId, pszId, sizeof(pOut->szId));
    SDL_strlcpy(pOut->szName, pszName[0] ? pszName : pszId, sizeof(pOut->szName));
    SDL_strlcpy(pOut->szVersion, ModJsonString(pRoot, "version", "0.1.0"), sizeof(pOut->szVersion));
    SDL_strlcpy(pOut->szAuthor, ModJsonString(pRoot, "author", "Unknown"), sizeof(pOut->szAuthor));
    SDL_strlcpy(pOut->szDescription, ModJsonString(pRoot, "description", ""), sizeof(pOut->szDescription));
    if (!pszId[0] || !pszName[0]) {
        ModJsonFree(pRoot);
        SDL_strlcpy(pszError, "mod.json needs an \"id\" and a \"name\"", lErrorSize);
        return false;
    }
    if (!ModIdIsValid(pszId)) {
        ModJsonFree(pRoot);
        SDL_strlcpy(pszError, "Invalid id: use 1-63 of a-z 0-9 _ . - starting with a letter or digit", lErrorSize);
        return false;
    }

    const SModJson *pSchema = ModJsonGet(pRoot, "schema_version");
    if (pSchema) {
        const double dSchema = pSchema->eType == MOD_JSON_NUMBER ? pSchema->fValue : 0.0;
        if (!(dSchema >= 1.0 && dSchema <= 1000000.0) || dSchema != SDL_floor(dSchema)) {
            AppendNotice(pOut, "%s", "schema_version is not a positive integer");
        } else {
            pOut->lSchemaVersion = static_cast<int32>(dSchema);
            if (pOut->lSchemaVersion > MOD_SCHEMA_VERSION) {
                char szVersion[16];
                SDL_snprintf(szVersion, sizeof(szVersion), "%d", pOut->lSchemaVersion);
                AppendNotice(pOut, "Made for a newer mod format (schema %s); some features may not work", szVersion);
            }
        }
    }

    SDL_strlcpy(pOut->szIconPath, ModJsonString(pRoot, "icon", ""), sizeof(pOut->szIconPath));
    const SModJson *pEntry = ModJsonGet(pRoot, "entry");
    if (pEntry && pEntry->eType == MOD_JSON_OBJECT) {
        SDL_strlcpy(pOut->szLauncherEntry, ModJsonString(pEntry, "launcher", ""), sizeof(pOut->szLauncherEntry));
        SDL_strlcpy(pOut->szLuaLibrary, ModJsonString(pEntry, "library", ""), sizeof(pOut->szLuaLibrary));
        SDL_strlcpy(pOut->szLuaEntry, ModJsonString(pEntry, "lua", ""), sizeof(pOut->szLuaEntry));
    } else if (pEntry && pEntry->eType == MOD_JSON_STRING && pEntry->pszValue) {
        SDL_strlcpy(pOut->szLuaEntry, pEntry->pszValue, sizeof(pOut->szLuaEntry));
    }
    if (!pOut->szLuaEntry[0] && ModPackageHasFile(pPackage, "scripts/main.lua"))
        SDL_strlcpy(pOut->szLuaEntry, "scripts/main.lua", sizeof(pOut->szLuaEntry));

    const SModJson *pMode = ModJsonGet(pRoot, "gamemode");
    if (pMode && pMode->eType == MOD_JSON_OBJECT) {
        const char *pszModeId = ModJsonString(pMode, "id", pOut->szId);
        if (!ModIdIsValid(pszModeId)) {
            ModJsonFree(pRoot);
            SDL_strlcpy(pszError, "Invalid gamemode id: use the same rules as the mod id", lErrorSize);
            return false;
        }
        pOut->bHasGamemode = true;
        SDL_strlcpy(pOut->szGamemodeId, pszModeId, sizeof(pOut->szGamemodeId));
        SDL_strlcpy(pOut->szGamemodeTitle, ModJsonString(pMode, "title", pOut->szName), sizeof(pOut->szGamemodeTitle));
        SDL_strlcpy(pOut->szGamemodeSubtitle, ModJsonString(pMode, "subtitle", ""), sizeof(pOut->szGamemodeSubtitle));
        SDL_strlcpy(pOut->szGamemodeStartScene, ModJsonString(pMode, "start_scene", ""), sizeof(pOut->szGamemodeStartScene));
        pOut->bSeparateSave = ModJsonBool(pMode, "separate_save", false);
        pOut->bMenuGamemode = ModJsonBool(pMode, "main_menu", false);
    }
    pOut->eCategory = ParseCategory(ModJsonString(pRoot, "category", ""), pOut->bHasGamemode, pOut);
    pOut->bContracts = ModJsonBool(pRoot, "contracts", false);

    const SModJson *pDeps = ModJsonGet(pRoot, "dependencies");
    if (pDeps && pDeps->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pDeps->lCount && pOut->lDependencyCount < MOD_MAX_REFS; i++) {
            const SModJson *pItem = pDeps->ppItems[i];
            const char *pszDep = 0;
            if (pItem->eType == MOD_JSON_STRING)
                pszDep = pItem->pszValue;
            else if (pItem->eType == MOD_JSON_OBJECT)
                pszDep = ModJsonString(pItem, "id", "");
            if (pszDep && pszDep[0])
                SDL_strlcpy(pOut->aszDependencies[pOut->lDependencyCount++], pszDep, sizeof(pOut->aszDependencies[0]));
        }
    }
    const SModJson *pConflicts = ModJsonGet(pRoot, "conflicts");
    if (pConflicts && pConflicts->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pConflicts->lCount && pOut->lConflictCount < MOD_MAX_REFS; i++) {
            const SModJson *pItem = pConflicts->ppItems[i];
            if (pItem->eType == MOD_JSON_STRING && pItem->pszValue && pItem->pszValue[0])
                SDL_strlcpy(pOut->aszConflicts[pOut->lConflictCount++], pItem->pszValue, sizeof(pOut->aszConflicts[0]));
        }
    }

    // Optional per-mod settings schema ("settings": [ { key, label, type, default, min, max, step, choices, max_length, help } ]).
    const SModJson *pSettings = ModJsonGet(pRoot, "settings");
    if (pSettings && pSettings->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pSettings->lCount && pOut->lSettingCount < MOD_MAX_SETTINGS; i++) {
            const SModJson *pItem = pSettings->ppItems[i];
            if (!pItem || pItem->eType != MOD_JSON_OBJECT)
                continue;
            const char *pszKey = ModJsonString(pItem, "key", "");
            if (!pszKey[0])
                continue;
            ParseSetting(pItem, pOut->aSettings[pOut->lSettingCount++], pszKey, pOut);
        }
    }
    ParseBindings(ModJsonGet(pRoot, "bindings"), pOut);
    // "toggle": the bool setting, or the array of them, that turns a built-in
    // mod off when none is on.
    const SModJson *pToggle = ModJsonGet(pRoot, "toggle");
    if (pToggle && pToggle->eType == MOD_JSON_STRING && pToggle->pszValue[0]) {
        SDL_strlcpy(pOut->aszToggles[pOut->lToggleCount++], pToggle->pszValue, sizeof(pOut->aszToggles[0]));
    } else if (pToggle && pToggle->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pToggle->lCount && pOut->lToggleCount < MOD_MAX_TOGGLES; i++) {
            const SModJson *pItem = pToggle->ppItems[i];
            if (pItem->eType == MOD_JSON_STRING && pItem->pszValue[0])
                SDL_strlcpy(pOut->aszToggles[pOut->lToggleCount++], pItem->pszValue, sizeof(pOut->aszToggles[0]));
        }
    }

    // Optional custom/remix levels ("levels": [ { id, title, base_scene, briefing } ]).
    const SModJson *pLevels = ModJsonGet(pRoot, "levels");
    if (pLevels && pLevels->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pLevels->lCount && pOut->lLevelCount < MOD_MAX_LEVELS; i++) {
            const SModJson *pItem = pLevels->ppItems[i];
            if (!pItem || pItem->eType != MOD_JSON_OBJECT)
                continue;
            const char *pszLvlId = ModJsonString(pItem, "id", "");
            const char *pszTitle = ModJsonString(pItem, "title", "");
            const char *pszBase = ModJsonString(pItem, "base_scene", "");
            if (!pszLvlId[0] || !pszTitle[0] || !pszBase[0])
                continue;
            SModLevelDef &Lvl = pOut->aLevels[pOut->lLevelCount++];
            SDL_zero(Lvl);
            SDL_strlcpy(Lvl.szId, pszLvlId, sizeof(Lvl.szId));
            SDL_strlcpy(Lvl.szTitle, pszTitle, sizeof(Lvl.szTitle));
            SDL_strlcpy(Lvl.szBaseScene, pszBase, sizeof(Lvl.szBaseScene));
            SDL_strlcpy(Lvl.szBriefing, ModJsonString(pItem, "briefing", ""), sizeof(Lvl.szBriefing));
            SDL_strlcpy(Lvl.szModId, pOut->szId, sizeof(Lvl.szModId));
            SDL_strlcpy(Lvl.szMission, ModJsonString(pItem, "mission", ""), sizeof(Lvl.szMission));
            // "scene_code": the level's own row of scene names; "mission_slot"
            // ("M01") the campaign slot it plays in, which a scene code hides.
            const char *pszCode = ModJsonString(pItem, "scene_code", "");
            if (SDL_strlen(pszCode) < sizeof(Lvl.szSceneCode))
                SDL_strlcpy(Lvl.szSceneCode, pszCode, sizeof(Lvl.szSceneCode));
            const char *pszSlot = ModJsonString(pItem, "mission_slot", "");
            Lvl.lMissionIndex = MissionIndexFromScene(pszSlot[0] ? pszSlot : pszBase);
        }
    }
    ModJsonFree(pRoot);
    return true;
}

static void LoadModSettings(SModInfo *pMod)
{
    if (!pMod || (pMod->lSettingCount == 0 && pMod->lBindingCount == 0))
        return;
    const SModJson *pMods = SettingsModsJson();
    const SModJson *pConfigs = pMods ? ModJsonGet(pMods, "configs") : 0;
    const SModJson *pRoot = pConfigs ? ModJsonGet(pConfigs, pMod->szId) : 0;
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT)
        return;
    for (int32 i = 0; i < pMod->lSettingCount; i++) {
        SModSettingDef &Def = pMod->aSettings[i];
        const SModJson *pVal = ModJsonGet(pRoot, Def.szKey);
        if (!pVal)
            continue;
        if (Def.eType == MOD_SETTING_BOOL && pVal->eType == MOD_JSON_BOOL) {
            Def.bValueBool = pVal->bValue;
        } else if ((Def.eType == MOD_SETTING_INT || Def.eType == MOD_SETTING_FLOAT) && pVal->eType == MOD_JSON_NUMBER) {
            if (pVal->fValue == pVal->fValue)
                Def.dValueNum = SDL_clamp(pVal->fValue, Def.dMin, Def.dMax);
        } else if (Def.eType == MOD_SETTING_CHOICE && pVal->eType == MOD_JSON_STRING && pVal->pszValue) {
            for (int32 c = 0; c < Def.lChoiceCount; c++) {
                if (SDL_strcasecmp(Def.aszChoices[c], pVal->pszValue) == 0) {
                    Def.lValueChoice = c;
                    break;
                }
            }
        } else if (Def.eType == MOD_SETTING_STRING && pVal->eType == MOD_JSON_STRING && pVal->pszValue) {
            CopySettingString(Def.szValueStr, sizeof(Def.szValueStr), pVal->pszValue, Def.lMaxLength);
        }
    }
    // The player's keys for the mod's bindings: "_bindings": { id: { key, key2, pad } }.
    const SModJson *pBindings = ModJsonGet(pRoot, "_bindings");
    for (int32 i = 0; pBindings && pBindings->eType == MOD_JSON_OBJECT && i < pMod->lBindingCount; i++) {
        SModBindingDef &Def = pMod->aBindings[i];
        const SModJson *pBinding = ModJsonGet(pBindings, Def.szId);
        if (!pBinding || pBinding->eType != MOD_JSON_OBJECT)
            continue;
        const char *pszKey = ModJsonString(pBinding, "key", 0);
        if (pszKey)
            Def.aKeys[0] = ParseKeyName(pszKey);
        const char *pszKey2 = ModJsonString(pBinding, "key2", 0);
        if (pszKey2)
            Def.aKeys[1] = ParseKeyName(pszKey2);
        const char *pszPad = ModJsonString(pBinding, "pad", 0);
        if (pszPad)
            Def.lPad = SettingsParseGamepadBind(pszPad, GAMEPAD_BIND_NONE);
    }
}

static SModJson *BuildSingleModConfigJson(const SModInfo *pMod)
{
    SModJson *pRoot = ModJsonNewObject();
    if (!pRoot)
        return 0;
    for (int32 i = 0; i < pMod->lSettingCount; i++) {
        const SModSettingDef &Def = pMod->aSettings[i];
        if (Def.eType == MOD_SETTING_BOOL)
            ModJsonObjectSet(pRoot, Def.szKey, ModJsonNewBool(Def.bValueBool));
        else if (Def.eType == MOD_SETTING_INT || Def.eType == MOD_SETTING_FLOAT)
            ModJsonObjectSet(pRoot, Def.szKey, ModJsonNewNumber(Def.dValueNum));
        else if (const char *pszChoice = ModManagerSettingChoiceText(&Def))
            ModJsonObjectSet(pRoot, Def.szKey, ModJsonNewString(pszChoice));
        else if (Def.eType == MOD_SETTING_STRING)
            ModJsonObjectSet(pRoot, Def.szKey, ModJsonNewString(Def.szValueStr));
    }
    if (pMod->lBindingCount > 0) {
        SModJson *pBindings = ModJsonNewObject();
        for (int32 i = 0; i < pMod->lBindingCount; i++) {
            const SModBindingDef &Def = pMod->aBindings[i];
            SModJson *pBinding = ModJsonNewObject();
            ModJsonObjectSet(pBinding, "key", ModJsonNewString(Def.aKeys[0] != SDL_SCANCODE_UNKNOWN ? SDL_GetScancodeName(Def.aKeys[0]) : "none"));
            ModJsonObjectSet(pBinding, "key2", ModJsonNewString(Def.aKeys[1] != SDL_SCANCODE_UNKNOWN ? SDL_GetScancodeName(Def.aKeys[1]) : "none"));
            ModJsonObjectSet(pBinding, "pad", ModJsonNewString(SettingsGamepadBindName(Def.lPad)));
            ModJsonObjectSet(pBindings, Def.szId, pBinding);
        }
        ModJsonObjectSet(pRoot, "_bindings", pBindings);
    }
    return pRoot;
}

static SModJson *BuildModsJson()
{
    const SModJson *pPrev = SettingsModsJson();
    SModJson *pRoot = ModJsonNewObject();
    if (!pRoot)
        return 0;
    if (s_Mods.bSafeMode && pPrev && pPrev->eType == MOD_JSON_OBJECT) {
        // In safe mode, user mods were not scanned; preserve their saved order/enabled/gamemode.
        ModJsonObjectSet(pRoot, "active_gamemode", ModJsonNewString(ModJsonString(pPrev, "active_gamemode", "")));
        const SModJson *pPrevOrder = ModJsonGet(pPrev, "order");
        const SModJson *pPrevEnabled = ModJsonGet(pPrev, "enabled");
        ModJsonObjectSet(pRoot, "order", pPrevOrder ? ModJsonClone(pPrevOrder) : ModJsonNewArray());
        ModJsonObjectSet(pRoot, "enabled", pPrevEnabled ? ModJsonClone(pPrevEnabled) : ModJsonNewArray());
    } else {
        ModJsonObjectSet(pRoot, "active_gamemode", ModJsonNewString(s_Mods.szActiveGamemode));
        SModJson *pOrder = ModJsonNewArray();
        SModJson *pEnabled = ModJsonNewArray();
        for (int32 i = 0; i < s_Mods.lModCount; i++) {
            if (s_Mods.aMods[i].bError || s_Mods.aMods[i].bBuiltin)
                continue;
            ModJsonArrayPush(pOrder, ModJsonNewString(s_Mods.aMods[i].szId));
            if (s_Mods.aMods[i].bEnabled)
                ModJsonArrayPush(pEnabled, ModJsonNewString(s_Mods.aMods[i].szId));
        }
        ModJsonObjectSet(pRoot, "order", pOrder);
        ModJsonObjectSet(pRoot, "enabled", pEnabled);
    }
    const SModJson *pPrevConfigs = pPrev ? ModJsonGet(pPrev, "configs") : 0;
    SModJson *pConfigs = (pPrevConfigs && pPrevConfigs->eType == MOD_JSON_OBJECT) ? ModJsonClone(pPrevConfigs) : ModJsonNewObject();
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        const SModInfo &Mod = s_Mods.aMods[i];
        if (Mod.bError || (Mod.lSettingCount == 0 && Mod.lBindingCount == 0) || !ModIdIsValid(Mod.szId))
            continue;
        SModJson *pModObj = BuildSingleModConfigJson(&Mod);
        if (pModObj)
            ModJsonObjectSet(pConfigs, Mod.szId, pModObj);
    }
    ModJsonObjectSet(pRoot, "configs", pConfigs);
    return pRoot;
}

static void SaveModSettings(const SModInfo *pMod)
{
    if (!pMod || !s_Mods.bInitialized || (pMod->lSettingCount == 0 && pMod->lBindingCount == 0))
        return;
    SettingsSave();
}

static bool HasPackagePath(const char *pszPath)
{
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (SDL_strcmp(s_Mods.aMods[i].szPath, pszPath) == 0)
            return true;
    }
    return false;
}

// Lists a package that cannot be used, with the reason, so its card says why.
static void AddErrorEntry(SModInfo &Info, const char *pszPath, const char *pszReason)
{
    if (s_Mods.lModCount >= MOD_MAX_COUNT)
        return;
    Info.bError = true;
    Info.bEnabled = false;
    Info.pPackage = 0;
    Info.lSettingCount = 0;
    Info.lLevelCount = 0;
    Info.bHasGamemode = false;
    SDL_strlcpy(Info.szPath, pszPath, sizeof(Info.szPath));
    if (!Info.szName[0])
        SDL_strlcpy(Info.szName, PortHostBaseName(pszPath), sizeof(Info.szName));
    SDL_snprintf(Info.szNotice, sizeof(Info.szNotice), "Not loaded: %s", pszReason);
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mods: %s: %s", pszPath, pszReason);
    s_Mods.aMods[s_Mods.lModCount++] = Info;
}

static void TryLoadCandidate(const char *pszPath, bool bArchiveName)
{
    if (s_Mods.lModCount >= MOD_MAX_COUNT || HasPackagePath(pszPath))
        return;
    SModInfo Info;
    SDL_zero(Info);
    SModPackage *pPackage = ModPackageOpen(pszPath);
    if (!pPackage) {
        if (bArchiveName)
            AddErrorEntry(Info, pszPath, "not a readable zip archive");
        return;
    }
    char szError[128] = "";
    if (!ParseManifest(pPackage, &Info, szError, sizeof(szError))) {
        const bool bHasManifest = ModPackageHasFile(pPackage, "mod.json");
        ModPackageClose(pPackage);
        // A folder without mod.json is not a mod; anything else that looks
        // like one is listed with the reason.
        if (bHasManifest || bArchiveName)
            AddErrorEntry(Info, pszPath, szError);
        return;
    }
    if (FindModIndex(Info.szId) >= 0) {
        ModPackageClose(pPackage);
        // The player's own copy of a bundled mod wins, without a warning.
        if (s_Mods.bScanningBundled)
            return;
        char szReason[128];
        SDL_snprintf(szReason, sizeof(szReason), "another package already uses the id %s", Info.szId);
        AddErrorEntry(Info, pszPath, szReason);
        return;
    }
    Info.pPackage = pPackage;
    Info.bBuiltin = s_Mods.bScanningBuiltin;
    Info.bBundled = s_Mods.bScanningBundled;
    LoadModSettings(&Info);
    s_Mods.aMods[s_Mods.lModCount++] = Info;
}

struct SModScanList {
    char *apszNames[MOD_SCAN_MAX_ENTRIES];
    int32 lCount;
};

static SDL_EnumerationResult SDLCALL CollectDirectoryEntry(void *pUser, const char *, const char *pszName)
{
    SModScanList *pList = static_cast<SModScanList *>(pUser);
    if (!pszName || pszName[0] == '.')
        return SDL_ENUM_CONTINUE;
    if (pList->lCount >= MOD_SCAN_MAX_ENTRIES)
        return SDL_ENUM_SUCCESS;
    char *pszCopy = SDL_strdup(pszName);
    if (pszCopy)
        pList->apszNames[pList->lCount++] = pszCopy;
    return SDL_ENUM_CONTINUE;
}

static int SDLCALL CompareNames(const void *pA, const void *pB)
{
    const char *pszA = *static_cast<char *const *>(pA);
    const char *pszB = *static_cast<char *const *>(pB);
    const int lFolded = SDL_strcasecmp(pszA, pszB);
    return lFolded ? lFolded : SDL_strcmp(pszA, pszB);
}

// Whether pszName is one of the folders a release lists in its shipped.txt
// (one name a line) in builtin_mods or bundled_mods. A release unpacked over
// an older one leaves the folders it dropped or moved, which would load in
// place of what it ships: v0.1.5's builtin_mods/randomiser, the old gamemode,
// took the id of v0.1.6's bundled_mods/randomiser. Without a list (a
// development build reads the source tree) every folder is shipped.
static bool IsShippedFolder(const char *pszList, const char *pszName)
{
    if (!pszList)
        return true;
    const size_t lName = SDL_strlen(pszName);
    for (const char *pszLine = pszList; *pszLine;) {
        const char *pszEnd = pszLine;
        while (*pszEnd && *pszEnd != '\n' && *pszEnd != '\r')
            pszEnd++;
        if (static_cast<size_t>(pszEnd - pszLine) == lName && SDL_strncasecmp(pszLine, pszName, lName) == 0)
            return true;
        pszLine = pszEnd;
        while (*pszLine == '\n' || *pszLine == '\r')
            pszLine++;
    }
    return false;
}

// Loads the folder's mods in name order, so which of two packages with the
// same id loads does not depend on the file system's listing order. With
// bShipped (builtin_mods, bundled_mods), only the folders its shipped.txt
// lists.
static void ScanModsDirectory(const char *pszDir, bool bShipped = false)
{
    if (!pszDir || !pszDir[0])
        return;
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszDir, &Info) || Info.type != SDL_PATHTYPE_DIRECTORY)
        return;
    SModScanList *pList = static_cast<SModScanList *>(SDL_calloc(1, sizeof(SModScanList)));
    if (!pList)
        return;
    SDL_EnumerateDirectory(pszDir, CollectDirectoryEntry, pList);
    SDL_qsort(pList->apszNames, static_cast<size_t>(pList->lCount), sizeof(pList->apszNames[0]), CompareNames);
    const size_t lDir = SDL_strlen(pszDir);
    const bool bSlash = lDir > 0 && (pszDir[lDir - 1] == '/' || pszDir[lDir - 1] == '\\');
    char *pszShipped = 0;
    if (bShipped) {
        char szList[USER_FILE_MAX_PATH];
        SDL_snprintf(szList, sizeof(szList), bSlash ? "%sshipped.txt" : "%s/shipped.txt", pszDir);
        pszShipped = static_cast<char *>(SDL_LoadFile(szList, 0));
    }
    for (int32 i = 0; i < pList->lCount; i++) {
        const char *pszName = pList->apszNames[i];
        char szFull[USER_FILE_MAX_PATH];
        const int lWritten = SDL_snprintf(szFull, sizeof(szFull), bSlash ? "%s%s" : "%s/%s", pszDir, pszName);
        SDL_PathInfo Entry;
        if (lWritten > 0 && static_cast<size_t>(lWritten) < sizeof(szFull) && SDL_GetPathInfo(szFull, &Entry)) {
            if (Entry.type == SDL_PATHTYPE_DIRECTORY && !IsShippedFolder(pszShipped, pszName))
                SDL_Log("mods: %s is not in this version's shipped.txt (left by an older one?), not loaded", szFull);
            else if (Entry.type == SDL_PATHTYPE_DIRECTORY)
                TryLoadCandidate(szFull, false);
            else if (Entry.type == SDL_PATHTYPE_FILE &&
                (PortEndsWithNoCase(pszName, ".zip") || PortEndsWithNoCase(pszName, ".obmod")))
                TryLoadCandidate(szFull, true);
        }
        SDL_free(pList->apszNames[i]);
    }
    SDL_free(pszShipped);
    SDL_free(pList);
}

static void LockVfs()
{
    if (s_Mods.pVfsLock)
        SDL_LockMutex(s_Mods.pVfsLock);
}

static void UnlockVfs()
{
    if (s_Mods.pVfsLock)
        SDL_UnlockMutex(s_Mods.pVfsLock);
}

// Drops what the VFS remembers about the active set: the unpacked file and
// the prefix answers.
static void InvalidateVfsCache()
{
    LockVfs();
    SDL_free(s_Mods.Cache.pData);
    SDL_zero(s_Mods.Cache);
    s_Mods.lPrefixCount = 0;
    UnlockVfs();
}

static bool IsToggle(const SModInfo &Mod, const char *pszKey)
{
    for (int32 t = 0; t < Mod.lToggleCount; t++) {
        if (SDL_strcasecmp(pszKey, Mod.aszToggles[t]) == 0)
            return true;
    }
    return false;
}

// Whether a mod is a candidate before dependencies and conflicts are looked at.
// A built-in mod runs while one of its toggle settings is on (bool true, or
// choice index > 0 such as HUD style != Original; always, without a toggle).
static bool BuiltinToggledOn(const SModInfo &Mod)
{
    bool bAnyToggle = false;
    for (int32 s = 0; s < Mod.lSettingCount; s++) {
        if (!IsToggle(Mod, Mod.aSettings[s].szKey))
            continue;
        const SModSettingDef &Def = Mod.aSettings[s];
        if (Def.eType == MOD_SETTING_BOOL) {
            if (Def.bValueBool)
                return true;
        } else if (Def.eType == MOD_SETTING_CHOICE) {
            if (Def.lValueChoice > 0)
                return true;
        } else {
            return true;
        }
        bAnyToggle = true;
    }
    return !bAnyToggle;
}

// Whether a gamemode mod can run: a built-in one toggled on, or an enabled
// installed one.
static bool GamemodeUsable(const SModInfo &Mod)
{
    if (Mod.bError || !Mod.bHasGamemode)
        return false;
    if (Mod.bBuiltin)
        return BuiltinToggledOn(Mod);
    return !s_Mods.bSafeMode && Mod.bEnabled;
}

// A gamemode Quick Play offers: a main-menu one has its own entry instead.
static bool GamemodeAvailable(const SModInfo &Mod)
{
    return GamemodeUsable(Mod) && !Mod.bMenuGamemode;
}

static bool IsSelected(const SModInfo &Mod)
{
    if (Mod.bError)
        return false;
    // A main-menu gamemode runs only for a game started from its entry.
    if (Mod.bHasGamemode && Mod.bMenuGamemode)
        return !s_Mods.bSafeMode && GamemodeUsable(Mod) && SDL_strcasecmp(Mod.szGamemodeId, s_Mods.szLaunchGamemode) == 0;
    if (Mod.bHasGamemode && s_Mods.szLaunchGamemode[0])
        return false;
    if (Mod.bBuiltin) {
        if (!BuiltinToggledOn(Mod))
            return false;
        // Built-in gamemode mods only run while
        // selected as the active mutually exclusive gamemode.
        if (Mod.bHasGamemode)
            return !s_Mods.bSafeMode && SDL_strcasecmp(Mod.szGamemodeId, s_Mods.szActiveGamemode) == 0;
        return true;
    }
    if (s_Mods.bSafeMode || !Mod.bEnabled)
        return false;
    // Gamemode mods only run when selected as the active mutually exclusive gamemode.
    if (Mod.bHasGamemode)
        return SDL_strcasecmp(Mod.szGamemodeId, s_Mods.szActiveGamemode) == 0;
    return true;
}

static void UpdateSaveFolder()
{
    s_Mods.szSaveFolder[0] = 0;
    const SModInfo *pMode = ModManagerActiveGamemodeMod();
    if (pMode && pMode->bActive && pMode->bSeparateSave && ModIdIsValid(pMode->szGamemodeId))
        SDL_snprintf(s_Mods.szSaveFolder, sizeof(s_Mods.szSaveFolder), "mod_saves/%s/", pMode->szGamemodeId);
}

// Decides which mods are active and in what order: a mod whose dependency is
// missing or inactive, or that names an enabled mod as a conflict, stays off
// with the reason on its card, and the rest are ordered dependencies first,
// otherwise keeping the user's order. Mods in a dependency cycle stay off.
static void RecomputeActivation()
{
    bool abActive[MOD_MAX_COUNT];
    bool abSelected[MOD_MAX_COUNT];
    const int32 lCount = s_Mods.lModCount;
    for (int32 i = 0; i < lCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        SDL_strlcpy(Mod.szWarning, Mod.szNotice, sizeof(Mod.szWarning));
        abSelected[i] = IsSelected(Mod);
        abActive[i] = abSelected[i];
    }
    for (int32 i = 0; i < lCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        for (int32 c = 0; abActive[i] && c < Mod.lConflictCount; c++) {
            const int32 j = FindModIndex(Mod.aszConflicts[c]);
            if (j >= 0 && j != i && abSelected[j]) {
                abActive[i] = false;
                SDL_snprintf(Mod.szWarning, sizeof(Mod.szWarning), "Not loaded: conflicts with %s", s_Mods.aMods[j].szName);
            }
        }
    }
    // Turning one mod off can strand mods that depend on it.
    for (bool bChanged = true; bChanged;) {
        bChanged = false;
        for (int32 i = 0; i < lCount; i++) {
            SModInfo &Mod = s_Mods.aMods[i];
            for (int32 d = 0; abActive[i] && d < Mod.lDependencyCount; d++) {
                const int32 j = FindModIndex(Mod.aszDependencies[d]);
                const char *pszReason = 0;
                if (j < 0)
                    pszReason = "Not loaded: missing dependency %s";
                else if (!s_Mods.aMods[j].bEnabled && !s_Mods.aMods[j].bBuiltin)
                    pszReason = "Not loaded: dependency %s is disabled";
                else if (!abActive[j])
                    pszReason = "Not loaded: dependency %s is not active";
                if (pszReason) {
                    abActive[i] = false;
                    bChanged = true;
                    SDL_snprintf(Mod.szWarning, sizeof(Mod.szWarning), pszReason, Mod.aszDependencies[d]);
                }
            }
        }
    }
    // Stable topological order: repeatedly take the first mod in the user's
    // order whose dependencies are all placed.
    bool abPlaced[MOD_MAX_COUNT];
    SDL_zeroa(abPlaced);
    s_Mods.lActiveOrderCount = 0;
    for (;;) {
        int32 lNext = -1;
        for (int32 i = 0; i < lCount && lNext < 0; i++) {
            if (!abActive[i] || abPlaced[i])
                continue;
            bool bReady = true;
            const SModInfo &Mod = s_Mods.aMods[i];
            for (int32 d = 0; d < Mod.lDependencyCount && bReady; d++) {
                const int32 j = FindModIndex(Mod.aszDependencies[d]);
                bReady = j >= 0 && abPlaced[j];
            }
            if (bReady)
                lNext = i;
        }
        if (lNext < 0)
            break;
        abPlaced[lNext] = true;
        s_Mods.alActiveOrder[s_Mods.lActiveOrderCount++] = lNext;
    }
    for (int32 i = 0; i < lCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        if (abActive[i] && !abPlaced[i]) {
            abActive[i] = false;
            SDL_strlcpy(Mod.szWarning, "Not loaded: circular dependency", sizeof(Mod.szWarning));
        }
        Mod.bActive = abActive[i];
    }
    UpdateSaveFolder();
    InvalidateVfsCache();
}

static void ValidateActiveGamemode()
{
    if (!s_Mods.szActiveGamemode[0])
        return;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        const SModInfo &Mod = s_Mods.aMods[i];
        if (GamemodeAvailable(Mod) && SDL_strcasecmp(Mod.szGamemodeId, s_Mods.szActiveGamemode) == 0)
            return;
    }
    s_Mods.szActiveGamemode[0] = 0;
}

static bool SameDirectoryPath(const char *pszA, const char *pszB)
{
    if (!pszA || !pszB)
        return false;
    char szA[USER_FILE_MAX_PATH];
    char szB[USER_FILE_MAX_PATH];
    SDL_strlcpy(szA, pszA, sizeof(szA));
    SDL_strlcpy(szB, pszB, sizeof(szB));
    for (char *p = szA; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    for (char *p = szB; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    size_t lA = SDL_strlen(szA);
    size_t lB = SDL_strlen(szB);
    while (lA > 1 && szA[lA - 1] == '/')
        szA[--lA] = 0;
    while (lB > 1 && szB[lB - 1] == '/')
        szB[--lB] = 0;
    return SDL_strcasecmp(szA, szB) == 0;
}

static void LoadConfig()
{
    const SModJson *pRoot = SettingsModsJson();
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT)
        return;
    SDL_strlcpy(s_Mods.szActiveGamemode, ModJsonString(pRoot, "active_gamemode", ""), sizeof(s_Mods.szActiveGamemode));

    // Apply load order first.
    const SModJson *pOrder = ModJsonGet(pRoot, "order");
    if (pOrder && pOrder->eType == MOD_JSON_ARRAY) {
        // The built-in mods keep their places at the front.
        int32 lNextSlot = s_Mods.lBuiltinCount;
        for (uint32 i = 0; i < pOrder->lCount && lNextSlot < s_Mods.lModCount; i++) {
            const SModJson *pItem = pOrder->ppItems[i];
            if (pItem->eType != MOD_JSON_STRING || !pItem->pszValue || !pItem->pszValue[0])
                continue;
            for (int32 j = lNextSlot; j < s_Mods.lModCount; j++) {
                if (!s_Mods.aMods[j].bError && SDL_strcasecmp(s_Mods.aMods[j].szId, pItem->pszValue) == 0) {
                    if (j != lNextSlot) {
                        SModInfo Temp = s_Mods.aMods[j];
                        for (int32 k = j; k > lNextSlot; k--)
                            s_Mods.aMods[k] = s_Mods.aMods[k - 1];
                        s_Mods.aMods[lNextSlot] = Temp;
                    }
                    lNextSlot++;
                    break;
                }
            }
        }
    }

    // Apply enabled flags.
    const SModJson *pEnabled = ModJsonGet(pRoot, "enabled");
    if (pEnabled && pEnabled->eType == MOD_JSON_ARRAY) {
        for (uint32 i = 0; i < pEnabled->lCount; i++) {
            const SModJson *pItem = pEnabled->ppItems[i];
            if (pItem->eType != MOD_JSON_STRING || !pItem->pszValue)
                continue;
            const int32 j = FindModIndex(pItem->pszValue);
            if (j >= 0 && !s_Mods.aMods[j].bBuiltin)
                s_Mods.aMods[j].bEnabled = true;
        }
    }
}

static void ClearPackages()
{
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        ModPackageClose(s_Mods.aMods[i].pPackage);
        s_Mods.aMods[i].pPackage = 0;
    }
    s_Mods.lModCount = 0;
    s_Mods.lBuiltinCount = 0;
    s_Mods.lActiveOrderCount = 0;
    s_Mods.szSaveFolder[0] = 0;
    InvalidateVfsCache();
}

void ModManagerInit(bool bNoMods)
{
    if (s_Mods.bInitialized)
        return;
    SDL_zero(s_Mods);
    s_Mods.bInitialized = true;
    s_Mods.pVfsLock = SDL_CreateMutex();
    SettingsSetModsProvider(BuildModsJson);
    const char *pszNoMods = SDL_getenv("OPENBLOOD_NO_MODS");
    s_Mods.bSafeMode = bNoMods || (pszNoMods && pszNoMods[0] && SDL_strcmp(pszNoMods, "0") != 0);
    ModManagerRefresh();
}

void ModManagerRefresh()
{
    ClearPackages();
    // The built-in mods are part of the port: always first, also in safe mode.
    s_Mods.bScanningBuiltin = true;
    ScanModsDirectory(ModManagerBuiltinFolder(), true);
    s_Mods.bScanningBuiltin = false;
    s_Mods.lBuiltinCount = s_Mods.lModCount;
    if (s_Mods.bSafeMode) {
        // Safe mode is the way out of a mod that breaks the game, so nothing
        // of any installed mod is opened or parsed.
        SDL_Log("mods: safe mode, mods folders not scanned");
        RecomputeActivation();
        return;
    }
    // 1. Optional CLI/env override directory.
    if (s_ModCli.szModsDir[0])
        ScanModsDirectory(s_ModCli.szModsDir);
    const char *pszEnvDir = SDL_getenv("OPENBLOOD_MODS_DIR");
    if (pszEnvDir && pszEnvDir[0] && !SameDirectoryPath(pszEnvDir, s_ModCli.szModsDir))
        ScanModsDirectory(pszEnvDir);
    // 2. Primary user mods folder (<root>/mods).
    char szUserMods[USER_FILE_MAX_PATH];
    ModManagerModsFolder(szUserMods, sizeof(szUserMods));
    ScanModsDirectory(szUserMods);
    // 3. A mods folder next to the executable (if different from <root>/mods).
    const char *pszBase = SDL_GetBasePath();
    if (pszBase) {
        char szLocalMods[USER_FILE_MAX_PATH];
        SDL_snprintf(szLocalMods, sizeof(szLocalMods), "%smods", pszBase);
        if (!SameDirectoryPath(szLocalMods, szUserMods))
            ScanModsDirectory(szLocalMods);
    }
    // 4. The mods shipped with the port, last so an installed copy wins.
    s_Mods.bScanningBundled = true;
    ScanModsDirectory(ModManagerBundledFolder(), true);
    s_Mods.bScanningBundled = false;

    LoadConfig();
    // Env overrides (OPENBLOOD_ONLY_MODS, OPENBLOOD_ENABLE_MOD, OPENBLOOD_GAMEMODE, OPENBLOOD_CUSTOM_LEVEL).
    const char *pszOnly = SDL_getenv("OPENBLOOD_ONLY_MODS");
    if (s_ModCli.bOnlyMods || (pszOnly && pszOnly[0] && SDL_strcmp(pszOnly, "0") != 0)) {
        for (int32 i = s_Mods.lBuiltinCount; i < s_Mods.lModCount; i++)
            s_Mods.aMods[i].bEnabled = false;
    }
    const char *pszEnable = SDL_getenv("OPENBLOOD_ENABLE_MOD");
    if (pszEnable && pszEnable[0]) {
        char szList[512];
        SDL_strlcpy(szList, pszEnable, sizeof(szList));
        char *pTok = szList;
        while (pTok && *pTok) {
            char *pComma = SDL_strchr(pTok, ',');
            if (pComma)
                *pComma = 0;
            while (*pTok == ' ')
                pTok++;
            const int32 j = FindModIndex(pTok);
            if (j >= 0 && !s_Mods.aMods[j].bBuiltin)
                s_Mods.aMods[j].bEnabled = true;
            pTok = pComma ? (pComma + 1) : 0;
        }
    }
    for (int32 i = 0; i < s_ModCli.lEnableCount; i++) {
        const int32 j = FindModIndex(s_ModCli.aszEnable[i]);
        if (j >= 0 && !s_Mods.aMods[j].bBuiltin)
            s_Mods.aMods[j].bEnabled = true;
    }
    for (int32 i = 0; i < s_ModCli.lDisableCount; i++) {
        const int32 j = FindModIndex(s_ModCli.aszDisable[i]);
        if (j >= 0 && !s_Mods.aMods[j].bBuiltin)
            s_Mods.aMods[j].bEnabled = false;
    }
    const char *pszMode = s_ModCli.szGamemode[0] ? s_ModCli.szGamemode : SDL_getenv("OPENBLOOD_GAMEMODE");
    if (pszMode && pszMode[0]) {
        if (SDL_strcasecmp(pszMode, "campaign") == 0 || SDL_strcasecmp(pszMode, "none") == 0) {
            s_Mods.szActiveGamemode[0] = 0;
        } else {
            SDL_strlcpy(s_Mods.szActiveGamemode, pszMode, sizeof(s_Mods.szActiveGamemode));
            for (int32 i = 0; i < s_Mods.lModCount; i++) {
                if (s_Mods.aMods[i].bHasGamemode && SDL_strcasecmp(s_Mods.aMods[i].szGamemodeId, pszMode) == 0) {
                    // A main-menu gamemode runs as if started from its entry.
                    if (s_Mods.aMods[i].bMenuGamemode) {
                        SDL_strlcpy(s_Mods.szLaunchGamemode, pszMode, sizeof(s_Mods.szLaunchGamemode));
                        s_Mods.szActiveGamemode[0] = 0;
                    }
                    if (!s_Mods.aMods[i].bBuiltin)
                        s_Mods.aMods[i].bEnabled = true;
                }
            }
        }
    }
    const char *pszCustomLvl = SDL_getenv("OPENBLOOD_CUSTOM_LEVEL");
    if (pszCustomLvl && pszCustomLvl[0])
        SDL_strlcpy(s_Mods.szActiveCustomLevel, pszCustomLvl, sizeof(s_Mods.szActiveCustomLevel));
    ValidateActiveGamemode();
    RecomputeActivation();
    SDL_Log("mods: discovered %d mod(s), %d active, and %d built-in from %s", ModManagerUserCount(),
        ModManagerUserActiveCount(), s_Mods.lBuiltinCount, ModManagerBuiltinFolder()[0] ? ModManagerBuiltinFolder() : "nowhere");
}

void ModManagerSave()
{
    if (!s_Mods.bInitialized || s_Mods.bSafeMode)
        return;
    SettingsSave();
}

void ModManagerShutdown()
{
    if (!s_Mods.bInitialized)
        return;
    SettingsSetModsProvider(0);
    ClearPackages();
    if (s_Mods.pVfsLock)
        SDL_DestroyMutex(s_Mods.pVfsLock);
    s_Mods.pVfsLock = 0;
    s_Mods.bInitialized = false;
}

bool ModManagerSafeMode()
{
    return s_Mods.bSafeMode;
}

int32 ModManagerCount()
{
    return s_Mods.lModCount;
}

const SModInfo *ModManagerGet(int32 lIndex)
{
    if (lIndex < 0 || lIndex >= s_Mods.lModCount)
        return 0;
    return &s_Mods.aMods[lIndex];
}

// In safe mode no installed mod is scanned, so the active set is the built-in
// mods alone (docs/modding/builtin.md: they run in safe mode too).
bool ModManagerIsModActive(const SModInfo *pMod)
{
    return pMod && pMod->bActive;
}

int32 ModManagerActiveCount()
{
    return s_Mods.lActiveOrderCount;
}

int32 ModManagerUserCount()
{
    return s_Mods.lModCount - s_Mods.lBuiltinCount;
}

int32 ModManagerUserActiveCount()
{
    int32 lCount = 0;
    for (int32 i = s_Mods.lBuiltinCount; i < s_Mods.lModCount; i++)
        lCount += s_Mods.aMods[i].bActive ? 1 : 0;
    return lCount;
}

bool ModManagerContractsEnabled()
{
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (s_Mods.aMods[i].bActive && s_Mods.aMods[i].bContracts)
            return true;
    }
    return false;
}

// A folder of mods shipped with the port (pszName: "builtin_mods" or
// "bundled_mods"), found once into pszFolder: the environment variable, or
// beside the executable in a release (a macOS bundle: in Resources, which
// SDL_GetBasePath names); a development build reads the source tree's.
static const char *ShippedModsFolder(char *pszFolder, size_t lSize, const char *pszName, const char *pszEnvName)
{
    if (pszFolder[0])
        return pszFolder;
    const char *pszEnv = SDL_getenv(pszEnvName);
    if (pszEnv && pszEnv[0]) {
        SDL_strlcpy(pszFolder, pszEnv, lSize);
        return pszFolder;
    }
#if defined(SDL_PLATFORM_ANDROID)
    const char *pszBase = SDL_GetAndroidInternalStoragePath();
#else
    const char *pszBase = SDL_GetBasePath();
#endif
    if (pszBase) {
        char szBeside[USER_FILE_MAX_PATH];
        SDL_snprintf(szBeside, sizeof(szBeside), "%s/%s", pszBase, pszName);
        SDL_PathInfo Info;
        if (SDL_GetPathInfo(szBeside, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY) {
            SDL_strlcpy(pszFolder, szBeside, lSize);
            return pszFolder;
        }
#if defined(OPENBLOOD_DEV_BUILTIN_MODS)
        // Development build under build/port/<target>/: check the source tree relatively
        // without baking any host filesystem path into the binary.
        SDL_snprintf(szBeside, sizeof(szBeside), "%s/../../../port/%s", pszBase, pszName);
        if (SDL_GetPathInfo(szBeside, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY) {
            SDL_strlcpy(pszFolder, szBeside, lSize);
            return pszFolder;
        }
#endif
    }
#if defined(OPENBLOOD_DEV_BUILTIN_MODS)
    {
        char szTree[USER_FILE_MAX_PATH];
        SDL_snprintf(szTree, sizeof(szTree), "port/%s", pszName);
        SDL_PathInfo Info;
        if (SDL_GetPathInfo(szTree, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY) {
            SDL_strlcpy(pszFolder, szTree, lSize);
            return pszFolder;
        }
    }
#endif
    return pszFolder;
}

const char *ModManagerBuiltinFolder()
{
    return ShippedModsFolder(s_Mods.szBuiltinFolder, sizeof(s_Mods.szBuiltinFolder), "builtin_mods", "OPENBLOOD_BUILTIN_MODS_DIR");
}

const char *ModManagerBundledFolder()
{
    return ShippedModsFolder(s_Mods.szBundledFolder, sizeof(s_Mods.szBundledFolder), "bundled_mods", "OPENBLOOD_BUNDLED_MODS_DIR");
}

int32 ModManagerActiveOrderCount()
{
    return ModManagerActiveCount();
}

const SModInfo *ModManagerActiveOrderGet(int32 lIndex)
{
    if (lIndex < 0 || lIndex >= s_Mods.lActiveOrderCount)
        return 0;
    return &s_Mods.aMods[s_Mods.alActiveOrder[lIndex]];
}

bool ModManagerToggle(int32 lIndex)
{
    if (lIndex < 0 || lIndex >= s_Mods.lModCount)
        return false;
    SModInfo &Mod = s_Mods.aMods[lIndex];
    if (Mod.bError || Mod.bBuiltin)
        return false;
    Mod.bEnabled = !Mod.bEnabled;
    if (Mod.bHasGamemode) {
        if (Mod.bEnabled && !s_Mods.szActiveGamemode[0])
            SDL_strlcpy(s_Mods.szActiveGamemode, Mod.szGamemodeId, sizeof(s_Mods.szActiveGamemode));
        else if (!Mod.bEnabled && SDL_strcasecmp(s_Mods.szActiveGamemode, Mod.szGamemodeId) == 0)
            s_Mods.szActiveGamemode[0] = 0;
    }
    ValidateActiveGamemode();
    RecomputeActivation();
    ModManagerSave();
    return Mod.bEnabled;
}

static void SwapMods(int32 lA, int32 lB)
{
    SModInfo Temp = s_Mods.aMods[lA];
    s_Mods.aMods[lA] = s_Mods.aMods[lB];
    s_Mods.aMods[lB] = Temp;
    RecomputeActivation();
    ModManagerSave();
}

// The built-in mods stay in front of the installed ones.
bool ModManagerMoveUp(int32 lIndex)
{
    if (lIndex <= s_Mods.lBuiltinCount || lIndex >= s_Mods.lModCount)
        return false;
    SwapMods(lIndex, lIndex - 1);
    return true;
}

bool ModManagerMoveDown(int32 lIndex)
{
    if (lIndex < s_Mods.lBuiltinCount || lIndex + 1 >= s_Mods.lModCount)
        return false;
    SwapMods(lIndex, lIndex + 1);
    return true;
}

void ModManagerDisableAll()
{
    for (int32 i = s_Mods.lBuiltinCount; i < s_Mods.lModCount; i++)
        s_Mods.aMods[i].bEnabled = false;
    s_Mods.szActiveGamemode[0] = 0;
    RecomputeActivation();
    ModManagerSave();
}

const SModInfo *ModManagerLauncherMode(int32 lIndex)
{
    const SModInfo *pMod = ModManagerGet(lIndex);
    if (s_Mods.bSafeMode || !pMod || !pMod->bMenuGamemode || !pMod->szLauncherEntry[0] || !GamemodeUsable(*pMod))
        return 0;
    return pMod;
}

const SModInfo *ModManagerMenuGamemode()
{
    if (s_Mods.bSafeMode)
        return 0;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (s_Mods.aMods[i].bMenuGamemode && !s_Mods.aMods[i].szLauncherEntry[0] && GamemodeUsable(s_Mods.aMods[i]))
            return &s_Mods.aMods[i];
    }
    return 0;
}

void ModManagerSetLaunchGamemode(const char *pszId)
{
    if (SDL_strcasecmp(s_Mods.szLaunchGamemode, pszId ? pszId : "") == 0)
        return;
    SDL_strlcpy(s_Mods.szLaunchGamemode, pszId ? pszId : "", sizeof(s_Mods.szLaunchGamemode));
    RecomputeActivation();
}

const char *ModManagerLaunchGamemode()
{
    return s_Mods.szLaunchGamemode;
}

int32 ModManagerGamemodeChoiceCount()
{
    int32 lCount = 1; // 0 = CAMPAIGN
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (GamemodeAvailable(s_Mods.aMods[i]))
            lCount++;
    }
    return lCount;
}

static const SModInfo *GamemodeAtChoice(int32 lChoice)
{
    if (lChoice <= 0)
        return 0;
    int32 lIndex = 1;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (GamemodeAvailable(s_Mods.aMods[i])) {
            if (lIndex == lChoice)
                return &s_Mods.aMods[i];
            lIndex++;
        }
    }
    return 0;
}

const char *ModManagerGamemodeChoiceTitle(int32 lChoice)
{
    const SModInfo *pMod = GamemodeAtChoice(lChoice);
    return pMod ? pMod->szGamemodeTitle : "CAMPAIGN";
}

const char *ModManagerGamemodeChoiceId(int32 lChoice)
{
    const SModInfo *pMod = GamemodeAtChoice(lChoice);
    return pMod ? pMod->szGamemodeId : "";
}

int32 ModManagerActiveGamemodeChoice()
{
    if (!s_Mods.szActiveGamemode[0])
        return 0;
    int32 lIndex = 1;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (GamemodeAvailable(s_Mods.aMods[i])) {
            if (SDL_strcasecmp(s_Mods.aMods[i].szGamemodeId, s_Mods.szActiveGamemode) == 0)
                return lIndex;
            lIndex++;
        }
    }
    return 0;
}

void ModManagerSetActiveGamemodeChoice(int32 lChoice)
{
    const char *pszId = ModManagerGamemodeChoiceId(lChoice);
    SDL_strlcpy(s_Mods.szActiveGamemode, pszId, sizeof(s_Mods.szActiveGamemode));
    RecomputeActivation();
    ModManagerSave();
}

// The gamemode this game runs: a main-menu one started from its entry, else
// Quick Play's choice.
static const char *RunningGamemodeId()
{
    return s_Mods.szLaunchGamemode[0] ? s_Mods.szLaunchGamemode : s_Mods.szActiveGamemode;
}

const char *ModManagerActiveGamemodeId()
{
    return s_Mods.bSafeMode ? "" : RunningGamemodeId();
}

const SModInfo *ModManagerActiveGamemodeMod()
{
    const char *pszId = RunningGamemodeId();
    if (s_Mods.bSafeMode || !pszId[0])
        return 0;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (GamemodeUsable(s_Mods.aMods[i]) && SDL_strcasecmp(s_Mods.aMods[i].szGamemodeId, pszId) == 0)
            return &s_Mods.aMods[i];
    }
    return 0;
}

const char *ModManagerSaveFolder()
{
    return s_Mods.bSafeMode ? "" : s_Mods.szSaveFolder;
}

// The active mod that serves pszRelativePath: the last in activation order
// that has it, so a mod overrides the mods it depends on.
static const SModInfo *VfsOwner(const char *pszRelativePath, size_t *plSize)
{
    if (s_Mods.bSafeMode || !pszRelativePath || !pszRelativePath[0])
        return 0;
    for (int32 i = s_Mods.lActiveOrderCount - 1; i >= 0; i--) {
        const SModInfo &Mod = s_Mods.aMods[s_Mods.alActiveOrder[i]];
        if (ModPackageFileSize(Mod.pPackage, pszRelativePath, plSize))
            return &Mod;
    }
    return 0;
}

bool ModVfsExists(const char *pszRelativePath)
{
    size_t lSize = 0;
    return VfsOwner(pszRelativePath, &lSize) != 0;
}

bool ModVfsSize(const char *pszRelativePath, size_t *plSize)
{
    size_t lSize = 0;
    if (!VfsOwner(pszRelativePath, &lSize))
        return false;
    if (plSize)
        *plSize = lSize;
    return true;
}

void *ModVfsReadFile(const char *pszRelativePath, size_t *plSize)
{
    if (s_Mods.bSafeMode || !pszRelativePath || !pszRelativePath[0])
        return 0;
    for (int32 i = s_Mods.lActiveOrderCount - 1; i >= 0; i--) {
        void *pData = ModPackageReadFile(s_Mods.aMods[s_Mods.alActiveOrder[i]].pPackage, pszRelativePath, plSize);
        if (pData)
            return pData;
    }
    return 0;
}

int64 ModVfsReadRange(const char *pszRelativePath, uint64 lOffset, void *pDst, size_t lSize)
{
    if (s_Mods.bSafeMode || !pszRelativePath || !pszRelativePath[0])
        return -1;
    LockVfs();
    SModVfsCache &Cache = s_Mods.Cache;
    if (!Cache.pData || SDL_strcmp(Cache.szPath, pszRelativePath) != 0) {
        SDL_free(Cache.pData);
        SDL_zero(Cache);
        size_t lFileSize = 0;
        void *pData = ModVfsReadFile(pszRelativePath, &lFileSize);
        if (!pData) {
            UnlockVfs();
            return -1;
        }
        Cache.pData = pData;
        Cache.lSize = lFileSize;
        SDL_strlcpy(Cache.szPath, pszRelativePath, sizeof(Cache.szPath));
    }
    size_t lCopy = 0;
    if (lOffset < Cache.lSize) {
        const size_t lAvail = Cache.lSize - static_cast<size_t>(lOffset);
        lCopy = lSize < lAvail ? lSize : lAvail;
        if (lCopy && pDst)
            SDL_memcpy(pDst, static_cast<const uint8 *>(Cache.pData) + lOffset, lCopy);
    }
    UnlockVfs();
    return static_cast<int64>(lCopy);
}

bool ModVfsHasPrefix(const char *pszPrefix)
{
    if (s_Mods.bSafeMode || !pszPrefix || !pszPrefix[0] || s_Mods.lActiveOrderCount == 0)
        return false;
    LockVfs();
    for (int32 i = 0; i < s_Mods.lPrefixCount; i++) {
        if (SDL_strcmp(s_Mods.aPrefixes[i].szPrefix, pszPrefix) == 0) {
            const bool bHas = s_Mods.aPrefixes[i].bHas;
            UnlockVfs();
            return bHas;
        }
    }
    bool bHas = false;
    for (int32 i = 0; i < s_Mods.lActiveOrderCount && !bHas; i++)
        bHas = ModPackageHasPrefix(s_Mods.aMods[s_Mods.alActiveOrder[i]].pPackage, pszPrefix);
    if (s_Mods.lPrefixCount < MOD_VFS_PREFIX_CACHE && SDL_strlen(pszPrefix) < sizeof(s_Mods.aPrefixes[0].szPrefix)) {
        SModVfsPrefix &Entry = s_Mods.aPrefixes[s_Mods.lPrefixCount++];
        SDL_strlcpy(Entry.szPrefix, pszPrefix, sizeof(Entry.szPrefix));
        Entry.bHas = bHas;
    }
    UnlockVfs();
    return bHas;
}

int32 ModManagerSettingCount(int32 lModIndex)
{
    if (lModIndex < 0 || lModIndex >= s_Mods.lModCount)
        return 0;
    return s_Mods.aMods[lModIndex].lSettingCount;
}

const SModSettingDef *ModManagerSettingGet(int32 lModIndex, int32 lSettingIndex)
{
    if (lModIndex < 0 || lModIndex >= s_Mods.lModCount)
        return 0;
    const SModInfo &Mod = s_Mods.aMods[lModIndex];
    if (lSettingIndex < 0 || lSettingIndex >= Mod.lSettingCount)
        return 0;
    return &Mod.aSettings[lSettingIndex];
}

static SModSettingDef *SettingAt(int32 lModIndex, int32 lSettingIndex, SModInfo **ppMod)
{
    if (lModIndex < 0 || lModIndex >= s_Mods.lModCount)
        return 0;
    SModInfo &Mod = s_Mods.aMods[lModIndex];
    if (lSettingIndex < 0 || lSettingIndex >= Mod.lSettingCount)
        return 0;
    *ppMod = &Mod;
    return &Mod.aSettings[lSettingIndex];
}

bool ModManagerSettingSetBool(int32 lModIndex, int32 lSettingIndex, bool bValue)
{
    SModInfo *pMod = 0;
    SModSettingDef *pDef = SettingAt(lModIndex, lSettingIndex, &pMod);
    if (!pDef)
        return false;
    pDef->bValueBool = bValue;
    SaveModSettings(pMod);
    // A built-in mod's toggle turns the mod on or off (from the next start for
    // its scripts).
    if (pMod->bBuiltin && IsToggle(*pMod, pDef->szKey))
        RecomputeActivation();
    return true;
}

bool ModManagerSettingSetNumber(int32 lModIndex, int32 lSettingIndex, double dValue)
{
    SModInfo *pMod = 0;
    SModSettingDef *pDef = SettingAt(lModIndex, lSettingIndex, &pMod);
    if (!pDef || !(dValue == dValue))
        return false;
    pDef->dValueNum = SDL_clamp(dValue, pDef->dMin, pDef->dMax);
    SaveModSettings(pMod);
    return true;
}

// A built-in mod's action setting carries a "preset": the values it gives
// built-in mods' settings ({ mod id: { key: value } }). Pressing it applies
// them once; the player can change any of them after. Read from mod.json
// again, as it happens only on a player's press.
static bool ApplyActionPreset(const SModInfo *pMod, const SModSettingDef *pDef)
{
    if (!pMod->bBuiltin)
        return false;
    SModPackage *pPackage = ModPackageOpen(pMod->szPath);
    if (!pPackage)
        return false;
    size_t lSize = 0;
    void *pData = ModPackageReadFile(pPackage, "mod.json", &lSize);
    ModPackageClose(pPackage);
    if (!pData)
        return false;
    SModJson *pRoot = ModJsonParse(static_cast<const char *>(pData), lSize);
    SDL_free(pData);
    const SModJson *pSettings = ModJsonGet(pRoot, "settings");
    const SModJson *pPreset = 0;
    for (uint32 i = 0; pSettings && pSettings->eType == MOD_JSON_ARRAY && i < pSettings->lCount && !pPreset; i++) {
        const SModJson *pItem = pSettings->ppItems[i];
        if (pItem->eType == MOD_JSON_OBJECT && SDL_strcasecmp(ModJsonString(pItem, "key", ""), pDef->szKey) == 0)
            pPreset = ModJsonGet(pItem, "preset");
    }
    const bool bApplied = pPreset && pPreset->eType == MOD_JSON_OBJECT;
    for (uint32 m = 0; bApplied && m < pPreset->lCount; m++) {
        const char *pszModId = pPreset->pMembers[m].pszKey;
        const SModJson *pValues = pPreset->pMembers[m].pValue;
        const int32 lTarget = FindModIndex(pszModId);
        if (lTarget < 0 || !s_Mods.aMods[lTarget].bBuiltin || pValues->eType != MOD_JSON_OBJECT)
            continue;
        for (uint32 v = 0; v < pValues->lCount; v++) {
            const char *pszKey = pValues->pMembers[v].pszKey;
            const SModJson *pValue = pValues->pMembers[v].pValue;
            if (pValue->eType == MOD_JSON_BOOL)
                ModManagerSetSettingByKey(pszModId, pszKey, pValue->bValue, 0.0, 0, 0);
            else if (pValue->eType == MOD_JSON_NUMBER)
                ModManagerSetSettingByKey(pszModId, pszKey, false, pValue->fValue, 0, 1);
            else if (pValue->eType == MOD_JSON_STRING)
                ModManagerSetSettingByKey(pszModId, pszKey, false, 0.0, pValue->pszValue, 2);
        }
    }
    ModJsonFree(pRoot);
    return bApplied;
}

bool ModManagerSettingActivate(int32 lModIndex, int32 lSettingIndex)
{
    SModInfo *pMod = 0;
    SModSettingDef *pDef = SettingAt(lModIndex, lSettingIndex, &pMod);
    if (!pDef || pDef->eType != MOD_SETTING_ACTION)
        return false;
    return ApplyActionPreset(pMod, pDef);
}

bool ModManagerActivateByKey(const char *pszModId, const char *pszKey)
{
    const int32 lMod = pszModId && pszKey ? FindModIndex(pszModId) : -1;
    for (int32 s = 0; lMod >= 0 && s < s_Mods.aMods[lMod].lSettingCount; s++) {
        if (SDL_strcasecmp(s_Mods.aMods[lMod].aSettings[s].szKey, pszKey) == 0)
            return ModManagerSettingActivate(lMod, s);
    }
    return false;
}

bool ModManagerSettingSetChoice(int32 lModIndex, int32 lSettingIndex, int32 lChoice)
{
    SModInfo *pMod = 0;
    SModSettingDef *pDef = SettingAt(lModIndex, lSettingIndex, &pMod);
    if (!pDef || pDef->lChoiceCount <= 0)
        return false;
    pDef->lValueChoice = SDL_clamp(lChoice, 0, pDef->lChoiceCount - 1);
    SaveModSettings(pMod);
    if (pMod->bBuiltin && IsToggle(*pMod, pDef->szKey))
        RecomputeActivation();
    return true;
}

bool ModManagerSettingSetString(int32 lModIndex, int32 lSettingIndex, const char *pszValue)
{
    SModInfo *pMod = 0;
    SModSettingDef *pDef = SettingAt(lModIndex, lSettingIndex, &pMod);
    if (!pDef || pDef->eType != MOD_SETTING_STRING)
        return false;
    CopySettingString(pDef->szValueStr, sizeof(pDef->szValueStr), pszValue, pDef->lMaxLength);
    SaveModSettings(pMod);
    return true;
}

const SModSettingDef *ModManagerFindSetting(const char *pszModId, const char *pszKey)
{
    if (!pszModId || !pszKey)
        return 0;
    const int32 i = FindModIndex(pszModId);
    if (i < 0)
        return 0;
    for (int32 s = 0; s < s_Mods.aMods[i].lSettingCount; s++) {
        if (SDL_strcasecmp(s_Mods.aMods[i].aSettings[s].szKey, pszKey) == 0)
            return &s_Mods.aMods[i].aSettings[s];
    }
    return 0;
}

const char *ModManagerSettingChoiceText(const SModSettingDef *pDef)
{
    if (!pDef || pDef->eType != MOD_SETTING_CHOICE || pDef->lValueChoice < 0 || pDef->lValueChoice >= pDef->lChoiceCount)
        return 0;
    return pDef->aszChoices[pDef->lValueChoice];
}

bool ModManagerSettingChoiceIs(const char *pszModId, const char *pszKey, const char *pszChoice)
{
    const char *pszValue = ModManagerSettingChoiceText(ModManagerFindSetting(pszModId, pszKey));
    return pszValue && SDL_strcasecmp(pszValue, pszChoice) == 0;
}

bool BuiltinModOption(const char *modId, const char *key)
{
    const SModSettingDef *setting = ModManagerFindSetting(modId, key);
    return setting && setting->eType == MOD_SETTING_BOOL && setting->bValueBool;
}

static bool SettingRequirementMet(const SModInfo &Mod, const char *pszRequires)
{
    if (!pszRequires || !pszRequires[0])
        return true;
    const char *pszEq = SDL_strchr(pszRequires, '=');
    if (!pszEq) {
        const SModSettingDef *pRequired = ModManagerFindSetting(Mod.szId, pszRequires);
        return !pRequired || pRequired->eType != MOD_SETTING_BOOL || pRequired->bValueBool;
    }
    char szKey[48];
    const size_t lKey = static_cast<size_t>(pszEq - pszRequires);
    if (lKey == 0 || lKey >= sizeof(szKey))
        return true;
    SDL_memcpy(szKey, pszRequires, lKey);
    szKey[lKey] = 0;
    const char *pszExpected = pszEq + 1;
    const SModSettingDef *pRequired = ModManagerFindSetting(Mod.szId, szKey);
    if (!pRequired)
        return true;
    if (const char *pszChoice = ModManagerSettingChoiceText(pRequired))
        return SDL_strcasecmp(pszChoice, pszExpected) == 0;
    if (pRequired->eType == MOD_SETTING_STRING)
        return SDL_strcasecmp(pRequired->szValueStr, pszExpected) == 0;
    if (pRequired->eType == MOD_SETTING_BOOL) {
        const bool bWant = SDL_strcasecmp(pszExpected, "true") == 0 || SDL_strcmp(pszExpected, "1") == 0;
        return pRequired->bValueBool == bWant;
    }
    return true;
}

bool ModManagerSettingEnabled(int32 lModIndex, int32 lSettingIndex)
{
    const SModSettingDef *pDef = ModManagerSettingGet(lModIndex, lSettingIndex);
    if (!pDef)
        return false;
    const SModInfo &Mod = s_Mods.aMods[lModIndex];
    // An action sets other mods' settings, so it works while its own mod is
    // off (such as HUD style's defaults with the Original HUD).
    const bool bToggle = Mod.bBuiltin && (IsToggle(Mod, pDef->szKey) || pDef->eType == MOD_SETTING_ACTION);
    if (Mod.bBuiltin && !bToggle && !BuiltinToggledOn(Mod))
        return false;
    return SettingRequirementMet(Mod, pDef->szRequires);
}

bool ModManagerSettingVisible(int32 lModIndex, int32 lSettingIndex)
{
    const SModSettingDef *pDef = ModManagerSettingGet(lModIndex, lSettingIndex);
    if (!pDef || pDef->bHidden)
        return false;
    if (!pDef->szRequires[0] || !SDL_strchr(pDef->szRequires, '='))
        return true;
    return SettingRequirementMet(s_Mods.aMods[lModIndex], pDef->szRequires);
}

bool ModManagerSetSettingByKey(const char *pszModId, const char *pszKey, bool bBoolVal, double dNumVal, const char *pszStrVal, int32 lKind)
{
    if (!pszModId || !pszKey)
        return false;
    const int32 i = FindModIndex(pszModId);
    if (i < 0)
        return false;
    for (int32 s = 0; s < s_Mods.aMods[i].lSettingCount; s++) {
        SModSettingDef &Def = s_Mods.aMods[i].aSettings[s];
        if (SDL_strcasecmp(Def.szKey, pszKey) != 0)
            continue;
        if (Def.eType == MOD_SETTING_BOOL && lKind == 0)
            return ModManagerSettingSetBool(i, s, bBoolVal);
        if ((Def.eType == MOD_SETTING_INT || Def.eType == MOD_SETTING_FLOAT) && lKind == 1)
            return ModManagerSettingSetNumber(i, s, dNumVal);
        if (Def.eType == MOD_SETTING_STRING && lKind == 2 && pszStrVal)
            return ModManagerSettingSetString(i, s, pszStrVal);
        if (Def.eType == MOD_SETTING_CHOICE && lKind == 2 && pszStrVal) {
            for (int32 c = 0; c < Def.lChoiceCount; c++) {
                if (SDL_strcasecmp(Def.aszChoices[c], pszStrVal) == 0)
                    return ModManagerSettingSetChoice(i, s, c);
            }
        }
        return false;
    }
    return false;
}

int32 ModManagerLevelCount()
{
    if (s_Mods.bSafeMode)
        return 0;
    int32 lTotal = 0;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (ModManagerIsModActive(&s_Mods.aMods[i]))
            lTotal += s_Mods.aMods[i].lLevelCount;
    }
    return lTotal;
}

const SModLevelDef *ModManagerLevelGet(int32 lIndex)
{
    if (s_Mods.bSafeMode || lIndex < 0)
        return 0;
    int32 lCur = 0;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        if (!ModManagerIsModActive(&s_Mods.aMods[i]))
            continue;
        if (lIndex < lCur + s_Mods.aMods[i].lLevelCount)
            return &s_Mods.aMods[i].aLevels[lIndex - lCur];
        lCur += s_Mods.aMods[i].lLevelCount;
    }
    return 0;
}

const SModLevelDef *ModManagerActiveCustomLevel()
{
    if (s_Mods.bSafeMode || !s_Mods.szActiveCustomLevel[0])
        return 0;
    const int32 lCount = ModManagerLevelCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModLevelDef *pLvl = ModManagerLevelGet(i);
        if (pLvl && SDL_strcasecmp(pLvl->szId, s_Mods.szActiveCustomLevel) == 0)
            return pLvl;
    }
    return 0;
}

void ModManagerSetActiveCustomLevel(const char *pszLevelId)
{
    if (pszLevelId && pszLevelId[0])
        SDL_strlcpy(s_Mods.szActiveCustomLevel, pszLevelId, sizeof(s_Mods.szActiveCustomLevel));
    else
        s_Mods.szActiveCustomLevel[0] = 0;
}

int32 ModManagerBindingCount(int32 lModIndex)
{
    if (lModIndex < 0 || lModIndex >= s_Mods.lModCount)
        return 0;
    return s_Mods.aMods[lModIndex].lBindingCount;
}

const SModBindingDef *ModManagerBindingGet(int32 lModIndex, int32 lBindingIndex)
{
    if (lModIndex < 0 || lModIndex >= s_Mods.lModCount)
        return 0;
    const SModInfo &Mod = s_Mods.aMods[lModIndex];
    if (lBindingIndex < 0 || lBindingIndex >= Mod.lBindingCount)
        return 0;
    return &Mod.aBindings[lBindingIndex];
}

const SModBindingDef *ModManagerFindBinding(const char *pszModId, const char *pszBindingId)
{
    if (!pszModId || !pszBindingId)
        return 0;
    const int32 i = FindModIndex(pszModId);
    if (i < 0)
        return 0;
    for (int32 b = 0; b < s_Mods.aMods[i].lBindingCount; b++) {
        if (SDL_strcasecmp(s_Mods.aMods[i].aBindings[b].szId, pszBindingId) == 0)
            return &s_Mods.aMods[i].aBindings[b];
    }
    return 0;
}

static SModBindingDef *BindingAt(int32 lModIndex, int32 lBindingIndex)
{
    return const_cast<SModBindingDef *>(ModManagerBindingGet(lModIndex, lBindingIndex));
}

void ModManagerBindingsClearKey(SDL_Scancode Key)
{
    if (Key == SDL_SCANCODE_UNKNOWN)
        return;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        bool bChanged = false;
        for (int32 b = 0; b < Mod.lBindingCount; b++) {
            for (int32 k = 0; k < MOD_BINDING_KEYS; k++) {
                if (Mod.aBindings[b].aKeys[k] == Key) {
                    Mod.aBindings[b].aKeys[k] = SDL_SCANCODE_UNKNOWN;
                    bChanged = true;
                }
            }
        }
        if (bChanged)
            SaveModSettings(&Mod);
    }
}

void ModManagerBindingsClearPad(int32 lPad)
{
    if (lPad == GAMEPAD_BIND_NONE)
        return;
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        bool bChanged = false;
        for (int32 b = 0; b < Mod.lBindingCount; b++) {
            if (Mod.aBindings[b].lPad == lPad) {
                Mod.aBindings[b].lPad = GAMEPAD_BIND_NONE;
                bChanged = true;
            }
        }
        if (bChanged)
            SaveModSettings(&Mod);
    }
}

void ModManagerBindingSetKey(int32 lModIndex, int32 lBindingIndex, int32 lSlot, SDL_Scancode Key)
{
    SModBindingDef *pDef = BindingAt(lModIndex, lBindingIndex);
    if (!pDef || lSlot < 0 || lSlot >= MOD_BINDING_KEYS)
        return;
    pDef->aKeys[lSlot] = Key;
    SaveModSettings(&s_Mods.aMods[lModIndex]);
}

void ModManagerBindingSetPad(int32 lModIndex, int32 lBindingIndex, int32 lPad)
{
    SModBindingDef *pDef = BindingAt(lModIndex, lBindingIndex);
    if (!pDef)
        return;
    pDef->lPad = lPad;
    SaveModSettings(&s_Mods.aMods[lModIndex]);
}

void ModManagerBindingsReset()
{
    for (int32 i = 0; i < s_Mods.lModCount; i++) {
        SModInfo &Mod = s_Mods.aMods[i];
        if (Mod.lBindingCount == 0)
            continue;
        for (int32 b = 0; b < Mod.lBindingCount; b++) {
            for (int32 k = 0; k < MOD_BINDING_KEYS; k++)
                Mod.aBindings[b].aKeys[k] = Mod.aBindings[b].aDefaultKeys[k];
            Mod.aBindings[b].lPad = Mod.aBindings[b].lDefaultPad;
        }
        SaveModSettings(&Mod);
    }
}

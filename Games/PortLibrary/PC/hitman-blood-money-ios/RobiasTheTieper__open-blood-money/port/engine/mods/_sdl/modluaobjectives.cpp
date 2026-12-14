// Objectives mods add to the mission (obm.mission.add_objective). A level's
// objectives are the locale's /<Level>/MissionObjectives/<n> folders, 1 to 6
// (ZHM3BriefingControl::ObjectiveExists checks for <n>/Type). A mod's objective
// is a set of such keys this file answers before the scene's table
// (ResourceCollection::Lookup in localeoverridesdl.cpp, PortModLocaleLookup).
// They last until the scene unloads; saved games do not keep them.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modhooks.h"

enum {
    OBJECTIVES_FIRST = 1,
    OBJECTIVES_LAST = 6,
    OBJECTIVES_KEYS_PER = 3,
    OBJECTIVES_MAX_KEYS = (OBJECTIVES_LAST - OBJECTIVES_FIRST + 1) * OBJECTIVES_KEYS_PER,
    OBJECTIVES_KEY_SIZE = 128,
    OBJECTIVES_TEXT_SIZE = 128,
    // Resource::GetText's flag: the entry has text.
    OBJECTIVES_MASK_TEXT = 0x01
};

struct SModLocaleString {
    char szKey[OBJECTIVES_KEY_SIZE];
    // As the table stores an entry: the flags byte, then the text.
    char aData[1 + OBJECTIVES_TEXT_SIZE];
};

static SModLocaleString s_aStrings[OBJECTIVES_MAX_KEYS];
static int32 s_lStringCount;

// The key as Lookup reads it: no leading slashes, runs of them as one.
static void NormalizeKey(const char *pszKey, char *pszOut, size_t lSize)
{
    size_t j = 0;
    while (*pszKey == '/')
        pszKey++;
    for (; *pszKey && j + 1 < lSize; pszKey++) {
        if (*pszKey == '/' && j > 0 && pszOut[j - 1] == '/')
            continue;
        pszOut[j++] = *pszKey;
    }
    pszOut[j] = 0;
}

char *PortModLocaleLookup(const char *pszKey)
{
    if (s_lStringCount == 0 || !pszKey)
        return 0;
    char szKey[OBJECTIVES_KEY_SIZE];
    NormalizeKey(pszKey, szKey, sizeof(szKey));
    for (int32 i = 0; i < s_lStringCount; i++) {
        if (SDL_strcasecmp(s_aStrings[i].szKey, szKey) == 0)
            return s_aStrings[i].aData;
    }
    return 0;
}

static bool SetString(const char *pszKey, const char *pszText)
{
    char szKey[OBJECTIVES_KEY_SIZE];
    NormalizeKey(pszKey, szKey, sizeof(szKey));
    SModLocaleString *pString = 0;
    for (int32 i = 0; i < s_lStringCount && !pString; i++) {
        if (SDL_strcasecmp(s_aStrings[i].szKey, szKey) == 0)
            pString = &s_aStrings[i];
    }
    if (!pString) {
        if (s_lStringCount >= OBJECTIVES_MAX_KEYS)
            return false;
        pString = &s_aStrings[s_lStringCount++];
        SDL_strlcpy(pString->szKey, szKey, sizeof(pString->szKey));
    }
    pString->aData[0] = OBJECTIVES_MASK_TEXT;
    SDL_strlcpy(pString->aData + 1, pszText, sizeof(pString->aData) - 1);
    return true;
}

// add_objective(text [, target=false]): a new objective in the first free
// slot; its number, or nil when the mission has 6 already.
static int LuaMissionAddObjective(lua_State *L)
{
    const char *pszText = luaL_checkstring(L, 1);
    const bool bTarget = lua_toboolean(L, 2) != 0;
    ZHM3GameData *pGame = HM3Game();
    ZHM3LevelControl *pLevel = pGame ? pGame->GetLevelControl() : 0;
    ZLevelLinking *pLinking = pGame ? pGame->GetLevelLinking() : 0;
    const char *pszLevel = pLinking ? pLinking->LevelNumToName(pLinking->GetCurrentLevelNum()) : 0;
    if (!pLevel || !pszLevel || !g_pEngineData || !g_pEngineData->m_pLocaleResources) {
        lua_pushnil(L);
        return 1;
    }
    for (int32 i = OBJECTIVES_FIRST; i <= OBJECTIVES_LAST; i++) {
        if (pLevel->ObjectiveExists(i, true))
            continue;
        char szKey[OBJECTIVES_KEY_SIZE];
        bool bOk = true;
        SDL_snprintf(szKey, sizeof(szKey), "/%s/MissionObjectives/%d/Objective", pszLevel, i);
        bOk = bOk && SetString(szKey, pszText);
        SDL_snprintf(szKey, sizeof(szKey), "/%s/MissionObjectives/%d/ObjectiveDetail", pszLevel, i);
        bOk = bOk && SetString(szKey, pszText);
        // The Type key makes the objective exist; T counts it among the
        // mission's targets (GetNumberOfTargetObjectives), O as optional.
        SDL_snprintf(szKey, sizeof(szKey), "/%s/MissionObjectives/%d/Type", pszLevel, i);
        bOk = bOk && SetString(szKey, bTarget ? "T" : "O");
        if (!bOk || !pLevel->ObjectiveExists(i, true))
            break;
        pLevel->UnHideObjective(i);
        pLevel->UnCompleteObjective(i);
        pLevel->ClearChangedObjectiveText(i);
        pLevel->ClearChangedObjectivePath(i);
        lua_pushinteger(L, i);
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

void ModLuaObjectivesReset()
{
    SDL_zeroa(s_aStrings);
    s_lStringCount = 0;
}

static const luaL_Reg s_aObmMissionObjectiveFunctions[] = {
    { "add_objective", LuaMissionAddObjective },
    { 0, 0 }
};

void ModLuaRegisterObjectives(lua_State *L)
{
    ModLuaAddNamespace(L, "mission", s_aObmMissionObjectiveFunctions);
}

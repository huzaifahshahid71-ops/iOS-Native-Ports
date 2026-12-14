#include "engine/mods/_sdl/modluastate.h"
#include "engine/enginedata/locale.h"

enum {
    MOD_LOCALE_FOLDER = 0x10,
    MOD_LOCALE_HAS_TEXT = 0x01,
    MOD_LOCALE_MAX_KEY = 255
};

OBM_PRIVATE_MEMBER(LocaleBuffer, ResourceCollection, char *, m_pBuffer);

static int LuaJsonEncode(lua_State *L)
{
    luaL_checkany(L, 1);
    const bool bPretty = lua_toboolean(L, 2) != 0;
    bool bTooLarge = false;
    SModJson *pJson = ModLuaToJson(L, 1, &bTooLarge);
    if (bTooLarge) {
        ModJsonFree(pJson);
        return luaL_error(L, "the value has more than %d values, or a table with more than %d keys",
            static_cast<int>(MOD_JSON_MAX_NODES), static_cast<int>(MOD_JSON_MAX_MEMBERS));
    }
    char *pszText = ModJsonSerialize(pJson, bPretty);
    ModJsonFree(pJson);
    if (!pszText)
        return luaL_error(L, "not enough memory");
    lua_pushstring(L, pszText);
    SDL_free(pszText);
    return 1;
}

static int LuaJsonDecode(lua_State *L)
{
    size_t lLength = 0;
    const char *pszText = luaL_checklstring(L, 1, &lLength);
    if (lLength > MOD_JSON_MAX_FILE_SIZE) {
        lua_pushnil(L);
        lua_pushfstring(L, "the text is larger than %d bytes", static_cast<int>(MOD_JSON_MAX_FILE_SIZE));
        return 2;
    }
    SModJson *pJson = ModJsonParse(pszText, lLength);
    if (!pJson) {
        lua_pushnil(L);
        lua_pushstring(L, "not valid JSON, or past the JSON limits");
        return 2;
    }
    PushJsonToLua(L, pJson);
    ModJsonFree(pJson);
    return 1;
}

static uint32 ReadLocaleOffset(const unsigned char *pEnd)
{
    return static_cast<uint32>(pEnd[-1]) << 24 | static_cast<uint32>(pEnd[-2]) << 16 | static_cast<uint32>(pEnd[-3]) << 8 |
        static_cast<uint32>(pEnd[-4]);
}

static const char *LocaleElementName(const char *pNode, uint32 lIndex)
{
    const uint8 lCount = static_cast<uint8>(pNode[0]);
    const char *pNames = pNode + lCount * 4 - 3;
    if (lIndex == 0)
        return pNames;
    return pNames + ReadLocaleOffset(reinterpret_cast<const unsigned char *>(pNode) + 1 + lIndex * 4);
}

static int CompareLocaleName(const char *pszName, const char *pszSegment, size_t lLength)
{
    const int lCompare = strncasecmp(pszName, pszSegment, lLength);
    if (lCompare != 0)
        return lCompare;
    return pszName[lLength] ? 1 : 0;
}

static const char *FindLocaleElement(const char *pNode, const char *pszSegment, size_t lLength)
{
    uint32 lFirst = 0;
    uint32 lCount = static_cast<uint8>(pNode[0]);
    while (lCount > 0) {
        const uint32 lHalf = lCount / 2;
        const uint32 lMiddle = lFirst + lHalf;
        if (CompareLocaleName(LocaleElementName(pNode, lMiddle), pszSegment, lLength) < 0) {
            lFirst = lMiddle + 1;
            lCount -= lHalf + 1;
        } else {
            lCount = lHalf;
        }
    }
    if (lFirst >= static_cast<uint8>(pNode[0]))
        return 0;
    const char *pszName = LocaleElementName(pNode, lFirst);
    return CompareLocaleName(pszName, pszSegment, lLength) == 0 ? pszName + lLength + 1 : 0;
}

static const char *FindLocaleText(const char *pNode, const char *pszKey)
{
    for (;;) {
        while (*pszKey == '/')
            pszKey++;
        size_t lLength = 0;
        while (pszKey[lLength] && pszKey[lLength] != '/')
            lLength++;
        if (lLength == 0)
            return 0;
        const char *pMask = FindLocaleElement(pNode, pszKey, lLength);
        if (!pMask)
            return 0;
        const char *pszRest = pszKey + lLength;
        while (*pszRest == '/')
            pszRest++;
        if (!*pszRest) {
            if (*pMask & MOD_LOCALE_FOLDER)
                return 0;
            return *pMask & MOD_LOCALE_HAS_TEXT ? pMask + 1 : "";
        }
        if (*pMask != MOD_LOCALE_FOLDER)
            return 0;
        pNode = pMask + 1;
        pszKey = pszRest;
    }
}

static int LuaLocaleGet(lua_State *L)
{
    size_t lLength = 0;
    const char *pszKey = luaL_checklstring(L, 1, &lLength);
    ResourceCollection *pLocale = g_pEngineData ? g_pEngineData->m_pLocaleResources : 0;
    const char *pBuffer = pLocale ? pLocale->*OBM_PRIVATE(LocaleBuffer) : 0;
    const char *pszText = pBuffer && lLength <= MOD_LOCALE_MAX_KEY && SDL_strlen(pszKey) == lLength ? FindLocaleText(pBuffer, pszKey) : 0;
    if (pszText)
        lua_pushstring(L, pszText);
    else
        lua_pushnil(L);
    return 1;
}

static int LuaLocaleLanguage(lua_State *L)
{
    lua_pushstring(L, "en");
    return 1;
}

static const luaL_Reg s_aJsonFunctions[] = {
    { "encode", LuaJsonEncode },
    { "decode", LuaJsonDecode },
    { 0, 0 }
};

static const luaL_Reg s_aLocaleFunctions[] = {
    { "get", LuaLocaleGet },
    { "language", LuaLocaleLanguage },
    { 0, 0 }
};

void ModLuaRegisterText(lua_State *L)
{
    ModLuaAddNamespace(L, "json", s_aJsonFunctions);
    ModLuaAddNamespace(L, "locale", s_aLocaleFunctions);
}

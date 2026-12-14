// The pause map's icons and labels mods add (obm.map). The map draws them after
// its own each frame (CIngameMap::UpdateIconPositions in
// ingamemapoverridesdl.cpp); they are not the level's, so saved games do not
// keep them.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/collision/old/zcollisionbaseold.h"

enum {
    MAP_MAX_ENTRIES = 64,
    MAP_MAX_ID = 48,
    MAP_MAX_ROOMS = 16
};

struct SMapIconKind {
    const char *pszName;
    uint32 lIcon;
};

// The map legend's icons, named as obm.world.map_icons names kinds and roles.
static const SMapIconKind s_aIconKinds[] = {
    { "guard", CMapObject::Enemy },
    { "police", CMapObject::Police },
    { "civilian", CMapObject::Neutral },
    { "vip", CMapObject::VIP },
    { "target", CMapObject::Target },
    { "optional_target", CMapObject::OptionalTarget },
    { "animal", CMapObject::Animal },
    { "dead_guard", CMapObject::EnemyDead },
    { "dead_police", CMapObject::PoliceDead },
    { "dead_civilian", CMapObject::NeutralDead },
    { "dead_vip", CMapObject::VIPDead },
    { "dead_target", CMapObject::TargetDead },
    { "dead_optional_target", CMapObject::DeadOptionalTarget },
    { "dead_animal", CMapObject::AnimalDead },
    { "point_of_interest", CMapObject::InterestPoint },
    { "exit", CMapObject::ExitPoint },
    { "stairs", CMapObject::Stairs },
    { "stairs_up", CMapObject::StairsUp },
    { "stairs_down", CMapObject::StairsDown },
    { "ladder", CMapObject::Ladder },
    { "elevator", CMapObject::Elevator },
    { "sewer", CMapObject::SewerHole },
    { "power_switch", CMapObject::PowerSwitch },
    { "vehicle", CMapObject::Vehicle },
    { "helicopter", CMapObject::Helicopter },
    { "pickup", CMapObject::Pickup },
    { "guard_quarters", CMapObject::Guardquarters },
    { "ica", CMapObject::ICA },
};

static SModMapEntry s_aEntries[MAP_MAX_ENTRIES];
static char s_aszIds[MAP_MAX_ENTRIES][MAP_MAX_ID];
static int32 s_lEntryCount;

int32 PortModMapEntries(const SModMapEntry **ppEntries)
{
    *ppEntries = s_aEntries;
    return s_lEntryCount;
}

uint32 PortModMapIcon(REF rGeom, uint32 lIcon)
{
    for (int32 i = s_lEntryCount - 1; i >= 0; i--) {
        if (s_aEntries[i].bOverride && s_aEntries[i].rGeom == rGeom)
            return s_aEntries[i].lIcon;
    }
    return lIcon;
}

static bool RemoveEntry(const char *pszId)
{
    for (int32 i = 0; i < s_lEntryCount; i++) {
        if (SDL_strcmp(s_aszIds[i], pszId) != 0)
            continue;
        for (int32 j = i + 1; j < s_lEntryCount; j++) {
            s_aEntries[j - 1] = s_aEntries[j];
            SDL_memcpy(s_aszIds[j - 1], s_aszIds[j], sizeof(s_aszIds[j]));
        }
        s_lEntryCount--;
        SDL_zero(s_aEntries[s_lEntryCount]);
        s_aszIds[s_lEntryCount][0] = 0;
        return true;
    }
    return false;
}

// Puts the entry under the id, replacing the one of that id; false when the
// list is full.
static bool StoreEntry(const char *pszId, const SModMapEntry &Entry)
{
    RemoveEntry(pszId);
    if (s_lEntryCount >= MAP_MAX_ENTRIES)
        return false;
    s_aEntries[s_lEntryCount] = Entry;
    SDL_strlcpy(s_aszIds[s_lEntryCount], pszId, MAP_MAX_ID);
    s_lEntryCount++;
    return true;
}

static const char *CheckId(lua_State *L, int lArg)
{
    size_t lLength = 0;
    const char *pszId = luaL_checklstring(L, lArg, &lLength);
    luaL_argcheck(L, lLength > 0 && lLength < MAP_MAX_ID, lArg, "1 to 47 bytes expected");
    return pszId;
}

// add_icon(id, ref, kind): the map's icon of that kind at the object.
static int LuaMapAddIcon(lua_State *L)
{
    const char *pszId = CheckId(L, 1);
    ZGEOM *pGeom = ModRefToGeom(luaL_checkinteger(L, 2));
    const char *pszKind = luaL_checkstring(L, 3);
    const SMapIconKind *pKind = 0;
    for (const SMapIconKind &Kind : s_aIconKinds) {
        if (SDL_strcasecmp(Kind.pszName, pszKind) == 0)
            pKind = &Kind;
    }
    luaL_argcheck(L, pKind != 0, 3, "a map icon kind expected (obm.map docs list them)");
    if (!pGeom) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "no such object");
        return 2;
    }
    SModMapEntry Entry;
    SDL_zero(Entry);
    Entry.rGeom = pGeom->GetRef();
    Entry.bOverride = lua_toboolean(L, 4);
    Entry.lIcon = pKind->lIcon;
    if (!StoreEntry(pszId, Entry)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "64 map entries already");
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

// The room holding the point, as obm.world.room_at finds it.
static ZROOM *RoomAt(const float *vPos)
{
    if (!ZCollisionBase::s_pCollisionBase)
        return 0;
    float mIdentity[9];
    mreset(mIdentity);
    float vPoint[3] = { vPos[0], vPos[1], vPos[2] };
    float vSize[3] = { 1.0f, 1.0f, 1.0f };
    ZROOM *apRooms[MAP_MAX_ROOMS];
    const uint32 lRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(apRooms, apRooms + MAP_MAX_ROOMS, mIdentity, vPoint, vSize, false);
    return lRooms ? apRooms[0] : 0;
}

// add_label(id, ref_or_xyz, text [, color=0xffffff]): text on the map at the
// object or at { x, y, z }.
static int LuaMapAddLabel(lua_State *L)
{
    const char *pszId = CheckId(L, 1);
    SModMapEntry Entry;
    SDL_zero(Entry);
    Entry.bLabel = true;
    ZGEOM *pAnchor = 0;
    if (lua_istable(L, 2)) {
        for (int32 i = 0; i < 3; i++) {
            static const char *const s_apAxes[3] = { "x", "y", "z" };
            lua_Number fValue = 0.0;
            if (!ModReadNumberField(L, 2, s_apAxes[i], &fValue)) {
                lua_rawgeti(L, 2, i + 1);
                luaL_argcheck(L, lua_isnumber(L, -1), 2, "{ x, y, z } expected");
                fValue = lua_tonumber(L, -1);
                lua_pop(L, 1);
            }
            luaL_argcheck(L, ModIsFinite(fValue), 2, "finite coordinates expected");
            Entry.vPos[i] = static_cast<float>(fValue);
        }
        Entry.bHasPos = true;
        pAnchor = RoomAt(Entry.vPos);
    } else {
        pAnchor = ModRefToGeom(luaL_checkinteger(L, 2));
    }
    const char *pszText = luaL_checkstring(L, 3);
    const lua_Integer lColor = luaL_optinteger(L, 4, 0xffffff);
    if (!pAnchor) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, Entry.bHasPos ? "the point is in no room" : "no such object");
        return 2;
    }
    Entry.rGeom = pAnchor->GetRef();
    Entry.lColor = static_cast<uint32>(lColor) & 0xffffffu;
    // A leading % makes the map draw the text itself rather than look it up
    // (CMapIconDraw::AddText).
    Entry.szText[0] = '%';
    SDL_strlcpy(Entry.szText + 1, pszText, sizeof(Entry.szText) - 1);
    if (!StoreEntry(pszId, Entry)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "64 map entries already");
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaMapRemove(lua_State *L)
{
    lua_pushboolean(L, RemoveEntry(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}

static int LuaMapClear(lua_State *)
{
    ModLuaMapReset();
    return 0;
}

void ModLuaMapReset()
{
    SDL_zeroa(s_aEntries);
    SDL_zeroa(s_aszIds);
    s_lEntryCount = 0;
}

static const luaL_Reg s_aObmMapFunctions[] = {
    { "add_icon", LuaMapAddIcon },
    { "add_label", LuaMapAddLabel },
    { "remove", LuaMapRemove },
    { "clear", LuaMapClear },
    { 0, 0 }
};

void ModLuaRegisterMap(lua_State *L)
{
    ModLuaAddNamespace(L, "map", s_aObmMapFunctions);
}

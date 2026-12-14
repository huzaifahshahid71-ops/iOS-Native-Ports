// obm.scene, gamemode, world, player, mission, rating, level, difficulty,
// weapons, ai, dialogue and physics, and the game hooks that feed their events.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/enginedata/listuser.h"
#include "engine/geomsbase/zlist.h"
#include "hitman3/background/hitmanguide.h"
#include "engine/eventsbase/action.h"
#include "engine/system/sysinterface.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "engine/enginedata/eventbuffer.h"

// --- Actor / Item helpers ---

static const char *ActorRoleName(eCharacterType eType)
{
    switch (eType) {
    case eCharacterType_Target:
        return "target";
    case eCharacterType_OptionalTarget:
        return "optional_target";
    case eCharacterType_Enemy:
        return "guard";
    case eCharacterType_Policeman:
        return "police";
    case eCharacterType_VIP:
        return "vip";
    case eCharacterType_Civilian:
        return "civilian";
    default:
        return "other";
    }
}

static bool ParseActorRole(const char *pszRole, eCharacterType *peType, uint32 *plLiveIcon)
{
    if (!pszRole)
        return false;
    if (SDL_strcasecmp(pszRole, "target") == 0) {
        *peType = eCharacterType_Target;
        *plLiveIcon = ActorMapIcon_Target;
        return true;
    }
    if (SDL_strcasecmp(pszRole, "optional_target") == 0) {
        *peType = eCharacterType_OptionalTarget;
        *plLiveIcon = ActorMapIcon_OptionalTarget;
        return true;
    }
    if (SDL_strcasecmp(pszRole, "guard") == 0 || SDL_strcasecmp(pszRole, "enemy") == 0) {
        *peType = eCharacterType_Enemy;
        *plLiveIcon = ActorMapIcon_Enemy;
        return true;
    }
    if (SDL_strcasecmp(pszRole, "police") == 0) {
        *peType = eCharacterType_Policeman;
        *plLiveIcon = ActorMapIcon_Police;
        return true;
    }
    if (SDL_strcasecmp(pszRole, "vip") == 0) {
        *peType = eCharacterType_VIP;
        *plLiveIcon = ActorMapIcon_VIP;
        return true;
    }
    if (SDL_strcasecmp(pszRole, "civilian") == 0) {
        *peType = eCharacterType_Civilian;
        *plLiveIcon = ActorMapIcon_Neutral;
        return true;
    }
    return false;
}

static const char *SpeciesName(EActorSpecies eSpecies)
{
    switch (eSpecies) {
    case eHuman:
        return "human";
    case eDog:
        return "dog";
    case eRat:
        return "rat";
    case eCorpse:
        return "corpse";
    case eWheelChair:
        return "wheelchair";
    default:
        return "other";
    }
}

static const char *ActorDisplayName(const ZHM3Actor *pActor)
{
    const char *pszName = BaseGeomName(pActor->m_pBaseGeom);
    if (pszName && SDL_strcasecmp(pszName, "Ground") != 0 && SDL_strcasecmp(pszName, "Actor") != 0 &&
        SDL_strcmp(pszName, "<NONAME>") != 0)
        return pszName;
    const ZGEOM *pParent = pActor->Parent();
    while (pParent) {
        const char *pszParent = BaseGeomName(pParent->m_pBaseGeom);
        if (pszParent && SDL_strcmp(pszParent, "<NONAME>") != 0 &&
            SDL_strcasecmp(pszParent, "Ground") != 0 &&
            SDL_strcasecmp(pszParent, "Actors") != 0 &&
            SDL_strcasecmp(pszParent, "Characters") != 0)
            return pszParent;
        pParent = pParent->Parent();
    }
    return pszName ? pszName : "ACTOR";
}

void PushActorTable(lua_State *L, ZHM3Actor *pActor)
{
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    pActor->GetRootPoint(vPos);
    const bool bDead = pActor->GetActorState() == ZActor::ACTORSTATE_DEAD || pActor->IsDead();
    const bool bSedated = pActor->flags.bits.m_bUnconscious != 0 || pActor->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS;
    lua_createtable(L, 0, 13);
    lua_pushinteger(L, static_cast<lua_Integer>(pActor->GetRef()));
    lua_setfield(L, -2, "ref");
    lua_pushstring(L, ActorDisplayName(pActor));
    lua_setfield(L, -2, "name");
    lua_pushstring(L, pActor->m_pCurrentRoom ? BaseGeomName(pActor->m_pCurrentRoom->m_pBaseGeom) : "");
    lua_setfield(L, -2, "room");
    lua_pushstring(L, SpeciesName(pActor->m_eActorSpecies));
    lua_setfield(L, -2, "species");
    lua_pushstring(L, ActorRoleName(pActor->m_eCharacterType));
    lua_setfield(L, -2, "role");
    lua_pushboolean(L, !bDead ? 1 : 0);
    lua_setfield(L, -2, "alive");
    lua_pushboolean(L, bDead ? 1 : 0);
    lua_setfield(L, -2, "dead");
    lua_pushboolean(L, bSedated ? 1 : 0);
    lua_setfield(L, -2, "sedated");
    lua_pushnumber(L, pActor->m_fHitpoints);
    lua_setfield(L, -2, "health");
    lua_pushnumber(L, vPos[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, vPos[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, vPos[2]);
    lua_setfield(L, -2, "z");
    lua_pushstring(L, ModOutfitName(pActor->m_rHitmanAs));
    lua_setfield(L, -2, "outfit");
    ZGEOM *pWeaponTemplate = ModRefToGeom(pActor->GetWeaponTemplate());
    lua_pushstring(L, pWeaponTemplate ? BaseGeomName(pWeaponTemplate->m_pBaseGeom) : "");
    lua_setfield(L, -2, "weapon");
    lua_pushstring(L, pWeaponTemplate ? ModItemClassName(ZHM3Inventory::GetItemType(pWeaponTemplate)) : "");
    lua_setfield(L, -2, "weapon_class");
}

static int LuaSceneName(lua_State *L)
{
    if (!g_pEngineData) {
        lua_pushstring(L, "");
        return 1;
    }
    char szBase[96];
    SceneBaseName(g_pEngineData->GetSceneName(), szBase, sizeof(szBase));
    lua_pushstring(L, szBase);
    return 1;
}

static int LuaSceneIsGameplay(lua_State *L)
{
    bool bGameplay = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded &&
        IsGameplayScene(g_pEngineData->GetSceneName());
    lua_pushboolean(L, bGameplay ? 1 : 0);
    return 1;
}

static int LuaSceneLoad(lua_State *L)
{
    const char *pszScene = luaL_checkstring(L, 1);
    // ZScene::Load copies the name into m_SceneName[260] unchecked.
    luaL_argcheck(L, SDL_strlen(pszScene) < sizeof(static_cast<ZScene *>(0)->m_SceneName), 1, "scene path too long");
    if (g_pEngineData && pszScene[0])
        g_pEngineData->LoadScene(pszScene);
    return 0;
}

static int LuaGamemodeActive(lua_State *L)
{
    const char *pszId = ModManagerActiveGamemodeId();
    if (pszId && pszId[0])
        lua_pushstring(L, pszId);
    else
        lua_pushnil(L);
    return 1;
}

// Ends the game as the pause menu's Quit to launcher does, at the end of
// this frame. The launcher opens on the page the game was started from.
static int LuaGamemodeQuitToLauncher(lua_State *)
{
    if (g_pSysInterface) {
        g_pSysInterface->m_bQuit = true;
        LauncherRequestReturn();
    }
    return 0;
}

static int LuaWorldActors(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int lIndex = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || IsGeomType<ZHitman3>(pGeom) || !IsGeomType<ZHM3Actor>(pGeom))
            continue;
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
        PushActorTable(L, pActor);
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static int LuaWorldActor(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom)) {
        lua_pushnil(L);
        return 1;
    }
    PushActorTable(L, static_cast<ZHM3Actor *>(pGeom));
    return 1;
}

static int LuaWorldSetActorRole(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    const char *pszRole = luaL_checkstring(L, 2);
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    eCharacterType eType = eCharacterType_Civilian;
    uint32 lIcon = ActorMapIcon_Neutral;
    if (!ParseActorRole(pszRole, &eType, &lIcon)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
    pActor->m_eCharacterType = eType;
    // Update the pause map and Reprisal minimap icon immediately.
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetIngameMap()) {
        CIngameMap *pMap = pGame->GetIngameMap();
        SIconInstance *pExisting = pMap->GetIcon(rActor);
        if (pExisting)
            pMap->RemoveIcon(pExisting);
        SIconInstance NewIcon;
        NewIcon.rGeomObj = rActor;
        NewIcon.bVisible = true;
        NewIcon.iIconIndex = pActor->IsDead() ? pActor->GetDeadIcon() : lIcon;
        pMap->AddIcon(&NewIcon, true);
    }
    // Keep ZHM3LevelControl's target table in sync for stats/scripts.
    if (pGame && pGame->GetLevelControl()) {
        ZHM3LevelControl *pLC = pGame->GetLevelControl();
        if (eType == eCharacterType_Target || eType == eCharacterType_OptionalTarget) {
            // The first free target slot (one whose ref is 0), if there is one.
            if (pLC->GetTargetNum(rActor) < 0 && pLC->GetTargetNum(0) >= 0)
                pLC->SetTargetNum(rActor, pLC->GetTargetNum(0) + 1);
        } else {
            int32 lSlot = pLC->GetTargetNum(rActor);
            if (lSlot >= 0)
                pLC->SetTargetNum(0, lSlot + 1);
        }
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaWorldItems(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int lIndex = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZItem>(pGeom) || IsGeomType<ZItemContainer>(pGeom))
            continue;
        ZItem *pItem = static_cast<ZItem *>(pGeom);
        ZGEOM *pOwner = pItem->GetItemOwner();
        float mRot[9];
        float vPos[3] = { 0.0f, 0.0f, 0.0f };
        pItem->GetItemRootTM(mRot, vPos);
        lua_createtable(L, 0, 11);
        ModPushItemIdentity(L, pItem);
        lua_pushboolean(L, IsGeomType<ZItemWeapon>(pItem) ? 1 : 0);
        lua_setfield(L, -2, "is_weapon");
        lua_pushboolean(L, pOwner != 0 ? 1 : 0);
        lua_setfield(L, -2, "owned");
        lua_pushinteger(L, static_cast<lua_Integer>(pItem->GetState()));
        lua_setfield(L, -2, "state");
        lua_pushnumber(L, vPos[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, vPos[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, vPos[2]);
        lua_setfield(L, -2, "z");
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static int LuaWorldSwapItems(lua_State *L)
{
    REF rA = static_cast<REF>(luaL_checkinteger(L, 1));
    REF rB = static_cast<REF>(luaL_checkinteger(L, 2));
    ZGEOM *pGeomA = ModRefToGeom(rA);
    ZGEOM *pGeomB = ModRefToGeom(rB);
    if (!pGeomA || !pGeomB || !IsGeomType<ZItem>(pGeomA) || !IsGeomType<ZItem>(pGeomB)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZItem *pA = static_cast<ZItem *>(pGeomA);
    ZItem *pB = static_cast<ZItem *>(pGeomB);
    if (pA->GetItemOwner() || pB->GetItemOwner()) {
        lua_pushboolean(L, 0);
        return 1;
    }
    float mA[9], vA[3];
    float mB[9], vB[3];
    pA->GetItemRootTM(mA, vA);
    pB->GetItemRootTM(mB, vB);
    pA->Place(mB, vB);
    pB->Place(mA, vA);
    lua_pushboolean(L, 1);
    return 1;
}

// The ground direction (x, z) an object faces, as the pause map draws it: the
// way to a point one metre ahead of it.
static void GroundFacing(const ZGEOM *pGeom, const float *pPosition, float *pfX, float *pfZ)
{
    float vAhead[3] = { 0.0f, 0.0f, -100.0f };
    pGeom->GetRootPoint(vAhead);
    float fX = vAhead[0] - pPosition[0];
    float fZ = vAhead[2] - pPosition[2];
    const float fLength = SDL_sqrtf(fX * fX + fZ * fZ);
    if (fLength > 0.0001f) {
        fX /= fLength;
        fZ /= fLength;
    }
    *pfX = fX;
    *pfZ = fZ;
}

const char *SuspicionLevelName(int lLevel)
{
    switch (lLevel) {
    case eInterestlevel_Interesting:
        return "interesting";
    case eInterestlevel_Strange:
        return "strange";
    case eInterestlevel_Suspicious:
        return "suspicious";
    case eInterestlevel_Threatening:
        return "threatening";
    case eInterestlevel_Dangerous:
        return "dangerous";
    default:
        return "neutral";
    }
}

static bool OutfitAllowsWeapon(ZHitman3 *pHitman, ZItemWeapon *pWeapon);

static int LuaWorldPlayer(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman) {
        lua_pushnil(L);
        return 1;
    }
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    pHitman->GetRootPoint(vPos);
    ZOSD *pOsd = pGame->GetOSD();
    ZLevelLinking *pLink = pGame->GetLevelLinking();
    float fHealthFrac = pOsd ? PortOsdHealth(pOsd) : 1.0f;
    float fHealth = pHitman->m_fHitpoints;
    float fTension = pOsd ? PortOsdTension(pOsd) : pGame->GetTension();
    int32 lTensionLevel = pOsd ? PortOsdTensionLevel(pOsd) : 0;
    ZItem *pRItem = pHitman->GetRHandItem();
    const char *pszWeapon = "";
    if (pRItem) {
        ZItemTemplate *pTpl = pRItem->GetItemTemplate();
        pszWeapon = pTpl ? BaseGeomName(pTpl->m_pBaseGeom) : BaseGeomName(pRItem->m_pBaseGeom);
    }
    bool recorded = false;
    bool bSuitLost = false;
    if (pGame->GetLevelControl()) {
        bSuitLost = PortPlayerUsedDisguise(pGame->GetLevelControl());
        recorded = PortPlayerCaughtOnTape();
    }
    lua_createtable(L, 0, 21);
    lua_pushinteger(L, static_cast<lua_Integer>(pHitman->GetRef()));
    lua_setfield(L, -2, "ref");
    lua_pushboolean(L, !pHitman->IsDead() ? 1 : 0);
    lua_setfield(L, -2, "alive");
    lua_pushboolean(L, pHitman->IsInUnallowedZone() ? 1 : 0);
    lua_setfield(L, -2, "trespassing");
    lua_pushboolean(L, recorded);
    lua_setfield(L, -2, "recorded");
    lua_pushnumber(L, fHealth);
    lua_setfield(L, -2, "health");
    lua_pushnumber(L, fHealthFrac);
    lua_setfield(L, -2, "health_frac");
    lua_pushnumber(L, fTension);
    lua_setfield(L, -2, "tension");
    lua_pushinteger(L, lTensionLevel);
    lua_setfield(L, -2, "tension_level");
    lua_pushstring(L, SuspicionLevelName(lTensionLevel));
    lua_setfield(L, -2, "suspicion_level");
    lua_pushstring(L, pszWeapon);
    lua_setfield(L, -2, "weapon");
    ZItemWeapon *firearm = pHitman->GetRHandWeapon();
    lua_pushboolean(L, firearm && firearm->GetWeaponTemplate()->CanFireProjectiles());
    lua_setfield(L, -2, "firearm");
    lua_pushboolean(L, firearm && IsGeomType<ZHM3ItemWeapon>(firearm) && !static_cast<ZHM3ItemWeapon *>(firearm)->IsUndetectable());
    lua_setfield(L, -2, "weapon_detectable");
    lua_pushboolean(L, firearm && !OutfitAllowsWeapon(pHitman, firearm));
    lua_setfield(L, -2, "weapon_disallowed");
    lua_pushinteger(L, pHitman->m_iProjectilesInMagazine);
    lua_setfield(L, -2, "ammo_mag");
    lua_pushinteger(L, pHitman->m_iNrAmmoProjectiles);
    lua_setfield(L, -2, "ammo_reserve");
    lua_pushinteger(L, firearm && firearm->GetWeaponTemplate() ? firearm->GetWeaponTemplate()->GetDefaultProjectilesPerMagazine() : 0);
    lua_setfield(L, -2, "ammo_capacity");
    lua_pushboolean(L, !bSuitLost ? 1 : 0);
    lua_setfield(L, -2, "suit_only");
    lua_pushstring(L, pHitman->GetCurrentSuit() ? BaseGeomName(pHitman->GetCurrentSuit()->m_pBaseGeom) : "");
    lua_setfield(L, -2, "outfit");
    lua_pushinteger(L, pLink ? static_cast<lua_Integer>(pLink->GetHitmanMoney()) : 0);
    lua_setfield(L, -2, "money");
    lua_pushinteger(L, pLink ? static_cast<lua_Integer>(pLink->GetDifficulty()) : 1);
    lua_setfield(L, -2, "difficulty");
    lua_pushnumber(L, vPos[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, vPos[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, vPos[2]);
    lua_setfield(L, -2, "z");
    float fFacingX;
    float fFacingZ;
    GroundFacing(pHitman, vPos, &fFacingX, &fFacingZ);
    lua_pushnumber(L, fFacingX);
    lua_setfield(L, -2, "fx");
    lua_pushnumber(L, fFacingZ);
    lua_setfield(L, -2, "fz");
    lua_pushstring(L, pHitman->m_pCurrentRoom ? BaseGeomName(pHitman->m_pCurrentRoom->m_pBaseGeom) : "");
    lua_setfield(L, -2, "room");
    return 1;
}

static int LuaWorldSetActorHp(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    float fHp = static_cast<float>(ModCheckFinite(L, 2));
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
    pActor->InitializeHitpoints(fHp);
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaPlayerGiveMoney(lua_State *L)
{
    int32 lDelta = static_cast<int32>(luaL_checkinteger(L, 1));
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetLevelLinking()) {
        pGame->GetLevelLinking()->IncMoney(lDelta);
        lua_pushinteger(L, static_cast<lua_Integer>(pGame->GetLevelLinking()->GetHitmanMoney()));
        return 1;
    }
    lua_pushinteger(L, 0);
    return 1;
}

static int LuaPlayerSetHealth(lua_State *L)
{
    float fHp = static_cast<float>(ModCheckFinite(L, 1));
    ZHitman3 *pHitman = ModHitman();
    if (pHitman) {
        pHitman->m_fHitpoints = fHp;
        lua_pushboolean(L, 1);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaPlayerHeal(lua_State *L)
{
    float fAmount = static_cast<float>(ModOptFinite(L, 1, 100.0));
    ZHitman3 *pHitman = ModHitman();
    if (pHitman) {
        pHitman->GiveHealth(fAmount, false);
        lua_pushboolean(L, 1);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaPlayerGiveItem(lua_State *L)
{
    const char *pszTpl = luaL_checkstring(L, 1);
    if (pszTpl && pszTpl[0]) {
        DebugUiQueueGiveItem(pszTpl);
        lua_pushboolean(L, 1);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaWorldFindGeom(lua_State *L)
{
    const char *pszPattern = luaL_checkstring(L, 1);
    if (!g_pEngineData || !g_pEngineData->m_pRoot) {
        lua_pushnil(L);
        return 1;
    }
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        const char *pszName = pBase->m_Name;
        if (pszName && SDL_strcasestr(pszName, pszPattern)) {
            lua_pushinteger(L, static_cast<lua_Integer>(pBase->m_pExtraGeom ? pBase->m_pExtraGeom->GetRef() : 0));
            return 1;
        }
    }
    lua_pushnil(L);
    return 1;
}

// obm.world.ref(name_or_path): a scene path ("ROOT\\Level\\Exit", as the
// scene's properties name objects) through ZEngineDataBase::GetREFByName, or
// else the first object whose name is exactly `name` (case-insensitive).
static int LuaWorldRef(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    if (!g_pEngineData || !g_pEngineData->m_pRoot || !pszName[0]) {
        lua_pushnil(L);
        return 1;
    }
    if (SDL_strchr(pszName, '\\')) {
        const REF rGeom = g_pEngineData->GetREFByName(pszName);
        if (rGeom)
            lua_pushinteger(L, static_cast<lua_Integer>(rGeom));
        else
            lua_pushnil(L);
        return 1;
    }
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        if (pBase->m_Name && SDL_strcasecmp(pBase->m_Name, pszName) == 0 && pBase->m_pExtraGeom) {
            lua_pushinteger(L, static_cast<lua_Integer>(pBase->m_pExtraGeom->GetRef()));
            return 1;
        }
    }
    lua_pushnil(L);
    return 1;
}

static int LuaWorldLightLinks(lua_State *L)
{
    ZBaseGeom *pBase = ModRefToBaseGeom(luaL_checkinteger(L, 1));
    if (!pBase || !g_pEngineData) {
        lua_pushnil(L);
        return 1;
    }
    CListUser *pLists = g_pEngineData->GetListUser();
    uint32 lCount = 0;
    uintptr *pMembers = pLists ? pLists->UnfoldList(&lCount, pBase->m_uListID) : 0;
    lua_createtable(L, lCount, 0);
    for (uint32 i = 0; i < lCount; i++) {
        const ZBaseGeom *pMember = reinterpret_cast<const ZBaseGeom *>(pMembers[i]);
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, pMember->GetRef());
        lua_setfield(L, -2, "ref");
        lua_pushstring(L, pMember->Name());
        lua_setfield(L, -2, "name");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int LuaWorldGetPos(lua_State *L)
{
    REF rGeom = static_cast<REF>(luaL_checkinteger(L, 1));
    ZGEOM *pGeom = ModRefToGeom(rGeom);
    if (!pGeom)
        return 0;
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    if (lua_toboolean(L, 2) && pGeom->m_pBaseGeom)
        SDL_memcpy(vPos, pGeom->m_pBaseGeom->m_vCen, sizeof(vPos));
    pGeom->GetRootPoint(vPos);
    lua_pushnumber(L, vPos[0]);
    lua_pushnumber(L, vPos[1]);
    lua_pushnumber(L, vPos[2]);
    return 3;
}

void MoveGeomWorldPos(ZGEOM *pGeom, const float vPos[3])
{
    // A NaN or infinite place from Lua would stay in the object's matrix (and
    // in 47's, for the camera, the rooms and every distance test after it).
    if (!pGeom || !pGeom->m_pBaseGeom || !ModIsFinite(vPos[0]) || !ModIsFinite(vPos[1]) || !ModIsFinite(vPos[2]))
        return;
    // ZActor::SetWorldPosition intentionally calls ZDebugBreak() in the original engine;
    // actors must be repositioned via SetActorWorldPosition (their parent group).
    if (IsGeomType<ZHitman3>(pGeom)) {
        ZHitman3 *pHitman = static_cast<ZHitman3 *>(pGeom);
        float m0[9];
        float vOld[3];
        pHitman->GetRootTM(m0, vOld);
        pHitman->MoveToMatPos(m0, vPos);
        return;
    }
    if (IsGeomType<ZActor>(pGeom) || IsGeomType<ZHM3Actor>(pGeom)) {
        ZActor *pActor = static_cast<ZActor *>(pGeom);
        // The boid that steers the actor keeps its own position: move it too,
        // as the game's teleports do, or the actor is pulled back.
        if (pActor->GetBoid() && pActor->m_pBaseGeom->ParentGroup()) {
            float m0[9];
            float vOld[3];
            pActor->GetActorRootTM(m0, vOld);
            pActor->MoveToMatPos(m0, vPos);
            return;
        }
        if (pActor->m_pBaseGeom->ParentGroup()) {
            pActor->SetActorWorldPosition(vPos);
            return;
        }
        pActor->ZGEOM::SetWorldPosition(vPos);
        return;
    }
    pGeom->SetWorldPosition(vPos);
}

static int LuaWorldSetPos(lua_State *L)
{
    REF rGeom = static_cast<REF>(luaL_checkinteger(L, 1));
    float vPos[3] = {
        static_cast<float>(ModCheckFinite(L, 2)),
        static_cast<float>(ModCheckFinite(L, 3)),
        static_cast<float>(ModCheckFinite(L, 4))
    };
    ZGEOM *pGeom = ModRefToGeom(rGeom);
    if (!pGeom) {
        lua_pushboolean(L, 0);
        return 1;
    }
    MoveGeomWorldPos(pGeom, vPos);
    // An optional yaw in degrees turns the object too (obm.world.set_yaw).
    if (!lua_isnoneornil(L, 5))
        ModSetGeomYaw(pGeom, static_cast<float>(ModCheckFinite(L, 5)));
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaMissionSetCustomRules(lua_State *L)
{
    g_ModLua.bCustomMissionRules = lua_toboolean(L, 1) != 0;
    return 0;
}

static int LuaMissionComplete(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetLevelControl()) {
        bool bPrev = g_ModLua.bCustomMissionRules;
        g_ModLua.bCustomMissionRules = false;
        pGame->GetLevelControl()->MissionCompleted();
        g_ModLua.bCustomMissionRules = bPrev;
    }
    return 0;
}

static int LuaMissionFail(lua_State *L)
{
    // ResourceCollection::GetResourceText copies the key into a 200-byte
    // buffer unchecked, so the reason is cut to fit.
    char szReason[200];
    SDL_strlcpy(szReason, luaL_optstring(L, 1, "Mission Failed"), sizeof(szReason));
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetLevelControl()) {
        bool bPrev = g_ModLua.bCustomMissionRules;
        g_ModLua.bCustomMissionRules = false;
        pGame->GetLevelControl()->MissionFailed(szReason);
        g_ModLua.bCustomMissionRules = bPrev;
    }
    return 0;
}

static int LuaMissionLevelTime(lua_State *L)
{
    lua_pushnumber(L, g_ModLua.fSceneElapsed);
    return 1;
}

// The mission's game clock as the end-of-mission screen shows it: the game
// stores FrameTime's ticks (1/1024 s) as the level time and shows them as
// milliseconds (ZHM3LevelControl::MissionCompleted2, "LevelTime"). It stops
// while the game is paused.
static int LuaMissionGameTime(lua_State *L)
{
    const int32 lTicks = g_pSysInterface ? g_pSysInterface->FrameTime.secs : 0;
    lua_pushnumber(L, lTicks > 0 ? static_cast<double>(lTicks) / 1000.0 : 0.0);
    return 1;
}

static int LuaMissionSetObjectiveText(lua_State *L)
{
    int32 lIndex = static_cast<int32>(luaL_checkinteger(L, 1));
    // The briefing control keeps 6 objectives (m_aszChangedObjectiveTexts).
    luaL_argcheck(L, lIndex >= 1 && lIndex <= 6, 1, "an objective number 1 to 6 expected");
    // ZHM3BriefingControl::ChangeObjectiveText copies the text (or what the
    // locale gives for it) into a 128-byte buffer unchecked; cut to fit.
    char szText[128];
    SDL_strlcpy(szText, luaL_checkstring(L, 2), sizeof(szText));
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetLevelControl())
        pGame->GetLevelControl()->ChangeObjectiveText(lIndex, szText);
    return 0;
}

static int LuaMissionCompleteObjective(lua_State *L)
{
    int32 lIndex = static_cast<int32>(luaL_checkinteger(L, 1));
    luaL_argcheck(L, lIndex >= 1 && lIndex <= 6, 1, "an objective number 1 to 6 expected");
    bool bTick = lua_isnoneornil(L, 2) ? true : (lua_toboolean(L, 2) != 0);
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetLevelControl())
        pGame->GetLevelControl()->CompleteObjective(lIndex, bTick);
    return 0;
}

static int LuaRatingLive(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    if (!pGame || !pGame->GetLevelControl()) {
        lua_pushnil(L);
        return 1;
    }
    char szRating[64] = "";
    bool bSuitLost = false;
    bool bValid = DebugUiMissionRating(szRating, sizeof(szRating), &bSuitLost);
    sStatStruct Stats;
    PortLiveRatingStats(pGame->GetLevelControl(), Stats);
    SRatingReasonSDL aReasons[RATING_REASON_MAX];
    int32 lReasons = DebugUiRatingReasons(aReasons, RATING_REASON_MAX);
    lua_createtable(L, 0, 32);
    lua_pushstring(L, bValid ? szRating : "N/A");
    lua_setfield(L, -2, "rating");
    lua_pushboolean(L, bSuitLost ? 1 : 0);
    lua_setfield(L, -2, "suit_lost");
    lua_pushboolean(L, (bValid && lReasons == 0 && SDL_strcasecmp(szRating, "SILENT ASSASSIN") == 0) ? 1 : 0);
    lua_setfield(L, -2, "silent_assassin");
    lua_pushinteger(L, Stats.lWitnesses);
    lua_setfield(L, -2, "witnesses");
    lua_pushinteger(L, Stats.lBodiesFound);
    lua_setfield(L, -2, "bodies_found");
    lua_pushinteger(L, Stats.lTargetBodiesFound);
    lua_setfield(L, -2, "target_bodies_found");
    lua_pushinteger(L, Stats.lSedatedBodiesFound);
    lua_setfield(L, -2, "sedated_bodies_found");
    lua_pushinteger(L, Stats.lCaughtOnTape);
    lua_setfield(L, -2, "caught_on_tape");
    lua_pushinteger(L, Stats.lCoverBlown);
    lua_setfield(L, -2, "cover_blown");
    lua_pushinteger(L, Stats.lAlarms);
    lua_setfield(L, -2, "alarms");
    lua_pushinteger(L, Stats.lInnocentsKilled);
    lua_setfield(L, -2, "innocents_killed");
    lua_pushinteger(L, Stats.lEnemiesKilled);
    lua_setfield(L, -2, "enemies_killed");
    lua_pushinteger(L, Stats.lPoliceMenKilled);
    lua_setfield(L, -2, "police_killed");
    lua_pushinteger(L, Stats.lTargetsKilled);
    lua_setfield(L, -2, "targets_killed");
    lua_pushinteger(L, Stats.lAccidentKills);
    lua_setfield(L, -2, "accident_kills");
    lua_pushinteger(L, Stats.lFiberwireKills);
    lua_setfield(L, -2, "fiberwire_kills");
    lua_pushinteger(L, Stats.lShotsFired);
    lua_setfield(L, -2, "shots_fired");
    lua_pushinteger(L, Stats.lDisguisesUsed);
    lua_setfield(L, -2, "disguises_used");
    lua_pushinteger(L, Stats.lNotoriety);
    lua_setfield(L, -2, "notoriety");
    lua_pushinteger(L, Stats.lEnemiesWounded);
    lua_setfield(L, -2, "enemies_wounded");
    lua_pushinteger(L, Stats.lEnemiesSedated);
    lua_setfield(L, -2, "enemies_sedated");
    lua_pushinteger(L, Stats.lPoliceMenWounded);
    lua_setfield(L, -2, "police_wounded");
    lua_pushinteger(L, Stats.lInnocentsWounded);
    lua_setfield(L, -2, "innocents_wounded");
    lua_pushinteger(L, Stats.lTargetsWounded);
    lua_setfield(L, -2, "targets_wounded");
    lua_pushinteger(L, Stats.lFriskFailed);
    lua_setfield(L, -2, "frisk_failed");
    lua_pushinteger(L, Stats.lCustomWeaponsLeftOnLevel);
    lua_setfield(L, -2, "items_left");
    lua_pushboolean(L, Stats.lSuitLeftOnLevel ? 1 : 0);
    lua_setfield(L, -2, "suit_left");
    lua_pushinteger(L, Stats.lHeadShots);
    lua_setfield(L, -2, "headshots");
    lua_pushinteger(L, Stats.lBodiesHidden);
    lua_setfield(L, -2, "bodies_hidden");
    lua_createtable(L, lReasons, 0);
    for (int32 i = 0; i < lReasons; i++) {
        lua_createtable(L, 0, 2);
        lua_pushstring(L, aReasons[i].pszName);
        lua_setfield(L, -2, "name");
        lua_pushinteger(L, aReasons[i].lCount);
        lua_setfield(L, -2, "count");
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "reasons");
    return 1;
}

enum {
    MOD_LUA_MAX_MAP_ICONS = 256
};

enum {
    GUIDE_MAX = 256,
    GUIDE_MAX_MESHES = 8
};

// A window or drainpipe guide, the face 47 climbs (four corners in root
// space) and the level's models of it, found by name where they lie: a
// drainpipe's pipe, a window's frame and glass. Most levels draw windows as
// part of their walls, with no model of their own.
struct SGuideModelsSDL {
    REF guide;
    float aCorners[4][3];
    uint32 lNrMeshes;
    REF aMeshes[GUIDE_MAX_MESHES];
};

static struct {
    const ZBaseGeom *pRoot;
    const ZLIST *pList;
    uint32 lNrGuides;
    SGuideModelsSDL aGuides[GUIDE_MAX];
} s_GuideModels;

// How far a model's centre may stand off the guide's bounds (a pipe's
// thickness), and how much bigger than the guide it may be.
static const float GUIDE_MODEL_MARGIN = 40.0f;
static const float GUIDE_MODEL_RADIUS_SCALE = 1.5f;
static const float GUIDE_MODEL_RADIUS_EXTRA = 150.0f;

static ZLIST *GuideList()
{
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    ZLIST *list = static_cast<ZLIST *>(g_pEngineData->m_pRoot->FindGeom("MovementGuideList", 0));
    return list && list->m_pZList ? list : 0;
}

static bool IsClimbGuide(ZGEOM *geom)
{
    if (!geom || !IsGeomType<ZHM3HitmanMovementGuide>(geom) || !geom->m_pBaseGeom)
        return false;
    const ZHM3HitmanMovementGuide *guide = static_cast<ZHM3HitmanMovementGuide *>(geom);
    return guide->m_eGuideType == guide->eWindow || guide->m_eGuideType == guide->eDrainPipe;
}

// The guide's local box: its four vertices, or for a guide made from a model
// (windows) its bounds.
static void GuideLocalBox(const ZHM3HitmanMovementGuide *guide, float *vMin, float *vMax)
{
    const ZBaseGeom *pBase = guide->m_pBaseGeom;
    for (uint32 c = 0; c != 3; c++) {
        vMin[c] = vMax[c] = guide->m_Vertices[c];
        for (uint32 i = 1; i != 4; i++) {
            vMin[c] = SDL_min(vMin[c], guide->m_Vertices[i * 3 + c]);
            vMax[c] = SDL_max(vMax[c], guide->m_Vertices[i * 3 + c]);
        }
    }
    if (vMax[0] - vMin[0] + vMax[1] - vMin[1] + vMax[2] - vMin[2] > 1.0f)
        return;
    for (uint32 c = 0; c != 3; c++) {
        vMin[c] = pBase->m_vCen[c] - pBase->m_vSize[c];
        vMax[c] = pBase->m_vCen[c] + pBase->m_vSize[c];
    }
}

// The box a guide's models stand in, in root space, with its half diagonal,
// and the face 47 climbs: the upright plane through the middle of the box,
// across its thinner horizontal side. A drainpipe's box is the guide's; a
// window guide's is the wall below the sill, so a window's is the opening of
// the same size above it.
static float GuideRootBounds(const ZHM3HitmanMovementGuide *guide, float *vMin, float *vMax, float (*pCorners)[3])
{
    const ZBaseGeom *pBase = guide->m_pBaseGeom;
    float vLocalMin[3];
    float vLocalMax[3];
    GuideLocalBox(guide, vLocalMin, vLocalMax);
    // The local axis nearest the root's up.
    float vOrigin[3];
    SDL_memcpy(vOrigin, vLocalMin, sizeof(vOrigin));
    pBase->GetRootPoint(vOrigin);
    float afLength[3];
    uint32 lUp = 1;
    float fBestUp = -1.0f;
    for (uint32 c = 0; c != 3; c++) {
        float v[3];
        SDL_memcpy(v, vLocalMin, sizeof(v));
        v[c] += 1.0f;
        pBase->GetRootPoint(v);
        const float dx = v[0] - vOrigin[0];
        const float dy = v[1] - vOrigin[1];
        const float dz = v[2] - vOrigin[2];
        afLength[c] = (vLocalMax[c] - vLocalMin[c]) * SDL_sqrtf(dx * dx + dy * dy + dz * dz);
        const float fUp = SDL_fabsf(dy) / SDL_max(SDL_sqrtf(dx * dx + dy * dy + dz * dz), 1e-6f);
        if (fUp > fBestUp) {
            fBestUp = fUp;
            lUp = c;
        }
    }
    if (guide->m_eGuideType == guide->eWindow) {
        const float fHeight = vLocalMax[lUp] - vLocalMin[lUp];
        vLocalMin[lUp] = vLocalMax[lUp];
        vLocalMax[lUp] += fHeight;
    }
    for (uint32 i = 0; i != 8; i++) {
        float v[3];
        for (uint32 c = 0; c != 3; c++)
            v[c] = (i >> c) & 1 ? vLocalMax[c] : vLocalMin[c];
        pBase->GetRootPoint(v);
        for (uint32 c = 0; c != 3; c++) {
            vMin[c] = i ? SDL_min(vMin[c], v[c]) : v[c];
            vMax[c] = i ? SDL_max(vMax[c], v[c]) : v[c];
        }
    }
    const uint32 a = (lUp + 1) % 3;
    const uint32 b = (lUp + 2) % 3;
    const uint32 lThin = afLength[a] <= afLength[b] ? a : b;
    const uint32 lAcross = lThin == a ? b : a;
    for (uint32 i = 0; i != 4; i++) {
        float *v = pCorners[i];
        v[lThin] = 0.5f * (vLocalMin[lThin] + vLocalMax[lThin]);
        v[lAcross] = (i == 1 || i == 2) ? vLocalMax[lAcross] : vLocalMin[lAcross];
        v[lUp] = i >= 2 ? vLocalMax[lUp] : vLocalMin[lUp];
        pBase->GetRootPoint(v);
    }
    const float dx = vMax[0] - vMin[0];
    const float dy = vMax[1] - vMin[1];
    const float dz = vMax[2] - vMin[2];
    return 0.5f * SDL_sqrtf(dx * dx + dy * dy + dz * dz);
}

// Which guides a level model may belong to, by its name: a pipe's to
// drainpipes; a window's, its frame's or its glass to windows (not the wall
// pieces with a window in them, nor lights or chimes). -1 for neither.
static int32 GuideModelKind(const char *pszName)
{
    if (SDL_strcasestr(pszName, "pipe"))
        return ZHM3HitmanMovementGuide::eDrainPipe;
    if (!SDL_strcasestr(pszName, "win") || SDL_strcasestr(pszName, "wind") || SDL_strcasestr(pszName, "wall") ||
        SDL_strcasestr(pszName, "spot") || SDL_strcasestr(pszName, "omni") || SDL_strcasestr(pszName, "light"))
        return -1;
    return ZHM3HitmanMovementGuide::eWindow;
}

static void FindGuideModels(ZLIST *list)
{
    const bool bTrace = SDL_getenv("OPENBLOOD_TRACE_GUIDE_MODELS") != 0;
    s_GuideModels.pRoot = g_pEngineData->m_pRoot->m_pBaseGeom;
    s_GuideModels.pList = list;
    s_GuideModels.lNrGuides = 0;
    float aMin[GUIDE_MAX][3];
    float aMax[GUIDE_MAX][3];
    float aRadius[GUIDE_MAX];
    RefRun run;
    list->m_pZList->RunInitNxtRef(&run);
    for (REF ref = list->m_pZList->RunNxtRef(&run); run._RunPtr && s_GuideModels.lNrGuides < GUIDE_MAX;
        ref = list->m_pZList->RunNxtRef(&run)) {
        ZGEOM *geom = ZGEOM::RefToPtr(ref);
        if (!IsClimbGuide(geom))
            continue;
        const uint32 g = s_GuideModels.lNrGuides++;
        SDL_zero(s_GuideModels.aGuides[g]);
        s_GuideModels.aGuides[g].guide = ref;
        aRadius[g] = GuideRootBounds(static_cast<ZHM3HitmanMovementGuide *>(geom), aMin[g], aMax[g], s_GuideModels.aGuides[g].aCorners);
    }
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        if (!pBase->GetPrimHandle() || !pBase->m_pExtraGeom || !pBase->m_Name)
            continue;
        const int32 lKind = GuideModelKind(pBase->m_Name);
        if (lKind < 0)
            continue;
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (IsGeomType<ZActor>(pGeom) || IsGeomType<ZItem>(pGeom) || IsGeomType<ZHM3HitmanMovementGuide>(pGeom))
            continue;
        float vCen[3];
        SDL_memcpy(vCen, pBase->m_vCen, sizeof(vCen));
        pBase->GetRootPoint(vCen);
        for (uint32 g = 0; g != s_GuideModels.lNrGuides; g++) {
            SGuideModelsSDL *pModels = &s_GuideModels.aGuides[g];
            const ZHM3HitmanMovementGuide *guide = static_cast<ZHM3HitmanMovementGuide *>(ZGEOM::RefToPtr(pModels->guide));
            bool bOn = guide->m_eGuideType == lKind && pModels->lNrMeshes < GUIDE_MAX_MESHES &&
                pBase->m_fRadius <= aRadius[g] * GUIDE_MODEL_RADIUS_SCALE + GUIDE_MODEL_RADIUS_EXTRA;
            for (uint32 c = 0; c != 3 && bOn; c++)
                bOn = vCen[c] >= aMin[g][c] - GUIDE_MODEL_MARGIN && vCen[c] <= aMax[g][c] + GUIDE_MODEL_MARGIN;
            if (!bOn)
                continue;
            pModels->aMeshes[pModels->lNrMeshes++] = pGeom->GetRef();
            if (bTrace)
                SDL_Log("guide models: %s %u model %s", lKind == guide->eWindow ? "window" : "drainpipe", g, pBase->m_Name);
        }
    }
    if (bTrace)
        for (uint32 g = 0; g != s_GuideModels.lNrGuides; g++)
            SDL_Log("guide models: guide %u at %.0f %.0f %.0f size %.0f %.0f %.0f: %u models", g, 0.5f * (aMin[g][0] + aMax[g][0]),
                0.5f * (aMin[g][1] + aMax[g][1]), 0.5f * (aMin[g][2] + aMax[g][2]), aMax[g][0] - aMin[g][0], aMax[g][1] - aMin[g][1],
                aMax[g][2] - aMin[g][2], s_GuideModels.aGuides[g].lNrMeshes);
}

static void UpdateGuideModels(ZLIST *list)
{
    if (s_GuideModels.pRoot != g_pEngineData->m_pRoot->m_pBaseGeom || s_GuideModels.pList != list ||
        (s_GuideModels.lNrGuides && !IsClimbGuide(ZGEOM::RefToPtr(s_GuideModels.aGuides[0].guide))))
        FindGuideModels(list);
}

static const SGuideModelsSDL *GuideModels(REF guide)
{
    for (uint32 g = 0; g != s_GuideModels.lNrGuides; g++)
        if (s_GuideModels.aGuides[g].guide == guide)
            return &s_GuideModels.aGuides[g];
    return 0;
}

// Windows and drainpipes are represented by invisible movement guides. Use the
// registered guides and their world-space bounds even when there is no draw
// mesh; `corners` is the face 47 climbs, `models` the drainpipe's own meshes,
// for highlights.
static int LuaWorldTraversalGuides(lua_State *L)
{
    lua_newtable(L);
    if (!ModHitman())
        return 1;
    ZLIST *list = GuideList();
    if (!list)
        return 1;
    UpdateGuideModels(list);
    RefRun run;
    list->m_pZList->RunInitNxtRef(&run);
    int count = 0;
    for (REF ref = list->m_pZList->RunNxtRef(&run); run._RunPtr; ref = list->m_pZList->RunNxtRef(&run)) {
        ZGEOM *geom = ZGEOM::RefToPtr(ref);
        if (!IsClimbGuide(geom) || !geom->m_pBaseGeom->IsActive())
            continue;
        ZHM3HitmanMovementGuide *guide = static_cast<ZHM3HitmanMovementGuide *>(geom);
        V3 pos;
        SDL_memcpy(pos, guide->m_pBaseGeom->m_vCen, sizeof(pos));
        guide->GetRootPoint(pos);
        lua_createtable(L, 0, 5);
        lua_pushstring(L, guide->m_eGuideType == guide->eWindow ? "window" : "drainpipe");
        lua_setfield(L, -2, "kind");
        lua_pushnumber(L, pos[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, pos[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, pos[2]);
        lua_setfield(L, -2, "z");
        const SGuideModelsSDL *pModels = GuideModels(ref);
        const uint32 lNrModels = pModels ? pModels->lNrMeshes : 0;
        lua_createtable(L, static_cast<int>(lNrModels), 0);
        for (uint32 i = 0; i != lNrModels; i++) {
            lua_pushinteger(L, static_cast<lua_Integer>(pModels->aMeshes[i]));
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        lua_setfield(L, -2, "models");
        lua_createtable(L, pModels ? 4 : 0, 0);
        for (uint32 i = 0; pModels && i != 4; i++) {
            lua_createtable(L, 0, 3);
            lua_pushnumber(L, pModels->aCorners[i][0]);
            lua_setfield(L, -2, "x");
            lua_pushnumber(L, pModels->aCorners[i][1]);
            lua_setfield(L, -2, "y");
            lua_pushnumber(L, pModels->aCorners[i][2]);
            lua_setfield(L, -2, "z");
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        lua_setfield(L, -2, "corners");
        lua_rawseti(L, -2, ++count);
    }
    return 1;
}

OBM_PRIVATE_MEMBER(LuaActionControllerList, ZActionController, ZDistCheck, m_DistCheck);
OBM_PRIVATE_MEMBER(LuaActionArray, ZAction, ActionArray, m_ActionArray);

// obm.world.interactables([max_dist=1000]): the objects with an action 47
// could use, wherever he stands, within max_dist of him: doors, switches,
// elevator panels, the places to put a bomb or an item, items to pick up.
// People, 47 and the items someone carries are left out. An array of
// { ref, x, y, z, dist, pickup }, the position the object's centre.
static int LuaWorldInteractables(lua_State *L)
{
    const float fMaxDist = static_cast<float>(luaL_optnumber(L, 1, 1000.0));
    lua_newtable(L);
    ZHitman3 *pHitman = ModHitman();
    ZActionController *pController = pHitman && g_pEngineData ? ZActionController::GetCurrentController(false) : 0;
    if (!pController)
        return 1;
    float vHitman[3] = { 0.0f, 0.0f, 0.0f };
    pHitman->GetRootPoint(vHitman);
    const ZDistCheck &List = pController->*OBM_PRIVATE(LuaActionControllerList);
    int count = 0;
    for (int32 i = 0; i < List.Count(); i++) {
        ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(List.Get(i)));
        ZGEOM *pGeom = pAction ? pAction->GetBaseGeom() : 0;
        if (!pGeom || !pGeom->m_pBaseGeom || !pGeom->m_pBaseGeom->IsActive() || IsGeomType<ZActor>(pGeom) ||
            IsGeomType<ZHM3Actor>(pGeom) || IsGeomType<ZHitman3>(pGeom))
            continue;
        if (IsGeomType<ZItem>(pGeom) && static_cast<ZItem *>(pGeom)->GetItemOwner())
            continue;
        // The object's actions, any of them shown and enabled.
        ActionArray &Actions = pAction->*OBM_PRIVATE(LuaActionArray);
        bool bUsable = false;
        bool bPickup = false;
        for (uint32 a = 0; a < Actions.Count(); a++) {
            const ZAction *pEntry = Actions[a];
            if (!pEntry || (pEntry->GetActionControl() & (ACTIONCONTROL_Hidden | ACTIONCONTROL_Disabled)))
                continue;
            bUsable = true;
            bPickup = bPickup || pEntry->GetType() == AT_PICKUP || pEntry->GetType() == AT_PICKUP_NOINIT;
        }
        if (!bUsable)
            continue;
        float vPos[3];
        SDL_memcpy(vPos, pGeom->m_pBaseGeom->m_vCen, sizeof(vPos));
        pGeom->GetRootPoint(vPos);
        const float dx = vPos[0] - vHitman[0];
        const float dy = vPos[1] - vHitman[1];
        const float dz = vPos[2] - vHitman[2];
        const float fDist = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(fDist <= fMaxDist))
            continue;
        lua_createtable(L, 0, 6);
        lua_pushinteger(L, static_cast<lua_Integer>(pGeom->GetRef()));
        lua_setfield(L, -2, "ref");
        lua_pushnumber(L, vPos[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, vPos[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, vPos[2]);
        lua_setfield(L, -2, "z");
        lua_pushnumber(L, fDist);
        lua_setfield(L, -2, "dist");
        lua_pushboolean(L, bPickup ? 1 : 0);
        lua_setfield(L, -2, "pickup");
        lua_rawseti(L, -2, ++count);
    }
    return 1;
}

// obm.world.map_icons(): the pause map's live icons (what the map shows on
// the current difficulty, 47 and the legend left out): an array of { kind,
// role, ref, x, y, z, fx, fz }. kind is "person", "dead", "target",
// "point_of_interest" or "exit" (with { navigation = true } also "stairs",
// "stairs_up", "stairs_down", "ladder", "elevator", "sewer", "power_switch",
// "vehicle", "helicopter", "pickup", "guard_quarters" and "ica"); role, for
// people and bodies, "guard", "police", "civilian", "vip", "target" or
// "optional_target"; fx, fz the ground direction the icon's object faces;
// current true for the icons on the map 47 is on (his floor).
static int LuaWorldMapIcons(lua_State *L)
{
    static SMapIconSDL s_aIcons[MOD_LUA_MAX_MAP_ICONS];
    bool bNavigation = false;
    bool bAnimals = false;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "navigation");
        bNavigation = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 1, "animals");
        bAnimals = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
    }
    const int32 lCount = MapIconsGather(s_aIcons, MOD_LUA_MAX_MAP_ICONS, bNavigation, bAnimals);
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        const SMapIconSDL &Icon = s_aIcons[i];
        float fX;
        float fZ;
        GroundFacing(Icon.pGeom, Icon.vPosition, &fX, &fZ);
        lua_createtable(L, 0, 10);
        lua_pushinteger(L, Icon.lType);
        lua_setfield(L, -2, "type_id");
        lua_pushstring(L, MapIconKindName(Icon.lKind));
        lua_setfield(L, -2, "kind");
        lua_pushstring(L, MapIconRoleName(Icon.lRole));
        lua_setfield(L, -2, "role");
        lua_pushinteger(L, static_cast<lua_Integer>(Icon.pGeom->GetRef()));
        lua_setfield(L, -2, "ref");
        lua_pushnumber(L, Icon.vPosition[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, Icon.vPosition[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, Icon.vPosition[2]);
        lua_setfield(L, -2, "z");
        lua_pushnumber(L, fX);
        lua_setfield(L, -2, "fx");
        lua_pushnumber(L, fZ);
        lua_setfield(L, -2, "fz");
        lua_pushboolean(L, Icon.bCurrent ? 1 : 0);
        lua_setfield(L, -2, "current");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

// Whether 47's outfit carries the weapon openly, as ZHitman3::
// DressPropertyIsWeaponsAllowed asks, but without that check's exemption for
// the fibre wire: Reprisal marks the wire as illegal too. The remote control
// is never a weapon.
static bool OutfitAllowsWeapon(ZHitman3 *pHitman, ZItemWeapon *pWeapon)
{
    if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3RemoteControl)
        return true;
    ZHM3HmAs *pSuit = pHitman->GetCurrentSuit();
    if (!pSuit)
        return false;
    RefRun RRun;
    pSuit->GetWeaponsAllowed().RunInitNxtRef(&RRun);
    for (REF rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun); RRun._RunPtr; rRef = pSuit->GetWeaponsAllowed().RunNxtRef(&RRun)) {
        if (ZGEOM::RefToPtr(rRef) == pWeapon->GetWeaponTemplate())
            return true;
    }
    return false;
}

// obm.world.map_labels(): the pause map's room and area names: an array of
// { text, x, y, z, current }, current for the labels on 47's map (floor).
static int LuaWorldMapLabels(lua_State *L)
{
    static SMapLabelSDL s_aLabels[MOD_LUA_MAX_MAP_ICONS];
    const int32 lCount = MapLabelsGather(s_aLabels, MOD_LUA_MAX_MAP_ICONS);
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        const SMapLabelSDL &Label = s_aLabels[i];
        lua_createtable(L, 0, 5);
        lua_pushstring(L, Label.szText);
        lua_setfield(L, -2, "text");
        lua_pushnumber(L, Label.vPosition[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, Label.vPosition[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, Label.vPosition[2]);
        lua_setfield(L, -2, "z");
        lua_pushboolean(L, Label.bCurrent ? 1 : 0);
        lua_setfield(L, -2, "current");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

// obm.rating.display(): the built-in rating mod's settings
// (port/builtin_mods/rating), whether the live rating shows and its details,
// so a HUD mod that draws the rating itself follows them.
static int LuaRatingDisplay(lua_State *L)
{
    const SModSettingDef *pShow = ModManagerFindSetting("openblood.rating", "show");
    const SModSettingDef *pDetails = ModManagerFindSetting("openblood.rating", "details");
    const bool bShow = pShow && pShow->bValueBool;
    lua_pushboolean(L, bShow ? 1 : 0);
    lua_pushboolean(L, bShow && pDetails && pDetails->bValueBool ? 1 : 0);
    return 2;
}

// --- Custom Levels & JSON Loading ---

static int LuaLevelActive(lua_State *L)
{
    const SModLevelDef *pLvl = ModManagerActiveCustomLevel();
    if (pLvl)
        lua_pushstring(L, pLvl->szId);
    else
        lua_pushnil(L);
    return 1;
}

static int LuaLevelInfo(lua_State *L)
{
    const SModLevelDef *pLvl = ModManagerActiveCustomLevel();
    if (!pLvl) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 6);
    lua_pushstring(L, pLvl->szId);
    lua_setfield(L, -2, "id");
    lua_pushstring(L, pLvl->szMission);
    lua_setfield(L, -2, "mission");
    lua_pushstring(L, pLvl->szTitle);
    lua_setfield(L, -2, "title");
    lua_pushstring(L, pLvl->szBaseScene);
    lua_setfield(L, -2, "base_scene");
    lua_pushstring(L, pLvl->szBriefing);
    lua_setfield(L, -2, "briefing");
    lua_pushstring(L, pLvl->szModId);
    lua_setfield(L, -2, "mod_id");
    return 1;
}

static int LuaLevelLoadJson(lua_State *L)
{
    const char *pszRel = luaL_checkstring(L, 1);
    size_t lSize = 0;
    void *pData = ModVfsReadFile(pszRel, &lSize);
    if (!pData) {
        lua_pushnil(L);
        return 1;
    }
    SModJson *pJson = ModJsonParse(static_cast<const char *>(pData), lSize);
    SDL_free(pData);
    if (!pJson) {
        lua_pushnil(L);
        return 1;
    }
    PushJsonToLua(L, pJson);
    ModJsonFree(pJson);
    return 1;
}

// --- Difficulty / AI Rebalance API ---

static int LuaDifficultyGet(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    if (!pGame || !pGame->GetLevelLinking()) {
        lua_pushnil(L);
        return 1;
    }
    int32 lDiff = pGame->GetLevelLinking()->GetDifficulty();
    sDifficultySettings S = pGame->GetDifficultySettings();
    lua_createtable(L, 0, 24);
    lua_pushinteger(L, lDiff);
    lua_setfield(L, -2, "level");
    lua_pushnumber(L, S.fstanddowntime);
    lua_setfield(L, -2, "stand_down_time");
    lua_pushnumber(L, S.fseethroughdisguisedistance);
    lua_setfield(L, -2, "see_through_disguise_distance");
    lua_pushnumber(L, S.fseethroughdisguisespeed);
    lua_setfield(L, -2, "see_through_disguise_speed");
    lua_pushnumber(L, S.frunsuspiciousrange);
    lua_setfield(L, -2, "run_suspicious_range");
    lua_pushnumber(L, S.faccuracymodifier);
    lua_setfield(L, -2, "accuracy_modifier");
    lua_pushnumber(L, S.frofmultiplier);
    lua_setfield(L, -2, "rof_multiplier");
    lua_pushnumber(L, S.faimspeed);
    lua_setfield(L, -2, "aim_speed");
    lua_pushnumber(L, S.fshothearingrange);
    lua_setfield(L, -2, "shot_hearing_range");
    lua_pushnumber(L, S.fscreamhearingrange);
    lua_setfield(L, -2, "scream_hearing_range");
    lua_pushnumber(L, S.fcheckfootstepsbehindrange);
    lua_setfield(L, -2, "footsteps_behind_range");
    lua_pushnumber(L, S.factorrelaxedvisionrange);
    lua_setfield(L, -2, "relaxed_vision_range");
    lua_pushnumber(L, S.factorrelaxedfov);
    lua_setfield(L, -2, "relaxed_fov");
    lua_pushnumber(L, S.factoralertvisionrange);
    lua_setfield(L, -2, "alert_vision_range");
    lua_pushnumber(L, S.factoralertfov);
    lua_setfield(L, -2, "alert_fov");
    lua_pushnumber(L, S.flockpicktimemultiplier);
    lua_setfield(L, -2, "lockpick_time_multiplier");
    lua_pushinteger(L, S.ihitmanhitpoints);
    lua_setfield(L, -2, "hitman_hp");
    lua_pushinteger(L, S.iguardhitpoints);
    lua_setfield(L, -2, "guard_hp");
    lua_pushinteger(L, S.icivilianhitpoints);
    lua_setfield(L, -2, "civilian_hp");
    lua_pushinteger(L, S.itargethitpoints);
    lua_setfield(L, -2, "target_hp");
    lua_pushboolean(L, S.bheadshotsagainsthitman != 0 ? 1 : 0);
    lua_setfield(L, -2, "headshots_against_hitman");
    lua_pushnumber(L, S.fmoneymultiplier);
    lua_setfield(L, -2, "money_multiplier");
    return 1;
}

static void ReadDiffFloat(lua_State *L, const char *pszKey, int32 lSlot, SDifficultyOverride *pOut, float *pDst)
{
    lua_Number fValue = 0.0;
    if (ModReadNumberField(L, 1, pszKey, &fValue) && ModIsFinite(fValue)) {
        *pDst = static_cast<float>(fValue);
        pOut->bHas[lSlot] = true;
    }
}

static void ReadDiffInt(lua_State *L, const char *pszKey, int32 lSlot, SDifficultyOverride *pOut, int *pDst)
{
    // A number with a fraction (100.5) is floored, where lua_tointeger gave 0;
    // the value is kept in the int range.
    lua_Number fValue = 0.0;
    if (ModReadNumberField(L, 1, pszKey, &fValue) && ModIsFinite(fValue)) {
        *pDst = static_cast<int>(SDL_clamp(SDL_floor(fValue), -2147483648.0, 2147483647.0));
        pOut->bHas[lSlot] = true;
    }
}

static void ReadDiffBool(lua_State *L, const char *pszKey, int32 lSlot, SDifficultyOverride *pOut, unsigned char *pDst)
{
    lua_getfield(L, 1, pszKey);
    if (lua_isboolean(L, -1)) {
        *pDst = lua_toboolean(L, -1) ? 1 : 0;
        pOut->bHas[lSlot] = true;
    }
    lua_pop(L, 1);
}

// Copies the fields of Src that pbHas marks (in obm.difficulty.set's slot
// order) into pDst.
static void CopyDifficultyFields(sDifficultySettings *pDst, const sDifficultySettings &Src, const bool *pbHas)
{
    if (pbHas[0])
        pDst->fstanddowntime = Src.fstanddowntime;
    if (pbHas[1])
        pDst->fseethroughdisguisedistance = Src.fseethroughdisguisedistance;
    if (pbHas[2])
        pDst->fseethroughdisguisespeed = Src.fseethroughdisguisespeed;
    if (pbHas[3])
        pDst->frunsuspiciousrange = Src.frunsuspiciousrange;
    if (pbHas[4])
        pDst->faccuracymodifier = Src.faccuracymodifier;
    if (pbHas[5])
        pDst->frofmultiplier = Src.frofmultiplier;
    if (pbHas[6])
        pDst->faimspeed = Src.faimspeed;
    if (pbHas[7])
        pDst->fshothearingrange = Src.fshothearingrange;
    if (pbHas[8])
        pDst->fscreamhearingrange = Src.fscreamhearingrange;
    if (pbHas[9])
        pDst->fcheckfootstepsbehindrange = Src.fcheckfootstepsbehindrange;
    if (pbHas[10])
        pDst->factorrelaxedvisionrange = Src.factorrelaxedvisionrange;
    if (pbHas[11])
        pDst->factorrelaxedfov = Src.factorrelaxedfov;
    if (pbHas[12])
        pDst->factoralertvisionrange = Src.factoralertvisionrange;
    if (pbHas[13])
        pDst->factoralertfov = Src.factoralertfov;
    if (pbHas[14])
        pDst->flockpicktimemultiplier = Src.flockpicktimemultiplier;
    if (pbHas[15])
        pDst->ihitmanhitpoints = Src.ihitmanhitpoints;
    if (pbHas[16])
        pDst->iguardhitpoints = Src.iguardhitpoints;
    if (pbHas[17])
        pDst->icivilianhitpoints = Src.icivilianhitpoints;
    if (pbHas[18])
        pDst->itargethitpoints = Src.itargethitpoints;
    if (pbHas[19])
        pDst->bheadshotsagainsthitman = Src.bheadshotsagainsthitman;
    if (pbHas[20])
        pDst->fmoneymultiplier = Src.fmoneymultiplier;
}

static int LuaDifficultySet(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    SDifficultyOverride Staged;
    SDL_zero(Staged);
    sDifficultySettings &V = Staged.Values;
    ReadDiffFloat(L, "stand_down_time", 0, &Staged, &V.fstanddowntime);
    ReadDiffFloat(L, "see_through_disguise_distance", 1, &Staged, &V.fseethroughdisguisedistance);
    ReadDiffFloat(L, "see_through_disguise_speed", 2, &Staged, &V.fseethroughdisguisespeed);
    ReadDiffFloat(L, "run_suspicious_range", 3, &Staged, &V.frunsuspiciousrange);
    ReadDiffFloat(L, "accuracy_modifier", 4, &Staged, &V.faccuracymodifier);
    ReadDiffFloat(L, "rof_multiplier", 5, &Staged, &V.frofmultiplier);
    ReadDiffFloat(L, "aim_speed", 6, &Staged, &V.faimspeed);
    ReadDiffFloat(L, "shot_hearing_range", 7, &Staged, &V.fshothearingrange);
    ReadDiffFloat(L, "scream_hearing_range", 8, &Staged, &V.fscreamhearingrange);
    ReadDiffFloat(L, "footsteps_behind_range", 9, &Staged, &V.fcheckfootstepsbehindrange);
    ReadDiffFloat(L, "relaxed_vision_range", 10, &Staged, &V.factorrelaxedvisionrange);
    ReadDiffFloat(L, "relaxed_fov", 11, &Staged, &V.factorrelaxedfov);
    ReadDiffFloat(L, "alert_vision_range", 12, &Staged, &V.factoralertvisionrange);
    ReadDiffFloat(L, "alert_fov", 13, &Staged, &V.factoralertfov);
    ReadDiffFloat(L, "lockpick_time_multiplier", 14, &Staged, &V.flockpicktimemultiplier);
    ReadDiffInt(L, "hitman_hp", 15, &Staged, &V.ihitmanhitpoints);
    ReadDiffInt(L, "guard_hp", 16, &Staged, &V.iguardhitpoints);
    ReadDiffInt(L, "civilian_hp", 17, &Staged, &V.icivilianhitpoints);
    ReadDiffInt(L, "target_hp", 18, &Staged, &V.itargethitpoints);
    ReadDiffBool(L, "headshots_against_hitman", 19, &Staged, &V.bheadshotsagainsthitman);
    ReadDiffFloat(L, "money_multiplier", 20, &Staged, &V.fmoneymultiplier);
    g_ModLua.Difficulty.bActive = true;
    CopyDifficultyFields(&g_ModLua.Difficulty.Values, V, Staged.bHas);
    for (int32 i = 0; i < 21; i++) {
        if (Staged.bHas[i])
            g_ModLua.Difficulty.bHas[i] = true;
    }
    return 0;
}

static int LuaDifficultyReset(lua_State *)
{
    SDL_zero(g_ModLua.Difficulty);
    return 0;
}

static int LuaWorldNearbyGeoms(lua_State *L)
{
    float fMaxDist = static_cast<float>(luaL_optnumber(L, 1, 1500.0));
    lua_newtable(L);
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || !g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    float vPlayer[3] = { 0.0f, 0.0f, 0.0f };
    pHitman->GetRootPoint(vPlayer);
    int32 lIdx = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && lIdx <= 64;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        if (!pBase->m_Name || !pBase->GetPrimHandle())
            continue;
        float vPos[3] = { 0.0f, 0.0f, 0.0f };
        pBase->GetRootPoint(vPos);
        float dx = vPos[0] - vPlayer[0];
        float dy = vPos[1] - vPlayer[1];
        float dz = vPos[2] - vPlayer[2];
        float fDist = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
        if (fDist <= fMaxDist) {
            lua_createtable(L, 0, 5);
            lua_pushstring(L, pBase->m_Name);
            lua_setfield(L, -2, "name");
            lua_pushnumber(L, fDist);
            lua_setfield(L, -2, "dist");
            lua_pushnumber(L, vPos[0]);
            lua_setfield(L, -2, "x");
            lua_pushnumber(L, vPos[1]);
            lua_setfield(L, -2, "y");
            lua_pushnumber(L, vPos[2]);
            lua_setfield(L, -2, "z");
            lua_rawseti(L, -2, lIdx++);
        }
    }
    return 1;
}

// --- Weapons, Ballistics & Gadgets ---

struct SWeaponTemplateAccess : ZItemTemplateWeapon {
    static float &Damage(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fDamageMultiplier; }
    static float &Impact(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fImpact; }
    static float &Precision(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fPrecisionDeg; }
    static float &ShotTime(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fTimeBetweenShot; }
    static float &NearRange(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fNearRange; }
    static float &FarRange(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fFarRange; }
    static float &Velocity(ZItemTemplateWeapon *p) { return static_cast<SWeaponTemplateAccess *>(p)->m_fMuzzleVelocity; }
};

static ZItemTemplateWeapon *FindWeaponTemplate(lua_State *L, int idx)
{
    if (lua_isinteger(L, idx)) {
        ZGEOM *pG = ModRefToGeom(lua_tointeger(L, idx));
        if (pG && IsGeomType<ZItemTemplateWeapon>(pG))
            return static_cast<ZItemTemplateWeapon *>(pG);
        if (pG && IsGeomType<ZItemWeapon>(pG))
            return static_cast<ZItemWeapon *>(pG)->GetWeaponTemplate();
        return 0;
    }
    const char *pszPat = luaL_checkstring(L, idx);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pG = pBase->m_pExtraGeom;
        if (pG && IsGeomType<ZItemTemplateWeapon>(pG) && pBase->m_Name && SDL_strcasestr(pBase->m_Name, pszPat))
            return static_cast<ZItemTemplateWeapon *>(pG);
    }
    return 0;
}

static int LuaWeaponsList(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int32 n = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pG = pBase->m_pExtraGeom;
        if (!pG || !IsGeomType<ZItemTemplateWeapon>(pG))
            continue;
        ZItemTemplateWeapon *pW = static_cast<ZItemTemplateWeapon *>(pG);
        lua_createtable(L, 0, 7);
        lua_pushinteger(L, static_cast<lua_Integer>(pW->GetRef()));
        lua_setfield(L, -2, "ref");
        lua_pushstring(L, BaseGeomName(pW->m_pBaseGeom));
        lua_setfield(L, -2, "name");
        lua_pushnumber(L, SWeaponTemplateAccess::Damage(pW));
        lua_setfield(L, -2, "damage");
        lua_pushnumber(L, SWeaponTemplateAccess::Impact(pW));
        lua_setfield(L, -2, "impact");
        lua_pushnumber(L, SWeaponTemplateAccess::Precision(pW));
        lua_setfield(L, -2, "spread");
        lua_pushnumber(L, SWeaponTemplateAccess::ShotTime(pW));
        lua_setfield(L, -2, "shot_time");
        lua_pushnumber(L, SWeaponTemplateAccess::FarRange(pW));
        lua_setfield(L, -2, "range");
        lua_rawseti(L, -2, n++);
    }
    return 1;
}

static int LuaWeaponsSetStats(lua_State *L)
{
    if (!lua_isinteger(L, 1))
        luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    float afVal[7];
    bool abHas[7];
    abHas[0] = ModReadFloatField(L, 2, "damage", &afVal[0]);
    abHas[1] = ModReadFloatField(L, 2, "impact", &afVal[1]);
    abHas[2] = ModReadFloatField(L, 2, "spread", &afVal[2]);
    abHas[3] = ModReadFloatField(L, 2, "shot_time", &afVal[3]);
    abHas[4] = ModReadFloatField(L, 2, "near_range", &afVal[4]);
    abHas[5] = ModReadFloatField(L, 2, "range", &afVal[5]);
    abHas[6] = ModReadFloatField(L, 2, "velocity", &afVal[6]);
    ZItemTemplateWeapon *pW = FindWeaponTemplate(L, 1);
    if (!pW) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (abHas[0])
        SWeaponTemplateAccess::Damage(pW) = afVal[0];
    if (abHas[1])
        SWeaponTemplateAccess::Impact(pW) = afVal[1];
    if (abHas[2])
        SWeaponTemplateAccess::Precision(pW) = afVal[2];
    if (abHas[3])
        SWeaponTemplateAccess::ShotTime(pW) = afVal[3];
    if (abHas[4])
        SWeaponTemplateAccess::NearRange(pW) = afVal[4];
    if (abHas[5])
        SWeaponTemplateAccess::FarRange(pW) = afVal[5];
    if (abHas[6])
        SWeaponTemplateAccess::Velocity(pW) = afVal[6];
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaWorldExplode(lua_State *L)
{
    float x = static_cast<float>(ModCheckFinite(L, 1));
    float y = static_cast<float>(ModCheckFinite(L, 2));
    float z = static_cast<float>(ModCheckFinite(L, 3));
    float fRadius = static_cast<float>(ModOptFinite(L, 4, 450.0));
    float fDamage = static_cast<float>(ModOptFinite(L, 5, 120.0));
    float fForce = static_cast<float>(ModOptFinite(L, 6, 35.0));
    int32 lHit = 0;
    if (!(fRadius > 0.0f)) {
        lua_pushinteger(L, 0);
        return 1;
    }
    ZHitman3 *pHitman = ModHitman();
    REF rKiller = pHitman ? pHitman->GetRef() : 0;
    if (g_pEngineData && g_pEngineData->m_pRoot) {
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pG = pBase->m_pExtraGeom;
            if (!pG || IsGeomType<ZHitman3>(pG) || !IsGeomType<ZHM3Actor>(pG))
                continue;
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pG);
            if (PortModActorInvulnerable(pActor->GetRef()))
                continue;
            float vP[3] = { 0, 0, 0 };
            pActor->GetRootPoint(vP);
            float dx = vP[0] - x, dy = vP[1] - y, dz = vP[2] - z;
            float d = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
            if (d <= fRadius) {
                float fFalloff = 1.0f - (d / fRadius);
                float vDir[3] = { d > 1.0f ? dx / d : 0.0f, 0.45f, d > 1.0f ? dz / d : 1.0f };
                float vHit[3] = { x, y, z };
                if (fDamage * fFalloff >= pActor->m_fHitpoints) {
                    pActor->DieByForce(vHit, vDir, fForce * (0.4f + fFalloff), rKiller);
                } else {
                    pActor->TakeDamage(fDamage * fFalloff);
                }
                lHit++;
            }
        }
    }
    const float vCenter[3] = { x, y, z };
    PortModOnExplosion(vCenter, fRadius, 0);
    g_ModLua.fShakeIntensity = SDL_max(g_ModLua.fShakeIntensity, 10.0f);
    g_ModLua.fShakeTimer = SDL_max(g_ModLua.fShakeTimer, 0.45f);
    lua_pushinteger(L, lHit);
    return 1;
}

static int LuaWorldDistract(lua_State *L)
{
    float x = static_cast<float>(luaL_checknumber(L, 1));
    float y = static_cast<float>(luaL_checknumber(L, 2));
    float z = static_cast<float>(luaL_checknumber(L, 3));
    float fRadius = static_cast<float>(luaL_optnumber(L, 4, 800.0));
    int32 lAlerted = 0;
    if (g_pEngineData && g_pEngineData->m_pRoot) {
        ZMSG lMsg = ScriptEngine::GetRegisterZMessageID("Investigate");
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pG = pBase->m_pExtraGeom;
            if (!pG || IsGeomType<ZHitman3>(pG) || !IsGeomType<ZHM3Actor>(pG))
                continue;
            ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pG);
            if (pActor->IsDead())
                continue;
            float vP[3] = { 0, 0, 0 };
            pActor->GetRootPoint(vP);
            float dx = vP[0] - x, dy = vP[1] - y, dz = vP[2] - z;
            if (SDL_sqrtf(dx * dx + dy * dy + dz * dz) <= fRadius) {
                if (lMsg)
                    ScriptEngine::SendCommand(pActor->GetRef(), lMsg, 0, 0);
                lAlerted++;
            }
        }
    }
    lua_pushinteger(L, lAlerted);
    return 1;
}

// --- AI Patrols & Custom Dialogue ---

static int LuaAiTeleport(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    float vPos[3] = {
        static_cast<float>(ModCheckFinite(L, 2)),
        static_cast<float>(ModCheckFinite(L, 3)),
        static_cast<float>(ModCheckFinite(L, 4))
    };
    ZGEOM *pG = ModRefToGeom(rActor);
    if (!pG) {
        lua_pushboolean(L, 0);
        return 1;
    }
    MoveGeomWorldPos(pG, vPos);
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaAiSetPatrol(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    luaL_checktype(L, 2, LUA_TTABLE);
    float fSpeed = static_cast<float>(luaL_optnumber(L, 3, 140.0));
    SModPatrol P;
    SDL_zero(P);
    P.rActor = rActor;
    P.fSpeed = fSpeed;
    lua_Integer lLen = luaL_len(L, 2);
    for (lua_Integer i = 1; i <= lLen && P.lPointCount < MOD_LUA_MAX_PATROL_PTS; i++) {
        lua_rawgeti(L, 2, i);
        if (lua_istable(L, -1)) {
            lua_getfield(L, -1, "x");
            float x = static_cast<float>(luaL_optnumber(L, -1, 0));
            lua_pop(L, 1);
            lua_getfield(L, -1, "y");
            float y = static_cast<float>(luaL_optnumber(L, -1, 0));
            lua_pop(L, 1);
            lua_getfield(L, -1, "z");
            float z = static_cast<float>(luaL_optnumber(L, -1, 0));
            lua_pop(L, 1);
            lua_getfield(L, -1, "wait");
            float w = static_cast<float>(luaL_optnumber(L, -1, 1.5));
            lua_pop(L, 1);
            P.avPoints[P.lPointCount][0] = x;
            P.avPoints[P.lPointCount][1] = y;
            P.avPoints[P.lPointCount][2] = z;
            P.afWait[P.lPointCount] = w;
            P.lPointCount++;
        }
        lua_pop(L, 1);
    }
    P.bActive = P.lPointCount >= 2;
    // opts.pathfind: the person walks (or with opts.run runs) between the
    // points with the pathfinder, as obm.ai.go_to does (modluaactors.cpp).
    bool bPathfind = false;
    bool bRun = false;
    if (lua_istable(L, 4)) {
        lua_getfield(L, 4, "pathfind");
        bPathfind = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 4, "run");
        bRun = lua_toboolean(L, -1) != 0;
        lua_pop(L, 2);
    }
    if (bPathfind) {
        for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
            if (g_ModLua.aPatrols[i].rActor == rActor)
                SDL_zero(g_ModLua.aPatrols[i]);
        }
        ZGEOM *pActor = ModRefToGeom(rActor);
        const bool bOk = pActor && IsGeomType<ZHM3Actor>(pActor) &&
            ModLuaSetPathPatrol(rActor, P.avPoints, P.afWait, P.lPointCount, bRun);
        lua_pushboolean(L, bOk ? 1 : 0);
        return 1;
    }
    ModLuaClearPathPatrol(rActor);
    int32 lSlot = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        if (g_ModLua.aPatrols[i].bActive && g_ModLua.aPatrols[i].rActor == rActor) {
            lSlot = i;
            break;
        }
        if (!g_ModLua.aPatrols[i].bActive && lSlot < 0)
            lSlot = i;
    }
    if (lSlot < 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    g_ModLua.aPatrols[lSlot] = P;
    lua_pushboolean(L, P.bActive ? 1 : 0);
    return 1;
}

static int LuaAiClearPatrol(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        if (g_ModLua.aPatrols[i].bActive && g_ModLua.aPatrols[i].rActor == rActor)
            SDL_zero(g_ModLua.aPatrols[i]);
    }
    ModLuaClearPathPatrol(rActor);
    return 0;
}

static int LuaDialogueSay(lua_State *L)
{
    const char *pszSpeaker = luaL_checkstring(L, 1);
    const char *pszText = luaL_checkstring(L, 2);
    const char *pszWav = luaL_optstring(L, 3, "");
    float fDur = static_cast<float>(luaL_optnumber(L, 4, 4.5));
    SDL_strlcpy(g_ModLua.szDialogSpeaker, pszSpeaker, sizeof(g_ModLua.szDialogSpeaker));
    SDL_strlcpy(g_ModLua.szDialogText, pszText, sizeof(g_ModLua.szDialogText));
    g_ModLua.fDialogTimer = fDur > 0.2f ? fDur : 3.0f;
    if (pszWav && pszWav[0]) {
        size_t lSz = 0;
        void *pData = ModVfsReadFile(pszWav, &lSz);
        if (pData) {
            SoundModPlayWav(pData, lSz, 0.9f, false);
            SDL_free(pData);
        }
    }
    return 0;
}

static int LuaPhysicsRagdoll(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    float fx = static_cast<float>(ModOptFinite(L, 2, 0.0));
    float fy = static_cast<float>(ModOptFinite(L, 3, 1.0));
    float fz = static_cast<float>(ModOptFinite(L, 4, 0.0));
    float fForce = static_cast<float>(ModOptFinite(L, 5, 25.0));
    ZGEOM *pG = ModRefToGeom(rActor);
    if (!pG || !IsGeomType<ZHM3Actor>(pG)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pG);
    float vPos[3] = { 0, 0, 0 };
    pActor->GetRootPoint(vPos);
    float vDir[3] = { fx, fy, fz };
    ZHitman3 *pHitman = ModHitman();
    REF rKiller = pHitman ? pHitman->GetRef() : 0;
    pActor->DieByForce(vPos, vDir, fForce, rKiller);
    lua_pushboolean(L, 1);
    return 1;
}

bool PerformWorldRaycast(const float vStart[3], const float vEnd[3],
    float vOutHit[3], float vOutNorm[3], float *pfOutDist,
    REF *prOutGeom, char *pszOutName, size_t lNameSize, bool *pbOutActor)
{
    float dx = vEnd[0] - vStart[0];
    float dy = vEnd[1] - vStart[1];
    float dz = vEnd[2] - vStart[2];
    float fMaxDist = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
    if (fMaxDist < 0.01f)
        return false;
    float vDir[3] = { dx / fMaxDist, dy / fMaxDist, dz / fMaxDist };
    bool bHit = false;
    float fBestDist = fMaxDist;
    float vBestPos[3] = { vEnd[0], vEnd[1], vEnd[2] };
    float vBestNorm[3] = { 0.0f, 1.0f, 0.0f };
    REF rBestGeom = 0;
    char szBestName[128] = "";
    bool bBestActor = false;

    // 1. Engine static + dynamic geometry collision (walls, floors, doors, objects).
    if (g_pEngineData && g_pEngineData->m_pRoot) {
        COLI Coli;
        Coli.lp[0] = vStart[0];
        Coli.lp[1] = vStart[1];
        Coli.lp[2] = vStart[2];
        Coli.ln[0] = dx;
        Coli.ln[1] = dy;
        Coli.ln[2] = dz;
        Coli.t = 1.0f;
        Coli.m_bBothSides = true;
        if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Sight, -1, true, true)) {
            float d = Coli.t * fMaxDist;
            if (d >= 0.0f && d < fBestDist) {
                bHit = true;
                fBestDist = d;
                vBestPos[0] = Coli.cp[0];
                vBestPos[1] = Coli.cp[1];
                vBestPos[2] = Coli.cp[2];
                Coli.Normal(vBestNorm);
                rBestGeom = Coli.ColiRef;
                if (ZGEOM *pHitG = ModRefToGeom(rBestGeom)) {
                    if (pHitG->m_pBaseGeom && pHitG->m_pBaseGeom->Name())
                        SDL_strlcpy(szBestName, pHitG->m_pBaseGeom->Name(), sizeof(szBestName));
                    bBestActor = IsGeomType<ZHM3Actor>(pHitG) || IsGeomType<ZActor>(pHitG);
                }
            }
        }
    }

    // 2. The ray against the capsules of living actors.
    if (g_pEngineData && g_pEngineData->m_pRoot) {
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pG = pBase->m_pExtraGeom;
            if (!pG || !IsGeomType<ZHM3Actor>(pG) || IsGeomType<ZHitman3>(pG))
                continue;
            float vP[3] = { 0, 0, 0 };
            pG->GetRootPoint(vP);
            float cx = vP[0], cy = vP[1] + 95.0f, cz = vP[2];
            float ox = cx - vStart[0], oy = cy - vStart[1], oz = cz - vStart[2];
            float proj = ox * vDir[0] + oy * vDir[1] + oz * vDir[2];
            if (proj < 10.0f || proj >= fBestDist)
                continue;
            float px = vStart[0] + vDir[0] * proj - cx;
            float py = (vStart[1] + vDir[1] * proj - cy) * 0.45f; // capsule stretch along Y
            float pz = vStart[2] + vDir[2] * proj - cz;
            if (px * px + py * py + pz * pz <= 42.0f * 42.0f) {
                bHit = true;
                fBestDist = proj;
                vBestPos[0] = vStart[0] + vDir[0] * proj;
                vBestPos[1] = vStart[1] + vDir[1] * proj;
                vBestPos[2] = vStart[2] + vDir[2] * proj;
                vBestNorm[0] = -vDir[0];
                vBestNorm[1] = 0.0f;
                vBestNorm[2] = -vDir[2];
                rBestGeom = pG->GetRef();
                SDL_strlcpy(szBestName, pBase->Name() ? pBase->Name() : "Actor", sizeof(szBestName));
                bBestActor = true;
            }
        }
    }

    // 3. Ray vs. standalone spawned .glb props.
    float fPropDist = fBestDist;
    float vPropNorm[3] = { 0, 1, 0 };
    char szPropId[64] = "";
    if (ModPropsRaycast(vStart, vDir, fBestDist, &fPropDist, vPropNorm, szPropId, sizeof(szPropId))) {
        bHit = true;
        fBestDist = fPropDist;
        vBestPos[0] = vStart[0] + vDir[0] * fPropDist;
        vBestPos[1] = vStart[1] + vDir[1] * fPropDist;
        vBestPos[2] = vStart[2] + vDir[2] * fPropDist;
        SDL_memcpy(vBestNorm, vPropNorm, 12);
        rBestGeom = 0;
        SDL_snprintf(szBestName, sizeof(szBestName), "prop:%s", szPropId);
        bBestActor = false;
    }

    if (bHit) {
        if (vOutHit)
            SDL_memcpy(vOutHit, vBestPos, 12);
        if (vOutNorm)
            SDL_memcpy(vOutNorm, vBestNorm, 12);
        if (pfOutDist)
            *pfOutDist = fBestDist;
        if (prOutGeom)
            *prOutGeom = rBestGeom;
        if (pszOutName && lNameSize)
            SDL_strlcpy(pszOutName, szBestName, lNameSize);
        if (pbOutActor)
            *pbOutActor = bBestActor;
    }
    return bHit;
}

// --- World Raycast & 3D Drawing ---

static int LuaWorldRaycast(lua_State *L)
{
    float vStart[3] = {
        static_cast<float>(luaL_checknumber(L, 1)),
        static_cast<float>(luaL_checknumber(L, 2)),
        static_cast<float>(luaL_checknumber(L, 3))
    };
    float vEnd[3] = {
        static_cast<float>(luaL_checknumber(L, 4)),
        static_cast<float>(luaL_checknumber(L, 5)),
        static_cast<float>(luaL_checknumber(L, 6))
    };
    float vHit[3], vNorm[3], fDist = 0.0f;
    REF rGeom = 0;
    char szName[128] = "";
    bool bActor = false;
    if (!PerformWorldRaycast(vStart, vEnd, vHit, vNorm, &fDist, &rGeom, szName, sizeof(szName), &bActor)) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 10);
    lua_pushboolean(L, 1);
    lua_setfield(L, -2, "hit");
    lua_pushnumber(L, vHit[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, vHit[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, vHit[2]);
    lua_setfield(L, -2, "z");
    lua_pushnumber(L, vNorm[0]);
    lua_setfield(L, -2, "nx");
    lua_pushnumber(L, vNorm[1]);
    lua_setfield(L, -2, "ny");
    lua_pushnumber(L, vNorm[2]);
    lua_setfield(L, -2, "nz");
    lua_pushnumber(L, fDist);
    lua_setfield(L, -2, "dist");
    lua_pushinteger(L, static_cast<lua_Integer>(rGeom));
    lua_setfield(L, -2, "ref");
    lua_pushstring(L, szName);
    lua_setfield(L, -2, "name");
    lua_pushboolean(L, bActor ? 1 : 0);
    lua_setfield(L, -2, "is_actor");
    return 1;
}

// --- Deep Player & AI Control (Enforcers, Allies, Forward Vectors, Health, Disguises) ---

SModAiTag *FindOrAllocAiTag(REF rActor, bool bCreate)
{
    int32 lFree = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_AI_TAGS; i++) {
        if (g_ModLua.aAiTags[i].bActive && g_ModLua.aAiTags[i].rActor == rActor)
            return &g_ModLua.aAiTags[i];
        if (!g_ModLua.aAiTags[i].bActive && lFree < 0)
            lFree = i;
    }
    if (!bCreate || lFree < 0)
        return 0;
    SDL_zero(g_ModLua.aAiTags[lFree]);
    g_ModLua.aAiTags[lFree].bActive = true;
    g_ModLua.aAiTags[lFree].rActor = rActor;
    return &g_ModLua.aAiTags[lFree];
}

static int LuaAiSetEnforcer(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    bool bOn = lua_toboolean(L, 2) != 0;
    SModAiTag *pT = FindOrAllocAiTag(rActor, bOn);
    if (pT)
        pT->bEnforcer = bOn;
    return 0;
}

static int LuaAiIsEnforcer(lua_State *L)
{
    SModAiTag *pT = FindOrAllocAiTag(static_cast<REF>(luaL_checkinteger(L, 1)), false);
    lua_pushboolean(L, (pT && pT->bEnforcer) ? 1 : 0);
    return 1;
}

static int LuaAiMakeAlly(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    bool bOn = lua_toboolean(L, 2) != 0;
    SModAiTag *pT = FindOrAllocAiTag(rActor, bOn);
    if (pT) {
        pT->bAlly = bOn;
        if (bOn)
            pT->bEnforcer = false;
    }
    return 0;
}

static int LuaAiIsAlly(lua_State *L)
{
    SModAiTag *pT = FindOrAllocAiTag(static_cast<REF>(luaL_checkinteger(L, 1)), false);
    lua_pushboolean(L, (pT && pT->bAlly) ? 1 : 0);
    return 1;
}

static int LuaAiSetSuspicion(lua_State *L)
{
    REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    float fVal = SDL_clamp(static_cast<float>(ModCheckFinite(L, 2)), 0.0f, 1.0f);
    SModAiTag *pT = FindOrAllocAiTag(rActor, true);
    if (pT)
        pT->fSuspicion = fVal;
    return 0;
}

static int LuaAiGetSuspicion(lua_State *L)
{
    SModAiTag *pT = FindOrAllocAiTag(static_cast<REF>(luaL_checkinteger(L, 1)), false);
    lua_pushnumber(L, pT ? pT->fSuspicion : 0.0);
    return 1;
}

// The geom's forward axis (its root matrix's third row) as three numbers, or nil.
static int PushForward(lua_State *L, ZGEOM *pG)
{
    if (!pG || !pG->m_pBaseGeom) {
        lua_pushnil(L);
        return 1;
    }
    float m[9] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
    pG->GetRootMat(m);
    // People and 47 face their -Z axis (as GroundFacing and the pause map
    // take it).
    lua_pushnumber(L, -m[6]);
    lua_pushnumber(L, -m[7]);
    lua_pushnumber(L, -m[8]);
    return 3;
}

static int LuaAiGetForward(lua_State *L)
{
    return PushForward(L, ModRefToGeom(luaL_checkinteger(L, 1)));
}

static int LuaPlayerGetForward(lua_State *L)
{
    return PushForward(L, ModHitman());
}

static int LuaPlayerGetHealth(lua_State *L)
{
    ZHitman3 *pH = ModHitman();
    lua_pushnumber(L, pH ? static_cast<double>(pH->m_fHitpoints) : 0.0);
    return 1;
}

// --- Interactive World Objects: Doors, Security Cameras & Alarms ---

CDoorBase *FindDoorEvent(ZGEOM *pG)
{
    if (!pG)
        return 0;
    if (ZEventBase *pEvent = pG->FindEvent("SingleDoor"))
        return static_cast<CDoor *>(pEvent);
    if (ZEventBase *pEvent = pG->FindEvent("MultiDoor"))
        return static_cast<CMultiDoor *>(pEvent);
    return 0;
}

ZSecurityCamera *FindCameraEvent(ZGEOM *pG)
{
    if (!pG)
        return 0;
    if (ZEventBase *pEv = pG->FindEvent("ZSecurityCamera"))
        return static_cast<ZSecurityCamera *>(pEv);
    if (ZEventBase *pEv = pG->FindEvent("SecurityCamera"))
        return static_cast<ZSecurityCamera *>(pEv);
    return 0;
}

void PushDoor(lua_State *L, ZGEOM *pG, CDoorBase *pDoor)
{
    float vP[3] = { 0, 0, 0 };
    pG->GetRootPoint(vP);
    lua_createtable(L, 0, 8);
    lua_pushinteger(L, static_cast<lua_Integer>(pG->GetRef()));
    lua_setfield(L, -2, "ref");
    lua_pushstring(L, pG->m_pBaseGeom->Name() ? pG->m_pBaseGeom->Name() : "Door");
    lua_setfield(L, -2, "name");
    lua_pushnumber(L, vP[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, vP[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, vP[2]);
    lua_setfield(L, -2, "z");
    lua_pushboolean(L, pDoor->IsLocked() ? 1 : 0);
    lua_setfield(L, -2, "locked");
    lua_pushboolean(L, SDL_fabsf(pDoor->m_fPercentOpen) >= 0.999f);
    lua_setfield(L, -2, "open");
    lua_pushnumber(L, pDoor->m_fPercentOpen);
    lua_setfield(L, -2, "openness");
}

static int LuaWorldDoor(lua_State *L)
{
    ZGEOM *pG = ModRefToGeom(luaL_checkinteger(L, 1));
    CDoorBase *pDoor = FindDoorEvent(pG);
    if (!pDoor)
        return 0;
    PushDoor(L, pG, pDoor);
    return 1;
}

static int LuaWorldDoors(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int lIdx = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pG = pBase->m_pExtraGeom;
        CDoorBase *pDoor = FindDoorEvent(pG);
        if (!pDoor)
            continue;
        PushDoor(L, pG, pDoor);
        lua_rawseti(L, -2, lIdx++);
    }
    return 1;
}

static int LuaWorldSetDoor(lua_State *L)
{
    ZGEOM *pG = ModRefToGeom(luaL_checkinteger(L, 1));
    const char *pszAct = luaL_checkstring(L, 2);
    CDoorBase *pDoor = FindDoorEvent(pG);
    if (!pDoor) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (SDL_strcasecmp(pszAct, "open") == 0) {
        ZGEOM *pOperator = lua_isnoneornil(L, 3) ? ModHitman() : ModRefToGeom(luaL_checkinteger(L, 3));
        if (!pOperator) {
            lua_pushboolean(L, 0);
            return 1;
        }
        pDoor->Unlock();
        lua_pushboolean(L, pDoor->RequestOpen(pOperator));
        return 1;
    } else if (SDL_strcasecmp(pszAct, "close") == 0) {
        pDoor->Close();
    } else if (SDL_strcasecmp(pszAct, "lock") == 0) {
        pDoor->Close();
        pDoor->Lock();
    } else if (SDL_strcasecmp(pszAct, "unlock") == 0) {
        pDoor->Unlock();
    } else {
        lua_pushboolean(L, 0);
        return 1;
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaWorldCameras(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int lIdx = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pG = pBase->m_pExtraGeom;
        ZSecurityCamera *pCam = FindCameraEvent(pG);
        if (!pCam)
            continue;
        float vP[3] = { 0, 0, 0 };
        pG->GetRootPoint(vP);
        lua_createtable(L, 0, 7);
        lua_pushinteger(L, static_cast<lua_Integer>(pG->GetRef()));
        lua_setfield(L, -2, "ref");
        lua_pushstring(L, pBase->Name() ? pBase->Name() : "Camera");
        lua_setfield(L, -2, "name");
        lua_pushnumber(L, vP[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, vP[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, vP[2]);
        lua_setfield(L, -2, "z");
        lua_pushboolean(L, pCam->m_eCurrentState != CS_OFFLINE ? 1 : 0);
        lua_setfield(L, -2, "online");
        lua_pushnumber(L, pCam->m_fRange);
        lua_setfield(L, -2, "range");
        lua_rawseti(L, -2, lIdx++);
    }
    return 1;
}

static int LuaWorldSetCameraDisabled(lua_State *L)
{
    ZGEOM *pG = ModRefToGeom(luaL_checkinteger(L, 1));
    bool bDisable = lua_toboolean(L, 2) != 0;
    ZSecurityCamera *pCam = FindCameraEvent(pG);
    if (!pCam) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pCam->Command(bDisable ? pCam->m_msgDeactivate : pCam->m_msgActivate, 0);
    if (bDisable)
        pCam->m_eCurrentState = CS_OFFLINE;
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaWorldTriggerAlarm(lua_State *L)
{
    bool bOn = lua_toboolean(L, 1) != 0;
    ZMSG lMsg = ScriptEngine::GetRegisterZMessageID(bOn ? "FireAlarmOn" : "FireAlarmOff");
    int32 lSent = 0;
    if (lMsg && g_pEngineData && g_pEngineData->m_pRoot) {
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pG = pBase->m_pExtraGeom;
            if (!pG || !pBase->Name())
                continue;
            if (SDL_strcasestr(pBase->Name(), "alarm") || SDL_strcasestr(pBase->Name(), "siren")) {
                ScriptEngine::SendCommand(pG->GetRef(), lMsg, 0, 0);
                lSent++;
            }
        }
    }
    lua_pushinteger(L, lSent);
    return 1;
}

void PortModOnWeaponFired(REF rWeapon)
{
    if (!g_ModLua.L)
        return;
    lua_pushinteger(g_ModLua.L, static_cast<lua_Integer>(rWeapon));
    FireEvent("weapon_fired", 1);
}

void PortModApplyDifficulty(sDifficultySettings *pSettings)
{
    if (!pSettings || !g_ModLua.Difficulty.bActive)
        return;
    CopyDifficultyFields(pSettings, g_ModLua.Difficulty.Values, g_ModLua.Difficulty.bHas);
}

void PortModOnActorKilled(REF rActor)
{
    if (!g_ModLua.L)
        return;
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (pGeom && IsGeomType<ZHM3Actor>(pGeom)) {
        PushActorTable(g_ModLua.L, static_cast<ZHM3Actor *>(pGeom));
        ModPushKillInfo(g_ModLua.L, static_cast<ZHM3Actor *>(pGeom));
    } else {
        lua_pushinteger(g_ModLua.L, static_cast<lua_Integer>(rActor));
        lua_pushnil(g_ModLua.L);
    }
    FireEvent("actor_killed", 2);
}

bool PortModSuppressMissionOutcome(bool bFailed, const char *pszReason)
{
    if (!g_ModLua.L)
        return false;
    // Tell mods how the level control is about to end the mission, whether or not the
    // stock outcome goes ahead ("complete" or "fail", and the failure's locale key).
    SDL_Log("mods: stock mission %s (%s)", bFailed ? "fail" : "complete", pszReason ? pszReason : "");
    lua_pushstring(g_ModLua.L, bFailed ? "fail" : "complete");
    lua_pushstring(g_ModLua.L, pszReason ? pszReason : "");
    FireEvent("mission_outcome", 2);
    if (!g_ModLua.bCustomMissionRules) {
        ModLuaMenuNoteOutcome(bFailed, pszReason);
        return false;
    }
    SDL_Log("mods: suppressed stock mission %s (%s)", bFailed ? "fail" : "complete", pszReason ? pszReason : "");
    return true;
}

static const luaL_Reg s_aObmSceneFunctions[] = {
    { "name", LuaSceneName },
    { "is_gameplay", LuaSceneIsGameplay },
    { "load", LuaSceneLoad },
    { 0, 0 }
};

static const luaL_Reg s_aObmGamemodeFunctions[] = {
    { "active", LuaGamemodeActive },
    { "quit_to_launcher", LuaGamemodeQuitToLauncher },
    { 0, 0 }
};

static const luaL_Reg s_aObmWorldFunctions[] = {
    { "actors", LuaWorldActors },
    { "light_links", LuaWorldLightLinks },
    { "map_icons", LuaWorldMapIcons },
    { "map_labels", LuaWorldMapLabels },
    { "traversal_guides", LuaWorldTraversalGuides },
    { "interactables", LuaWorldInteractables },
    { "actor", LuaWorldActor },
    { "set_actor_role", LuaWorldSetActorRole },
    { "set_actor_hp", LuaWorldSetActorHp },
    { "items", LuaWorldItems },
    { "swap_items", LuaWorldSwapItems },
    { "player", LuaWorldPlayer },
    { "find_geom", LuaWorldFindGeom },
    { "ref", LuaWorldRef },
    { "nearby_geoms", LuaWorldNearbyGeoms },
    { "get_pos", LuaWorldGetPos },
    { "set_pos", LuaWorldSetPos },
    { "explode", LuaWorldExplode },
    { "distract", LuaWorldDistract },
    { "raycast", LuaWorldRaycast },
    { "doors", LuaWorldDoors },
    { "door", LuaWorldDoor },
    { "set_door", LuaWorldSetDoor },
    { "cameras", LuaWorldCameras },
    { "set_camera_disabled", LuaWorldSetCameraDisabled },
    { "trigger_alarm", LuaWorldTriggerAlarm },
    { 0, 0 }
};

static const luaL_Reg s_aObmWeaponsFunctions[] = {
    { "list", LuaWeaponsList },
    { "set_stats", LuaWeaponsSetStats },
    { 0, 0 }
};

static const luaL_Reg s_aObmAiFunctions[] = {
    { "teleport", LuaAiTeleport },
    { "set_patrol", LuaAiSetPatrol },
    { "clear_patrol", LuaAiClearPatrol },
    { "set_enforcer", LuaAiSetEnforcer },
    { "is_enforcer", LuaAiIsEnforcer },
    { "make_ally", LuaAiMakeAlly },
    { "is_ally", LuaAiIsAlly },
    { "set_suspicion", LuaAiSetSuspicion },
    { "get_suspicion", LuaAiGetSuspicion },
    { "set_invulnerable", LuaAiSetInvulnerable },
    { "is_invulnerable", LuaAiIsInvulnerable },
    { "get_forward", LuaAiGetForward },
    { 0, 0 }
};

static const luaL_Reg s_aObmDialogueFunctions[] = {
    { "say", LuaDialogueSay },
    { 0, 0 }
};

static const luaL_Reg s_aObmPhysicsFunctions[] = {
    { "ragdoll", LuaPhysicsRagdoll },
    { 0, 0 }
};

static const luaL_Reg s_aObmPlayerFunctions[] = {
    { "get", LuaWorldPlayer },
    { "give_money", LuaPlayerGiveMoney },
    { "set_health", LuaPlayerSetHealth },
    { "heal", LuaPlayerHeal },
    { "give_item", LuaPlayerGiveItem },
    { "get_forward", LuaPlayerGetForward },
    { "get_health", LuaPlayerGetHealth },
    { 0, 0 }
};

static const luaL_Reg s_aObmMissionFunctions[] = {
    { "set_custom_rules", LuaMissionSetCustomRules },
    { "complete", LuaMissionComplete },
    { "fail", LuaMissionFail },
    { "level_time", LuaMissionLevelTime },
    { "game_time", LuaMissionGameTime },
    { "set_objective_text", LuaMissionSetObjectiveText },
    { "complete_objective", LuaMissionCompleteObjective },
    { "show_info", LuaMissionShowInfo },
    { "show_warning", LuaMissionShowWarning },
    { 0, 0 }
};

static const luaL_Reg s_aObmRatingFunctions[] = {
    { "live", LuaRatingLive },
    { "display", LuaRatingDisplay },
    { 0, 0 }
};

static const luaL_Reg s_aObmLevelFunctions[] = {
    { "active", LuaLevelActive },
    { "info", LuaLevelInfo },
    { "load_json", LuaLevelLoadJson },
    { 0, 0 }
};

static const luaL_Reg s_aObmDifficultyFunctions[] = {
    { "get", LuaDifficultyGet },
    { "set", LuaDifficultySet },
    { "reset", LuaDifficultyReset },
    { 0, 0 }
};

// Adds this file's namespaces to the obm table on top of the stack.
void ModLuaRegisterWorld(lua_State *L)
{
    ModLuaAddNamespace(L, "scene", s_aObmSceneFunctions);
    ModLuaAddNamespace(L, "gamemode", s_aObmGamemodeFunctions);
    ModLuaAddNamespace(L, "world", s_aObmWorldFunctions);
    ModLuaAddNamespace(L, "weapons", s_aObmWeaponsFunctions);
    ModLuaAddNamespace(L, "ai", s_aObmAiFunctions);
    ModLuaAddNamespace(L, "dialogue", s_aObmDialogueFunctions);
    ModLuaAddNamespace(L, "physics", s_aObmPhysicsFunctions);
    ModLuaAddNamespace(L, "player", s_aObmPlayerFunctions);
    ModLuaAddNamespace(L, "mission", s_aObmMissionFunctions);
    ModLuaAddNamespace(L, "rating", s_aObmRatingFunctions);
    ModLuaAddNamespace(L, "level", s_aObmLevelFunctions);
    ModLuaAddNamespace(L, "difficulty", s_aObmDifficultyFunctions);
}

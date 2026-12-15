#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modhooks.h"
#include "hitman3/gui/gui.h"

enum {
    MOD_EVENTS_MAX_QUEUED = 64,
    MOD_EVENTS_MAX_ITEMS = 128,
    MOD_EVENTS_MAX_DOORS = 256,
    MOD_EVENTS_MAX_ACTORS = 256,
    MOD_EVENTS_DAMAGE_SOURCES = 32,
    MOD_EVENTS_FIRST_OBJECTIVE = 1,
    MOD_EVENTS_LAST_OBJECTIVE = 6
};

enum EModQueuedEvent {
    MOD_EVENT_PLAYER_DAMAGED,
    MOD_EVENT_ACTOR_DAMAGED,
    MOD_EVENT_BODY_FOUND,
    MOD_EVENT_ACTION,
    MOD_EVENT_EXPLOSION
};

enum EModObjectiveState {
    MOD_OBJECTIVE_UNKNOWN = -1,
    MOD_OBJECTIVE_NONE = 0,
    MOD_OBJECTIVE_OPEN = 1,
    MOD_OBJECTIVE_COMPLETED = 2,
    MOD_OBJECTIVE_HIDDEN = 3
};

enum {
    MOD_DOOR_LOCKED = 1,
    MOD_DOOR_OPEN = 2
};

struct SModQueuedEvent {
    int32 eType;
    REF rSubject;
    REF rSource;
    float fAmount;
    int32 lAction;
    int32 lActionType;
    float afPos[3];
};

struct SModEventsState {
    bool bPrimed;
    int32 lTensionLevel;
    REF rOutfit;
    bool bPauseMenu;
    REF rRoom;
    bool bTrespassing;
    bool bRecorded;
    bool bPlayerDead;
    REF rLastPlayerDamageSource;
    REF rFrisker;
    int32 lFriskFailed;
    REF arActors[MOD_EVENTS_MAX_ACTORS];
    uint8 alActorStates[MOD_EVENTS_MAX_ACTORS];
    int32 lActorCount;
    int32 alObjectives[MOD_EVENTS_LAST_OBJECTIVE + 1];
    REF arItems[MOD_EVENTS_MAX_ITEMS];
    int32 lItemCount;
    REF arDoors[MOD_EVENTS_MAX_DOORS];
    uint8 alDoorStates[MOD_EVENTS_MAX_DOORS];
    int32 lDoorCount;
    SModQueuedEvent aQueue[MOD_EVENTS_MAX_QUEUED];
    int32 lQueueCount;
    REF arDamaged[MOD_EVENTS_DAMAGE_SOURCES];
    REF arDamageSources[MOD_EVENTS_DAMAGE_SOURCES];
    int32 lNextDamageSource;
};

static SModEventsState s_Events;

static void QueueEvent(int32 eType, REF rSubject, REF rSource, float fAmount)
{
    if (!g_ModLua.L || !g_ModLua.bSceneLoadedFired || s_Events.lQueueCount >= MOD_EVENTS_MAX_QUEUED)
        return;
    SModQueuedEvent &Event = s_Events.aQueue[s_Events.lQueueCount++];
    Event.eType = eType;
    Event.rSubject = rSubject;
    Event.rSource = rSource;
    Event.fAmount = fAmount;
    Event.lAction = -1;
    Event.lActionType = -1;
}

void PortModOnPlayerDamaged(float fDamage, REF rSource)
{
    s_Events.rLastPlayerDamageSource = rSource;
    QueueEvent(MOD_EVENT_PLAYER_DAMAGED, 0, rSource, fDamage);
}

void PortModNoteDamageSource(REF rActor, REF rSource)
{
    const int32 lSlot = s_Events.lNextDamageSource;
    s_Events.arDamaged[lSlot] = rActor;
    s_Events.arDamageSources[lSlot] = rSource;
    s_Events.lNextDamageSource = (lSlot + 1) % MOD_EVENTS_DAMAGE_SOURCES;
}

static REF TakeDamageSource(REF rActor, bool bByHitman)
{
    for (int32 i = 0; i < MOD_EVENTS_DAMAGE_SOURCES; i++) {
        if (s_Events.arDamaged[i] == rActor) {
            const REF rSource = s_Events.arDamageSources[i];
            s_Events.arDamaged[i] = 0;
            return rSource;
        }
    }
    ZHitman3 *pHitman = bByHitman ? ModHitman() : 0;
    return pHitman ? pHitman->GetRef() : 0;
}

void PortModOnActorDamaged(REF rActor, float fDamage, bool bByHitman)
{
    if (fDamage > 0.0f)
        QueueEvent(MOD_EVENT_ACTOR_DAMAGED, rActor, TakeDamageSource(rActor, bByHitman), fDamage);
}

void PortModOnBodyFound(REF rBody, REF rFinder)
{
    QueueEvent(MOD_EVENT_BODY_FOUND, rBody, rFinder, 0.0f);
}

void PortModOnActionPerformed(int32 eAction, int32 eActionType, REF rObject)
{
    const int32 lBefore = s_Events.lQueueCount;
    QueueEvent(MOD_EVENT_ACTION, rObject, 0, 0.0f);
    if (s_Events.lQueueCount == lBefore)
        return;
    s_Events.aQueue[lBefore].lAction = eAction;
    s_Events.aQueue[lBefore].lActionType = eActionType;
}

// A ZAction's EActionType, for the entries the menu carries out without an
// EHM3Action.
static const char *ZActionTypeName(int32 eType)
{
    switch (eType) {
    case AT_PICKUP:
    case AT_PICKUP_NOINIT:
        return "pickup";
    case AT_CLOTHES:
        return "change_clothes";
    case AT_OPENDOOR:
    case AT_CLOSEDOOR:
    case AT_PICKDOOR:
    case AT_OPERATEDOOR:
    case AT_USEKEYCARD:
        return "door";
    case AT_DRAG:
        return "drag_body";
    case AT_DROPBODY:
        return "drop_body";
    case AT_PLACEITEM:
    case AT_PLACE_NOINIT:
    case AT_PLACEITEMTOPOS:
    case AT_PLACEBOMB:
        return "place";
    case AT_RETRIEVEITEM:
        return "retrieve";
    case AT_CLIMBWINDOW:
        return "climb_window";
    case AT_HIDECLOSET:
        return "hide";
    case AT_PEEKHOLE:
        return "keyhole";
    default:
        return "other";
    }
}

void PortModOnExplosion(const float *pPos, float fRadius, REF rObject)
{
    const int32 lBefore = s_Events.lQueueCount;
    QueueEvent(MOD_EVENT_EXPLOSION, rObject, 0, fRadius);
    if (s_Events.lQueueCount != lBefore)
        SDL_memcpy(s_Events.aQueue[lBefore].afPos, pPos, sizeof(float) * 3);
}

void PortModOnActorFired(REF rShooter, REF rWeapon)
{
    ZGEOM *pShooter = ModRefToGeom(rShooter);
    if (!g_ModLua.L || !g_ModLua.bSceneLoadedFired || !pShooter || !IsGeomType<ZHM3Actor>(pShooter))
        return;
    PushActorTable(g_ModLua.L, static_cast<ZHM3Actor *>(pShooter));
    lua_pushinteger(g_ModLua.L, static_cast<lua_Integer>(rWeapon));
    FireEvent("actor_fired", 2);
}

static void PushRefOrNil(lua_State *L, REF rRef)
{
    if (rRef && ModRefToGeom(rRef))
        lua_pushinteger(L, static_cast<lua_Integer>(rRef));
    else
        lua_pushnil(L);
}

static void PushActorOrRef(lua_State *L, REF rActor)
{
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (pGeom && IsGeomType<ZHM3Actor>(pGeom))
        PushActorTable(L, static_cast<ZHM3Actor *>(pGeom));
    else
        lua_pushinteger(L, static_cast<lua_Integer>(rActor));
}

static void PushItem(lua_State *L, REF rItem)
{
    ZGEOM *pGeom = ModRefToGeom(rItem);
    lua_createtable(L, 0, 5);
    if (pGeom && IsGeomType<ZItem>(pGeom)) {
        ModPushItemIdentity(L, pGeom);
        return;
    }
    lua_pushinteger(L, static_cast<lua_Integer>(rItem));
    lua_setfield(L, -2, "ref");
}

static void FireQueued(const SModQueuedEvent &Event)
{
    lua_State *L = g_ModLua.L;
    if (Event.eType == MOD_EVENT_PLAYER_DAMAGED) {
        lua_pushnumber(L, Event.fAmount);
        PushRefOrNil(L, Event.rSource);
        FireEvent("player_damaged", 2);
    } else if (Event.eType == MOD_EVENT_ACTOR_DAMAGED) {
        PushActorOrRef(L, Event.rSubject);
        lua_pushnumber(L, Event.fAmount);
        PushRefOrNil(L, Event.rSource);
        FireEvent("actor_damaged", 3);
    } else if (Event.eType == MOD_EVENT_BODY_FOUND) {
        PushActorOrRef(L, Event.rSubject);
        PushRefOrNil(L, Event.rSource);
        FireEvent("body_found", 2);
    } else if (Event.eType == MOD_EVENT_ACTION) {
        lua_pushstring(L, Event.lAction >= 0 ? ActionTypeName(Event.lAction) : ZActionTypeName(Event.lActionType));
        PushRefOrNil(L, Event.rSubject);
        FireEvent("action_performed", 2);
    } else if (Event.eType == MOD_EVENT_EXPLOSION) {
        lua_pushnumber(L, Event.afPos[0]);
        lua_pushnumber(L, Event.afPos[1]);
        lua_pushnumber(L, Event.afPos[2]);
        lua_pushnumber(L, Event.fAmount);
        PushRefOrNil(L, Event.rSubject);
        FireEvent("explosion", 5);
    }
}

static void FireQueue()
{
    SModQueuedEvent aQueue[MOD_EVENTS_MAX_QUEUED];
    const int32 lCount = s_Events.lQueueCount;
    SDL_memcpy(aQueue, s_Events.aQueue, sizeof(SModQueuedEvent) * lCount);
    s_Events.lQueueCount = 0;
    for (int32 i = 0; i < lCount && g_ModLua.L; i++)
        FireQueued(aQueue[i]);
}

static int32 ObjectiveState(ZHM3LevelControl *pLevel, int32 lObjective)
{
    if (!pLevel->ObjectiveExists(lObjective, true))
        return MOD_OBJECTIVE_NONE;
    if (pLevel->IsObjectiveCompleted(lObjective))
        return MOD_OBJECTIVE_COMPLETED;
    if (!pLevel->ObjectiveExists(lObjective, false))
        return MOD_OBJECTIVE_HIDDEN;
    return MOD_OBJECTIVE_OPEN;
}

static const char *ObjectiveStateName(int32 lState)
{
    if (lState == MOD_OBJECTIVE_COMPLETED)
        return "completed";
    if (lState == MOD_OBJECTIVE_HIDDEN)
        return "hidden";
    if (lState == MOD_OBJECTIVE_OPEN)
        return "open";
    return "none";
}

static uint8 DoorState(CDoorBase *pDoor)
{
    uint8 lState = 0;
    if (pDoor->IsLocked())
        lState |= MOD_DOOR_LOCKED;
    if (SDL_fabsf(pDoor->m_fPercentOpen) > 0.01f)
        lState |= MOD_DOOR_OPEN;
    return lState;
}

static void ListDoors()
{
    s_Events.lDoorCount = 0;
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && s_Events.lDoorCount < MOD_EVENTS_MAX_DOORS;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        CDoorBase *pDoor = FindDoorEvent(pGeom);
        if (!pDoor)
            continue;
        s_Events.arDoors[s_Events.lDoorCount] = pGeom->GetRef();
        s_Events.alDoorStates[s_Events.lDoorCount] = DoorState(pDoor);
        s_Events.lDoorCount++;
    }
}

static int32 ReadInventory(ZHitman3 *pHitman, REF *pItems)
{
    REFTAB *pInventory = pHitman->InitInventoryPtr() ? pHitman->GetInventory() : 0;
    if (!pInventory)
        return 0;
    int32 lCount = 0;
    RefRun Run;
    pInventory->RunInitNxtRef(&Run);
    for (REF rItem = pInventory->RunNxtRef(&Run); Run._RunPtr && lCount < MOD_EVENTS_MAX_ITEMS; rItem = pInventory->RunNxtRef(&Run)) {
        if (rItem)
            pItems[lCount++] = rItem;
    }
    return lCount;
}

static bool HasRef(const REF *pRefs, int32 lCount, REF rRef)
{
    for (int32 i = 0; i < lCount; i++) {
        if (pRefs[i] == rRef)
            return true;
    }
    return false;
}

enum {
    MOD_ACTOR_SEES_47 = 1,
    MOD_ACTOR_UNCONSCIOUS = 2,
    MOD_ACTOR_DEAD = 4
};

static uint8 ActorState(ZHM3Actor *pActor)
{
    if (pActor->GetActorState() == ZActor::ACTORSTATE_DEAD || pActor->IsDead())
        return MOD_ACTOR_DEAD;
    if (pActor->flags.bits.m_bUnconscious || pActor->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS)
        return MOD_ACTOR_UNCONSCIOUS;
    return pActor->flags.bits.m_bHitmanVisible ? MOD_ACTOR_SEES_47 : 0;
}

static ZHM3Actor *EventActor(REF rActor)
{
    ZGEOM *pGeom = ModRefToGeom(rActor);
    return pGeom && IsGeomType<ZHM3Actor>(pGeom) && !IsGeomType<ZHitman3>(pGeom) ? static_cast<ZHM3Actor *>(pGeom) : 0;
}

// The scene's people, 47 left out, listed once when the events are primed.
static void ListActors()
{
    s_Events.lActorCount = 0;
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && s_Events.lActorCount < MOD_EVENTS_MAX_ACTORS;
        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZHM3Actor *pActor = pBase->m_pExtraGeom ? EventActor(pBase->m_pExtraGeom->GetRef()) : 0;
        if (!pActor)
            continue;
        s_Events.arActors[s_Events.lActorCount] = pActor->GetRef();
        s_Events.alActorStates[s_Events.lActorCount] = ActorState(pActor);
        s_Events.lActorCount++;
    }
}

enum EModActorEvent {
    MOD_ACTOR_EVENT_SPOTTED,
    MOD_ACTOR_EVENT_LOST_SIGHT,
    MOD_ACTOR_EVENT_KNOCKED_OUT,
    MOD_ACTOR_EVENT_WOKE
};

static void FireActorEvent(ZHM3Actor *pActor, int32 eEvent)
{
    PushActorTable(g_ModLua.L, pActor);
    if (eEvent == MOD_ACTOR_EVENT_SPOTTED)
        FireEvent("spotted", 1);
    else if (eEvent == MOD_ACTOR_EVENT_LOST_SIGHT)
        FireEvent("lost_sight", 1);
    else if (eEvent == MOD_ACTOR_EVENT_KNOCKED_OUT)
        FireEvent("actor_knocked_out", 1);
    else
        FireEvent("actor_woke", 1);
}

static void PollActors()
{
    for (int32 i = 0; i < s_Events.lActorCount && g_ModLua.L; i++) {
        ZHM3Actor *pActor = EventActor(s_Events.arActors[i]);
        if (!pActor)
            continue;
        const uint8 lState = ActorState(pActor);
        const uint8 lPrevious = s_Events.alActorStates[i];
        if (lState == lPrevious)
            continue;
        s_Events.alActorStates[i] = lState;
        if (lPrevious & MOD_ACTOR_SEES_47)
            FireActorEvent(pActor, MOD_ACTOR_EVENT_LOST_SIGHT);
        if (lState & MOD_ACTOR_UNCONSCIOUS)
            FireActorEvent(pActor, MOD_ACTOR_EVENT_KNOCKED_OUT);
        else if ((lPrevious & MOD_ACTOR_UNCONSCIOUS) && !(lState & MOD_ACTOR_DEAD))
            FireActorEvent(pActor, MOD_ACTOR_EVENT_WOKE);
        if (lState & MOD_ACTOR_SEES_47)
            FireActorEvent(pActor, MOD_ACTOR_EVENT_SPOTTED);
    }
}

static int32 FriskFailures(ZHM3LevelControl *pLevel)
{
    if (!pLevel)
        return 0;
    sStatStruct Stats;
    PortLiveRatingStats(pLevel, Stats);
    return Stats.lFriskFailed;
}

static void PollFrisk(ZHM3GameData *pGame, ZHM3LevelControl *pLevel)
{
    const REF rFrisker = pGame->m_rActorFriskingHM;
    if (rFrisker == s_Events.rFrisker)
        return;
    const REF rPrevious = s_Events.rFrisker;
    s_Events.rFrisker = rFrisker;
    const int32 lFailed = FriskFailures(pLevel);
    if (rPrevious) {
        PushActorOrRef(g_ModLua.L, rPrevious);
        lua_pushboolean(g_ModLua.L, lFailed > s_Events.lFriskFailed ? 1 : 0);
        FireEvent("frisk_ended", 2);
    }
    s_Events.lFriskFailed = lFailed;
    if (rFrisker && g_ModLua.L) {
        PushActorOrRef(g_ModLua.L, rFrisker);
        FireEvent("frisk_started", 1);
    }
}

static void PollPlayerDeath(ZHitman3 *pHitman)
{
    const bool bDead = pHitman->m_bDeathSequenceActive || pHitman->IsDead();
    if (bDead == s_Events.bPlayerDead)
        return;
    s_Events.bPlayerDead = bDead;
    if (!bDead)
        return;
    PushRefOrNil(g_ModLua.L, s_Events.rLastPlayerDamageSource);
    FireEvent("player_killed", 1);
}

static void Prime(ZHM3GameData *pGame, ZHitman3 *pHitman, ZOSD *pOsd, ZGui *pGui, ZHM3LevelControl *pLevel)
{
    s_Events.lTensionLevel = PortOsdTensionLevel(pOsd);
    s_Events.rOutfit = pHitman->GetCurrentSuit() ? pHitman->GetCurrentSuit()->GetRef() : 0;
    s_Events.bPauseMenu = pGui && pGui->IsIngameMenuOpen();
    s_Events.rRoom = pHitman->m_pCurrentRoom ? pHitman->m_pCurrentRoom->GetRef() : 0;
    s_Events.bTrespassing = pHitman->IsInUnallowedZone();
    s_Events.bRecorded = pLevel && PortPlayerCaughtOnTape();
    for (int32 i = MOD_EVENTS_FIRST_OBJECTIVE; i <= MOD_EVENTS_LAST_OBJECTIVE; i++)
        s_Events.alObjectives[i] = pLevel ? ObjectiveState(pLevel, i) : MOD_OBJECTIVE_UNKNOWN;
    s_Events.lItemCount = ReadInventory(pHitman, s_Events.arItems);
    ListDoors();
    ListActors();
    s_Events.bPlayerDead = pHitman->m_bDeathSequenceActive || pHitman->IsDead();
    s_Events.rFrisker = pGame ? pGame->m_rActorFriskingHM : 0;
    s_Events.lFriskFailed = FriskFailures(pLevel);
    s_Events.bPrimed = true;
}

static void PollTension(ZOSD *pOsd)
{
    const int32 lLevel = PortOsdTensionLevel(pOsd);
    if (lLevel == s_Events.lTensionLevel)
        return;
    const int32 lPrevious = s_Events.lTensionLevel;
    s_Events.lTensionLevel = lLevel;
    lua_pushstring(g_ModLua.L, SuspicionLevelName(lLevel));
    lua_pushstring(g_ModLua.L, SuspicionLevelName(lPrevious));
    FireEvent("alert_changed", 2);
}

static void PollOutfit(ZHitman3 *pHitman)
{
    ZHM3HmAs *pSuit = pHitman->GetCurrentSuit();
    const REF rOutfit = pSuit ? pSuit->GetRef() : 0;
    if (rOutfit == s_Events.rOutfit)
        return;
    s_Events.rOutfit = rOutfit;
    if (!pSuit)
        return;
    PushOutfit(g_ModLua.L, pSuit, pHitman);
    FireEvent("disguise_changed", 1);
}

static void PollPauseMenu(ZGui *pGui)
{
    const bool bOpen = pGui && pGui->IsIngameMenuOpen();
    if (bOpen == s_Events.bPauseMenu)
        return;
    s_Events.bPauseMenu = bOpen;
    lua_pushboolean(g_ModLua.L, bOpen ? 1 : 0);
    FireEvent("pause_menu", 1);
}

static void PollRoom(ZHitman3 *pHitman)
{
    ZROOM *pRoom = pHitman->m_pCurrentRoom;
    const REF rRoom = pRoom ? pRoom->GetRef() : 0;
    if (rRoom == s_Events.rRoom)
        return;
    ZGEOM *pPrevious = ModRefToGeom(s_Events.rRoom);
    s_Events.rRoom = rRoom;
    if (!pRoom)
        return;
    PushRoom(g_ModLua.L, pRoom);
    if (pPrevious && IsGeomType<ZROOM>(pPrevious))
        PushRoom(g_ModLua.L, static_cast<ZROOM *>(pPrevious));
    else
        lua_pushnil(g_ModLua.L);
    FireEvent("room_changed", 2);
}

// Pushes the flag and returns true when it changed since the last frame.
static bool FlagChanged(bool bNow, bool *pbLast)
{
    if (bNow == *pbLast)
        return false;
    *pbLast = bNow;
    lua_pushboolean(g_ModLua.L, bNow ? 1 : 0);
    return true;
}

static void PollObjectives(ZHM3LevelControl *pLevel)
{
    if (!pLevel)
        return;
    for (int32 i = MOD_EVENTS_FIRST_OBJECTIVE; i <= MOD_EVENTS_LAST_OBJECTIVE; i++) {
        const int32 lState = ObjectiveState(pLevel, i);
        const int32 lPrevious = s_Events.alObjectives[i];
        s_Events.alObjectives[i] = lState;
        if (lPrevious == MOD_OBJECTIVE_UNKNOWN || lPrevious == lState || lState == MOD_OBJECTIVE_NONE)
            continue;
        lua_pushinteger(g_ModLua.L, i);
        lua_pushstring(g_ModLua.L, ObjectiveStateName(lState));
        FireEvent("objective_changed", 2);
    }
}

static void PollInventory(ZHitman3 *pHitman)
{
    REF arItems[MOD_EVENTS_MAX_ITEMS];
    REF arPrevious[MOD_EVENTS_MAX_ITEMS];
    const int32 lCount = ReadInventory(pHitman, arItems);
    const int32 lPrevious = s_Events.lItemCount;
    SDL_memcpy(arPrevious, s_Events.arItems, sizeof(REF) * lPrevious);
    SDL_memcpy(s_Events.arItems, arItems, sizeof(REF) * lCount);
    s_Events.lItemCount = lCount;
    for (int32 i = 0; i < lPrevious && g_ModLua.L; i++) {
        if (HasRef(arItems, lCount, arPrevious[i]))
            continue;
        PushItem(g_ModLua.L, arPrevious[i]);
        FireEvent("item_dropped", 1);
    }
    for (int32 i = 0; i < lCount && g_ModLua.L; i++) {
        if (HasRef(arPrevious, lPrevious, arItems[i]))
            continue;
        PushItem(g_ModLua.L, arItems[i]);
        FireEvent("item_picked_up", 1);
    }
}

static void FireDoorAction(ZGEOM *pGeom, CDoorBase *pDoor, const char *pszAction)
{
    PushDoor(g_ModLua.L, pGeom, pDoor);
    lua_pushstring(g_ModLua.L, pszAction);
    FireEvent("door_changed", 2);
}

static void PollDoors()
{
    for (int32 i = 0; i < s_Events.lDoorCount && g_ModLua.L; i++) {
        ZGEOM *pGeom = ModRefToGeom(s_Events.arDoors[i]);
        CDoorBase *pDoor = FindDoorEvent(pGeom);
        if (!pDoor)
            continue;
        const uint8 lState = DoorState(pDoor);
        const uint8 lPrevious = s_Events.alDoorStates[i];
        if (lState == lPrevious)
            continue;
        s_Events.alDoorStates[i] = lState;
        if ((lPrevious & MOD_DOOR_LOCKED) && !(lState & MOD_DOOR_LOCKED))
            FireDoorAction(pGeom, pDoor, "unlock");
        if (!(lPrevious & MOD_DOOR_OPEN) && (lState & MOD_DOOR_OPEN))
            FireDoorAction(pGeom, pDoor, "open");
        if ((lPrevious & MOD_DOOR_OPEN) && !(lState & MOD_DOOR_OPEN))
            FireDoorAction(pGeom, pDoor, "close");
        if (!(lPrevious & MOD_DOOR_LOCKED) && (lState & MOD_DOOR_LOCKED))
            FireDoorAction(pGeom, pDoor, "lock");
    }
}

void ModLuaEventsFrame()
{
    if (!g_ModLua.L || !g_pEngineData || g_pEngineData->m_LoadingGame)
        return;
    ZHM3GameData *pGame = HM3Game();
    ZHitman3 *pHitman = ModHitman();
    ZOSD *pOsd = pGame ? pGame->GetOSD() : 0;
    if (!pHitman || !pOsd)
        return;
    ZGui *pGui = pGame->GetGUI();
    ZHM3LevelControl *pLevel = pGame->GetLevelControl();
    if (!s_Events.bPrimed) {
        Prime(pGame, pHitman, pOsd, pGui, pLevel);
        s_Events.lQueueCount = 0;
        return;
    }
    FireQueue();
    if (!g_ModLua.L || !ModHitman())
        return;
    PollTension(pOsd);
    PollOutfit(pHitman);
    PollPauseMenu(pGui);
    PollObjectives(pLevel);
    PollInventory(pHitman);
    PollDoors();
    if (!g_ModLua.L || !ModHitman())
        return;
    PollRoom(pHitman);
    if (FlagChanged(pHitman->IsInUnallowedZone(), &s_Events.bTrespassing))
        FireEvent("trespass_changed", 1);
    if (FlagChanged(pLevel && PortPlayerCaughtOnTape(), &s_Events.bRecorded))
        FireEvent("recorded_changed", 1);
    if (!g_ModLua.L || !ModHitman())
        return;
    PollActors();
    PollFrisk(pGame, pLevel);
    if (g_ModLua.L && ModHitman())
        PollPlayerDeath(pHitman);
}

void ModLuaEventsReset()
{
    SDL_zero(s_Events);
}

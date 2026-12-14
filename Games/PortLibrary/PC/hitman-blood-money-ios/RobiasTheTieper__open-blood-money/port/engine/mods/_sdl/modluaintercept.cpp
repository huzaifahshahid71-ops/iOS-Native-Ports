// The Lua intercepts (obm.intercept): the port's versions of the game functions
// concerned ask the mods before the game applies damage, lets an observer see
// through 47's disguise, picks something up, changes clothes or credits a kill,
// and do what the mods' answers say instead (docs/modding/lua.md). The damage
// intercept also serves obm.ai.set_invulnerable.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/system/sysinterface.h"
#include "hitman3/characters/damage.h"
#include "hitman3/characters/damagetype.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

enum {
    MOD_INTERCEPT_DAMAGE_NOTES = 16,
    MOD_INTERCEPT_MAX_INVULNERABLE = 64
};

// How long a damage message's note waits for the damage it brings: the script
// takes the damage when it handles the message, in the same frame or the next.
static const float MOD_INTERCEPT_NOTE_LIFETIME = 0.5f;

struct SModDamageNote {
    REF rTarget;
    REF rSource;
    int32 eKind;
    float fTime;
};

static struct SModInterceptState {
    SModDamageNote aNotes[MOD_INTERCEPT_DAMAGE_NOTES];
    int32 lNextNote;
    REF arInvulnerable[MOD_INTERCEPT_MAX_INVULNERABLE];
    int32 lInvulnerableCount;
} s_Intercept;

// The kinds of damage by EDamageType, as the damage intercept names them.
static const char *const s_apszDamageKinds[] = { "unknown", "bullet", "unarmed", "chloroform", "strangle", "edged",
    "cut_throat", "explosion", "melee", "blunt", "large_blunt", "pushed", "fall", "poison", "anaesthetic", "laxative",
    "strangle", "aphrodisiac" };

static const char *DamageKindName(int32 eKind)
{
    const int32 lCount = static_cast<int32>(sizeof(s_apszDamageKinds) / sizeof(s_apszDamageKinds[0]));
    return eKind >= 0 && eKind < lCount ? s_apszDamageKinds[eKind] : "unknown";
}

static const char *const s_apszKillCredits[] = { "player", "accident", "other" };

static void PushRefOrNil(lua_State *L, REF rRef)
{
    if (rRef && ModRefToGeom(rRef))
        lua_pushinteger(L, static_cast<lua_Integer>(rRef));
    else
        lua_pushnil(L);
}

void ModLuaInterceptReset()
{
    SDL_zero(s_Intercept);
}

void PortModNoteActorDamageMessage(REF rTarget, const void *pMessage)
{
    if (!rTarget || !pMessage)
        return;
    const zmsg_actordamage *pDamage = static_cast<const zmsg_actordamage *>(pMessage);
    SModDamageNote *pNote = 0;
    for (int32 i = 0; i < MOD_INTERCEPT_DAMAGE_NOTES && !pNote; i++) {
        if (s_Intercept.aNotes[i].rTarget == rTarget)
            pNote = &s_Intercept.aNotes[i];
    }
    if (!pNote) {
        pNote = &s_Intercept.aNotes[s_Intercept.lNextNote];
        s_Intercept.lNextNote = (s_Intercept.lNextNote + 1) % MOD_INTERCEPT_DAMAGE_NOTES;
    }
    pNote->rTarget = rTarget;
    pNote->rSource = pDamage->rowner;
    pNote->eKind = pDamage->idamagetype;
    pNote->fTime = g_pSysInterface->FrameTime;
}

// The note of the damage message the actor is taking damage from, which it uses up.
static bool TakeDamageNote(REF rTarget, SModDamageNote *pOut)
{
    for (int32 i = 0; i < MOD_INTERCEPT_DAMAGE_NOTES; i++) {
        SModDamageNote &Note = s_Intercept.aNotes[i];
        if (Note.rTarget != rTarget)
            continue;
        Note.rTarget = 0;
        if (g_pSysInterface->FrameTime - Note.fTime > MOD_INTERCEPT_NOTE_LIFETIME)
            return false;
        *pOut = Note;
        return true;
    }
    return false;
}

bool PortModActorInvulnerable(REF rActor)
{
    for (int32 i = 0; i < s_Intercept.lInvulnerableCount; i++) {
        if (s_Intercept.arInvulnerable[i] == rActor)
            return true;
    }
    return false;
}

// A number answer replaces the argument at lArg for the next interceptor (never
// below 0); false makes the answer 0 or cancels, and ends the round.
struct SModAmountAnswer {
    float fAmount;
    bool bFalse;
    int lArg;
};

static bool AmountAnswer(lua_State *L, int lFirstArg, void *pUser)
{
    SModAmountAnswer *pAnswer = static_cast<SModAmountAnswer *>(pUser);
    if (lua_type(L, -1) == LUA_TBOOLEAN && !lua_toboolean(L, -1)) {
        pAnswer->bFalse = true;
        return false;
    }
    if (lua_type(L, -1) == LUA_TNUMBER) {
        const lua_Number fValue = lua_tonumber(L, -1);
        if (fValue == fValue && fValue < 1.0e30 && fValue > -1.0e30) {
            pAnswer->fAmount = SDL_max(static_cast<float>(fValue), 0.0f);
            lua_pushnumber(L, pAnswer->fAmount);
            lua_replace(L, lFirstArg + pAnswer->lArg);
        }
    }
    return true;
}

bool PortModInterceptActorDamage(ZHM3Actor *pActor, float *pfDamage)
{
    SModDamageNote Note;
    if (!TakeDamageNote(pActor->GetRef(), &Note)) {
        Note.rSource = 0;
        Note.eKind = UNKNOWN;
    }
    if (PortModActorInvulnerable(pActor->GetRef())) {
        *pfDamage = 0.0f;
        return true;
    }
    if (!ModInterceptActive("damage"))
        return true;
    lua_State *L = g_ModLua.L;
    PushActorTable(L, pActor);
    lua_pushnumber(L, *pfDamage);
    PushRefOrNil(L, Note.rSource);
    lua_pushstring(L, DamageKindName(Note.eKind));
    SModAmountAnswer Answer = { *pfDamage, false, 1 };
    FireIntercept("damage", 4, AmountAnswer, &Answer);
    if (Answer.bFalse)
        return false;
    *pfDamage = Answer.fAmount;
    return true;
}

bool PortModInterceptPlayerDamage(float *pfDamage, REF rSource, int32 eKind)
{
    if (!ModInterceptActive("player_damage"))
        return true;
    lua_State *L = g_ModLua.L;
    lua_pushnumber(L, *pfDamage);
    PushRefOrNil(L, rSource);
    lua_pushstring(L, DamageKindName(eKind));
    SModAmountAnswer Answer = { *pfDamage, false, 0 };
    FireIntercept("player_damage", 3, AmountAnswer, &Answer);
    if (Answer.bFalse)
        return false;
    *pfDamage = Answer.fAmount;
    return true;
}

float PortModInterceptSuspicion(REF rObserver, float fLoss)
{
    if (!ModInterceptActive("suspicion"))
        return fLoss;
    ZGEOM *pGeom = ModRefToGeom(rObserver);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom))
        return fLoss;
    lua_State *L = g_ModLua.L;
    PushActorTable(L, static_cast<ZHM3Actor *>(pGeom));
    lua_pushnumber(L, fLoss);
    SModAmountAnswer Answer = { fLoss, false, 1 };
    FireIntercept("suspicion", 2, AmountAnswer, &Answer);
    return Answer.bFalse ? 0.0f : Answer.fAmount;
}

// False vetoes and ends the round.
static bool VetoAnswer(lua_State *L, int, void *pUser)
{
    if (lua_type(L, -1) == LUA_TBOOLEAN && !lua_toboolean(L, -1)) {
        *static_cast<bool *>(pUser) = false;
        return false;
    }
    return true;
}

bool PortModInterceptPickup(REF rItem)
{
    if (!ModInterceptActive("pickup"))
        return true;
    lua_State *L = g_ModLua.L;
    PushRefOrNil(L, rItem);
    ZGEOM *pGeom = ModRefToGeom(rItem);
    lua_pushstring(L, pGeom && pGeom->m_pBaseGeom ? BaseGeomName(pGeom->m_pBaseGeom) : "");
    bool bAllow = true;
    FireIntercept("pickup", 2, VetoAnswer, &bAllow);
    return bAllow;
}

bool PortModInterceptDisguise(REF rOutfit, REF rFrom)
{
    if (!ModInterceptActive("disguise"))
        return true;
    lua_State *L = g_ModLua.L;
    lua_pushstring(L, ModOutfitName(rOutfit));
    ZGEOM *pFrom = ModRefToGeom(rFrom);
    if (pFrom && IsGeomType<ZHM3Actor>(pFrom))
        PushActorTable(L, static_cast<ZHM3Actor *>(pFrom));
    else
        PushRefOrNil(L, rFrom);
    bool bAllow = true;
    FireIntercept("disguise", 2, VetoAnswer, &bAllow);
    return bAllow;
}

// "player", "accident" or "other" changes the credit, for the next interceptor too.
static bool KillAnswer(lua_State *L, int lFirstArg, void *pUser)
{
    if (lua_type(L, -1) != LUA_TSTRING)
        return true;
    const char *pszCredit = lua_tostring(L, -1);
    for (int32 i = 0; i < static_cast<int32>(sizeof(s_apszKillCredits) / sizeof(s_apszKillCredits[0])); i++) {
        if (SDL_strcmp(pszCredit, s_apszKillCredits[i]) == 0) {
            *static_cast<int32 *>(pUser) = i;
            lua_pushstring(L, s_apszKillCredits[i]);
            lua_replace(L, lFirstArg + 1);
        }
    }
    return true;
}

int32 PortModInterceptKill(REF rActor, int32 eCredit)
{
    if (!ModInterceptActive("kill"))
        return eCredit;
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom))
        return eCredit;
    lua_State *L = g_ModLua.L;
    PushActorTable(L, static_cast<ZHM3Actor *>(pGeom));
    lua_pushstring(L, s_apszKillCredits[eCredit]);
    FireIntercept("kill", 2, KillAnswer, &eCredit);
    return eCredit;
}

// obm.ai.set_invulnerable(ref, on): the actor takes no damage while on. True if
// the ref names an actor (and, turning it on, if there was room for it).
int LuaAiSetInvulnerable(lua_State *L)
{
    const REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    const bool bOn = lua_toboolean(L, 2) != 0;
    ZGEOM *pGeom = ModRefToGeom(rActor);
    if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    for (int32 i = 0; i < s_Intercept.lInvulnerableCount; i++) {
        if (s_Intercept.arInvulnerable[i] != rActor)
            continue;
        if (!bOn)
            s_Intercept.arInvulnerable[i] = s_Intercept.arInvulnerable[--s_Intercept.lInvulnerableCount];
        lua_pushboolean(L, 1);
        return 1;
    }
    if (bOn) {
        if (s_Intercept.lInvulnerableCount >= MOD_INTERCEPT_MAX_INVULNERABLE) {
            lua_pushboolean(L, 0);
            return 1;
        }
        s_Intercept.arInvulnerable[s_Intercept.lInvulnerableCount++] = rActor;
    }
    lua_pushboolean(L, 1);
    return 1;
}

int LuaAiIsInvulnerable(lua_State *L)
{
    lua_pushboolean(L, PortModActorInvulnerable(static_cast<REF>(luaL_checkinteger(L, 1))) ? 1 : 0);
    return 1;
}

// REPRISAL HANDLING (openblood.reprisal_weapons handling), kept out of the game
// source (port/overrides.json, docs/development/port/overrides.md): 47's front
// enemy, the person he can push, knock out or take as a human shield, is found
// in Reprisal's wider box. With the option off it is the game's code.
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/_sdl/frontenemysdl.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "openblood/crt.h"

// The game's front box for 47 (ZHitman3::ClassFrameUpdate) is 30 to each side,
// 60 up and down and 80 along, its centre 70 ahead. Reprisal builds its
// close-combat box from three preferences (registered defaults below): half
// extents (W, 60, D + B), centre 10 - D ahead, so it reaches as far ahead but
// 110 to each side and 110 behind.
static const float CLOSE_COMBAT_MAX_DISTANCE = 30.0f;    // CloseCombatMaxDistance (D)
static const float CLOSE_COMBAT_BACKWARDS_OFFSET = 100.0f; // CloseCombatBackwardsOffset (B)
static const float CLOSE_COMBAT_BOX_WIDTH = 110.0f;      // CloseCombatBoxWidth (W)
static const float GAME_FRONT_RANGE[3] = { 30.0f, 60.0f, 80.0f };
static const float GAME_FRONT_OFFSET_Z = 10.0f - 80.0f;
static const float REPRISAL_FRONT_RANGE[3] = { CLOSE_COMBAT_BOX_WIDTH, 60.0f, CLOSE_COMBAT_MAX_DISTANCE + CLOSE_COMBAT_BACKWARDS_OFFSET };
static const float REPRISAL_FRONT_OFFSET[3] = { 0.0f, 0.0f, 10.0f - CLOSE_COMBAT_MAX_DISTANCE };

static bool s_bGameFrontBox;

REF PortNearestFrontEnemyGameBox(ZPlayer *pPlayer)
{
    const float vOffset[3] = { 0.0f, 0.0f, GAME_FRONT_OFFSET_Z };
    s_bGameFrontBox = true;
    const REF rEnemy = pPlayer->GetNearestEnemy(vOffset, GAME_FRONT_RANGE);
    s_bGameFrontBox = false;
    return rEnemy;
}

// src/engine/geomsextend/zplayer.cpp, 0x001cfebc.
bool CheckPointInsideBox(const float *vPoint, const float *m0, const float *p0, const float *s0);

// ZPlayer::GetNearestEnemy's scan (0x001cff68), less its choice of the nearest.
void PortVisitFrontEnemies(ZPlayer *pPlayer, const float *v0, const float *s0, PortFrontEnemyVisit pfnVisit, void *pContext)
{
    M33 m0;
    V3 p0;
    V3 v1;
    pPlayer->GetRootCenter(m0, p0);
    vmmul(v1, v0, m0);
    vadd(p0, p0, v1);
    ZBaseGeom *GroupList[2048];
    uint32 lNrGroups = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(GroupList, GroupList + 2048, GT_Groups, m0, p0, s0, COLIMASK_Background, false, true, true);
    for (uint32 a = 0; a != lNrGroups; a++) {
        for (ZBaseGeom *pZGeom = static_cast<ZGROUP *>(GroupList[a]->m_pExtraGeom)->m_pGroupFirst; pZGeom; pZGeom = pZGeom->Next()) {
            if (!pZGeom->m_pExtraGeom)
                continue;
            if (!stristr(pZGeom->m_pExtraGeom->Name(), "ground"))
                continue;
            ZGEOM *pEnemy = pZGeom->m_pExtraGeom;
            if (!IsGeomType<ZActor>(pEnemy))
                continue;
            if (!static_cast<ZActor *>(pEnemy)->GetActorState())
                continue;
            if (!pPlayer->IsValidEnemy(pEnemy))
                continue;
            V3 p1;
            pEnemy->GetCen(p1);
            p1[1] += 25.0f;
            pEnemy->GetRootPoint(p1);
            if (!CheckPointInsideBox(p1, m0, p0, s0))
                continue;
            M33 m2;
            M33 m1;
            V3 v2;
            V3 v3;
            pPlayer->GetBoneMatPos(m2, v2, HEAD);
            pPlayer->GetRootPoint(v2);
            static_cast<ZLNKOBJ *>(pEnemy)->GetBoneMatPos(m1, v3, HEAD);
            pEnemy->GetRootPoint(v3);
            v3[1] += 20.0f;
            v2[1] += 20.0f;
            COLI coli;
            coli.m_bBothSides = true;
            v3copy(coli.lp, v2);
            vsub(coli.ln, v3, v2);
            if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Sight, -1, true, false))
                continue;
            pfnVisit(static_cast<ZActor *>(pEnemy), p0, p1, pContext);
        }
    }
}

struct SNearestEnemy {
    REF rNearest;
    V1 fNearestDistance;
};

static void NearestEnemyVisit(ZActor *pEnemy, const float *p0, const float *p1, void *pContext)
{
    SNearestEnemy *pNearest = static_cast<SNearestEnemy *>(pContext);
    V1 fDistance = vdist(p0, p1);
    if (fDistance < pNearest->fNearestDistance) {
        pNearest->fNearestDistance = fDistance;
        pNearest->rNearest = pEnemy->GetRef();
    }
}

// Port copy of 0x001cff68: ZPlayer::GetNearestEnemy (876 bytes) (src/engine/geomsextend/zplayer.cpp)
// The scan is PortVisitFrontEnemies, which the wire's Enhanced target shares.
REF ZPlayer::GetNearestEnemy(const float *v0, const float *s0)
{
    // Port: REPRISAL HANDLING widens 47's front box.
    if (!s_bGameFrontBox && IsGeomType<ZHitman3>(this) && s0[0] == GAME_FRONT_RANGE[0] && s0[1] == GAME_FRONT_RANGE[1] &&
        s0[2] == GAME_FRONT_RANGE[2] && v0[2] == GAME_FRONT_OFFSET_Z && ReprisalHandling()) {
        v0 = REPRISAL_FRONT_OFFSET;
        s0 = REPRISAL_FRONT_RANGE;
    }
    SNearestEnemy Nearest;
    Nearest.rNearest = 0;
    Nearest.fNearestDistance = 1e38f;
    PortVisitFrontEnemies(this, v0, s0, NearestEnemyVisit, &Nearest);
    return Nearest.rNearest;
}
#include "engine/ScriptInterfaces/pathfinder.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/boids/clients/human.h"
#include "engine/geomsextend/zactor.h"
#include "openblood/engine_types.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/pf4interface.h"

// 0x0026dd3c: Pathfinder__Isvectinside (104 bytes)
unsigned char Pathfinder__Isvectinside(v3 vIn) {
    V3 v0;
    v3copy(v0, &vIn.x);
    return g_pSysInterface->m_pEngineData->m_pPathfinder4Data->PositionInside(v0);
}

// 0x0026dda4: Pathfinder__Isposinside (64 bytes)
unsigned char Pathfinder__Isposinside(float x, float y, float z) {
    v3 v = { x, y, z };
    return Pathfinder__Isvectinside(v);
}

// 0x0026dde4: Pathfinder__Getsearchposaroundpos (480 bytes)
v3 Pathfinder__Getsearchposaroundpos(v3 center, float radius, int nPositions, int posNr) {
    PF4::ZInterface *pf = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation location;
    V2 vEnd;
    g_pEngineData->m_pPathfinder4Data->MapLocation(&center.x, location);
    float deltaAngle = 6.2831855f / nPositions + 3.1415927f;
    float rad = posNr * deltaAngle;
    vEnd[0] = radius * fast_cos(rad);
    vEnd[1] = radius * fast_sin(rad);
    V3 dir;
    zmath::vset(dir, vEnd[0], 0.0f, vEnd[1]);
    vEnd[0] = vEnd[0] + center.x;
    vEnd[1] = vEnd[1] + center.z;
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(location, vEnd, radius, vHitLine, vEvadePoint, bHit, 0, false, false);
    if (bHit)
        vsetlen(dir, fDist * 0.9f);
    v3 res;
    res.x = center.x + dir[0];
    res.y = center.y + dir[1];
    res.z = center.z + dir[2];
    return res;
}

// 0x0026dfc4: Pathfinder__Getposaroundpos (452 bytes)
v3 Pathfinder__Getposaroundpos(v3 pos, float radius) {
    PF4::ZInterface *pf = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation location;
    V2 vEnd;
    g_pEngineData->m_pPathfinder4Data->MapLocation(&pos.x, location);
    float rad = g_pSysInterface->FRand(0, 0) * 6.2831855f;
    vEnd[0] = radius * fast_cos(rad);
    vEnd[1] = radius * fast_sin(rad);
    V3 dir;
    zmath::vset(dir, vEnd[0], 0.0f, vEnd[1]);
    vEnd[0] = vEnd[0] + pos.x;
    vEnd[1] = vEnd[1] + pos.z;
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(location, vEnd, radius, vHitLine, vEvadePoint, bHit, 0, false, false);
    if (bHit)
        vsetlen(dir, fDist * 0.9f);
    v3 res;
    res.x = pos.x + dir[0];
    res.y = pos.y + dir[1];
    res.z = pos.z + dir[2];
    return res;
}

// 0x0026e188: Pathfinder__Getentitypos (96 bytes)
v3 Pathfinder__Getentitypos(REF rActor) {
    ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rActor));
    v3 pos;
    v3copy(&pos.x, pActor->m_Entity.GetPosition());
    return pos;
}

// 0x0026e1e8: Pathfinder__Getclosestwallpos (496 bytes)
v3 Pathfinder__Getclosestwallpos(REF rActor, v3 vDest) {
    ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rActor));
    if (!pActor) {
        vreset(&vDest.x);
        return vDest;
    }
    PF4::ZInterface *pf = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    V3 vD;
    v3copy(vD, &vDest.x);
    V3 v1;
    vreset(v1);
    pActor->GetRootPoint(v1);
    V3 v2;
    V2 vEnd;
    vEnd[0] = vD[0];
    vEnd[1] = vD[2];
    vsub(v2, vD, v1);
    float fMaxDist = vlen(v2);
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    float fDist = pf->FindWallIntersection(pActor->m_Entity.GetLocation(), vEnd, fMaxDist, vHitLine, vEvadePoint, bHit, 0, false, false);
    if (bHit) {
        vsub(vD, v1);
        vnorm(vD);
        vscalar(vD, fDist);
        vadd(vD, vD, v1);
    }
    v3copy(&vDest.x, vD);
    return vDest;
}

// 0x0026e3d8: Pathfinder__Teleportboid (100 bytes)
void Pathfinder__Teleportboid(REF rActor, v3 pos) {
    ZActor *pActor = static_cast<ZActor *>(ZGEOM::RefToPtr(rActor));
    if (pActor)
        pActor->GetBoid()->TeleportPosition(ZVector3f(pos.x, pos.y, pos.z));
}

// 0x0026e43c: Pathfinder__Iswallbetweenpoints (304 bytes)
unsigned char Pathfinder__Iswallbetweenpoints(v3 vPos, v3 vPos2) {
    PF4::ZInterface *pf = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation kLoc;
    V3 v0;
    V3 v1;
    V2 vEnd;
    v3copy(v0, &vPos.x);
    v3copy(v1, &vPos2.x);
    pf->MapLocation(v0, kLoc);
    vEnd[0] = v1[0];
    vEnd[1] = v1[2];
    float fMaxDist = vdist(v0, v1);
    V3 vHitLine[2];
    V3 vEvadePoint;
    bool bHit = false;
    pf->FindWallIntersection(kLoc, vEnd, fMaxDist, vHitLine, vEvadePoint, bHit, 0, true, false);
    return bHit != 0;
}


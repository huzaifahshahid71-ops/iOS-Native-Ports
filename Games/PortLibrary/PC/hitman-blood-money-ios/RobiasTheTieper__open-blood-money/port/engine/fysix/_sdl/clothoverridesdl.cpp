// The cloth's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md):
// - ZCloth::DrawIt steps the cloth in fixed 1/40 s steps from an accumulator;
//   above 30 frames a second a cloth drawn twice in a frame takes the frame's
//   time once (docs/guide/frame-rate.md);
// - with the launcher's PC physics it steps the cloth as the PC version does
//   (docs/guide/enhancements.md);
// - with the PC data it writes each strip element from the particle under it
//   (docs/development/port/pc-rendering.md, "47's tie").
#include "engine/system/_ps2/addscaled.h"
#include "engine/system/debugbreak.h"
#include "engine/fysix/cloth.h"
#include "engine/system/scratchpad.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

extern "C" void Cloth_UpdatePrims(float *pPositions, uint16 *pTriangles, uint32 lNrTriangles, uint32 lNrParticles, uint16 *pCopyList, uint32 lCopyListLen);

namespace {
// The PC version's cloth step and accumulator cap (0x762c14, 0x76340c) and its
// obstacle radius (0x41f00000).
const float PC_CLOTH_STEP = 0.02f;
const float PC_CLOTH_MAX_SYNC = 0.099999994f;
const float PC_CLOTH_OBSTACLE_RADIUS = 30.0f;

// Copy of the portable SolveConstraint in src/engine/fysix/cloth.cpp, a file-level
// function there: one distance constraint, as the PS2's inline VU0 code solves it.
void SolveConstraint(const ClothConstraint *pConstraint, float *pPositions, float fElasticity)
{
    float *a = &pPositions[pConstraint->ix1 * 3];
    float *b = &pPositions[pConstraint->ix2 * 3];
    V3 vDelta;
    vsub(vDelta, b, a);
    float fRatio = pConstraint->m_fDoubleSquare / (vdot(vDelta, vDelta) + pConstraint->m_fSquare);
    float fWeightA = pConstraint->m_fWeightedInvMassSum * fElasticity;
    float fWeightB = 0.0f - fElasticity + pConstraint->m_fWeightedInvMassSum * fElasticity;
    fWeightA = fWeightA - fWeightA * fRatio;
    fWeightB = fWeightB - fWeightB * fRatio;
    for (int i = 0; i < 3; i++) {
        a[i] = a[i] + vDelta[i] * fWeightA;
    }
    for (int i = 0; i < 3; i++) {
        b[i] = b[i] + vDelta[i] * fWeightB;
    }
}

// PC data: the PC version's cloth block has one particle per vertex of the PC
// mesh, in its vertex order and with no copy list, and the PC renderer writes
// them straight into the mesh's vertex buffer. The converter made that mesh
// strips (pcprims.cpp), which order the vertices by strip and repeat some, so
// the positions written as they came landed on the wrong elements and
// scrambled the cloth: 47's tie crumpled at the knot and went thin. Each strip
// element is matched once to the particle at its rest position, and the
// cloth's positions and normals are written per element.
struct SClothElementsSDL {
    const SPrimStripsPS2 *pStrips;
    uint16 *pParticles; // one per strip element; 0 when the strips do not lie on the cloth
};

SClothElementsSDL *s_pClothElements;
uint32 s_lClothElements;
uint32 s_lClothElementsCapacity;
uint32 s_lClothGeneration;
float *s_pClothScratch;
uint32 s_lClothScratchFloats;

// In every mission that has cloth, each element lies within 0.11 of a unit of
// its particle (the strips' grid and the PC data's own rounding) and none
// within 0.25 of two; the tie's particles are 0.6 or more apart.
const float CLOTH_MATCH_DISTANCE_SQ = 0.25f * 0.25f;

float *ClothScratch(uint32 lFloats)
{
    if (lFloats > s_lClothScratchFloats) {
        float *pScratch = static_cast<float *>(SDL_realloc(s_pClothScratch, lFloats * sizeof(float)));
        if (!pScratch)
            return 0;
        s_pClothScratch = pScratch;
        s_lClothScratchFloats = lFloats;
    }
    return s_pClothScratch;
}

// The particle under each element of the strips, matched against the rest
// positions before the cloth first writes them. Kept until the prims are
// replaced (MeshCacheGeneration).
const uint16 *ClothElementParticles(ZPrimControlPS2 *pControl, const SPrimStripsPS2 *pStrips, const float *pRest, uint32 lNrParticles)
{
    if (s_lClothGeneration != MeshCacheGeneration()) {
        for (uint32 i = 0; i != s_lClothElements; i++)
            SDL_free(s_pClothElements[i].pParticles);
        s_lClothElements = 0;
        s_lClothGeneration = MeshCacheGeneration();
    }
    for (uint32 i = 0; i != s_lClothElements; i++) {
        if (s_pClothElements[i].pStrips == pStrips)
            return s_pClothElements[i].pParticles;
    }
    if (s_lClothElements == s_lClothElementsCapacity) {
        uint32 lCapacity = s_lClothElementsCapacity ? s_lClothElementsCapacity * 2 : 16;
        SClothElementsSDL *pElements = static_cast<SClothElementsSDL *>(SDL_realloc(s_pClothElements, lCapacity * sizeof(SClothElementsSDL)));
        if (!pElements)
            return 0;
        s_pClothElements = pElements;
        s_lClothElementsCapacity = lCapacity;
    }
    SClothElementsSDL *pEntry = &s_pClothElements[s_lClothElements++];
    pEntry->pStrips = pStrips;
    pEntry->pParticles = 0;
    uint32 lEntries = pStrips->lNrEntries;
    if (!lEntries || lNrParticles > 0x10000)
        return 0;
    float *pVertices = static_cast<float *>(SDL_malloc(lEntries * 4 * sizeof(float)));
    uint16 *pParticles = static_cast<uint16 *>(SDL_malloc(lEntries * sizeof(uint16)));
    bool bMatch = pVertices && pParticles && pControl->UnpackVertices(pVertices, pStrips) == lEntries;
    for (uint32 e = 0; bMatch && e != lEntries; e++) {
        const float *v = pVertices + 4 * e;
        float fBest = 0.0f;
        uint32 lBest = 0;
        for (uint32 p = 0; p != lNrParticles; p++) {
            const float *r = pRest + 3 * p;
            float fDistance = (v[0] - r[0]) * (v[0] - r[0]) + (v[1] - r[1]) * (v[1] - r[1]) + (v[2] - r[2]) * (v[2] - r[2]);
            if (!p || fDistance < fBest) {
                fBest = fDistance;
                lBest = p;
            }
        }
        bMatch = fBest <= CLOTH_MATCH_DISTANCE_SQ;
        pParticles[e] = static_cast<uint16>(lBest);
    }
    SDL_free(pVertices);
    if (!bMatch) {
        SDL_Log("cloth: strips %p do not lie on the cloth's %u particles; left unwritten", static_cast<const void *>(pStrips), lNrParticles);
        SDL_free(pParticles);
        return 0;
    }
    pEntry->pParticles = pParticles;
    return pParticles;
}

// Writes the cloth to each strips sub-prim of lPrim that lies on its particles.
void ClothWritePcPrims(uint32 lPrim, const float *pPositions, const float *pNormals, const float *pRest, uint32 lNrParticles)
{
    ZPrimControlPS2 *pControl = static_cast<ZPrimControlPS2 *>(g_pRenderDll->m_pPrimControl);
    for (; lPrim; lPrim = pControl->GetSubPrim(lPrim, 1)) {
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(pControl->GetPrimData(lPrim));
        if ((pStrips->lType != PRIMTYPE_STRIPS && pStrips->lType != PRIMTYPE_STRIPS_DOT3) || pStrips->lKeys)
            continue;
        const uint16 *pParticles = ClothElementParticles(pControl, pStrips, pRest, lNrParticles);
        uint32 lEntries = pStrips->lNrEntries;
        float *pOut = pParticles ? ClothScratch(6 * lEntries) : 0;
        if (!pOut)
            continue;
        float *pOutNormals = pOut + 3 * lEntries;
        for (uint32 e = 0; e != lEntries; e++) {
            const uint32 p = 3 * pParticles[e];
            vcopy(pOut + 3 * e, pPositions + p);
            vcopy(pOutNormals + 3 * e, pNormals + p);
        }
        pControl->SetPrimExtraData(lPrim, PRIMDATA_VERTICES, pOut, lEntries);
        pControl->SetPrimExtraData(lPrim, PRIMDATA_NORMALS, pOutNormals, lEntries);
    }
}
} // namespace

// Port copy of ZCloth::DrawIt (src/engine/fysix/cloth.cpp, 0x0025a254).
void ZCloth::DrawIt(const float *m0, const float *p0)
{
    if (!m_lNrParticles)
        return;
    if (g_pSysInterface->DeltaFrameTime <= 0.0f)
        return;
    bool simulate = true;
    if (m_pCurClothPositionPtr) {
        if (ZAbs(static_cast<float>(g_pSysInterface->FrameTime - m_pCurClothPositionPtr->LastUsedTime)) < 0.000001f)
            simulate = false;
    }
    // Port: PC physics steps the cloth as the PC (0x580930): 1/50 s steps with
    // the accumulator capped at 0.1 s, where the PS2 takes 1/40 s steps and caps
    // it at 0.125 s.
    const bool bPcPhysics = Settings().bPcPhysics;
    const float fStep = bPcPhysics ? PC_CLOTH_STEP : 1.0f / 40.0f;
    const float fMaxSync = bPcPhysics ? PC_CLOTH_MAX_SYNC : 0.12499999f;
    bool positionsChanged = false;
    if (simulate) {
        m_fSyncTimeStep += g_pSysInterface->DeltaFrameTime;
        // Port: a cloth drawn twice in a frame (a character's coat in the main
        // view and in a shadow or mirror view) must take the frame's time once.
        // The test above skips the second call only when the first one stepped
        // and marked the buffer with this frame's time, which at 30 frames a
        // second is every frame; above 40 most frames take no step, and the
        // cloth gathered the frame's time once per call: 66 steps a second
        // instead of 40 in M01 at 144 frames a second. Above 30 frames a second
        // the buffer is marked whenever the frame's time is taken.
        if (!PS2FrameRate() && m_pCurClothPositionPtr)
            m_pCurClothPositionPtr->LastUsedTime = g_pSysInterface->FrameTime;
        if (m_fSyncTimeStep > fMaxSync)
            m_fSyncTimeStep = fMaxSync;
        while (m_fSyncTimeStep >= fStep) {
            positionsChanged = true;
            m_fSyncTimeStep -= fStep;
            const unsigned long long lTraceStart = PhysicsTraceBegin();
            V3 gravityVect = { 0.0f, -1.0f, 0.0f };
            uint32 i;
            uint32 j;
            vmtmul(gravityVect, m0);
            if (g_pSysInterface->WindowFirst->GetInCutSequence()) {
                ZPlayer *pHero = static_cast<ZPlayer *>(ZGEOM::RefToPtr(m_rHero));
                if (pHero && (pHero->m_CurrentStatus & PLAYER_STATUS_Dead)) {
                    zmath::vset(gravityVect, 0.0f, -1.0f, 0.0f);
                    GetLocalVect(gravityVect);
                }
            }
            if (!m_pCurClothPositionPtr) {
                if (g_pSysInterface->PreFrameTime >= m_pGroupActiveTime[0]) {
                    for (uint32 i = 0; i < m_iMaxNrVisible; i++) {
                        if (m_ppPositions[i].m_pOwner && g_pSysInterface->PreFrameTime > m_ppPositions[i].LastUsedTime) {
                            ZCloth *owner = m_ppPositions[i].m_pOwner;
                            owner->m_pCurClothPositionPtr = 0;
                            owner->BaseGeom()->SetPrim(owner->m_iOrgPrim);
                            m_ppPositions[i].m_pOwner = 0;
                        }
                    }
                    m_pGroupActiveTime[0] = g_pSysInterface->FrameTime;
                }
                for (uint32 i = 0; i < m_iMaxNrVisible; i++) {
                    if (!m_ppPositions[i].m_pOwner) {
                        m_pCurClothPositionPtr = &m_ppPositions[i];
                        m_ppPositions[i].m_pOwner = this;
                        m_ppPositions[i].LastUsedTime = g_pSysInterface->FrameTime;
                        PrepareCloth(i, gravityVect);
                        BaseGeom()->m_lControl = (BaseGeom()->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
                        BaseGeom()->SetPrim(m_pCurClothPositionPtr->m_Prim);
                        break;
                    }
                }
                if (m_pCurClothPositionPtr)
                    break; // Upload the newly prepared positions before drawing.
            }
            if (!m_pCurClothPositionPtr)
                return;
            M33 tm0;
            V3 tp0;
            V3 sz;
            V3 movement;
            float l2;
            endian_float *pPositions;
            m_pCurClothPositionPtr->LastUsedTime = g_pSysInterface->FrameTime;
            mreset(tm0);
            vcopy(tp0, m_pBaseGeom->Cen());
            vmmul(tp0, m0);
            vadd(tp0, p0);
            sz[2] = sz[1] = sz[0] = m_pBaseGeom->Radius();
            if (m_OldPosition[0] == 0.0f && m_OldPosition[1] == 0.0f && m_OldPosition[2] == 0.0f)
                vcopy(m_OldPosition, tp0);
            vsub(movement, tp0, m_OldPosition);
            vcopy(m_OldPosition, tp0);
            vmtmul(movement, m0);
            l2 = vlen2(movement);
            if (l2 > 10000.0f) {
                if (!IsGeomType<ZTie>(this)) {
                    endian_float *pPositions = m_pCurClothPositionPtr->m_pPositions;
                    for (i = 0; i < m_lNrParticles; i++) {
                        vcopy(pPositions + i * 3, m_pParticles + i * 3);
                        vcopy(pPositions + (i + m_lNrParticles) * 3, m_pParticles + i * 3);
                    }
                }
                vreset(movement);
            } else if (l2 > 225.0f) {
                vscalar(movement, 1.0f / ZSqrt(l2));
            } else {
                vscalar(movement, 1.0f / 15.0f);
            }
            if (m_iUseWind == MOVEMENTBASED)
                vscalar(m_WindSpeed, movement, 0.125f);
            pPositions = m_pCurClothPositionPtr->m_pPositions;
            // Port: the PC passes its 1/50 s step (0.02) to both.
            if (m_iUseWind != MOVEMENTBASED)
                ApplyGravity(pPositions, gravityVect, movement, bPcPhysics ? PC_CLOTH_STEP : 0.025f);
            else
                ApplyGravity(pPositions, gravityVect, 0, bPcPhysics ? PC_CLOTH_STEP : 0.025f);
            ApplyWind(pPositions, bPcPhysics ? PC_CLOTH_STEP : 0.025f);
            ZBaseGeom *list[4];
            uint32 lNrDynamicGeoms = 0;
            // Port: the PC looks for the obstacles after the iterations.
            if (m_iActorCollision == ALL && !bPcPhysics)
                lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
                    list, list + 4, GT_StdObjs, tm0, tp0, sz, COLIMASK_Background, false, true, true);
            for (j = 0; j < m_iIterations; j++) {
                ClothConstraint *pCur3 = m_pConstraints;
                endian_float *myPos;
                endian_float *myPars;
                int32 *zeroTest;
                for (i = 0; i < m_lNrConstraints; i++, pCur3++) {
                    SolveConstraint(pCur3, pPositions, m_fElasticity);
                }
                HandleTensions(pPositions);
                myPos = pPositions;
                myPars = m_pParticles;
                zeroTest = reinterpret_cast<int32 *>(m_pParticlesInvMass);
                for (i = 0; i < m_lNrParticles; i++) {
                    if (*zeroTest == 0) {
                        myPos[0] = myPars[0];
                        myPos[1] = myPars[1];
                        myPos[2] = myPars[2];
                    }
                    zeroTest++;
                    myPos += 3;
                    myPars += 3;
                }
                // Port: the PC handles the obstacles once per step, after the
                // iterations, with or without wind.
                if (m_iUseWind != NO && !bPcPhysics) {
                    switch (m_iActorCollision) {
                    case NONE:
                        break;
                    case HERO:
                        HandleObstacle(m_pHero, 30.0f);
                        break;
                    case ALL:
                        for (i = 0; i < lNrDynamicGeoms; i++) {
                            if (IsGeomType<ZSTDOBJ>(list[i]))
                                HandleObstacle(list[i]->GetGeom(), 35.0f);
                        }
                        break;
                    }
                }
            }
            if (bPcPhysics) {
                // Port: the PC version's obstacles (0x580930): radius 30 for the
                // hero and for every dynamic ZSTDOBJ, where the PS2 uses 35 for
                // the dynamic ones.
                switch (m_iActorCollision) {
                case NONE:
                    break;
                case HERO:
                    HandleObstacle(m_pHero, PC_CLOTH_OBSTACLE_RADIUS);
                    break;
                case ALL:
                    lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
                        list, list + 4, GT_StdObjs, tm0, tp0, sz, COLIMASK_Background, false, true, true);
                    for (i = 0; i < lNrDynamicGeoms; i++) {
                        if (IsGeomType<ZSTDOBJ>(list[i]))
                            HandleObstacle(list[i]->GetGeom(), PC_CLOTH_OBSTACLE_RADIUS);
                    }
                    break;
                }
            } else if (m_iUseWind == NO) {
                switch (m_iActorCollision) {
                case NONE:
                    break;
                case HERO:
                    HandleObstacle(m_pHero, 30.0f);
                    break;
                case ALL:
                    for (i = 0; i < lNrDynamicGeoms; i++) {
                        if (IsGeomType<ZSTDOBJ>(list[i]))
                            HandleObstacle(list[i]->GetGeom(), 35.0f);
                    }
                    break;
                }
            }
            CollidePlanes();
            for (uint32 k = 0; k < m_lCopyListLen;) {
                uint32 s = m_pCopyList[k++] * 3;
                uint32 d = m_pCopyList[k++] * 3;
                vcopy(pPositions + d, pPositions + s);
            }
            PhysicsTraceEnd(PHYSICS_TRACE_CLOTH, lTraceStart);
        }
    }
    if (!positionsChanged || !m_pCurClothPositionPtr)
        return;
    endian_float *pPositions = m_pCurClothPositionPtr->m_pPositions;
    Cloth_UpdatePrims(pPositions, m_pTriangles, m_lNrTriangles,
        m_lNrParticles, m_pCopyList, m_lCopyListLen);
    uint32 lCurPrim = m_pCurClothPositionPtr->m_Prim;
    const unsigned char *lNormals = SPR_CLOTH_NORMALS;
    if (PcDataActive())
        ClothWritePcPrims(lCurPrim, pPositions, reinterpret_cast<const float *>(lNormals), m_pParticles, m_lNrParticles);
    for (uint32 i = 0; i < m_lNrClothPrims && !PcDataActive(); i++) {
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(
            lCurPrim, PRIMDATA_VERTICES, &m_pCurClothPositionPtr->m_pPositions[m_pPrimIndex[i * 2]],
            m_pPrimIndex[i * 2 + 1]);
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(
            lCurPrim, PRIMDATA_NORMALS, reinterpret_cast<const void *>(lNormals + m_pPrimIndex[i * 2] * 4),
            m_pPrimIndex[i * 2 + 1]);
        lCurPrim = g_pRenderDll->m_pPrimControl->GetSubPrim(lCurPrim, 1);
    }
    BaseGeom()->m_lControl = (BaseGeom()->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
}

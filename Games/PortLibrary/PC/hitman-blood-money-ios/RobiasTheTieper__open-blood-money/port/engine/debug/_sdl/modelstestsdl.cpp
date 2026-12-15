// OPENBLOOD_MODELS_TEST=closeup: close-ups of the characters of a scene for
// pc_models (docs/development/port/pc-assets.md, "PC character models in a
// disc run"). From the 300th frame 47 is in play, every 200 frames 47 is put
// one metre behind the next actor (nearest first) and turned away from it, so
// the third-person camera, three metres behind 47, looks at the actor's front
// from about two metres: inside the characters' level 0. Each step is logged
// with the actor's name and position; OPENBLOOD_MODELS_LOG and the captures
// show what was drawn.
#include "engine/debug/_sdl/modelstestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include <SDL3/SDL.h>
#include <math.h>

namespace {

enum {
    CLOSEUP_START = 300,
    CLOSEUP_EVERY = 200,
    CLOSEUP_ACTORS = 64
};

const float CLOSEUP_BEHIND = 100.0f;    // 47 this far behind the actor

const char *s_pszScenario;
uint32 s_lFrames;
uint32 s_lStep;

struct SActorDistance {
    ZHM3Actor *pActor;
    float fDistance;
};

// The order is fixed at the first step, from 47's starting place, and
// cleared with the frame count, so a new scene gets its own.
SActorDistance s_aOrder[CLOSEUP_ACTORS];
uint32 s_lOrder;

int SDLCALL CompareDistance(const void *pA, const void *pB)
{
    float a = static_cast<const SActorDistance *>(pA)->fDistance, b = static_cast<const SActorDistance *>(pB)->fDistance;
    return a < b ? -1 : a > b ? 1
                              : 0;
}

void Closeup(ZHitman3 *pHitman)
{
    SActorDistance aActors[CLOSEUP_ACTORS];
    uint32 lActors = 0;
    V3 vHitman;
    vreset(vHitman);
    pHitman->GetRootPoint(vHitman);
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && lActors != CLOSEUP_ACTORS; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZHM3Actor>(pGeom))
            continue;
        V3 v;
        vreset(v);
        pGeom->GetRootPoint(v);
        aActors[lActors].pActor = static_cast<ZHM3Actor *>(pGeom);
        aActors[lActors].fDistance = vdist(v, vHitman);
        lActors++;
    }
    if (!lActors)
        return;
    if (!s_lOrder) {
        SDL_memcpy(s_aOrder, aActors, sizeof(SActorDistance) * lActors);
        s_lOrder = lActors;
        SDL_qsort(s_aOrder, s_lOrder, sizeof(SActorDistance), CompareDistance);
    }
    ZHM3Actor *pActor = s_aOrder[s_lStep % s_lOrder].pActor;
    s_lStep++;
    // An actor of the order that has since gone is skipped.
    bool bPresent = false;
    for (uint32 i = 0; i != lActors && !bPresent; i++)
        bPresent = aActors[i].pActor == pActor;
    if (!bPresent)
        return;
    M33 mActor;
    V3 vActor;
    mreset(mActor);
    vreset(vActor);
    pActor->GetRootMatPos(mActor, vActor);
    // The actor's forward axis is its matrix's third row; 47 stands behind it
    // and faces the other way, so his camera looks at the actor's front.
    float vForward[3] = { mActor[6], 0.0f, mActor[8] };
    float fLength = sqrtf(vForward[0] * vForward[0] + vForward[2] * vForward[2]);
    if (fLength < 1e-3f)
        return;
    vForward[0] /= fLength;
    vForward[2] /= fLength;
    M33 m0;
    for (uint32 i = 0; i != 9; i++)
        m0[i] = mActor[i];
    m0[0] = -mActor[0];
    m0[2] = -mActor[2];
    m0[6] = -mActor[6];
    m0[8] = -mActor[8];
    V3 vFeet;
    vFeet[0] = vActor[0] - vForward[0] * CLOSEUP_BEHIND;
    vFeet[1] = vActor[1];
    vFeet[2] = vActor[2] - vForward[2] * CLOSEUP_BEHIND;
    DebugMoveHitman(pHitman, m0, vFeet);
    const char *pszName = pActor->m_pBaseGeom ? pActor->m_pBaseGeom->Name() : 0;
    SDL_Log("models test: step %u at frame %u: 47 behind actor %s (prim %u) at (%.0f %.0f %.0f)", s_lStep, s_lFrames, pszName ? pszName : "?",
        pActor->m_pBaseGeom ? pActor->m_pBaseGeom->GetPrimHandle() : 0, vActor[0], vActor[1], vActor[2]);
}

} // namespace

void ModelsTestFrame()
{
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_MODELS_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (SDL_strcmp(s_pszScenario, "closeup") != 0)
        return;
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive) {
        s_lFrames = 0;
        s_lStep = 0;
        s_lOrder = 0;
        return;
    }
    s_lFrames++;
    if (s_lFrames >= CLOSEUP_START && (s_lFrames - CLOSEUP_START) % CLOSEUP_EVERY == 0)
        Closeup(pHitman);
}

#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGGAME_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_DEBUGGAME_H

// What the debug overlay and the test scenarios share of the game: its data
// as Blood Money's, and moving 47.

#include "engine/enginedata/gamedata.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/hitman3/hm3gamedata.h"

// The game data (0 before the game has started).
inline ZHM3GameData *DebugGameData()
{
    return static_cast<ZHM3GameData *>(g_pGameData);
}

// Moves 47 as the closet does: ZHitman3::SetForcedMatPos at his centre height
// above pFeet, then SetRootTMParent at pFeet, both turned by m0.
inline void DebugMoveHitman(ZHitman3 *pHitman, float *m0, const float *pFeet)
{
    V3 v0;
    v3copy(v0, pFeet);
    v0[1] += pHitman->GetCenterHeight();
    pHitman->SetForcedMatPos(m0, v0);
    v0[1] -= pHitman->GetCenterHeight();
    pHitman->SetRootTMParent(m0, v0);
}

// Moves 47 to pFeet as DebugMoveHitman does, facing the way he faces.
inline void DebugPlaceHitman(ZHitman3 *pHitman, const float *pFeet)
{
    M33 m0;
    mreset(m0);
    pHitman->GetRootMat(m0);
    DebugMoveHitman(pHitman, m0, pFeet);
}

#endif

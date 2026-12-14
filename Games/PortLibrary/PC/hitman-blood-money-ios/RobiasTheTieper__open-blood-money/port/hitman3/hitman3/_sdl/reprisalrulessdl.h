#ifndef OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_REPRISALRULESSDL_H
#define OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_REPRISALRULESSDL_H

// The arithmetic of Reprisal's gameplay rules that the port's Reprisal options
// reproduce (docs/development/reprisal-differences/gameplay-rules.md), header
// only so that tools/port/tests/reprisal_rules_test.cpp can check it.

#include "openblood/engine_types.h"
#include <math.h>

// Reprisal's fibre-wire facing angle (0x168ce4c): the degrees between the
// horizontal direction (fDx, fDz) from 47 to the target and the camera's
// heading (fCx, fCz). Each is made unit length, a zero one staying zero (its
// angle is then 90); a cosine above 1 counts as 0 degrees, below -1 as 180.
inline float ReprisalFacingAngle(float fDx, float fDz, float fCx, float fCz)
{
    const float fD = sqrtf(fDx * fDx + fDz * fDz);
    const float fC = sqrtf(fCx * fCx + fCz * fCz);
    if (fD == 0.0f || fC == 0.0f)
        return 90.0f;
    const float fDot = (fDx * fCx + fDz * fCz) / (fD * fC);
    if (!(fDot <= 1.0f))
        return 0.0f;
    if (fDot < -1.0f)
        return 180.0f;
    return acosf(fDot) * (180.0f / 3.14159265358979f);
}

// Whether 47 is in the target's rear sector: the target's angle to him, in
// degrees, at least (360 - sector) / 2 from its front.
inline bool ReprisalInRearSector(float fAngleToHitman, float fSector)
{
    return fabsf(fAngleToHitman) >= (360.0f - fSector) * 0.5f;
}

// The head shots that end the last stand, by difficulty (0 Rookie to 3
// Professional), as Reprisal's ZHitman3 constructor sets them.
inline int32 ReprisalLastStandHeadshots(int32 lDifficulty)
{
    static const int32 s_alKills[] = { 1, 1, 2, 3 };
    return lDifficulty >= 0 && lDifficulty <= 3 ? s_alKills[lDifficulty] : 3;
}

// The HUD's health during the last stand, in per cent (0x168a330).
inline int32 ReprisalLastStandHealth(float fElapsed, float fTimeToDie)
{
    return 100 - static_cast<int32>(fElapsed * 100.0f / fTimeToDie);
}

// Whether a shot starts the hot-swap's wait (WeaponRoundFire, 0x16e3134): the
// rounds in the magazine and in the spare clips, counted before the shot's
// round is taken, are one or none.
inline bool ReprisalHotSwapLastRound(int32 lInMagazine, int32 lPerMagazine, int32 lClips)
{
    return lInMagazine + lPerMagazine * lClips <= 1;
}

// Whether 47's active movement keeps the hot-swap's inventory shut (0x1698ab0):
// climbing (10 to 15), a ladder or drainpipe (17, 18), dead (19), lining up a
// kill (20) or jumping to a balcony (23).
inline bool ReprisalBusyMovement(uint32 lMovement)
{
    return lMovement < 24 && ((1u << lMovement) & 0x9efc00u) != 0;
}

// Reprisal's ammunition warning (0x16f3ad8): bMagazineWeapon is a weapon in the
// right hand whose template has magazines and whose reload is allowed. Returns
// "RELOADING", "RELOAD", "NO AMMO", "LOW AMMO" or 0, and whether it pulses.
inline const char *ReprisalAmmoWarningRule(bool bMagazineWeapon, bool bReloading, int32 lPerMagazine, int32 lInMagazine,
    bool bSpare, bool bAutoReload, bool *pbPulsing)
{
    *pbPulsing = false;
    if (!bMagazineWeapon)
        return bReloading ? "RELOADING" : 0;
    if (lPerMagazine <= 0)
        return 0;
    const float fLeft = static_cast<float>(lInMagazine) / static_cast<float>(lPerMagazine);
    if (lPerMagazine > 3 && fLeft == 0.0f && !bAutoReload && bSpare) {
        *pbPulsing = true;
        return "RELOAD";
    }
    if (fLeft == 0.0f && !bSpare) {
        *pbPulsing = true;
        return "NO AMMO";
    }
    if (lPerMagazine > 3 && fLeft <= 0.25f && bSpare)
        return "RELOAD";
    if (fLeft <= 0.25f && !bSpare)
        return "LOW AMMO";
    return 0;
}

#endif

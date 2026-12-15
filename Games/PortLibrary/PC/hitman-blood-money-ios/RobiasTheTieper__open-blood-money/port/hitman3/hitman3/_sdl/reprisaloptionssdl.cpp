#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "hitman3/hitman3/_sdl/reprisalrulessdl.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/infodisplay.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/mods/_sdl/modmanager.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/geomsextend/zmovement.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

OBM_PRIVATE_MEMBER(ReprisalSneakForward, ZMovementBaseMove, ZAnimVariationDefs, m_SneakForward);
OBM_PRIVATE_MEMBER(ReprisalCrouchForward, ZHM3MovementPrimaryMove, ZAnimVariationDefs, m_CrouchForward);

// Reprisal's preferences that the port has no option for, at their registered
// defaults (build/reprisal/defaults.txt).
// CrouchSpeedPercent: the forward crouch and sneak speeds, in per cent.
static const int32 CROUCH_SPEED_PERCENT = 150;
// LastStandInvicibilityTime: seconds 47 is unhurt after a last stand.
static const float LAST_STAND_INVINCIBILITY_TIME = 5.0f;
// ZFeralSkipLastStandUIGamepad shows the skip prompt 0x2cc ms after the start.
static const uint64 LAST_STAND_SKIP_DELAY_MS = 716;

// Reprisal's English texts (Localizable_Game.strings); the port has no others.
static const char *const LAST_STAND_OBJECTIVE = "Land %d headshots";         // InGame.LastStandObjective
static const char *const LAST_STAND_OBJECTIVE_ONE = "Land a headshot";        // InGame.LastStandObjectiveSingular

bool ReprisalGraphicsOption(const char *pszKey)
{
    const SModSettingDef *pDef = ModManagerFindSetting("openblood.reprisal_graphics", pszKey);
    return !pDef || pDef->eType != MOD_SETTING_BOOL || pDef->bValueBool;
}

int32 ReprisalStrangleMode()
{
    // The choices are Off, then Reprisal's Disabled, Classic and Enhanced.
    const SModSettingDef *pDef = ModManagerFindSetting("openblood.reprisal_weapons", "simple_wire");
    if (!pDef || pDef->eType != MOD_SETTING_CHOICE || pDef->lValueChoice <= 0 || pDef->lValueChoice > 3)
        return -1;
    return pDef->lValueChoice - 1;
}

// The difficulty, eROOKIE to ePROFESSIONAL, or -1.
static int32 ReprisalDifficulty()
{
    ZLevelLinking *pLinking = GetHM3GameData() ? GetHM3GameData()->GetLevelLinking() : 0;
    const int32 lDifficulty = pLinking ? pLinking->GetDifficulty() : -1;
    return lDifficulty >= eROOKIE && lDifficulty <= ePROFESSIONAL ? lDifficulty : -1;
}

bool ReprisalLastStand()
{
    return BuiltinModOption("openblood.reprisal_weapons", "last_stand");
}

float ReprisalLastStandKills(float fGameKills)
{
    if (!ReprisalLastStand())
        return fGameKills;
    // The ZHitman3 constructor: one head shot on Rookie and Normal, two on
    // Expert and the game's three on Professional.
    const int32 lDifficulty = ReprisalDifficulty();
    return lDifficulty < 0 ? fGameKills : static_cast<float>(ReprisalLastStandHeadshots(lDifficulty));
}

float ReprisalLastStandTimeToDie(float fGameTime)
{
    // Half as long again on Rookie.
    if (ReprisalLastStand() && ReprisalDifficulty() == eROOKIE)
        return fGameTime * 1.5f;
    return fGameTime;
}

float ReprisalLastStandGrace(float fGameGrace)
{
    return ReprisalLastStand() ? LAST_STAND_INVINCIBILITY_TIME : fGameGrace;
}

// The last stand as the port follows it.
struct SReprisalLastStand {
    ZHitman3 *pHitman;
    bool bActive;
    bool bObjective;
    bool bSkip;
    TIMETYPE ttStart;
    int32 lKills;
    uint64 lShownMs;
};
static SReprisalLastStand s_LastStand;

static int32 LastStandNeeded(ZHitman3 *pHitman)
{
    return static_cast<int32>(ReprisalLastStandKills(pHitman->m_fDeathSequenceNrKillsAbortSequence));
}

// The objective line, in the info display as a hint that stays (0x1699660
// and 0x16a7384); bNew plays the hint's sound, as the first one does.
static void ShowLastStandObjective(int32 lLeft, bool bNew)
{
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (!pOSD || !pOSD->GetInfoDisplay())
        return;
    char szText[64];
    if (lLeft == 1)
        SDL_strlcpy(szText, LAST_STAND_OBJECTIVE_ONE, sizeof(szText));
    else
        SDL_snprintf(szText, sizeof(szText), LAST_STAND_OBJECTIVE, static_cast<int>(lLeft));
    if (bNew)
        pOSD->AddHint(szText, false, false, OSDELEM_ALL, true, 0);
    else
        pOSD->GetInfoDisplay()->SetText(szText, 0.0f);
    s_LastStand.bObjective = true;
}

static void HideLastStandObjective()
{
    ZOSD *pOSD = GetHM3GameData() ? GetHM3GameData()->GetOSD() : 0;
    if (s_LastStand.bObjective && pOSD && pOSD->GetInfoDisplay())
        pOSD->GetInfoDisplay()->ClearText();
    s_LastStand.bObjective = false;
}

void ReprisalLastStandTrack(ZHitman3 *pHitman)
{
    if (!pHitman)
        return;
    if (pHitman != s_LastStand.pHitman) {
        s_LastStand = SReprisalLastStand();
        s_LastStand.pHitman = pHitman;
    }
    if (!ReprisalLastStand()) {
        HideLastStandObjective();
        s_LastStand.bActive = false;
        return;
    }
    if (pHitman->m_bDeathSequenceActive && (!s_LastStand.bActive || pHitman->m_ttDeathSequenceStartTime != s_LastStand.ttStart)) {
        // The start (0x1699660): the objective line and the skip prompt
        // (Reprisal's one-time tutorial popup is left out).
        s_LastStand.bActive = true;
        s_LastStand.bSkip = false;
        s_LastStand.ttStart = pHitman->m_ttDeathSequenceStartTime;
        s_LastStand.lKills = pHitman->m_iDeathSequenceNrKills;
        s_LastStand.lShownMs = SDL_GetTicks();
        ShowLastStandObjective(LastStandNeeded(pHitman) - s_LastStand.lKills, true);
    } else if (s_LastStand.bActive && pHitman->m_bDeathSequenceActive) {
        // Each head shot (0x16a7384) redraws the line while one is still needed.
        if (pHitman->m_iDeathSequenceNrKills != s_LastStand.lKills) {
            s_LastStand.lKills = pHitman->m_iDeathSequenceNrKills;
            const int32 lLeft = LastStandNeeded(pHitman) - s_LastStand.lKills;
            if (lLeft > 0)
                ShowLastStandObjective(lLeft, false);
        }
    } else if (s_LastStand.bActive) {
        // The end. A revival (0x16992fc) hides the line and shows 47's health
        // again; at his death the line stays, as in Reprisal.
        s_LastStand.bActive = false;
        s_LastStand.bSkip = false;
        if (!pHitman->IsDead()) {
            HideLastStandObjective();
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            if (pOSD && pHitman->GetMaxHitpoints() > 0.0f)
                pOSD->SetHitpoints(static_cast<int32>(pHitman->m_fHitpoints * 100.0f / pHitman->GetMaxHitpoints()));
        }
    }
}

void ReprisalLastStandRequestSkip()
{
    if (s_LastStand.bActive)
        s_LastStand.bSkip = true;
}

bool ReprisalLastStandTakeSkip()
{
    const bool bSkip = s_LastStand.bSkip;
    s_LastStand.bSkip = false;
    return bSkip;
}

bool ReprisalLastStandState(float *pfElapsed, float *pfDuration, int32 *plNeeded, int32 *plKills, bool *pbSkipShown)
{
    ZHitman3 *pHitman = GetHM3GameData() ? GetHM3GameData()->GetHitman() : 0;
    if (!pHitman || pHitman != s_LastStand.pHitman || !s_LastStand.bActive || !pHitman->m_bDeathSequenceActive)
        return false;
    *pfElapsed = static_cast<float>(g_pSysInterface->FrameTime - s_LastStand.ttStart);
    *pfDuration = ReprisalLastStandTimeToDie(pHitman->m_fDeathSequenceTimeToDie);
    *plNeeded = LastStandNeeded(pHitman);
    *plKills = pHitman->m_iDeathSequenceNrKills;
    *pbSkipShown = SDL_GetTicks() - s_LastStand.lShownMs > LAST_STAND_SKIP_DELAY_MS;
    return true;
}

bool ReprisalHitmanBusy(ZHitman3 *pHitman)
{
    // The active movement in {10-15, 17-20, 23} (Feral's flag at +0x2126 has
    // no counterpart), or a link action; then busy unless the link action is
    // the one Reprisal allows, a throw.
    const bool bMove = ReprisalBusyMovement(pHitman->GetActiveMovementType());
    const uint32 lAction = pHitman->CurrentLnkActionId();
    return (bMove || lAction != 0) && lAction != static_cast<uint32>(HITMANACTION_ThrowItem);
}

const char *ReprisalAmmoWarning(ZHitman3 *pHitman, bool *pbPulsing)
{
    // 0x16f3ad8. Weapons of three rounds or fewer never ask for a reload.
    *pbPulsing = false;
    if (!pHitman)
        return 0;
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    if (!pWeapon || !pWeapon->GetWeaponTemplate() || !pWeapon->GetWeaponTemplate()->CanHaveMagazines() || !pHitman->IsReloadAllowed())
        return ReprisalAmmoWarningRule(false, pHitman->IsReloadingOnProgress(), 0, 0, false, false, pbPulsing);
    const bool bSpare = pHitman->GetNumberOfAmmoClips(pWeapon) > 0 || (g_pEngineData && g_pEngineData->m_bInfAmmo);
    const bool bAutoReload = !BuiltinModOption("openblood.reprisal_weapons", "manual_reload");
    return ReprisalAmmoWarningRule(true, false, pWeapon->GetProjectilesPerMagazine(), pWeapon->GetProjectilesInMagazine(), bSpare,
        bAutoReload, pbPulsing);
}

// What the game itself would have m_bWantBlood be: on, off with the NoBlood
// option (ZSysInterface's start-up), and then what the Graphics menu's Show
// Blood saved (ZDefaultOptions).
static bool GameWantsBlood()
{
    CConfiguration *pConfig = g_pSysInterface->GetConfiguration();
    if (pConfig && pConfig->GetGenericOption("WantBlood"))
        return pConfig->GetGenericBool("WantBlood", true);
    return !g_pSysInterface->GetOption("NoBlood", 0);
}

bool ReprisalHandling()
{
    return BuiltinModOption("openblood.reprisal_weapons", "handling");
}

// The speed a forward animation moves 47 at, from its cycle
// (ZAnimVariationDefs::SetAnimProperties), times fScale. The game sets it again
// whenever the animation's variation changes, so this runs every frame.
static void ScaleMoveSpeed(ZAnimVariationDefs &Defs, float fScale)
{
    if (!Defs.m_pLastAnimHeader)
        return;
    Defs.SetAnimProperties();
    Defs.m_fSpeed *= fScale;
}

void ReprisalApplyFrameOptions(ZHitman3 *pHitman)
{
    if (pHitman) {
        // ZHM3MovementPrimaryMove::GetAnims scales only "/Sneak/Forward" and
        // "/Crouch/Forward", the two ends of m_BlendSneakForward: strafing,
        // backing off, turning and dragging keep the game's speeds.
        ZHM3MovementPrimaryMove *pMove = static_cast<ZHM3MovementPrimaryMove *>(pHitman->GetMovement(MC_BASEMOVE));
        if (pMove) {
            const float fScale = ReprisalHandling() ? static_cast<float>(CROUCH_SPEED_PERCENT) / 100.0f : 1.0f;
            ScaleMoveSpeed(pMove->*OBM_PRIVATE(ReprisalSneakForward), fScale);
            ScaleMoveSpeed(pMove->*OBM_PRIVATE(ReprisalCrouchForward), fScale);
        }
    }
    // SIMPLIFY STRANGLE sets the game's own auto-crouch, off in Disabled and on
    // otherwise; Off gives back the player's Controls menu choice.
    static bool s_bCrouchForced = false;
    static bool s_bCrouchBefore = true;
    if (pHitman) {
        const int32 lStrangle = ReprisalStrangleMode();
        if (lStrangle >= 0) {
            if (!s_bCrouchForced) {
                s_bCrouchBefore = pHitman->m_bAutoCrouchWhenTighteningFiberWire;
                s_bCrouchForced = true;
            }
            pHitman->m_bAutoCrouchWhenTighteningFiberWire = lStrangle != 0;
        } else if (s_bCrouchForced) {
            s_bCrouchForced = false;
            pHitman->m_bAutoCrouchWhenTighteningFiberWire = s_bCrouchBefore;
        }
    }
    if (!g_pSysInterface)
        return;
    static bool s_bBloodForcedOff = false;
    if (!ReprisalGraphicsOption("show_blood")) {
        s_bBloodForcedOff = true;
        g_pSysInterface->m_bWantBlood = false;
    } else if (s_bBloodForcedOff) {
        s_bBloodForcedOff = false;
        g_pSysInterface->m_bWantBlood = GameWantsBlood();
    }
}

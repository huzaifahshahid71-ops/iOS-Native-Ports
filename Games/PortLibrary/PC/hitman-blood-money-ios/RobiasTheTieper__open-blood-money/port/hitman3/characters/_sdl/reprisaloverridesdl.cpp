// 47's port behaviour for the options of Hitman: Blood Money — Reprisal
// (openblood.reprisal_weapons and openblood.reprisal_graphics,
// reprisaloptionssdl.h). Kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): each function is the game's text with
// the changes marked "Port:"; with the options at their defaults it is the
// game's code.
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/background/trailcontrol.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "hitman3/hitman3/_sdl/reprisalrulessdl.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/refcast.h"

// Port copy of 0x00333024: ZHitman3::UpdateDeathSequence (340 bytes) (src/hitman3/characters/zhitman3.cpp)
void ZHitman3::UpdateDeathSequence()
{
    // Port: ZHitman3::ClassFrameUpdate calls this first every frame; the
    // Reprisal options kept in the game's own flags are set here.
    ReprisalApplyFrameOptions(this);
    // Port: SCALED LAST STAND's objective line and skip prompt follow
    // the last stand's start, head shots and end, as in Reprisal.
    ReprisalLastStandTrack(this);
    if (!m_bDeathSequenceActive) {
        return;
    }
    // Port: SCALED LAST STAND takes one to three head shots, by difficulty, and
    // leaves 47 unhurt for longer after (ReprisalLastStandGrace).
    if (ReprisalLastStandKills(m_fDeathSequenceNrKillsAbortSequence) <= m_iDeathSequenceNrKills) {
        AbortDeathSequence();
        m_ttDamageGraceTime = g_pSysInterface->FrameTime + ReprisalLastStandGrace(2.0f);
        ReprisalLastStandTrack(this);
        return;
    }
    if (!(m_CurrentStatus & PLAYER_STATUS_Dead)) {
        // Port: with SCALED LAST STAND, Start (Esc on the keyboard) gives up the
        // last stand and moves the dying post-filter on to 1.5 s, and the HUD's
        // health drains over the last stand (Reprisal's 0x168a330).
        const bool bReprisal = ReprisalLastStand();
        if (bReprisal && ReprisalLastStandTakeSkip()) {
            Die(true, false);
            if (m_pPostFilterAnimDeathSequence) {
                m_pPostFilterAnimDeathSequence->Seek(1.5f);
            }
            return;
        }
        // Port: SCALED LAST STAND lasts longer on Rookie.
        const float fTimeToDie = ReprisalLastStandTimeToDie(m_fDeathSequenceTimeToDie);
        if (bReprisal && GetHM3GameData()->GetOSD()) {
            const float fElapsed = static_cast<float>(g_pSysInterface->FrameTime - m_ttDeathSequenceStartTime);
            GetHM3GameData()->GetOSD()->SetHitpoints(ReprisalLastStandHealth(fElapsed, fTimeToDie));
        }
        // Port: the game's unused "FrameTime - m_ttDeathSequenceStartTime;" is left out.
        float fDieTime = m_ttDeathSequenceStartTime + fTimeToDie;
        float fPostFilterTime = m_ttDeathSequenceStartTime + 0.5f;
        if (fPostFilterTime < g_pSysInterface->FrameTime && !m_bDiePostfilterEnabled) {
            ActivateDeathSequencePostFilter();
        }
        if (fDieTime < g_pSysInterface->FrameTime) {
            Die(true, false);
        }
    } else {
        m_bDeathSequenceActive = false;
    }
}

// Port copy of 0x0032a11c: ZHitman3::UpdateBloodTrails (604 bytes) (src/hitman3/characters/zhitman3.cpp)
void ZHitman3::UpdateBloodTrails()
{
    if (!m_iNumTrailsInCurrentTrail) {
        return;
    }
    if (!IsDragging()) {
        return;
    }
    ZHM3Actor *bleeding_guy = ref_cast<ZHM3Actor>(m_rDragTarget);
    if (!bleeding_guy) {
        return;
    }
    if (!bleeding_guy->ShouldActorBleed()) {
        return;
    }
    if (!bleeding_guy->GetLeaveBloodTrail()) {
        return;
    }
    const float time_passed = static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_LastUpdateBloodTrails);
    if (m_NextWaitTimeBloodTrails < time_passed) {
        if (m_BloodTrailStartFlag) {
            m_BloodTrailStartFlag = false;
            m_NextWaitTimeBloodTrails = time_passed + 1.0f;
            bleeding_guy->GetWorldPosition(m_BloodTrailStartPos);
            return;
        }
        V3 bleeding_guy_pos;
        V3 bleeding_guy_direction;
        bleeding_guy->GetWorldPosition(bleeding_guy_pos);
        vsub(bleeding_guy_direction, bleeding_guy_pos, m_BloodTrailStartPos);
        bleeding_guy_direction[1] = 0.0f;
        const float bleeding_guy_distance = vlen(bleeding_guy_direction);
        if (40.0f < bleeding_guy_distance) {
            vscalar(bleeding_guy_direction, 1.0f / bleeding_guy_distance);
            float bleeding_guy_direction_in_deg = RadToDeg(fast_acos(bleeding_guy_direction[0]));
            if (0.0f < bleeding_guy_direction[2]) {
                bleeding_guy_direction_in_deg = -bleeding_guy_direction_in_deg;
            }
            bleeding_guy_pos[1] += 100.0f;
            COLI Coli;
            if (!m_pBloodTrails->MakeBloodTrailColiCheck(bleeding_guy_pos, Coli)) {
                return;
            }
            // Port: with SHOW BLOOD off no mark is made, but the trail is kept as
            // before (with decal index 0, as when the floor has no blood trail
            // material), so that the guards who follow it are not changed.
            const uint32 index = ReprisalGraphicsOption("show_blood")
                ? m_pBloodTrails->CreateBloodTrail(&Coli, m_fCurrentTrailSize, bleeding_guy_direction_in_deg)
                : 0;
            GetHM3GameData()->GetTrailControl()->SetCurrentElementDecalIndex(index);
            GetHM3GameData()->GetTrailControl()->SetCurrentElementPos(Coli.cp);
            GetHM3GameData()->GetTrailControl()->NextElement();
            m_BloodTrailStartFlag = true;
            m_LastUpdateBloodTrails = g_pSysInterface->FrameTime;
            m_iNumTrailsInCurrentTrail--;
            m_fCurrentTrailSize -= 4.0f;
        }
    }
}

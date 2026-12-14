// The disguise tracker's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the Lua mods can scale
// how fast each observer sees through 47's disguise (obm.intercept "suspicion").
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/clothtracker.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3actorproperties.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"
#include "hitman3/gui/osd.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"
#include "openblood/crt.h"
#include "engine/mods/_sdl/modhooks.h"

extern int g_lShowDisguise;

static inline void ShowInspector(ZGROUP *, const SInspector &) {}

static inline ZHM3HmAs *GetHitmanSuit()
{
    return GetHM3GameData()->GetHitman()->m_pCurrentSuit;
}

// Port copy of 0x002d6b64: ZClothTracker::FrameUpdate (5396 bytes) (src/hitman3/background/clothtracker.cpp)
void ZClothTracker::FrameUpdate()
{
    if (g_lShowDisguise) {
        if (m_iCurrInspectCloth != -1) {
            for (uint32 i = 0; i < m_Inspectors.Count(); i++) {
                if (m_Inspectors.Get(i).iClothIdx == m_iCurrInspectCloth)
                    ShowInspector(ZGEOM::RefToPtr(m_Inspectors.Get(i).rSeerActor)->Parent(), m_Inspectors.Get(i));
            }
        }
    }

    m_fInspectTime -= g_pSysInterface->DeltaFrameTime;
    if (m_fInspectTime > 0.0f)
        return;

    m_fInspectTime = 0.1f;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    float fTimeMult = g_pSysInterface->DeltaFrameTime / 0.1f;
    V3 vHMPos;
    vreset(vHMPos);
    pHitman->GetRootPoint(vHMPos);

    for (int i = 0; i < m_Inspectors.Count(); i++) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_Inspectors.Get(i).rSeerActor));
        if (pActor && pActor->IsDead()) {
            m_Inspectors.RemoveByIdx(i);
            i--;
            continue;
        }

        float fspeed = 0.02f;
        float fmaxquality = 1.0f;
        if (m_Clothes.Get(m_Inspectors.Get(i).iClothIdx).bDisuiseBlown)
            fmaxquality = 0.5f;
        fspeed *= m_fNotorietySpeedMult;

        if (m_Inspectors.Get(i).bInvestigating) {
            ZHM3ActorProperties *pap = m_Inspectors.Get(i).rt_pActorProperty;
            if (pap && m_Inspectors.Get(i).bKnownCloth) {
                fspeed *= pap->GetRecognizeSpeedKnown();
            } else {
                float qual = m_Clothes.Get(m_Inspectors.Get(i).iClothIdx).fDisguiseQuality;
                if (pHitman->GetCurrentSuit()->m_eDressQuality == eQualityHitman && pHitman->GetCurrentZone() == 1 && !m_Inspectors.Get(i).bNotorietyBlowCover)
                    qual = 0.0f;
                fspeed *= qual;
            }

            if (m_Inspectors.Get(i).bNotorietyBlowCover)
                fspeed = 50.0f;

            V3 v0;
            vreset(v0);
            pActor->GetRootPoint(v0);

            float hmdist = vdist(vHMPos, v0);
            if (pap) {
                fspeed *= pap->GetInspectionMultiplier(hmdist);
            } else {
                float fMin = m_fDiffSeeThroughDisguiseDistance * m_fNotorietyDistMult * 100.0f;
                float fMax = m_fDiffSeeThroughDisguiseDistance * m_fNotorietyDistMult * 500.0f;
                if (pActor->IsSuitSuspected(pHitman->GetCurrentSuit()) || m_Inspectors.Get(i).fQuality < 0.0001f) {
                    fMax = 2000.0f;
                    if (pActor->IsSearching())
                        fspeed = 0.4f;
                    else
                        fspeed = 0.2f;
                }
                if (fMin < hmdist) {
                    if (fMax < hmdist)
                        fspeed = 0.0f;
                    else
                        fspeed *= 1.0f - (hmdist - fMin) / (fMax - fMin);
                }
            }

            if (pHitman->GetCurrentZone() == 0x80)
                fspeed = 100.0f;

            bool bNotSuspect = m_Inspectors.Get(i).fQuality < 0.5f;
            bool bNotBlown = m_Inspectors.Get(i).fQuality <= 0.0f;
            // Port: the Lua mods can scale how much this observer sees through it.
            float fLoss = fspeed * m_fDiffSpeedMult * fTimeMult;
            if (fLoss > 0.0f)
                fLoss = PortModInterceptSuspicion(m_Inspectors.Get(i).rSeerActor, fLoss);
            m_Inspectors.Get(i).fQuality -= fLoss;

            float fDisguiseValue = 100.0f - m_Inspectors.Get(i).fQuality * 100.0f;
            if (fDisguiseValue > 0.1f && fDisguiseValue < 30.0f)
                fDisguiseValue = 30.0f;
            GetHM3GameData()->GetOSD()->SetDisguiseValue(fDisguiseValue);
            GetHM3GameData()->GetOSD()->SetTensionf(100.0f - m_Inspectors.Get(i).fQuality * 100.0f);

            if (!bNotSuspect && m_Inspectors.Get(i).fQuality < 0.5f) {
                ZHitman3 *pPlayer = GetHM3GameData()->GetHitman();
                ZGEOM *pSeer = ZGEOM::RefToPtr(m_Inspectors.Get(i).rSeerActor);
                V3 HMPos;
                V3 SeerPos;
                pPlayer->GetWorldPosition(HMPos);
                pSeer->GetWorldPosition(SeerPos);
                float distance = vdist(HMPos, SeerPos);
                SendPerception(pSeer, ePerceptionType_HitmanVisible, distance, *reinterpret_cast<v3 *>(HMPos),
                    GetHM3GameData()->GetHitmanRef(), eInterestlevel_Strange,
                    pPlayer->GetCurrentSuit()->GetRef(), g_pSysInterface->FrameTime, ePerceptionInfo_DISGUISESUSPECTED);
            }

            if (!bNotBlown && m_Inspectors.Get(i).fQuality <= 0.0f) {
                bool bAlreadyBlown = m_Clothes.Get(m_Inspectors.Get(i).iClothIdx).bDisuiseBlown;
                m_Clothes.Get(m_Inspectors.Get(i).iClothIdx).bDisuiseBlown = true;
                bool bBlownSent = false;
                for (uint32 j = 0; j < m_Inspectors.Count(); j++) {
                    if (m_Inspectors.Get(j).iClothIdx == m_Inspectors.Get(i).iClothIdx && m_Inspectors.Get(j).bInvestigating) {
                        m_Inspectors.Get(j).fQuality = 0.0f;
                        ZHitman3 *pPlayer = GetHM3GameData()->GetHitman();
                        ZGEOM *pSeer = ZGEOM::RefToPtr(m_Inspectors.Get(j).rSeerActor);
                        V3 HMPos;
                        V3 SeerPos;
                        pPlayer->GetWorldPosition(HMPos);
                        pSeer->GetWorldPosition(SeerPos);
                        float distance = vdist(HMPos, SeerPos);
                        if (m_Inspectors.Get(i).bNotorietyBlowCover) {
                            SendPerception(pSeer, ePerceptionType_CoverBlown, distance, *reinterpret_cast<v3 *>(HMPos),
                                GetHM3GameData()->GetHitmanRef(), eInterestlevel_Threatening,
                                pPlayer->GetCurrentSuit()->GetRef(), g_pSysInterface->FrameTime, ePerceptionInfo_NOTORIETY);
                        } else {
                            SendPerception(pSeer, ePerceptionType_CoverBlown, distance, *reinterpret_cast<v3 *>(HMPos),
                                GetHM3GameData()->GetHitmanRef(), eInterestlevel_Threatening,
                                pPlayer->GetCurrentSuit()->GetRef(), g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
                        }
                        bBlownSent = true;
                    }
                }
                if (bBlownSent && !bAlreadyBlown) {
                    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
                    if (GetHitmanSuit()->m_eDressQuality != eQualityHitman)
                        ZHM3LevelControl::m_stats.lCoverBlown++;
                    pLevelControl->AddWitness(m_Inspectors.Get(i).rSeerActor);
                }
            }

            if (m_Inspectors.Get(i).fQuality < 0.0f)
                m_Inspectors.Get(i).fQuality = 0.0f;
        } else {
            ZHM3ActorProperties *pap = m_Inspectors.Get(i).rt_pActorProperty;
            if (pap)
                fspeed = 0.1f / pap->GetForgetTime();
            else
                fspeed = 0.1f / (m_fDiffForgetMult * 25.0f);
            m_Inspectors.Get(i).fQuality += fspeed * m_fDiffForgetMult * fTimeMult;
            if (fmaxquality <= m_Inspectors.Get(i).fQuality) {
                m_Inspectors.Get(i).fQuality = fmaxquality;
                m_Inspectors.RemoveByIdx(i);
                i--;
            }
        }
    }
}


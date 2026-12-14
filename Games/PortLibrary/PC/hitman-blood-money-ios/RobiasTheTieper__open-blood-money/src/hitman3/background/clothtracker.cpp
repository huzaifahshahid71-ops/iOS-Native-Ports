#include "openblood/replaceable.h"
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

static inline void ShowInspector(ZGROUP *, const SInspector &) {}

static inline ZHM3HmAs *GetHitmanSuit() {
    return GetHM3GameData()->GetHitman()->m_pCurrentSuit;
}

ZROUTCLASSINFO ZGEOM_ClothTracker_ClassInfo("ZGEOM_ClothTracker", sizeof(ZClothTracker), 0,
    "ClothTracker", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
int g_lShowDisguise = 0;

ZFactoryProducer<ZClothTracker> ZClothTracker_Producer("ZGEOM_ClothTracker", ZGEOM_ClothTracker_ClassInfo);
ZFactoryProducer<ZClothTracker> ZClothTracker_Producer2("ClothTracker", ZGEOM_ClothTracker_ClassInfo);

// 0x002d6124: ZClothTracker::ZClothTracker (108 bytes)
ZClothTracker::ZClothTracker() : m_fInspectTime(0.0f) {}

// 0x002d6190: ZClothTracker::Init (8 bytes)
void ZClothTracker::Init() {}

// 0x002d6198: ZClothTracker::Init2 (152 bytes)
void ZClothTracker::Init2() {
    sDifficultySettings difficulty;
    difficulty = GetHM3GameData()->GetDifficultySettings();
    m_fDiffSpeedMult = difficulty.fseethroughdisguisespeed;
    m_fDiffForgetMult = difficulty.fforgetdisguisespeed;
    m_fDiffSeeThroughDisguiseDistance = difficulty.fseethroughdisguisedistance;
    CalculateNotorietyModifiers();
}

// 0x002d6230: ZClothTracker::CalculateNotorietyModifiers (316 bytes)
void ZClothTracker::CalculateNotorietyModifiers() {
    m_fNotorietySpeedMult = 1.0f;
    m_fNotorietyDistMult = 1.0f;
    m_iNotoriety = GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->lNotoriety;
    if (m_iNotoriety >= 30 && m_iNotoriety < 40)
        m_fNotorietySpeedMult = 1.1f;
    else if (m_iNotoriety >= 40 && m_iNotoriety < 50)
        m_fNotorietySpeedMult = 1.15f;
    else if (m_iNotoriety >= 50 && m_iNotoriety < 60)
        m_fNotorietySpeedMult = 1.2f;
    else if (m_iNotoriety >= 60 && m_iNotoriety < 70) {
        m_fNotorietySpeedMult = 1.2f;
        m_fNotorietyDistMult = 1.1f;
    } else if (m_iNotoriety >= 70 && m_iNotoriety < 80) {
        m_fNotorietySpeedMult = 1.25f;
        m_fNotorietyDistMult = 1.2f;
    } else if (m_iNotoriety >= 80 && m_iNotoriety < 90) {
        m_fNotorietySpeedMult = 1.25f;
        m_fNotorietyDistMult = 1.3f;
    } else if (m_iNotoriety >= 90 && m_iNotoriety <= 100) {
        m_fNotorietySpeedMult = 1.4f;
        m_fNotorietyDistMult = 1.5f;
    }
}

// 0x002d636c: ZClothTracker::CopyData (24 bytes)
void ZClothTracker::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002d6384: ZClothTracker::AddCloth (272 bytes)
void ZClothTracker::AddCloth(REF rHitmanAs) {
    SClothInfo ci;
    switch (GetHitmanSuit()->m_eDressQuality) {
    case eQualityBad:
        ci.fDisguiseQuality = 0.7f;
        break;
    case eQualityGood:
        ci.fDisguiseQuality = 0.3f;
        break;
    case eQualitySuper:
        ci.fDisguiseQuality = 0.1f;
        break;
    case eQualityPerfect:
        ci.fDisguiseQuality = 0.0f;
        break;
    case eQualityHitman:
        ci.fDisguiseQuality = 0.5f;
        break;
    }
    ci.bDisuiseBlown = false;
    ci.rHitmanAs = rHitmanAs;
    m_Clothes.Add(ci);
}

// 0x002d6494: ZClothTracker::GetClothInfoIndex (168 bytes)
int ZClothTracker::GetClothInfoIndex(REF rHitmanAs) {
    for (uint32 i = 0; i < m_Clothes.Count(); i++) {
        if (m_Clothes.Get(i).rHitmanAs == rHitmanAs) {
            return i;
        }
    }
    return -1;
}

// 0x002d653c: ZClothTracker::GetInspectorIndex (268 bytes)
int ZClothTracker::GetInspectorIndex(REF rHitmanAs, REF rActor) {
    int iClothIdx = GetClothInfoIndex(rHitmanAs);
    for (uint32 i = 0; i < m_Inspectors.Count(); i++) {
        if (m_Inspectors.Get(i).rSeerActor == rActor && m_Inspectors.Get(i).iClothIdx == iClothIdx) {
            return i;
        }
    }
    return -1;
}

// 0x002d6648: ZClothTracker::AddInspector (572 bytes)
bool ZClothTracker::AddInspector(REF rActor, REF rHitmanAs) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    if (!pActor)
        return false;
    int cid = GetClothInfoIndex(rHitmanAs);
    if (cid == -1) {
        AddCloth(rHitmanAs);
        cid = m_Clothes.Count() - 1;
    }
    ZHM3ActorProperties *pAcp = static_cast<ZHM3ActorProperties *>(ZGEOM::RefToPtr(pActor->GetActorProperties()));
    if (pAcp && !IsGeomType<ZHM3ActorProperties>(pAcp))
        pAcp = 0;
    SInspector ins;
    ins.bInvestigating = true;
    ins.fQuality = m_Clothes.Get(cid).bDisuiseBlown ? 0.5f : 1.0f;
    ins.iClothIdx = cid;
    ins.rt_pActorProperty = pAcp;
    ins.bKnownCloth = pAcp ? pAcp->IsKnownHitmanAs(rHitmanAs) : false;
    ins.bNotorietyBlowCover = false;
    ins.rSeerActor = rActor;
    m_Inspectors.Add(ins);
    return true;
}

// 0x002d6884: ZClothTracker::Start_InvestigateHitman (256 bytes)
void ZClothTracker::Start_InvestigateHitman(REF rActor) {
    REF rHitmanAs = GetHitmanSuit()->GetRef();
    if (rHitmanAs) {
        int iInspector = GetInspectorIndex(rHitmanAs, rActor);
        if (iInspector == -1) {
            if (!AddInspector(rActor, rHitmanAs)) {
                return;
            }
            iInspector = m_Inspectors.Count() - 1;
        }
        m_Inspectors.Get(iInspector).bInvestigating = true;
        m_iCurrInspectCloth = GetClothInfoIndex(rHitmanAs);
    }
}

// 0x002d6984: ZClothTracker::End_InvestigateHitman (256 bytes)
void ZClothTracker::End_InvestigateHitman(REF rActor) {
    for (uint32 i = 0; i < m_Inspectors.Count(); i++) {
        if (m_Inspectors.Get(i).rSeerActor == rActor) {
            m_Inspectors.Get(i).bInvestigating = false;
        }
    }
}

// 0x002d6a84: ZClothTracker::ActorBlowingHitmansCover (216 bytes)
void ZClothTracker::ActorBlowingHitmansCover(REF rActor) {
    REF rHitmanAs = GetHitmanSuit()->GetRef();
    if (rHitmanAs && GetHitmanSuit()->m_eDressQuality != eQualityHitman) {
        int iInspector = GetInspectorIndex(rHitmanAs, rActor);
        if (iInspector != -1) {
            m_Inspectors.Get(iInspector).fQuality = 0.000001f;
        }
    }
}

// 0x002d6b5c: ZClothTracker::Command (8 bytes)
int32 ZClothTracker::Command(ZMSG Msg, void *pData) { return 0; }

// 0x002d6b64: ZClothTracker::FrameUpdate (5396 bytes)
OBM_FN void ZClothTracker::FrameUpdate() {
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
            m_Inspectors.Get(i).fQuality -= fspeed * m_fDiffSpeedMult * fTimeMult;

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

// 0x002d8078: __static_initialization_and_destruction_0 (616 bytes)

// 0x002d82e0: global constructors keyed to ZGEOM_ClothTracker_ClassInfo (28 bytes)

// 0x002d82fc: global destructors keyed to ZGEOM_ClothTracker_ClassInfo (28 bytes)

// 0x0045d994: ZClothTracker::~ZClothTracker (144 bytes)
ZClothTracker::~ZClothTracker() {}

// 0x0045dbac: ZClothTracker::GetProperties (12 bytes)
const ZPropertyInfo &ZClothTracker::GetProperties() const {
    return Info;
}

// 0x0045dbb8: ZClothTracker::End (8 bytes)
void ZClothTracker::End() {}

// 0x0045dc38: ZFactoryProducer<ZClothTracker>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZClothTracker>::Create(ZROUTCLASSINFO &);


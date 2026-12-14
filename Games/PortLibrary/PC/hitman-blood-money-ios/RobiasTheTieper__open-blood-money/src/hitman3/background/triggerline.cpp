#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/triggerline.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZGEOM_TriggerLine_ClassInfo("ZGEOM_TriggerLine", sizeof(ZTriggerLine), 0,
    "TriggerLine", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZTriggerLine> ZTriggerLine_Producer("ZGEOM_TriggerLine", ZGEOM_TriggerLine_ClassInfo);
ZFactoryProducer<ZTriggerLine> ZTriggerLine_Producer2("TriggerLine", ZGEOM_TriggerLine_ClassInfo);
ZMessageResolver ZTriggerLine::m_msgRemoveTrigger("RemoveTriggerLine");

// 0x00303a14: ZTriggerLine::ZTriggerLine (128 bytes)
ZTriggerLine::ZTriggerLine() {
    vreset(m_vPos);
    vreset(m_vDir);
    m_iActorType = 0;
    m_iHitmanType = 0;
    m_iNumberOfResults = 0;
    m_iCurrentCheckIndex = 0;
    m_fLength = 0.0f;
}

// 0x00303a94: ZTriggerLine::CopyData (8 bytes)
void ZTriggerLine::CopyData(ZEventBase *pSource) {}

// 0x00303a9c: ZTriggerLine::Init (112 bytes)
void ZTriggerLine::Init() {
    M33 mat;
    V3 pos;
    V3 dir;
    ZGEOM *pGeom = m_pBaseGeom;
    pGeom->GetRootTM(mat, pos);
    vscalar(dir, mat, -500.0f);
    SetPosAndDir(pos, dir);
}

// 0x00303b0c: ZTriggerLine::SetPosAndDir (532 bytes)
void ZTriggerLine::SetPosAndDir(float *pos, float *dir) {
    float height = 130.0f;

    v3copy(m_vPos, pos);
    v3copy(m_vDir, dir);
    m_fLength = vnorm(m_vDir);
    vaddscalar(m_vCheckBoxCenter, m_vPos, m_vDir, m_fLength * 0.5f);
    createmat(m_mCheckBoxMat, m_vDir, 0);
    g_pEngineData->m_pPathfinder4Data->MapLocation(m_vCheckBoxCenter, m_MapLocation);
    m_bActive = false;
    m_iActorType = g_pEngineData->m_pEntityTracker->ActorType();
    m_iHitmanType = g_pEngineData->m_pEntityTracker->HeroType();
    m_iNumberOfResults = 0;
    m_iCurrentCheckIndex = 0;
    m_fActivateTime = TIMETYPE(g_pSysInterface->FrameTime + TIMETYPE(3.0f));
    COLI coli;
    v3copy(coli.lp, m_vCheckBoxCenter);
    zmath::vset(coli.ln, 0.0f, -200.0f, 0.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, GEOMCLASS_StdObj, true, false)) {
        height = (m_vPos[1] - coli.cp[1]) + 10.0f;
    }
    zmath::vset(m_vCheckBoxSize, 150.0f, height, m_fLength * 0.5f);
}

// 0x00303d20: ZTriggerLine::TriggerLineTest (232 bytes)
ZTriggerLine::eLineTest ZTriggerLine::TriggerLineTest(ZLNKWHANDS *pActor) {
    V3 vActorPos;
    eLineTest test;

    vreset(vActorPos);
    pActor->GetRootPoint(vActorPos);
    vsub(vActorPos, m_vCheckBoxCenter);
    vmtmul(vActorPos, vActorPos, m_mCheckBoxMat);
    if (vActorPos[0] > 0.0f) {
        test = POSITIVE;
    } else {
        test = NEGATIVE;
    }
    vabs(vActorPos);
    if (vActorPos[0] < m_vCheckBoxSize[0] && vActorPos[1] < m_vCheckBoxSize[1] && vActorPos[2] < m_vCheckBoxSize[2]) {
        return test;
    }
    return OUTSIDE;
}

// 0x00303e08: ZTriggerLine::GetNearbyActors (196 bytes)
void ZTriggerLine::GetNearbyActors() {
    ZEntityTracker::ZResult aResults[50];
    int iResults;
    int i;

    iResults = g_pEngineData->m_pEntityTracker->GetClosest(m_MapLocation, aResults, 50, m_fLength, -1);
    m_iCurrentCheckIndex = 0;
    if (iResults <= 0) {
        return;
    }
    for (i = iResults; i != 0; i--) {
        const ZEntityTracker::ZResult &result = aResults[iResults - i];
        if (result.pNode->m_Type == m_iActorType || result.pNode->m_Type == m_iHitmanType) {
            ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(result.pNode->m_Data);
            eLineTest res = TriggerLineTest(pActor);
            if (res != OUTSIDE) {
                AddActor(pActor, res);
            }
        }
    }
}

// 0x00303ecc: ZTriggerLine::CheckNearbyActors (160 bytes)
void ZTriggerLine::CheckNearbyActors() {
    eLineTest test = TriggerLineTest(m_aNearbyActors[m_iCurrentCheckIndex].pActor);
    if (test == OUTSIDE) {
        RemoveActor(m_aNearbyActors[m_iCurrentCheckIndex].pActor);
        return;
    }
    if (test != m_aNearbyActors[m_iCurrentCheckIndex].Side) {
        m_aNearbyActors[m_iCurrentCheckIndex].Side = test;
        m_pBaseGeom->SendCommand(m_rReceiver, m_msgTrigger, 0);
    }
    m_iCurrentCheckIndex++;
}

// 0x00303f6c: ZTriggerLine::IsActorInList (60 bytes)
int ZTriggerLine::IsActorInList(ZLNKWHANDS *pActor) {
    for (uint32 i = 0; i < m_iNumberOfResults; i++) {
        if (m_aNearbyActors[i].pActor == pActor) {
            return i;
        }
    }
    return -1;
}

// 0x00303fa8: ZTriggerLine::AddActor (104 bytes)
void ZTriggerLine::AddActor(ZLNKWHANDS *pActor, eLineTest test) {
    if (IsActorInList(pActor) < 0 && m_iNumberOfResults < 10) {
        m_aNearbyActors[m_iNumberOfResults].pActor = pActor;
        m_aNearbyActors[m_iNumberOfResults++].Side = test;
    }
}

// 0x00304010: ZTriggerLine::RemoveActor (116 bytes)
void ZTriggerLine::RemoveActor(ZLNKWHANDS *pActor) {
    int index = IsActorInList(pActor);
    if (index >= 0) {
        m_iNumberOfResults--;
        if (static_cast<uint32>(index) < m_iNumberOfResults) {
            ZLNKWHANDS *lastActor = m_aNearbyActors[m_iNumberOfResults].pActor;
            eLineTest side = m_aNearbyActors[m_iNumberOfResults].Side;
            m_aNearbyActors[index].pActor = lastActor;
            m_aNearbyActors[index].Side = side;
        }
        m_aNearbyActors[m_iNumberOfResults].pActor = 0;
        m_aNearbyActors[m_iNumberOfResults].Side = OUTSIDE;
    }
}

// 0x00304084: ZTriggerLine::Command (60 bytes)
int32 ZTriggerLine::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgRemoveTrigger) {
        Remove();
    }
    return 0;
}

// 0x003040c0: ZTriggerLine::FrameUpdate (140 bytes)
void ZTriggerLine::FrameUpdate() {
    if (!m_bActive) {
        if (g_pSysInterface->FrameTime < m_fActivateTime) {
            return;
        }
        m_bActive = true;
    }
    if (m_iCurrentCheckIndex >= m_iNumberOfResults) {
        GetNearbyActors();
    } else {
        CheckNearbyActors();
    }
}

// 0x0030414c: __static_initialization_and_destruction_0 (696 bytes)

// 0x00304404: global constructors keyed to ZGEOM_TriggerLine_ClassInfo (28 bytes)

// 0x00304420: global destructors keyed to ZGEOM_TriggerLine_ClassInfo (28 bytes)

// 0x00460e18: ZTriggerLine::~ZTriggerLine (36 bytes)
ZTriggerLine::~ZTriggerLine() {}

// 0x00460e7c: ZTriggerLine::GetProperties (12 bytes)
const ZPropertyInfo &ZTriggerLine::GetProperties() const {
    return Info;
}

// 0x00460e88: ZFactoryProducer<ZTriggerLine>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZTriggerLine>::Create(ZROUTCLASSINFO &);


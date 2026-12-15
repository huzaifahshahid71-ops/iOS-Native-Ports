#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/movingsound.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sysinterface.h"

ZROUTCLASSINFO ZSNDOBJ_SoundMoveAround_ClassInfo("ZSNDOBJ_SoundMoveAround", sizeof(ZSoundMove), 0, "SoundMoveAround", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundMove> ZSoundMove_Producer("ZSNDOBJ_SoundMoveAround",
    ZSNDOBJ_SoundMoveAround_ClassInfo);
ZFactoryProducer<ZSoundMove> ZSoundMove_Producer2("SoundMoveAround",
    ZSNDOBJ_SoundMoveAround_ClassInfo);

// 0x001f4d1c: ZSoundMove::Init (156 bytes)
void ZSoundMove::Init() {
    m_lpZGeom_TheSound = m_pBaseGeom;
    m_iNumber = 0;
    REFTAB *pPlaces = &m_lPlaces;
    m_iPlacesCount = pPlaces->Count();
    GetNextPos(m_vSoundPos);
    GetNextPos(m_vSoundEndPos);
    CalculateNewDirection();
    PreviousTime = g_pSysInterface->FrameTime;
}

// 0x001f4db8: ZSoundMove::GetNextPos (208 bytes)
void ZSoundMove::GetNextPos(V3 &ThePos) {
    int32 iIndex = 0;
    if (&m_lPlaces) {
        RefRun run;
        (&m_lPlaces)->RunInitNxtRef(&run);
        REF rPlace = (&m_lPlaces)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pPlace = ZGEOM::RefToPtr(rPlace);
            if (iIndex == m_iNumber) {
                pPlace->GetPos(ThePos);
                break;
            }
            rPlace = (&m_lPlaces)->RunNxtRef(&run);
            iIndex++;
        }
    }
    m_iNumber++;
    if (m_iNumber >= m_iPlacesCount) {
        m_iNumber = 0;
    }
}

// 0x001f4e88: ZSoundMove::CalculateNewDirection (88 bytes)
void ZSoundMove::CalculateNewDirection() {
    const float *pEnd = m_vSoundEndPos;
    const float *pPos = m_vSoundPos;
    float *pDir = m_vSoundDir;
    vsub(pDir, pEnd, pPos);
    vnorm(pDir);
}

// 0x001f4ee0: ZSoundMove::FrameUpdate (440 bytes)
void ZSoundMove::FrameUpdate() {
    float fElapsed = (g_pSysInterface->FrameTime - PreviousTime) * 10.0f;
    m_vSoundPos[0] += m_vSoundDir[0] * m_fSoundSpeed * fElapsed;
    m_vSoundPos[1] += m_vSoundDir[1] * m_fSoundSpeed * fElapsed;
    m_vSoundPos[2] += m_vSoundDir[2] * m_fSoundSpeed * fElapsed;
    m_lpZGeom_TheSound->SetPos(m_vSoundPos);
    V3 vTemp;
    vsub(vTemp, m_vSoundPos, m_vSoundEndPos);
    if (ZDot(vTemp, m_vSoundDir) > 0.0f) {
        vcopy(m_vSoundPos, m_vSoundEndPos);
        GetNextPos(m_vSoundEndPos);
        CalculateNewDirection();
    }
    PreviousTime = g_pSysInterface->FrameTime;
}

// 0x00449d14: ZSoundMove::~ZSoundMove (72 bytes)
ZSoundMove::~ZSoundMove() {}

// 0x00449d5c: ZSoundMove::~ZSoundMove (88 bytes)

// 0x00449db4: ZSoundMove::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundMove::GetProperties() const {
    return Info;
}

// 0x00449dc0: ZFactoryProducer<ZSoundMove>::Create (112 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundMove>::Create(ZROUTCLASSINFO &);


#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/repositionsound.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"

ZROUTCLASSINFO ZSNDOBJ_SoundReposition_ClassInfo("ZSNDOBJ_SoundReposition", sizeof(ZSoundReposition), 0, "SoundReposition", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundReposition> ZSoundReposition_Producer("ZSNDOBJ_SoundReposition",
    ZSNDOBJ_SoundReposition_ClassInfo);
ZFactoryProducer<ZSoundReposition> ZSoundReposition_Producer2("SoundReposition",
    ZSNDOBJ_SoundReposition_ClassInfo);

// 0x001f5338: ZSoundReposition::ZSoundReposition (52 bytes)
ZSoundReposition::ZSoundReposition() {
}

// 0x001f536c: ZSoundReposition::Init (132 bytes)
void ZSoundReposition::Init() {
    if (!&m_lPlaces || !(&m_lPlaces)->Count()) {
        ZDebugBreak();
    }
    m_pSoundObject = static_cast<ZSNDOBJ *>(m_pBaseGeom);
    m_iNumber = 0;
    m_iPlacesCount = (&m_lPlaces)->Count();
    m_Time_Current = 0.0f;
    m_Time_Check = 0.0f;
    GetNextPos(m_vSoundPos);
}

// 0x001f53f0: ZSoundReposition::GetNextPos (304 bytes)
void ZSoundReposition::GetNextPos(V3 &ThePos) {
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
    float fStayRange = m_Stay_Max - m_Stay_Min;
    m_Time_Check = fStayRange * g_pSysInterface->FRand(0, 0) + m_Stay_Min;
    m_Time_Current = g_pSysInterface->FrameTime;
}

// 0x001f5520: ZSoundReposition::FrameUpdate (136 bytes)
void ZSoundReposition::FrameUpdate() {
    if (m_Time_Check < static_cast<float>(g_pSysInterface->FrameTime) - m_Time_Current) {
        GetNextPos(m_vSoundPos);
        m_pSoundObject->SetPos(m_vSoundPos);
    }
}

// 0x00449e94: ZSoundReposition::~ZSoundReposition (72 bytes)
ZSoundReposition::~ZSoundReposition() {}

// 0x00449edc: ZSoundReposition::~ZSoundReposition (88 bytes)

// 0x00449f34: ZSoundReposition::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundReposition::GetProperties() const {
    return Info;
}

// 0x00449f40: ZFactoryProducer<ZSoundReposition>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundReposition>::Create(ZROUTCLASSINFO &);


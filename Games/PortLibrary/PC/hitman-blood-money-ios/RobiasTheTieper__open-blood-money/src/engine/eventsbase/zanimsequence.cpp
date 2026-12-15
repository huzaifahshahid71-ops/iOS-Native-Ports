#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zanimsequence.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"

uint32 Link_ZAnimSequence;

ZROUTCLASSINFO ZGEOM_AnimSequence_ClassInfo("ZGEOM_AnimSequence", sizeof(ZAnimSequence), 0, "AnimSequence", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAnimSequence> ZAnimSequence_Producer("ZGEOM_AnimSequence",
    ZGEOM_AnimSequence_ClassInfo);
ZFactoryProducer<ZAnimSequence> ZAnimSequence_Producer2("AnimSequence",
    ZGEOM_AnimSequence_ClassInfo);

// 0x001e70fc: ZAnimSequence::ZAnimSequence (164 bytes)
ZAnimSequence::ZAnimSequence()
    : m_ObjectsPre(8, 0), m_ObjectsRun(8, 0), m_ObjectsPost(8, 0), m_fActivateTime(0), m_bRunning(false), m_RefRemap(8, 1) {
    m_msgSetPostLevel = g_pEngineData->RegisterZMsg("SetPostLevel", 0, 0, 0);
}

// 0x001e71a0: ZAnimSequence::~ZAnimSequence (96 bytes)
ZAnimSequence::~ZAnimSequence() {}

// 0x001e7200: ZAnimSequence::~ZAnimSequence (112 bytes)

// 0x001e7270: ZAnimSequence::CopyData (448 bytes)
void ZAnimSequence::CopyData(ZEventBase *pSource) {
    ZAnimSequence *pSourceAnim = static_cast<ZAnimSequence *>(pSource);
    m_msgActivate = pSourceAnim->m_msgActivate;
    m_msgSetPostLevel = pSourceAnim->m_msgSetPostLevel;
    if (&pSourceAnim->m_ObjectsPre) {
        RefRun run;
        (&pSourceAnim->m_ObjectsPre)->RunInitNxtRef(&run);
        REF rObject = (&pSourceAnim->m_ObjectsPre)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_ObjectsPre.Add(rObject);
            rObject = (&pSourceAnim->m_ObjectsPre)->RunNxtRef(&run);
        }
    }
    if (&pSourceAnim->m_ObjectsRun) {
        RefRun run;
        (&pSourceAnim->m_ObjectsRun)->RunInitNxtRef(&run);
        REF rObject = (&pSourceAnim->m_ObjectsRun)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_ObjectsRun.Add(rObject);
            rObject = (&pSourceAnim->m_ObjectsRun)->RunNxtRef(&run);
        }
    }
    if (&pSourceAnim->m_ObjectsPost) {
        RefRun run;
        (&pSourceAnim->m_ObjectsPost)->RunInitNxtRef(&run);
        REF rObject = (&pSourceAnim->m_ObjectsPost)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_ObjectsPost.Add(rObject);
            rObject = (&pSourceAnim->m_ObjectsPost)->RunNxtRef(&run);
        }
    }
    m_rOriginalAlign = pSourceAnim->m_rOriginalAlign;
    m_rSequenceAlign = pSourceAnim->m_rSequenceAlign;
    m_fRunningTime = pSourceAnim->m_fRunningTime;
    m_bDuplicate = pSourceAnim->m_bDuplicate;
    m_fActivateTime = pSourceAnim->m_fActivateTime;
    m_bRunning = pSourceAnim->m_bRunning;
    if (&pSourceAnim->m_RefRemap) {
        RefRun run;
        (&pSourceAnim->m_RefRemap)->RunInitNxtRef(&run);
        REF rObject = (&pSourceAnim->m_RefRemap)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_RefRemap.Add(rObject);
            rObject = (&pSourceAnim->m_RefRemap)->RunNxtRef(&run);
        }
    }
}

// 0x001e7430: ZAnimSequence::Init (24 bytes)
void ZAnimSequence::Init() {
    ActivateFrameUpdate(false);
}

// 0x001e7448: ZAnimSequence::Init2 (8 bytes)
void ZAnimSequence::Init2() {}

// 0x001e7450: ZAnimSequence::RefTabSub (216 bytes)
void ZAnimSequence::RefTabSub(REFTAB *prtDiff, REFTAB *prtSrc1, REFTAB *prtSrc2) const {
    prtDiff->Clear();
    if (prtSrc1) {
        RefRun run;
        prtSrc1->RunInitNxtRef(&run);
        REF rObject = prtSrc1->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!prtSrc2->Exists(rObject)) {
                prtDiff->Add(rObject);
            }
            rObject = prtSrc1->RunNxtRef(&run);
        }
    }
}

// 0x001e7528: ZAnimSequence::AddRemapGeom (44 bytes)
void ZAnimSequence::AddRemapGeom(REF rOriginal, REF rDuplicate) {
    REF *prOriginal = m_RefRemap.Add(rOriginal);
    *prOriginal = rDuplicate;
}

// 0x001e7554: ZAnimSequence::GetRemapGeom (44 bytes)
REF ZAnimSequence::GetRemapGeom(REF rOriginal) {
    REF *prOriginal = m_RefRemap.Find(rOriginal);
    if (!prOriginal) {
        return 0;
    }
    return prOriginal[1];
}

// 0x001e7580: ZAnimSequence::SwitchSequenceObjects (468 bytes)
void ZAnimSequence::SwitchSequenceObjects(REFTAB *prtSrc1, REFTAB *prtSrc2) {
    REFTAB32 difference;
    RefTabSub(&difference, prtSrc1, prtSrc2);
    RefRun run;
    difference.RunInitNxtRef(&run);
    REF objectRef = difference.RunNxtRef(&run);
    while (run._RunPtr) {
        ZGEOM *object = ZGEOM::RefToPtr(objectRef);
        if (object) {
            if (m_bDuplicate) {
                ZGEOM::RefToPtr(GetRemapGeom(object->GetRef()))->Delete();
            } else {
                object->MakeInactive();
            }
        }
        objectRef = difference.RunNxtRef(&run);
    }
    RefTabSub(&difference, prtSrc2, prtSrc1);
    difference.RunInitNxtRef(&run);
    objectRef = difference.RunNxtRef(&run);
    while (run._RunPtr) {
        ZGEOM *object = ZGEOM::RefToPtr(objectRef);
        if (object) {
            if (m_bDuplicate) {
                ZGEOM *duplicate = object->Duplicate(m_pBaseGeom->m_pBaseGeom->ParentGroup(), 0, true);
                AddRemapGeom(object->GetRef(), duplicate->GetRef());
                object = duplicate;
            }
            object->MakeActive();
            object->DoInit();
        }
        objectRef = difference.RunNxtRef(&run);
    }
}

// 0x001e7754: ZAnimSequence::PreToRun (28 bytes)
void ZAnimSequence::PreToRun() {
    SwitchSequenceObjects(&m_ObjectsPre, &m_ObjectsRun);
}

// 0x001e7770: ZAnimSequence::RunToPost (28 bytes)
void ZAnimSequence::RunToPost() {
    SwitchSequenceObjects(&m_ObjectsRun, &m_ObjectsPost);
}

// 0x001e778c: ZAnimSequence::StartSequence (100 bytes)
void ZAnimSequence::StartSequence() {
    if (!m_bRunning) {
        PreToRun();
        ActivateFrameUpdate(false);
        m_fActivateTime = g_pSysInterface->FrameTime;
        m_bRunning = true;
    }
}

// 0x001e77f0: ZAnimSequence::StopSequence (60 bytes)
void ZAnimSequence::StopSequence() {
    if (m_bRunning) {
        RunToPost();
        DeactivateFrameUpdate();
        m_bRunning = false;
    }
}

// 0x001e782c: ZAnimSequence::Command (92 bytes)
int32 ZAnimSequence::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivate) {
        StartSequence();
    } else if (Msg == m_msgSetPostLevel) {
        PreToRun();
        RunToPost();
    }
    return 1;
}

// 0x001e7888: ZAnimSequence::FrameUpdate (116 bytes)
void ZAnimSequence::FrameUpdate() {
    if (m_bRunning) {
        if (m_fActivateTime + m_fRunningTime < g_pSysInterface->FrameTime) {
            StopSequence();
        }
    }
}

// 0x00448b54: ZAnimSequence::GetProperties (12 bytes)
const ZPropertyInfo &ZAnimSequence::GetProperties() const {
    return Info;
}

// 0x00448b60: ZFactoryProducer<ZAnimSequence>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAnimSequence>::Create(ZROUTCLASSINFO &);


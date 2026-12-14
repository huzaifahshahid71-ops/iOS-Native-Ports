#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zvertanim.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZSTDOBJ_VertAnim_ClassInfo("ZSTDOBJ_VertAnim", sizeof(ZVertAnim), 0, "VertAnim", "ZSTDOBJ", 100, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZVertAnim> ZVertAnim_Producer("ZSTDOBJ_VertAnim",
    ZSTDOBJ_VertAnim_ClassInfo);
ZFactoryProducer<ZVertAnim> ZVertAnim_Producer2("VertAnim",
    ZSTDOBJ_VertAnim_ClassInfo);

// 0x001f0be0: ZVertAnim::ZVertAnim (104 bytes)
ZVertAnim::ZVertAnim() : m_fStartTime(0) {
    m_fFrameNr = 0.0f;
    m_fFPS = 25.0f;
    m_bLoop = true;
    m_bDelete = true;
    m_bDeleteEmptyParent = false;
    m_bForceUpdate = false;
    m_msgActivate = 0;
    m_bRunOffScreen = false;
    m_bAutoStart = true;
}

// 0x001f0c48: ZVertAnim::Init (696 bytes)
void ZVertAnim::Init() {
    m_pBaseGeom->CreateExData();
    m_pBaseGeom->pExData->_lControl |= EXGEOM_MovingObject;
    if (!m_bAutoStart) {
        DeactivateFrameUpdate();
    }
    m_fStartTime = g_pSysInterface->FrameTime;
    char szDebugText[128];
    uint32 lFrameStart;
    uint32 lFrameStep;
    uint32 lNrKeys;
    if (!g_pRenderDll->m_pPrimControl->GetPrimVertAnim(m_pBaseGeom->PrimHandle(), &lFrameStart, &lFrameStep, &lNrKeys)) {
        Remove();
        return;
    }
    m_fFrameNr = lFrameStart;
    m_pBaseGeom->CameraMessages(true);
    if (!m_bRunOffScreen) {
        DeactivateFrameUpdate();
    }
    float fRand = 0.0f;
    switch (m_Phase) {
    case eNeutral_:
        break;
    case eRandom_:
        fRand = g_pSysInterface->FRand(0, 0);
        break;
    case eSiblingSharedRandom_: {
        int seed = g_pSysInterface->Rand(0, 0);
        g_pSysInterface->SRand(static_cast<int32>(reinterpret_cast<uintptr>(m_pBaseGeom->Parent())), 0, 0);
        fRand = g_pSysInterface->FRand(0, 0);
        g_pSysInterface->SRand(seed, 0, 0);
        break;
    }
    }
    m_fStartTime -= fRand * (lNrKeys - 1) * lFrameStep / m_fFPS;
}

// 0x001f0f00: ZVertAnim::Command (244 bytes)
int32 ZVertAnim::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_CamEnterCamera:
        if (!m_bRunOffScreen) {
            ActivateFrameUpdate(false);
        }
        g_pRenderDll->m_pPrimControl->SetPrimFrameNr(m_pBaseGeom->m_pBaseGeom, m_fFrameNr);
        break;
    case ZMSG_CamLeaveCamera:
        if (!m_bRunOffScreen) {
            DeactivateFrameUpdate();
        }
        break;
    default:
        if (Msg == m_msgActivate) {
            m_pBaseGeom->MakeActive();
            ActivateFrameUpdate(false);
            m_fStartTime = g_pSysInterface->FrameTime;
            m_fFrameNr = 0.0f;
            FrameUpdate();
        }
        break;
    }
    return 0;
}

// 0x001f0ff4: ZVertAnim::CopyData (372 bytes)
void ZVertAnim::CopyData(ZEventBase *pSource) {
    ZVertAnim *pSourceAnim = static_cast<ZVertAnim *>(pSource);
    uint32 lFrameStart;
    uint32 lFrameStep;
    uint32 lNrKeys;

    m_bLoop = pSourceAnim->m_bLoop;
    m_bDelete = pSourceAnim->m_bDelete;
    m_bDeleteEmptyParent = pSourceAnim->m_bDeleteEmptyParent;
    m_bForceUpdate = pSourceAnim->m_bForceUpdate;
    m_msgActivate = pSourceAnim->m_msgActivate;
    m_fFPS = pSourceAnim->m_fFPS;
    m_bRunOffScreen = pSourceAnim->m_bRunOffScreen;
    m_bDeactivate = pSourceAnim->m_bDeactivate;
    m_lFrameStart = pSourceAnim->m_lFrameStart;
    m_lFrameEnd = pSourceAnim->m_lFrameEnd;
    m_bAutoStart = pSourceAnim->m_bAutoStart;
    m_pBaseGeom->CreateExData();
    m_pBaseGeom->pExData->_lControl |= EXGEOM_MovingObject;
    if (!m_bAutoStart) {
        DeactivateFrameUpdate();
    }
    m_fStartTime = g_pSysInterface->FrameTime;
    if (!g_pRenderDll->m_pPrimControl->GetPrimVertAnim(m_pBaseGeom->PrimHandle(), &lFrameStart, &lFrameStep, &lNrKeys)) {
        Remove();
        return;
    }
    m_fFrameNr = lFrameStart;
    m_pBaseGeom->CameraMessages(true);
    if (!m_bRunOffScreen) {
        DeactivateFrameUpdate();
    }
}

// 0x001f1168: ZVertAnim::FrameUpdate (668 bytes)
void ZVertAnim::FrameUpdate() {
    uint32 lFrameStart;
    uint32 lFrameStep;
    uint32 lNrKeys;
    if (!g_pRenderDll->m_pPrimControl->GetPrimVertAnim(m_pBaseGeom->PrimHandle(), &lFrameStart, &lFrameStep, &lNrKeys)) {
        Remove();
        return;
    }
    if (lNrKeys == 1) {
        return;
    }
    int64 lFrameEnd = lFrameStart + (lNrKeys - 1) * lFrameStep;
    int64 lFPS = static_cast<int32>(m_fFPS);
    TIMETYPE TimeDiff = g_pSysInterface->FrameTime - m_fStartTime;
    int64 lTimeDiff = TimeDiff.secs;
    int64 lFrameNr = (static_cast<int64>(lFrameStart) << 10) + lTimeDiff * lFPS;
    if (!m_bLoop && (lFrameEnd << 10) < lFrameNr) {
        m_pBaseGeom->m_pBaseGeom->CalcMaxMin();
        if (m_bDelete) {
            if (m_bDeleteEmptyParent && m_pBaseGeom->m_pBaseGeom->ParentGroup()->m_NrAttachGeom == 1) {
                m_pBaseGeom->m_pBaseGeom->ParentGroup()->Delete();
            } else if (m_bDelete) {
                m_pBaseGeom->Delete();
            }
        } else if (m_bDeactivate) {
            m_pBaseGeom->MakeInactive();
        } else {
            DeactivateFrameUpdate();
        }
    } else {
        int32 lKey32 = ((static_cast<int64>(m_lFrameStart) << 10) + lFrameNr - (static_cast<int64>(lFrameStart) << 10)) / lFrameStep % static_cast<int64>((lNrKeys - 1) << 10);
        float fKey = static_cast<float>(lKey32) * 0.0009765625f;
        m_fFrameNr = lFrameStart + fKey * lFrameStep;
        g_pRenderDll->m_pPrimControl->SetPrimFrameNr(m_pBaseGeom->m_pBaseGeom, m_fFrameNr);
    }
}

// 0x00449600: ZVertAnim::~ZVertAnim (36 bytes)
ZVertAnim::~ZVertAnim() {}

// 0x00449624: ZVertAnim::~ZVertAnim (64 bytes)

// 0x00449664: ZVertAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZVertAnim::GetProperties() const {
    return Info;
}

// 0x00449670: ZVertAnim::GetEventPriority (8 bytes)
EEventPriority ZVertAnim::GetEventPriority() const {
    return PRIORITY_VeryHigh;
}

// 0x00449678: ZFactoryProducer<ZVertAnim>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZVertAnim>::Create(ZROUTCLASSINFO &);


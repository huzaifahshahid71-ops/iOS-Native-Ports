#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zparamanim.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zlight.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_ParamAnim_ClassInfo("ZGEOM_ParamAnim", sizeof(ZParamAnim), 0, "ParamAnim", "ZGEOM", 100, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZParamAnim> ZParamAnim_Producer("ZGEOM_ParamAnim",
    ZGEOM_ParamAnim_ClassInfo);
ZFactoryProducer<ZParamAnim> ZParamAnim_Producer2("ParamAnim",
    ZGEOM_ParamAnim_ClassInfo);

// 0x001eace8: ZParamAnim::ZParamAnim (84 bytes)
ZParamAnim::ZParamAnim() : m_dPauseTime(0), m_dStartTime(0) {
    m_msgActivate = 0;
    m_fFPS = 0.0f;
}

// 0x001ead3c: ZParamAnim::PostLoad (156 bytes)
bool ZParamAnim::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (!bSavedGame) {
        if (m_fFPS == 0.0f) {
            m_fFPS = 25.0f;
        }
        m_fStartFrameTime /= m_fFPS;
        m_fEndFrameTime /= m_fFPS;
    }
    return true;
}

// 0x001eadd8: ZParamAnim::Init (276 bytes)
void ZParamAnim::Init() {
    if (!m_pBaseGeom->PrimHandle() && !IsGeomType<ZCAMERA>(m_pBaseGeom)) {
        ZDebugBreak();
        Remove();
        return;
    }
    m_dStartTime = 0;
    m_dPauseTime = 0;
    char szDebugText[128];
    RegisterMessages();
    CHUNKFILE *animation = m_pBaseGeom->GetChunkData(0x80004);
    if (!animation || !m_RunParamAnim.Create(animation, m_bLoop, m_fFPS)) {
        Remove();
    }
    if (!m_bRunOffScreen) {
        m_pBaseGeom->CameraMessages(true);
        DeactivateFrameUpdate();
    }
}

// 0x001eaeec: ZParamAnim::PostInit (112 bytes)
void ZParamAnim::PostInit() {
    if (m_pBaseGeom->PrimHandle() && !g_pRenderDll->m_pPrimControl->IsPrimUnique(m_pBaseGeom->PrimHandle()))
        m_pBaseGeom->m_pBaseGeom->CreateUniquePrim();
}

// 0x001eaf5c: ZParamAnim::RegisterMessages (128 bytes)
void ZParamAnim::RegisterMessages() {
    m_msgPause = g_pEngineData->RegisterZMsg("Pause", 0, 0, 0);
    m_msgUnPause = g_pEngineData->RegisterZMsg("UnPause", 0, 0, 0);
}

// 0x001eafdc: ZParamAnim::CopyData (316 bytes)
void ZParamAnim::CopyData(ZEventBase *pSource) {
    if (m_pBaseGeom->PrimHandle())
        m_pBaseGeom->m_pBaseGeom->CreateUniquePrim();
    ZParamAnim *pSourceParamAnim = static_cast<ZParamAnim *>(pSource);
    CHUNKFILE *pChunkFile = m_pBaseGeom->GetChunkData(0x80004);
    m_dStartTime = 0;
    m_dPauseTime = 0;
    char szDebugText[128];
    m_fStartFrameTime = 0.0f;
    m_fEndFrameTime = -1.0f;
    RegisterMessages();
    if (pChunkFile) {
        m_msgActivate = 0;
        m_bDelete = true;
        m_bRunOffScreen = pSourceParamAnim->m_bRunOffScreen;
        m_bDelete = pSourceParamAnim->m_bDelete;
        m_msgActivate = pSourceParamAnim->m_msgActivate;
        m_fStartFrameTime = pSourceParamAnim->m_fStartFrameTime;
        m_fEndFrameTime = pSourceParamAnim->m_fEndFrameTime;
        m_fFPS = pSourceParamAnim->m_fFPS;
        if (!m_RunParamAnim.Create(pChunkFile, true, m_fFPS))
            Remove();
    } else {
        Remove();
    }
    if (!m_bRunOffScreen) {
        m_pBaseGeom->CameraMessages(true);
        DeactivateFrameUpdate();
    }
}

// 0x001eb118: ZParamAnim::FrameUpdate (424 bytes)
void ZParamAnim::FrameUpdate() {
    if (m_dStartTime == 0) {
        m_dStartTime = PhasedFrameTime();
    }
    TIMETYPE dCurrentTime = g_pSysInterface->FrameTime - m_dStartTime + m_fStartFrameTime;
    V1 fFrameNo = m_RunParamAnim.Run(dCurrentTime);
    if (fFrameNo < 0.0f || (m_fEndFrameTime > 0.0f && dCurrentTime > m_fEndFrameTime)) {
        if (m_bDelete) {
            GetBaseGeom()->Delete();
        } else {
            GetBaseGeom()->MakeInactive();
        }
        return;
    }
    float fValue;
    if (m_RunParamAnim.Key(ZRunParamAnim::PARAM_CAMERA_FOV, fValue)) {
        static_cast<ZCAMERA *>(GetBaseGeom())->SetFOV(RadToDeg(fValue));
    }
    if (m_RunParamAnim.Key(ZRunParamAnim::PARAM_LIGHT_MULTIPLIER, fValue)) {
        static_cast<ZLIGHT *>(GetBaseGeom())->SetMultiplier(fValue);
    }
}

// 0x001eb2c0: ZParamAnim::Command (428 bytes)
int32 ZParamAnim::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_CamLeaveCamera:
        if (!m_bRunOffScreen) {
            DeactivateFrameUpdate();
        }
        break;
    case ZMSG_CamEnterCamera:
        if (!m_bRunOffScreen) {
            ActivateFrameUpdate(false);
        }
        break;
    case ZMSG_FrameStart:
        m_fStartFrameTime = *static_cast<int32 *>(pData) / 25.0f;
        break;
    case ZMSG_FrameEnd:
        m_fEndFrameTime = *static_cast<int32 *>(pData) / 25.0f;
        break;
    default:
        if (Msg == m_msgActivate) {
            m_pBaseGeom->MakeActive();
            ActivateFrameUpdate(false);
            m_dStartTime = PhasedFrameTime();
            FrameUpdate();
        }
        if (Msg == m_msgPause) {
            m_dPauseTime = g_pSysInterface->FrameTime;
        } else if (Msg == m_msgUnPause) {
            m_dStartTime += g_pSysInterface->FrameTime - m_dPauseTime;
        }
        break;
    }
    return 0;
}

// 0x001eb46c: ZParamAnim::PhasedFrameTime (384 bytes)
float ZParamAnim::PhasedFrameTime() {
    float fRand = 0.0f;
    switch (m_Phase) {
    case eNeutral:
        break;
    case eRandom:
        fRand = g_pSysInterface->FRand(0, 0);
        break;
    case eSiblingSharedRandom: {
        int seed = g_pSysInterface->Rand(0, 0);
        g_pSysInterface->SRand(static_cast<int32>(reinterpret_cast<uintptr>(m_pBaseGeom->Parent())), 0, 0);
        fRand = g_pSysInterface->FRand(0, 0);
        g_pSysInterface->SRand(seed, 0, 0);
        break;
    }
    }
    return g_pSysInterface->FrameTime - fRand * m_RunParamAnim.GetDuration();
}

// 0x001eb5ec: ZParamAnim::LoadSave (104 bytes)
void ZParamAnim::LoadSave(ISerializerStream &stream, const bool isSaving) {
    char szDebugText[128];
    m_RunParamAnim.LoadSave(stream, isSaving, m_pBaseGeom->GetChunkData(0x80004));
}

// 0x00448efc: ZParamAnim::~ZParamAnim (72 bytes)
ZParamAnim::~ZParamAnim() {}

// 0x00448f44: ZParamAnim::~ZParamAnim (88 bytes)

// 0x00448f9c: ZParamAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZParamAnim::GetProperties() const {
    return Info;
}

// 0x00448fa8: ZParamAnim::GetEventPriority (8 bytes)
EEventPriority ZParamAnim::GetEventPriority() const {
    return PRIORITY_VeryHigh;
}

// 0x00448fb0: ZFactoryProducer<ZParamAnim>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZParamAnim>::Create(ZROUTCLASSINFO &);


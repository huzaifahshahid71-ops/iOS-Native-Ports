#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zmatposanim.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zlight.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const float ZMatPosAnim_DefaultOffset[3] = { -1.0f, -1.0f, 1024.0f };

ZROUTCLASSINFO ZGEOM_MatPosAnim_ClassInfo("ZGEOM_MatPosAnim", sizeof(ZMatPosAnim), 0, "MatPosAnim", "ZGEOM", 100, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZMatPosAnim> ZMatPosAnim_Producer("ZGEOM_MatPosAnim",
    ZGEOM_MatPosAnim_ClassInfo);
ZFactoryProducer<ZMatPosAnim> ZMatPosAnim_Producer2("MatPosAnim",
    ZGEOM_MatPosAnim_ClassInfo);

ZMessageResolver ZMatPosAnim::s_msgGetFrameNr("MSG_GetMatPosFrameNr");
ZMessageResolver ZMatPosAnim::s_msgStopAnim("StopAnim");
ZMessageResolver ZMatPosAnim::s_msgForceStopAnim("ForceStopAnim");
ZMessageResolver ZMatPosAnim::s_msgRunOffScreen("RunOffScreen");
ZMessageResolver ZMatPosAnim::s_msgContinueAnim("ContinueAnim");
ZMessageResolver ZMatPosAnim::s_msgFrameCurrent("FrameCurrent");
ZMessageResolver ZMatPosAnim::s_msgReloadRelativePos("ReloadRelativePos");

// 0x001e9aac: ZMatPosAnim::ZMatPosAnim (184 bytes)
ZMatPosAnim::ZMatPosAnim()
    : m_fStopTime(0) {
    m_fElapsedTime = 0.0f;
    m_fStopTime = 0;
    mreset(m_mRotMat);
    vsetzero(m_vOffset);
    m_bActive = true;
    m_msgActivate = 0;
    m_bDelete = true;
    m_bDeleteEmptyParent = false;
    m_bLoop = true;
    m_bGetMatPos = false;
    m_bRelative = true;
    m_fFPS = 25.0f;
    m_bAutoStart = true;
    m_lFrameStart = 0;
    m_lFrameEnd = 0;
    m_bDeactivate = false;
    m_bRunOffScreen = false;
}

// 0x001e9b64: ZMatPosAnim::Init (1080 bytes)
void ZMatPosAnim::Init() {
    char szDebugText[128];
    CHUNKFILE *pChunkFile = m_pBaseGeom->GetChunkData('KEYS');
    if (!pChunkFile) {
        Remove();
        return;
    }
    RunMatPosAnim.Create(pChunkFile, g_pSysInterface->FrameTime, m_bLoop, m_fFPS);
    mreset(m_mOffset);
    M33 m0;
    V3 p0;
    if (m_bRelative) {
        m_pBaseGeom->GetRootTM(m_mOffset, m_vOffset);
        m_pBaseGeom->Parent()->GetLocalMatPos(m_mOffset, m_vOffset);
        RunMatPosAnim.Run(g_pSysInterface->FrameTime, m0, p0, ZMatPosAnim_DefaultOffset[0]);
        vmmul(p0, m_mRotMat);
        vsub(m_vOffset, p0);
        mmtmul(m_mOffset, m0);
    }
    if (m_bRotFix) {
        vreset(m_vRelativeOffset);
        RunMatPosAnim.Run(g_pSysInterface->FrameTime, m0, p0, ZMatPosAnim_DefaultOffset[0]);
        vsub(m_vRelativeOffset, p0);
    }
    if (m_lFrameStart) {
        RunMatPosAnim.SetFrameStart(m_lFrameStart);
    }
    if (m_lFrameEnd) {
        RunMatPosAnim.SetFrameEnd(m_lFrameEnd);
    }
    if (m_bGetMatPos) {
        RunMatPosAnim.Run(g_pSysInterface->FrameTime, m0, p0, ZMatPosAnim_DefaultOffset[0]);
        vadd(p0, m_vOffset);
        m_pBaseGeom->SetMatPos(m0, p0);
    }
    if (!m_bAutoStart) {
        m_bRunOffScreen = true;
        DeactivateFrameUpdate();
        m_bActive = false;
    }
    m_pBaseGeom->CreateExData();
    m_pBaseGeom->pExData->_lControl |= EXGEOM_MovingObject;
    if (!m_bRunOffScreen) {
        m_pBaseGeom->CameraMessages(true);
        DeactivateFrameUpdate();
    }
    if (IsGeomType<ZLIGHT>(m_pBaseGeom)) {
        static_cast<ZLIGHT *>(m_pBaseGeom)->m_lLightCon |= 0x10;
    }
    float rRand = 0.0f;
    switch (m_Phase) {
    case eRandom__:
        rRand = g_pSysInterface->FRand(0, 0);
        break;
    case eSiblingSharedRandom__: {
        int32 seed = g_pSysInterface->Rand(0, 0);
        g_pSysInterface->SRand(static_cast<int32>(reinterpret_cast<uintptr>(m_pBaseGeom->Parent())), 0, 0);
        rRand = g_pSysInterface->FRand(0, 0);
        g_pSysInterface->SRand(seed, 0, 0);
        break;
    }
    case eNeutral__:
        break;
    }
    m_fElapsedTime -= rRand * (RunMatPosAnim.GetFrameEnd() - RunMatPosAnim.GetFrameStart());
}

// 0x001e9f9c: ZMatPosAnim::CopyData (244 bytes)
void ZMatPosAnim::CopyData(ZEventBase *pSource) {
    ZMatPosAnim *pSourceMatPosAnim = static_cast<ZMatPosAnim *>(pSource);
    vcopy(m_vOffset, pSourceMatPosAnim->m_vOffset);
    m_msgActivate = pSourceMatPosAnim->m_msgActivate;
    mcpy(m_mOffset, pSourceMatPosAnim->m_mOffset);
    m_bDelete = pSourceMatPosAnim->m_bDelete;
    m_bDeactivate = pSourceMatPosAnim->m_bDeactivate;
    m_bDeleteEmptyParent = pSourceMatPosAnim->m_bDeleteEmptyParent;
    m_bRunOffScreen = pSourceMatPosAnim->m_bRunOffScreen;
    mcpy(m_mRotMat, pSourceMatPosAnim->m_mRotMat);
    m_fStopTime = pSourceMatPosAnim->m_fStopTime;
    m_fElapsedTime = pSourceMatPosAnim->m_fElapsedTime;
    m_bActive = pSourceMatPosAnim->m_bActive;
    m_fMaxKeyDistOnCam = pSourceMatPosAnim->m_fMaxKeyDistOnCam;
    m_bLoop = pSourceMatPosAnim->m_bLoop;
    m_bGetMatPos = pSourceMatPosAnim->m_bGetMatPos;
    m_bRelative = pSourceMatPosAnim->m_bRelative;
    m_fFPS = pSourceMatPosAnim->m_fFPS;
    m_bAutoStart = pSourceMatPosAnim->m_bAutoStart;
    m_lFrameStart = pSourceMatPosAnim->m_lFrameStart;
    m_lFrameEnd = pSourceMatPosAnim->m_lFrameEnd;
}

// 0x001ea090: ZMatPosAnim::LoadObject (156 bytes)
void ZMatPosAnim::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    RunMatPosAnim.SetChunkFile(m_pBaseGeom->GetChunkData('KEYS'));
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        RunMatPosAnim.LoadObject(stream);
    }
}

// 0x001ea12c: ZMatPosAnim::SaveObject (108 bytes)
void ZMatPosAnim::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        RunMatPosAnim.SaveObject(stream);
    }
}

// 0x001ea198: ZMatPosAnim::Command (912 bytes)
int32 ZMatPosAnim::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_CamEnterCamera:
        if (!m_bRunOffScreen && m_bActive == 1) {
            ActivateFrameUpdate(false);
        }
        return 0;
    case ZMSG_CamLeaveCamera:
        if (!m_bRunOffScreen && m_bActive == 1) {
            DeactivateFrameUpdate();
        }
        return 0;
    case ZMSG_FrameStart:
        RunMatPosAnim.SetFrameStart(*static_cast<int32 *>(pData));
        return 0;
    case ZMSG_FrameEnd:
        RunMatPosAnim.SetFrameEnd(*static_cast<int32 *>(pData));
        return 0;
    default:
        if (!static_cast<int32>(m_fStopTime) && Msg == s_msgStopAnim) {
            m_fStopTime = g_pSysInterface->FrameTime;
            DeactivateFrameUpdate();
            m_bActive = false;
            return 0;
        }
        if (Msg == s_msgForceStopAnim) {
            DeactivateFrameUpdate();
            return 0;
        }
        if (static_cast<int32>(m_fStopTime) && Msg == s_msgContinueAnim) {
            (void)(g_pSysInterface->FrameTime - m_fStopTime);
            m_fStopTime = 0;
            ActivateFrameUpdate(false);
            m_bActive = true;
            return 0;
        }
        if (Msg == m_msgActivate) {
            m_bActive = true;
            RunMatPosAnim.SetStartTime(g_pSysInterface->FrameTime);
            ActivateFrameUpdate(false);
            if (m_fElapsedTime == 0.0f) {
                FrameUpdate();
            }
            return 0;
        }
        if (Msg == s_msgGetFrameNr) {
            if (m_lRoutCases & ROUTCASE_FrameUpdate) {
                M33 m0;
                V3 p0;
                *static_cast<float *>(pData) = RunMatPosAnim.Run(g_pSysInterface->FrameTime, m0, p0, -1.0f);
            } else {
                *static_cast<float *>(pData) = -1.0f;
            }
            return 0;
        }
        if (Msg == s_msgRunOffScreen) {
            RunOffscreen(pData != 0);
            return 0;
        }
        if (Msg == s_msgFrameCurrent) {
            float fFrameTime = static_cast<int32>(reinterpret_cast<uintptr>(pData));
            float fFrame = fFrameTime / RunMatPosAnim.GetFPS();
            SetAnimFrameTime(fFrame);
            return 0;
        }
        if (Msg == s_msgReloadRelativePos) {
            M33 m0;
            V3 p0;
            m_pBaseGeom->GetRootTM(m_mOffset, m_vOffset);
            m_pBaseGeom->Parent()->GetLocalMatPos(m_mOffset, m_vOffset);
            RunMatPosAnim.Run(RunMatPosAnim.GetStartTime(), m0, p0, -1.0f);
            vmmul(p0, m_mRotMat);
            vsub(m_vOffset, p0);
            mmtmul(m_mOffset, m0);
            return 0;
        }
        break;
    }
    return 0;
}

// 0x001ea528: ZMatPosAnim::FrameUpdate (268 bytes)
void ZMatPosAnim::FrameUpdate() {
    float fFrameNr = SetAnimFrameTime(g_pSysInterface->FrameTime - m_fElapsedTime);
    if (fFrameNr < 0.0f) {
        if (m_bDelete) {
            if (m_bDeleteEmptyParent && GetBaseGeom()->Parent()->m_NrAttachGeom == 1) {
                GetBaseGeom()->Parent()->Delete();
            } else {
                m_pBaseGeom->Delete();
            }
        } else if (m_bDeactivate) {
            GetBaseGeom()->MakeInactive();
        } else {
            DeactivateFrameUpdate();
            m_bActive = false;
        }
    }
}

// 0x001ea634: ZMatPosAnim::SetRotMat (24 bytes)
void ZMatPosAnim::SetRotMat(M33p mRotMat) {
    mcpy(m_mRotMat, mRotMat);
}

// 0x001ea64c: ZMatPosAnim::SetOffset (32 bytes)
void ZMatPosAnim::SetOffset(float *vOffset) {
    vcopy(m_vOffset, vOffset);
}

// 0x001ea66c: ZMatPosAnim::RunOffscreen (64 bytes)
void ZMatPosAnim::RunOffscreen(bool bRunOffScreen) {
    if (bRunOffScreen) {
        ActivateFrameUpdate(false);
    }
    m_bRunOffScreen = bRunOffScreen;
}

// 0x001ea6ac: ZMatPosAnim::SetAnimFrameTime (360 bytes)
float ZMatPosAnim::SetAnimFrameTime(float fTime) {
    M33 m0;
    V3 p0;
    V1 fFrameNr = RunMatPosAnim.Run(TIMETYPE(fTime), m0, p0, m_fMaxKeyDistOnCam);
    vmmul(p0, m_mRotMat);
    if (m_bRotFix) {
        vadd(p0, m_vRelativeOffset);
        vmmul(p0, m_mOffset);
        vsub(p0, m_vRelativeOffset);
    }
    M33 m1;
    mcpy(m1, m_mOffset);
    mmmul(m1, m0);
    vadd(p0, m_vOffset);
    m_pBaseGeom->SetMatPos(m1, p0);
    return fFrameNr;
}

// 0x00448e28: ZMatPosAnim::~ZMatPosAnim (36 bytes)
ZMatPosAnim::~ZMatPosAnim() {}

// 0x00448e8c: ZMatPosAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZMatPosAnim::GetProperties() const {
    return Info;
}

// 0x00448e98: ZMatPosAnim::GetEventPriority (8 bytes)
EEventPriority ZMatPosAnim::GetEventPriority() const {
    return PRIORITY_VeryHigh;
}

// 0x00448ea0: ZFactoryProducer<ZMatPosAnim>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZMatPosAnim>::Create(ZROUTCLASSINFO &);


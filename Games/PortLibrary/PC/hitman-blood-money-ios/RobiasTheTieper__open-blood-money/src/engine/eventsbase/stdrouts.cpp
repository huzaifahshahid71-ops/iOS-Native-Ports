#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/stdrouts.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zpicobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/zstdlib/zscriptc_messages.h"

uint32 Link_StdRouts;

ZROUTCLASSINFO ZSTDOBJ_ScrollTexture_ClassInfo("ZSTDOBJ_ScrollTexture", sizeof(ZScrollTexture), 0, "ScrollTexture", "ZSTDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZScrollTexture> ZScrollTexture_Producer("ZSTDOBJ_ScrollTexture",
    ZSTDOBJ_ScrollTexture_ClassInfo);
ZFactoryProducer<ZScrollTexture> ZScrollTexture_Producer2("ScrollTexture",
    ZSTDOBJ_ScrollTexture_ClassInfo);
ZROUTCLASSINFO ZGEOM_Spin_ClassInfo("ZGEOM_Spin", sizeof(ZSpin), 0, "Spin", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZSpin> ZSpin_Producer("ZGEOM_Spin",
    ZGEOM_Spin_ClassInfo);
ZFactoryProducer<ZSpin> ZSpin_Producer2("Spin",
    ZGEOM_Spin_ClassInfo);
ZROUTCLASSINFO ZGEOM_ZSetZDefine_ClassInfo("ZGEOM_ZSetZDefine", sizeof(ZSetZDefine), 0, "ZSetZDefine", "ZGEOM", 0, 0x200, 0);
ZFactoryProducer<ZSetZDefine> ZSetZDefine_Producer("ZGEOM_ZSetZDefine",
    ZGEOM_ZSetZDefine_ClassInfo);
ZFactoryProducer<ZSetZDefine> ZSetZDefine_Producer2("ZSetZDefine",
    ZGEOM_ZSetZDefine_ClassInfo);
ZROUTCLASSINFO ZGEOM_RegisterSceneValName_ClassInfo("ZGEOM_RegisterSceneValName", sizeof(CRegisterSceneValName), 0, "RegisterSceneValName", "ZGEOM", 0, 0, 0);
ZFactoryProducer<CRegisterSceneValName> CRegisterSceneValName_Producer("ZGEOM_RegisterSceneValName",
    ZGEOM_RegisterSceneValName_ClassInfo);
ZFactoryProducer<CRegisterSceneValName> CRegisterSceneValName_Producer2("RegisterSceneValName",
    ZGEOM_RegisterSceneValName_ClassInfo);
ZROUTCLASSINFO ZPICOBJ_CameraFog_ClassInfo("ZPICOBJ_CameraFog", sizeof(CCameraFog), 0, "CameraFog", "ZPICOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<CCameraFog> CCameraFog_Producer("ZPICOBJ_CameraFog",
    ZPICOBJ_CameraFog_ClassInfo);
ZFactoryProducer<CCameraFog> CCameraFog_Producer2("CameraFog",
    ZPICOBJ_CameraFog_ClassInfo);

// 0x001e5b6c: ZScrollTexture::ZScrollTexture (148 bytes)
ZScrollTexture::ZScrollTexture() : m_pTexture(0) {
    m_msgStartAnimation = g_pEngineData->RegisterZMsg("MSG_StartAnimation", 0, 0, 0);
    m_msgStopAnimation = g_pEngineData->RegisterZMsg("MSG_StopAnimation", 0, 0, 0);
}

// 0x001e5c00: ZScrollTexture::Init (100 bytes)
void ZScrollTexture::Init() {
    char szDebugText[128];
    Reset();
    if (!m_pTexture) {
        Remove();
    } else {
        m_pTexture->SetMoveSpeedX(m_SpeedUV[0]);
        m_pTexture->SetMoveSpeedY(m_SpeedUV[1]);
        DeactivateFrameUpdate();
    }
}

// 0x001e5c64: ZScrollTexture::CopyData (84 bytes)
void ZScrollTexture::CopyData(ZEventBase *pSource) {
    ZScrollTexture *pOther = static_cast<ZScrollTexture *>(pSource);
    v2copy(m_OffsetUV, pOther->m_OffsetUV);
    m_pTexture = pOther->m_pTexture;
    m_lTextureId = pOther->m_lTextureId;
    v2copy(m_SpeedUV, pOther->m_SpeedUV);
    v2copy(m_RangeU, pOther->m_RangeU);
    v2copy(m_RangeV, pOther->m_RangeV);
}

// 0x001e5cb8: ZScrollTexture::Command (148 bytes)
int32 ZScrollTexture::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStartAnimation) {
        if (m_pTexture) {
            m_pTexture->SetMoveSpeedX(m_SpeedUV[0]);
            m_pTexture->SetMoveSpeedY(m_SpeedUV[1]);
        } else {
            ActivateFrameUpdate(false);
        }
    }
    if (Msg == m_msgStopAnimation) {
        if (m_pTexture) {
            m_pTexture->SetMoveSpeedX(0.0f);
            m_pTexture->SetMoveSpeedY(0.0f);
        } else {
            DeactivateFrameUpdate();
        }
    }
    return 0;
}

// 0x001e5d4c: ZScrollTexture::FrameUpdate (356 bytes)
void ZScrollTexture::FrameUpdate() {
    ZTextureBase *pTexture = g_pRenderDll->GetTexture(m_lTextureId);
    if (pTexture) {
        float OffsetUV[2] = { m_OffsetUV[0] + m_RangeU[0], m_OffsetUV[1] + m_RangeV[0] };
        if (OffsetUV[0] < 0.0f) {
            OffsetUV[0] += 1.0f;
        }
        if (OffsetUV[1] < 0.0f) {
            OffsetUV[1] += 1.0f;
        }
        if (OffsetUV[0] > 1.0f) {
            OffsetUV[0] -= 1.0f;
        }
        if (OffsetUV[1] > 1.0f) {
            OffsetUV[1] -= 1.0f;
        }
        pTexture->SetOffsetX(OffsetUV[0]);
        pTexture->SetOffsetY(OffsetUV[1]);
        float fLastUpdTime = g_pSysInterface->DeltaFrameTime;
        m_OffsetUV[0] = m_OffsetUV[0] + m_SpeedUV[0] * fLastUpdTime;
        m_OffsetUV[1] = m_OffsetUV[1] + m_SpeedUV[1] * fLastUpdTime;
        if (m_RangeU[1] != 0.0f) {
            m_OffsetUV[0] = fast_mod(m_OffsetUV[0], m_RangeU[1]);
        }
        if (m_RangeV[1] != 0.0f) {
            m_OffsetUV[1] = fast_mod(m_OffsetUV[1], m_RangeV[1]);
        }
    }
}

// 0x001e5eb0: ZScrollTexture::End (8 bytes)
void ZScrollTexture::End() {}

// 0x001e5eb8: ZSpin::GetStartSpinning (8 bytes)
void ZSpin::GetStartSpinning(bool &start_spinning) {}

// 0x001e5ec0: ZSpin::SetStartSpinning (36 bytes)
void ZSpin::SetStartSpinning(const bool &start_spinning) {
    if (!start_spinning) {
        DeactivateFrameUpdate();
    }
}

// 0x001e5ee4: ZSpin::Init (480 bytes)
void ZSpin::Init() {
    M33 m0;
    vscalar(m_vSpeed, 0.01745329f);
    m_pBaseGeom->GetMat(m0);
    vmmul(m_vSpeed, m_vSpeed, m0);
    m_bSpinDown = false;
    m_bSpinUp = false;
    m_bIdioticDesignOfItems = false;
    m_msgStart = g_pEngineData->RegisterZMsg("MSG_StartAnimation", 0, 0, 0);
    m_msgStop = g_pEngineData->RegisterZMsg("MSG_StopAnimation", 0, 0, 0);
    v3copy(m_vUnitAxis, m_vSpeed);
    vsetlen(m_vUnitAxis, 1.0f);
    zmath::vset(m_vAxisDot, ZDot(m_vUnitAxis, &m0[6]), ZDot(m_vUnitAxis, &m0[3]), ZDot(m_vUnitAxis, &m0[0]));
    for (int i = 0; i < 3; i++) {
        if (1.0f > ZAbs(m_vAxisDot[i])) {
            m_vRotationRadius[i] = ZSqrt(1.0f - m_vAxisDot[i] * m_vAxisDot[i]);
        } else {
            m_vRotationRadius[i] = 0.0f;
        }
    }
    m_pBaseGeom->CreateExData();
    m_pBaseGeom->pExData->_lControl |= EXGEOM_MovingObject;
    m_pBaseGeom->CameraMessages(true);
}

// 0x001e60c4: ZSpin::FrameUpdate (304 bytes)
void ZSpin::FrameUpdate() {
    V1 LastUpdTime = g_pSysInterface->DeltaFrameTime * 60.0f;
    V3 vRotation;
    if (m_bSpinDown) {
        (void)(2.0f - (g_pSysInterface->FrameTime - m_fSpinDownBeginTime));
        if (g_pSysInterface->FrameTime - m_fSpinDownBeginTime > 2.0f) {
            m_bSpinDown = false;
            DeactivateFrameUpdate();
        }
    } else if (m_bSpinUp) {
        (void)(g_pSysInterface->FrameTime - m_fSpinDownBeginTime);
        if (g_pSysInterface->FrameTime - m_fSpinDownBeginTime > 1.0f) {
            m_bSpinUp = false;
        }
    }
    vscalar(vRotation, m_vSpeed, LastUpdTime);
    M33 m0;
    m_pBaseGeom->GetMat(m0);
    mrot(m0, vRotation);
    CorrectMatrix(m0);
    m_pBaseGeom->SetMat(m0);
}

// 0x001e61f4: ZSpin::CorrectMatrix (452 bytes)
void ZSpin::CorrectMatrix(float *M) {
    V3 rP;
    V3 rN;
    float cor;
    float vl;
    V3 vCor;
    int offset[3] = { 6, 3, 0 };
    for (int i = 0; i < 3; i++) {
        vscalar(rP, m_vUnitAxis, m_vAxisDot[i]);
        vsub(rN, &M[offset[i]], rP);
        vl = vlen(rN);
        if (vl > 0.0f) {
            cor = ZDot(rN, m_vUnitAxis) / vl;
            vscalar(vCor, m_vUnitAxis, cor);
            vsub(rN, vCor);
        }
        vsetlen(rN, m_vRotationRadius[i]);
        vadd(&M[offset[i]], rN, rP);
    }
    createmat(M, M, &M[3]);
}

// 0x001e63b8: ZSpin::End (8 bytes)
void ZSpin::End() {}

// 0x001e63c0: ZSpin::Command (236 bytes)
int32 ZSpin::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_CamEnterCamera) {
        ActivateFrameUpdate(false);
    } else if (Msg == ZMSG_CamLeaveCamera) {
        DeactivateFrameUpdate();
    } else if (Msg == m_msgStart) {
        if (!m_bSpinUp && !m_bIdioticDesignOfItems) {
            m_fSpinDownBeginTime = g_pSysInterface->FrameTime;
            m_bIdioticDesignOfItems = m_bSpinUp = true;
        }
        if (m_pBaseGeom->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) {
            ActivateFrameUpdate(false);
        }
    } else if (Msg == m_msgStop) {
        m_bSpinUp = false;
        m_bIdioticDesignOfItems = false;
        m_bSpinDown = true;
        m_fSpinDownBeginTime = g_pSysInterface->FrameTime;
    }
    return 0;
}

// 0x001e64ac: ZSetZDefine::CopyData (200 bytes)
void ZSetZDefine::CopyData(ZEventBase *pSource) {
    ZSetZDefine *source = static_cast<ZSetZDefine *>(pSource);
    m_bUseParent = source->m_bUseParent;
    m_pszOptionalName = source->m_pszOptionalName;
}

// 0x001e6574: ZSetZDefine::Init (264 bytes)
void ZSetZDefine::Init() {
    ZGEOM *pTarget = m_pBaseGeom;
    if (m_bUseParent) {
        pTarget = pTarget->Parent();
    }
    if (m_pszOptionalName.GetString() && *m_pszOptionalName.GetString()) {
        g_pEngineData->GetSceneCom()->SetVal(m_pszOptionalName.GetString(), pTarget->GetRef(), CCOM_TYPE_INT32);
    } else {
        g_pEngineData->GetSceneCom()->SetVal(m_pBaseGeom->Name(), pTarget->GetRef(), CCOM_TYPE_INT32);
    }
    Remove();
}

// 0x001e667c: CRegisterSceneValName::GetName (12 bytes)
void CRegisterSceneValName::GetName(ZRTString &name) {
    ZDebugBreak();
}

// 0x001e6688: CRegisterSceneValName::SetName (116 bytes)
void CRegisterSceneValName::SetName(const ZRTString &name) {
    g_pEngineData->GetSceneCom()->SetVal(name.GetString(), m_pBaseGeom->GetRef(), CCOM_TYPE_INT32);
}

// 0x001e66fc: CRegisterSceneValName::Init (36 bytes)
void CRegisterSceneValName::Init() {
    Remove();
}

// 0x001e6720: CCameraFog::FrameUpdate (320 bytes)
void CCameraFog::FrameUpdate() {
    ZPICOBJ *pGeom = static_cast<ZPICOBJ *>(ZGEOM::RefToPtr(m_rCamera));
    if (pGeom) {
        V3 vPos;
        vreset(vPos);
        pGeom->GetRootPoint(vPos);
        uint32 dwColor = static_cast<ZPICOBJ *>(m_pBaseGeom)->ReadGlobalPixel(vPos, 0);
        float fFogNear = static_cast<float>((dwColor >> 16) & 0xff) / 255.0f;
        float fFogFar = static_cast<float>(dwColor & 0xff) / 255.0f;
        g_pEngineData->GetSceneCom()->SetVal("CameraFogBegin", fFogNear, CCOM_TYPE_FLOAT);
        g_pEngineData->GetSceneCom()->SetVal("CameraFogFull", fFogFar, CCOM_TYPE_FLOAT);
    }
}

// 0x0044858c: ZScrollTexture::~ZScrollTexture (36 bytes)
ZScrollTexture::~ZScrollTexture() {}

// 0x004485b0: ZScrollTexture::~ZScrollTexture (64 bytes)

// 0x004485f0: ZSpin::~ZSpin (36 bytes)
ZSpin::~ZSpin() {}

// 0x00448614: ZSpin::~ZSpin (64 bytes)

// 0x00448654: ZSetZDefine::~ZSetZDefine (148 bytes)
ZSetZDefine::~ZSetZDefine() {}

// 0x004486e8: ZSetZDefine::~ZSetZDefine (164 bytes)

// 0x0044878c: CRegisterSceneValName::~CRegisterSceneValName (36 bytes)
CRegisterSceneValName::~CRegisterSceneValName() {}

// 0x004487b0: CRegisterSceneValName::~CRegisterSceneValName (64 bytes)

// 0x004487f0: CCameraFog::~CCameraFog (36 bytes)
CCameraFog::~CCameraFog() {}

// 0x00448814: CCameraFog::~CCameraFog (64 bytes)

// 0x00448854: ZScrollTexture::GetProperties (12 bytes)
const ZPropertyInfo &ZScrollTexture::GetProperties() const {
    return Info;
}

// 0x00448860: ZSpin::GetProperties (12 bytes)
const ZPropertyInfo &ZSpin::GetProperties() const {
    return Info;
}

// 0x0044886c: ZSetZDefine::GetProperties (12 bytes)
const ZPropertyInfo &ZSetZDefine::GetProperties() const {
    return Info;
}

// 0x00448878: CRegisterSceneValName::GetProperties (12 bytes)
const ZPropertyInfo &CRegisterSceneValName::GetProperties() const {
    return Info;
}

// 0x00448884: CRegisterSceneValName::CopyData (8 bytes)
void CRegisterSceneValName::CopyData(ZEventBase *pSource) {}

// 0x0044888c: CCameraFog::GetProperties (12 bytes)
const ZPropertyInfo &CCameraFog::GetProperties() const {
    return Info;
}

// 0x00448898: ZFactoryProducer<ZScrollTexture>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZScrollTexture>::Create(ZROUTCLASSINFO &);

// 0x004488f4: ZFactoryProducer<ZSpin>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<ZSpin>::Create(ZROUTCLASSINFO &);

// 0x0044895c: ZFactoryProducer<ZSetZDefine>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<ZSetZDefine>::Create(ZROUTCLASSINFO &);

// 0x004489c4: ZFactoryProducer<CRegisterSceneValName>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CRegisterSceneValName>::Create(ZROUTCLASSINFO &);

// 0x00448a28: ZFactoryProducer<CCameraFog>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CCameraFog>::Create(ZROUTCLASSINFO &);


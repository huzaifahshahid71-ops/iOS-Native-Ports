#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/discomove.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_DiscoMove_ClassInfo("ZGEOM_DiscoMove", sizeof(ZDiscoMove), 0, "DiscoMove", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZDiscoMove> ZDiscoMove_Producer("ZGEOM_DiscoMove",
    ZGEOM_DiscoMove_ClassInfo);
ZFactoryProducer<ZDiscoMove> ZDiscoMove_Producer2("DiscoMove",
    ZGEOM_DiscoMove_ClassInfo);

// 0x001f4344: ZDiscoMove::Init (208 bytes)
void ZDiscoMove::Init() {
    m_vXSinSpeed[2] = 0.0f;
    m_vYSinSpeed[2] = 0.0f;
    m_vZSinSpeed[2] = 0.0f;
    vsetzero(m_vXSinPos);
    vsetzero(m_vYSinPos);
    vsetzero(m_vZSinPos);
    v3copy(m_vOrgPos, GetBaseGeom()->BaseGeom()->Pos());
    vzero(m_vLastPos);
    GetBaseGeom()->CreateExData();
    GetBaseGeom()->pExData->_lControl |= EXGEOM_MovingObject;
    GetBaseGeom()->CameraMessages(true);
}

// 0x001f4414: ZDiscoMove::FrameUpdate (672 bytes)
void ZDiscoMove::FrameUpdate() {
    V3 vCurSinVal;
    V3 vCurMove;
    V3 vCurHead;
    M33 mCurHead;
    float fLastUpdTime;
    M33 m;
    fLastUpdTime = g_pSysInterface->DeltaFrameTime * 10.0f;
    vscalar(&m[0], m_vXSinSpeed, fLastUpdTime);
    vscalar(&m[3], m_vYSinSpeed, fLastUpdTime);
    vscalar(&m[6], m_vZSinSpeed, fLastUpdTime);
    v2add(m_vXSinPos, &m[0]);
    v2add(m_vYSinPos, &m[3]);
    v2add(m_vZSinPos, &m[6]);
    vCurSinVal[0] = fast_sin(m_vXSinPos[0]);
    vCurSinVal[0] += fast_sin(m_vXSinPos[1]);
    vCurSinVal[1] = fast_sin(m_vYSinPos[0]);
    vCurSinVal[1] += fast_sin(m_vYSinPos[1]);
    vCurSinVal[2] = fast_sin(m_vZSinPos[0]);
    vCurSinVal[2] += fast_sin(m_vZSinPos[1]);
    vscalar(vCurSinVal, 0.5f);
    vmul(vCurMove, m_vMax, vCurSinVal);
    vadd(vCurMove, m_vOrgPos);
    GetBaseGeom()->SetPos(vCurMove);
    if (m_rTrackTo) {
        ZGEOM *pTrackTo = ZGEOM::RefToPtr(m_rTrackTo);
        if (!pTrackTo) {
            return;
        }
        V3 vTrackPos;
        pTrackTo->GetCen(vTrackPos);
        pTrackTo->GetRootPoint(vTrackPos);
        vsub(vCurHead, vTrackPos, vCurMove);
        createmat(mCurHead, vCurHead, 0);
        GetBaseGeom()->SetRootTM(mCurHead, vCurHead);
    } else if (m_bHeadZ) {
        vsub(vCurHead, vCurMove, m_vLastPos);
        v3copy(m_vLastPos, vCurMove);
        createmat(mCurHead, vCurHead, 0);
        GetBaseGeom()->SetMat(mCurHead);
    }
}

// 0x001f46b4: ZDiscoMove::Command (80 bytes)
int32 ZDiscoMove::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_CamEnterCamera) {
        ActivateFrameUpdate(false);
    } else if (Msg == ZMSG_CamLeaveCamera) {
        DeactivateFrameUpdate();
    }
    return 0;
}

// 0x00449b6c: ZDiscoMove::~ZDiscoMove (36 bytes)
ZDiscoMove::~ZDiscoMove() {}

// 0x00449b90: ZDiscoMove::~ZDiscoMove (64 bytes)

// 0x00449bd0: ZDiscoMove::GetProperties (12 bytes)
const ZPropertyInfo &ZDiscoMove::GetProperties() const {
    return Info;
}

// 0x00449bdc: ZFactoryProducer<ZDiscoMove>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZDiscoMove>::Create(ZROUTCLASSINFO &);


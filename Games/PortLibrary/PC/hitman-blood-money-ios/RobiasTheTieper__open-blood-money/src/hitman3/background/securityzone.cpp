#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "hitman3/background/securityzone.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_geometry.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_SecurityZone_ClassInfo("ZGEOM_SecurityZone", sizeof(ZSecurityZone), 0,
    "SecurityZone", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZSecurityZone> ZSecurityZone_Producer("ZGEOM_SecurityZone", ZGEOM_SecurityZone_ClassInfo);
ZFactoryProducer<ZSecurityZone> ZSecurityZone_Producer2("SecurityZone", ZGEOM_SecurityZone_ClassInfo);

// 0x002d3dc0: ZSecurityZone::Init (128 bytes)
void ZSecurityZone::Init() {
    m_bLastCheck = false;
    m_msgStart = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgStop = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
}

// 0x002d3e40: ZSecurityZone::GetZone (12 bytes)
void ZSecurityZone::GetZone(ESecurityZone_PATCH &zone) {
    ZDebugBreak();
}

// 0x002d3e4c: ZSecurityZone::SetZone (36 bytes)
void ZSecurityZone::SetZone(const ESecurityZone_PATCH &zone) {
    if (zone == 0) {
        m_eZone = 0;
    } else {
        m_eZone = 1 << (zone - 1);
    }
}

// 0x002d3e70: ZSecurityZone::CopyData (24 bytes)
void ZSecurityZone::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(m_eZone));
}

// 0x002d3e88: ZSecurityZone::FrameUpdate (716 bytes)
void ZSecurityZone::FrameUpdate() {
    ZGEOM &This = *GetBaseGeom();
    if (IsGeomType<ZROOM>(&This))
        return;
    if (IsGeomType<ZCubeGrid>(&This)) {
        ZCubeGrid *pGrid = static_cast<ZCubeGrid *>(GetBaseGeom());
        ZHitman3 *pHM3 = GetHM3GameData()->GetHitman();
        if (!pHM3)
            return;
        V3 p0;
        vzero(p0);
        pHM3->GetRootPoint(p0);
        pGrid->GetLocalPoint(p0);
        if (pGrid->IsLocalPointInside(p0)) {
            pHM3->OnEnterCustomSecurityZone(GetZone(), &This);
            m_bLastCheck = true;
        } else {
            if (m_bLastCheck) {
                if (m_bInvalidLeave)
                    pHM3->OnLeaveCustomSecurityZone(GetZone(), &This);
                m_bLastCheck = false;
            }
        }
    } else {
        ZHitman3 *pHM3 = GetHM3GameData()->GetHitman();
        if (!pHM3)
            return;
        V3 p0;
        vzero(p0);
        pHM3->GetRootPoint(p0);
        V3 vHMPos;
        v3copy(vHMPos, p0);
        GetBaseGeom()->GetLocalPoint(p0);
        if (IsGeomType<ZBoxPrimitive>(GetBaseGeom())) {
            if (GetBaseGeom()->CheckPointInside(p0, -10.0f)) {
                pHM3->OnEnterCustomSecurityZone(GetZone(), &This);
                m_bLastCheck = true;
            } else {
                if (m_bLastCheck) {
                    if (m_bInvalidLeave)
                        pHM3->OnLeaveCustomSecurityZone(GetZone(), &This);
                    m_bLastCheck = false;
                }
            }
        } else {
            V3 siz;
            V3 cen;
            M33 mmat;
            GetBaseGeom()->GetSize(siz);
            GetBaseGeom()->GetCen(cen);
            GetBaseGeom()->GetMat(mmat);
            GetBaseGeom()->GetRootPoint(cen);
            V3 v0;
            vsub(v0, vHMPos, cen);
            vmtmul(v0, mmat);
            if (v0[0] >= -siz[0] && v0[0] <= siz[0] && v0[1] >= -siz[1] && v0[1] <= siz[1] && v0[2] >= -siz[2] && v0[2] <= siz[2]) {
                pHM3->OnEnterCustomSecurityZone(GetZone(), &This);
                m_bLastCheck = true;
            } else {
                if (m_bLastCheck) {
                    if (m_bInvalidLeave)
                        pHM3->OnLeaveCustomSecurityZone(GetZone(), &This);
                    m_bLastCheck = false;
                }
            }
        }
    }
}

// 0x002d4154: ZSecurityZone::Command (104 bytes)
int32 ZSecurityZone::Command(ZMSG Msg, void *pData) {
    if (m_msgStart == Msg) {
        ActivateFrameUpdate(false);
    }
    if (m_msgStop == Msg) {
        FrameUpdate();
        DeactivateFrameUpdate();
    }
    return 0;
}

// 0x002d41bc: __static_initialization_and_destruction_0 (616 bytes)

// 0x002d4424: global constructors keyed to ZGEOM_SecurityZone_ClassInfo (28 bytes)

// 0x002d4440: global destructors keyed to ZGEOM_SecurityZone_ClassInfo (28 bytes)

// 0x0045d64c: ZSecurityZone::~ZSecurityZone (36 bytes)
ZSecurityZone::~ZSecurityZone() {}

// 0x0045d6b0: ZSecurityZone::GetProperties (12 bytes)
const ZPropertyInfo &ZSecurityZone::GetProperties() const {
    return Info;
}

// 0x0045d6bc: ZFactoryProducer<ZSecurityZone>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<ZSecurityZone>::Create(ZROUTCLASSINFO &);


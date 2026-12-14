#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zgeomspawn.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsextend/allocmany.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_GeomSpawn_ClassInfo("ZGEOM_GeomSpawn", sizeof(ZGeomSpawn), 0, "GeomSpawn", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZGeomSpawn> ZGeomSpawn_Producer("ZGEOM_GeomSpawn",
    ZGEOM_GeomSpawn_ClassInfo);
ZFactoryProducer<ZGeomSpawn> ZGeomSpawn_Producer2("GeomSpawn",
    ZGEOM_GeomSpawn_ClassInfo);

// 0x001e90f4: ZGeomSpawn::ZGeomSpawn (56 bytes)
ZGeomSpawn::ZGeomSpawn() : m_fNextTime(0), m_fStartTime(0) {}

// 0x001e912c: ZGeomSpawn::CopyData (208 bytes)
void ZGeomSpawn::CopyData(ZEventBase *pSource) {
    ZGeomSpawn *pOther = static_cast<ZGeomSpawn *>(pSource);
    m_fDelay = pOther->m_fDelay;
    m_fDeactivateTime = pOther->m_fDeactivateTime;
    vcopy(m_vRandomDirection, pOther->m_vRandomDirection);
    m_rSpawn = pOther->m_rSpawn;
    m_lDestination = pOther->m_lDestination;
    m_msgActivate = pOther->m_msgActivate;
    vcopy(m_vRandomPosition, pOther->m_vRandomPosition);
    m_fNextTime = pOther->m_fNextTime;
    m_fStartTime = pOther->m_fStartTime;
    m_bCheckVisible = pOther->m_bCheckVisible;
    m_bActive = pOther->m_bActive;
    m_bVisible = pOther->m_bVisible;
    m_bRandomDirection = pOther->m_bRandomDirection;
    m_bRandomPosition = pOther->m_bRandomPosition;
    m_bDelete = pOther->m_bDelete;
    m_bDeleteEmptyParent = pOther->m_bDeleteEmptyParent;
}

// 0x001e91fc: ZGeomSpawn::Init (356 bytes)
void ZGeomSpawn::Init() {
    m_fStartTime = g_pSysInterface->FrameTime;
    m_fNextTime = g_pSysInterface->FrameTime;
    m_bActive = false;
    m_bVisible = false;
    m_bRandomDirection = false;
    m_bRandomPosition = false;
    bool directionIsZero = vIsZero(m_vRandomDirection);
    if (!directionIsZero) {
        const float degreesToRadians = 0.01745329052209854f;
        m_vRandomDirection[0] *= degreesToRadians;
        m_vRandomDirection[1] *= degreesToRadians;
        m_vRandomDirection[2] *= degreesToRadians;
        m_bRandomDirection = true;
    }
    bool positionIsZero = vIsZero(m_vRandomPosition);
    if (!positionIsZero) {
        m_bRandomPosition = true;
    }
    if (!m_bCheckVisible) {
        m_bVisible = true;
    }
    DeactivateFrameUpdate();
    if (!m_msgActivate) {
        m_bActive = true;
    }
    m_pBaseGeom->CameraMessages(true);
}

// 0x001e9360: ZGeomSpawn::Command (284 bytes)
int32 ZGeomSpawn::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_CamEnterCamera:
        if (m_bCheckVisible) {
            m_bVisible = true;
            if (m_bActive && !CheckDeactivate()) {
                ActivateFrameUpdate(false);
            }
        }
        break;
    case ZMSG_CamLeaveCamera:
        if (m_bCheckVisible) {
            m_bVisible = false;
            if (m_bActive) {
                DeactivateFrameUpdate();
            }
        }
        break;
    default:
        if (m_msgActivate && Msg == m_msgActivate) {
            CheckDeactivate();
            if (!m_bActive) {
                m_bActive = true;
                m_fStartTime = g_pSysInterface->FrameTime;
                m_fNextTime = g_pSysInterface->FrameTime;
                if (m_bVisible) {
                    ActivateFrameUpdate(false);
                }
            }
        }
        break;
    }
    return 0;
}

// 0x001e947c: ZGeomSpawn::CheckDeactivate (160 bytes)
bool ZGeomSpawn::CheckDeactivate() {
    if (m_fDeactivateTime == 0.0f) {
        return false;
    }
    if (m_fStartTime + m_fDeactivateTime < g_pSysInterface->FrameTime) {
        if (m_msgActivate) {
            m_bActive = false;
            DeactivateFrameUpdate();
        } else {
            Remove();
        }
        return true;
    }
    return false;
}

// 0x001e951c: ZGeomSpawn::FrameUpdate (744 bytes)
void ZGeomSpawn::FrameUpdate() {
    ZGEOM *pSpawn = ZGEOM::RefToPtr(m_rSpawn);
    if (!pSpawn) {
        Remove();
        return;
    }
    TIMETYPE fFrameTime = g_pSysInterface->FrameTime;
    while (m_fNextTime < fFrameTime) {
        m_fNextTime += m_fDelay;
        M33 m0;
        V3 p0;
        m_pBaseGeom->GetMatPos(m0, p0);
        if (m_bRandomDirection) {
            V3 a0;
            vrand(a0);
            vmul(a0, m_vRandomDirection);
            mrot(m0, a0);
        }
        if (m_bRandomPosition) {
            V3 v0;
            vrand(v0);
            vmul(v0, m_vRandomPosition);
            vmmul(v0, m0);
            vadd(p0, p0, v0);
        }
        ZGROUP *pDestParent;
        if (m_lDestination == GD_PARENT) {
            pDestParent = m_pBaseGeom->Parent();
            if (IsGeomType<ZAllocMany>(pDestParent)) {
                vmmul(p0, pDestParent->m_pBaseGeom->m_mMat);
                vadd(p0, p0, pDestParent->m_pBaseGeom->m_vPos);
                vmmul(&m0[6], pDestParent->m_pBaseGeom->m_mMat);
                vmmul(&m0[3], pDestParent->m_pBaseGeom->m_mMat);
                vmmul(m0, pDestParent->m_pBaseGeom->m_mMat);
                pDestParent = pDestParent->Parent();
            }
        } else {
            pDestParent = m_pBaseGeom->Parent();
            pDestParent->GetRootMatPos(m0, p0);
            if (m_lDestination == GD_OWNER) {
                pDestParent = m_pBaseGeom->GetOwner(false);
                pDestParent->GetLocalMatPos(m0, p0);
            } else {
                pDestParent = g_pEngineData->m_pRoot;
            }
        }
        ZGEOM *pDest = pSpawn->DuplicateInit(pDestParent, m0, p0, 0, true);
        if (pDest) {
            pDest->MakeActive();
        }
    }
    CheckDeactivate();
}

// 0x001e9804: ZGeomSpawn::End (8 bytes)
void ZGeomSpawn::End() {}

// 0x00448d5c: ZGeomSpawn::~ZGeomSpawn (36 bytes)
ZGeomSpawn::~ZGeomSpawn() {}

// 0x00448d80: ZGeomSpawn::~ZGeomSpawn (64 bytes)

// 0x00448dc0: ZGeomSpawn::GetProperties (12 bytes)
const ZPropertyInfo &ZGeomSpawn::GetProperties() const {
    return Info;
}

// 0x00448dcc: ZFactoryProducer<ZGeomSpawn>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZGeomSpawn>::Create(ZROUTCLASSINFO &);


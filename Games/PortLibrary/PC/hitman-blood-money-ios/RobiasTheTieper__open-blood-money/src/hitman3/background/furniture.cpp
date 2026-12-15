#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/abs.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/background/furniture.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_Furniture_ClassInfo("ZGEOM_Furniture", sizeof(ZFurniture), 0, "Furniture", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZFurniture> ZFurniture_Producer("ZGEOM_Furniture", ZGEOM_Furniture_ClassInfo);
ZFactoryProducer<ZFurniture> ZFurniture_Producer2("Furniture", ZGEOM_Furniture_ClassInfo);

// 0x002ff668: ZFurniture::ZFurniture (72 bytes)
ZFurniture::ZFurniture() : m_iType(CHAIR), m_iMaxNumUsers(0), m_iNumUsers(0) {}

// 0x002ff6b0: ZFurniture::Init2 (280 bytes)
void ZFurniture::Init2() {
    char *pDebugOption;

    ZROOM *pRoom = m_pBaseGeom->m_pBaseGeom->GetOwnerRoom();
    REF rGeom = m_pBaseGeom->GetRef();
    pRoom->m_FurnitureList.Add(rGeom);
    static bool bPrint = g_pSysInterface->GetOption("DebugFurniture", &pDebugOption);
    switch (m_iType) {
    case SOFA_2PERS:
        m_iMaxNumUsers = 2;
        break;
    case SOFA_3PERS:
        m_iMaxNumUsers = 3;
        break;
    case CHAIR:
    case MOVEABLECHAIR:
    case BARCHAIR:
    case BED:
        m_iMaxNumUsers = 1;
        break;
    default:
        ZDebugBreak();
        break;
    }
    vreset(m_vResetPos);
    m_pBaseGeom->GetRootPoint(m_vResetPos);
    if (m_iType == MOVEABLECHAIR) {
        m_pBaseGeom->MakeDynamic(true);
    }
}

// 0x002ff7c8: ZFurniture::IsDeadActorInsideBounds (576 bytes)
// The original debug names of the three locals are kept: m0 is the root
// matrix, v0 the root position and s0 the size of the furniture geometry.
bool ZFurniture::IsDeadActorInsideBounds() const {
    char *pDebugOption;
    static bool bDebugFurniture = g_pSysInterface->GetOption("DebugFurniture", &pDebugOption);
    M33 m0;
    V3 v0;
    V3 s0;
    ZBaseGeom *pBaseGeoms[32];
    uint32 iNumGeoms;
    uint32 i;

    m_pBaseGeom->GetRootTM(m0, v0);
    m_pBaseGeom->GetSize(s0);
    v0[1] += s0[1];
    memset(pBaseGeoms, 0, sizeof(pBaseGeoms));
    // GeomConMask 2 is the collision mask the original passes here; the
    // recovered enum has no name for it.
    iNumGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        pBaseGeoms, pBaseGeoms + 32, GT_StdObjs, m0, v0, s0, COLIMASK_Background, false, true, true);
    if (iNumGeoms == 0) {
        return false;
    }
    for (i = 0; i < iNumGeoms; i++) {
        if (!IsGeomType<ZHM3Actor>(pBaseGeoms[i])) {
            continue;
        }
        if (static_cast<ZHM3Actor *>(pBaseGeoms[i]->m_pExtraGeom)->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
            V3 v1;
            vreset(v1);
            pBaseGeoms[i]->m_pExtraGeom->GetRootPoint(v1);
            vsub(v1, v0);
            vmtmul(v1, v1, m0);
            if (ZAbs(v1[0]) <= s0[0] + 5.0f && ZAbs(v1[1]) <= s0[1] + 5.0f) {
                return true;
            }
        }
    }
    return false;
}

// 0x002ffa08: ZFurniture::Command (124 bytes)
int32 ZFurniture::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_CamLeaveCamera) {
        if (!IsDeadActorInsideBounds()) {
            m_pBaseGeom->SetWorldPosition(m_vResetPos);
            m_lRoutCases &= ~static_cast<uint32>(ROUTCASE_Command);
            m_Bits.bPulledIn = false;
            m_pBaseGeom->CameraMessages(false);
        }
    }
    return 0;
}

// 0x002ffa84: ZFurniture::IsOccupied (84 bytes)
bool ZFurniture::IsOccupied() const {
    bool occupied = false;
    if (m_iNumUsers >= m_iMaxNumUsers || m_Bits.bPulledIn || IsDeadActorInsideBounds()) {
        occupied = true;
    }
    return occupied;
}

// 0x002ffad8: ZFurniture::SetPulledIn (12 bytes)
void ZFurniture::SetPulledIn(bool bPulledIn) {
    m_Bits.bPulledIn = bPulledIn;
}

// 0x002ffae4: ZFurniture::AddUser (300 bytes)
uint8 ZFurniture::AddUser(ZHM3Actor *pActor, float &fOffsetX) {
    m_iNumUsers++;
    switch (m_iType) {
    case CHAIR:
    case MOVEABLECHAIR:
        return 1;
    case BARCHAIR:
        return 2;
    case SOFA_2PERS:
        if (!m_Bits.bSofaLeftSideUser) {
            m_Bits.bSofaLeftSideUser = true;
            fOffsetX -= 35.0f;
            pActor->m_eSittingDetails = ZHM3Actor::eLeft;
            return 1;
        }
        if (!m_Bits.bSofaRightSideUser) {
            m_Bits.bSofaRightSideUser = true;
            fOffsetX += 35.0f;
            pActor->m_eSittingDetails = ZHM3Actor::eRight;
            return 1;
        }
        // The original has no break here: after the debug break it runs into
        // the three-person sofa case.
        ZDebugBreak();
    case SOFA_3PERS:
        if (!m_Bits.bSofaLeftSideUser) {
            m_Bits.bSofaLeftSideUser = true;
            fOffsetX -= 60.0f;
            pActor->m_eSittingDetails = ZHM3Actor::eLeft;
            return 1;
        }
        if (!m_Bits.bSofaRightSideUser) {
            m_Bits.bSofaRightSideUser = true;
            fOffsetX += 60.0f;
            pActor->m_eSittingDetails = ZHM3Actor::eRight;
            return 1;
        }
        if (!m_Bits.bSofaCenterSideUser) {
            m_Bits.bSofaCenterSideUser = true;
            pActor->m_eSittingDetails = ZHM3Actor::eCenter;
            return 1;
        }
        ZDebugBreak();
        return 0;
    case BED:
        return 3;
    }
    return 0;
}

// 0x002ffc10: ZFurniture::RemoveUser (348 bytes)
void ZFurniture::RemoveUser(ZHM3Actor *pActor) {
    m_iNumUsers--;
    if (m_iType == MOVEABLECHAIR) {
        if (m_iNumUsers == 0) {
            if (m_Bits.bPulledIn) {
                V3 v0;
                vreset(v0);
                m_pBaseGeom->GetRootPoint(v0);
                if (!vIsEqual(v0, m_vResetPos)) {
                    m_lRoutCases |= ROUTCASE_Command;
                    m_pBaseGeom->CameraMessages(true);
                }
            }
        }
    }
    switch (m_iType) {
    case SOFA_2PERS:
        if (pActor->m_eSittingDetails == ZHM3Actor::eLeft) {
            m_Bits.bSofaLeftSideUser = false;
            break;
        } else if (pActor->m_eSittingDetails == ZHM3Actor::eRight) {
            m_Bits.bSofaRightSideUser = false;
            break;
        } else {
            ZDebugBreak();
        }
    case SOFA_3PERS:
        if (pActor->m_eSittingDetails == ZHM3Actor::eLeft) {
            m_Bits.bSofaLeftSideUser = false;
        } else if (pActor->m_eSittingDetails == ZHM3Actor::eRight) {
            m_Bits.bSofaRightSideUser = false;
        } else if (pActor->m_eSittingDetails == ZHM3Actor::eCenter) {
            m_Bits.bSofaCenterSideUser = false;
        } else {
            ZDebugBreak();
        }
        break;
    default:
        break;
    }
    pActor->m_eSittingDetails = ZHM3Actor::eNone;
}

// 0x002ffd6c: __static_initialization_and_destruction_0 (612 bytes)

// 0x002fffd0: global constructors keyed to ZGEOM_Furniture_ClassInfo (28 bytes)

// 0x002fffec: global destructors keyed to ZGEOM_Furniture_ClassInfo (28 bytes)

// 0x00460778: ZFurniture::~ZFurniture (36 bytes)
ZFurniture::~ZFurniture() {}

// 0x004607dc: ZFurniture::GetProperties (12 bytes)
const ZPropertyInfo &ZFurniture::GetProperties() const {
    return Info;
}

// 0x004607e8: ZFactoryProducer<ZFurniture>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZFurniture>::Create(ZROUTCLASSINFO &);


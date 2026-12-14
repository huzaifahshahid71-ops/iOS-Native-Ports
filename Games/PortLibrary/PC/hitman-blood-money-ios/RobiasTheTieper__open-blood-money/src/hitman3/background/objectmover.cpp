#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/objectmover.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_geometry.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_ObjectMover_ClassInfo("ZGEOM_ObjectMover", sizeof(ZObjectMover), 0,
    "ObjectMover", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZObjectMover> ZObjectMover_Producer("ZGEOM_ObjectMover", ZGEOM_ObjectMover_ClassInfo);
ZFactoryProducer<ZObjectMover> ZObjectMover_Producer2("ObjectMover", ZGEOM_ObjectMover_ClassInfo);

// 0x002feeb4: ZObjectMover::ZObjectMover (76 bytes)
ZObjectMover::ZObjectMover() : m_rtWaypoints(2, 0) {
    m_iWaypointIndex = 0;
    m_bRunning = false;
    m_bEnoughWaypoints = false;
}

// 0x002fef00: ZObjectMover::Init (168 bytes)
void ZObjectMover::Init() {
    msg_Deactivate = g_pEngineData->RegisterZMsg("ObjectMoverDeactivate", 0, 0, 0);
    msg_Activate = g_pEngineData->RegisterZMsg("ObjectMoverActivate", 0, 0, 0);
    msg_AddItemToInventory = g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0);
}

// 0x002fefa8: ZObjectMover::PostLoad (76 bytes)
bool ZObjectMover::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    if (m_rtWaypoints.Count() > 0) {
        m_bEnoughWaypoints = true;
    }
    return loaded;
}

// 0x002feff4: ZObjectMover::CopyData (24 bytes)
void ZObjectMover::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002ff00c: ZObjectMover::Command (104 bytes)
int32 ZObjectMover::Command(ZMSG Msg, void *pData) {
    if (Msg == msg_Activate) {
        if (m_bEnoughWaypoints && !m_bRunning) {
            m_iWaypointIndex = 0;
            if (IncWaypointIndex()) {
                m_bEffectPlayed = false;
                m_bRunning = true;
            } else {
                m_bRunning = false;
            }
        }
    }
    return 0;
}

// 0x002ff074: ZObjectMover::FrameUpdate (436 bytes)
void ZObjectMover::FrameUpdate() {
    if (m_bRunning) {
        V3 old;
        vscalar(m_vMoveVector, m_vUnitVector, g_pSysInterface->m_fActualTimeDelta);
        v3copy(old, m_currentPosition);
        vadd(m_currentPosition, m_vMoveVector);
        m_pBaseGeom->SetWorldPosition(m_currentPosition);
        vsub(old, m_currentPosition);
        float moved = vlen(old);
        m_fRemainingDistance -= moved;
        if (m_fRemainingDistance < 0.0f) {
            m_bRunning = IncWaypointIndex();
        }
        if (!m_bRunning && !m_bEffectPlayed) {
            if (IsGeomType<ZItem>(m_pBaseGeom)) {
                static_cast<ZItem *>(m_pBaseGeom)->SetState(IS_HIDE, 0);
            }
            ActivateEffect();
            m_bEffectPlayed = true;
            if (m_rItemOwner) {
                ZGEOM *pGeom = m_pBaseGeom;
                pGeom->SendCommand(m_rItemOwner, msg_AddItemToInventory,
                    reinterpret_cast<void *>(pGeom->GetRef()));
            }
        }
    }
}

// 0x002ff228: ZObjectMover::IncWaypointIndex (260 bytes)
bool ZObjectMover::IncWaypointIndex() {
    if (m_iWaypointIndex + 1 <= m_rtWaypoints.Count()) {
        m_currentWaypoint = m_rtWaypoints.GetRefNr(m_iWaypointIndex++);
        ZGEOM *pWaypoint = ZGEOM::RefToPtr(m_currentWaypoint);
        if (!pWaypoint) {
            return false;
        }
        float *vWaypointPos = m_WaypointPos;
        float *vCurrentPos = m_currentPosition;
        pWaypoint->GetRootTM(m_WaypointMatrix, vWaypointPos);
        m_pBaseGeom->GetRootTM(m_currentMatrix, vCurrentPos);
        V3 vDirection;
        vsub(vDirection, vWaypointPos, vCurrentPos);
        m_fRemainingDistance = vlen(vDirection);
        vnorm(vDirection);
        vscalar(m_vUnitVector, vDirection, m_fUnitPerSec);
        return true;
    }
    return false;
}

// 0x002ff32c: ZObjectMover::ActivateEffect (156 bytes)
void ZObjectMover::ActivateEffect() {
    M33 mRoot;
    V3 vPos;
    m_pBaseGeom->m_pBaseGeom->GetOwnerRoom();
    m_pBaseGeom->GetRootTM(mRoot, vPos);
    ZGEOM *pEffectGroup = ZGEOM::RefToPtr(m_rEffectGroup);
    if (pEffectGroup) {
        ZGEOM *pEffect = pEffectGroup->DuplicateInit(g_pEngineData->m_pRoot, mRoot, vPos, 0, false);
        pEffect->MakeDynamic(true);
        pEffect->SetAutoRoomAssign(true);
    }
}

// 0x002ff3c8: __static_initialization_and_destruction_0 (616 bytes)

// 0x002ff630: global constructors keyed to ZGEOM_ObjectMover_ClassInfo (28 bytes)

// 0x002ff64c: global destructors keyed to ZGEOM_ObjectMover_ClassInfo (28 bytes)

// 0x00460670: ZObjectMover::~ZObjectMover (72 bytes)
ZObjectMover::~ZObjectMover() {}

// 0x00460710: ZObjectMover::GetProperties (12 bytes)
const ZPropertyInfo &ZObjectMover::GetProperties() const {
    return Info;
}

// 0x0046071c: ZFactoryProducer<ZObjectMover>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZObjectMover>::Create(ZROUTCLASSINFO &);


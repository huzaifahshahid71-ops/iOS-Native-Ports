#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/FireWork.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZGROUP_FireworkGroupController_ClassInfo("ZGROUP_FireworkGroupController", sizeof(CFireworkGroupController), 0,
    "FireworkGroupController", "ZGROUP", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<CFireworkGroupController> CFireworkGroupController_Producer(
    "ZGROUP_FireworkGroupController", ZGROUP_FireworkGroupController_ClassInfo);
ZFactoryProducer<CFireworkGroupController> CFireworkGroupController_Producer2(
    "FireworkGroupController", ZGROUP_FireworkGroupController_ClassInfo);
ZROUTCLASSINFO ZGEOM_FireworkBox_ClassInfo("ZGEOM_FireworkBox", sizeof(CFireworkBox), 0,
    "FireworkBox", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CFireworkBox> CFireworkBox_Producer("ZGEOM_FireworkBox", ZGEOM_FireworkBox_ClassInfo);
ZFactoryProducer<CFireworkBox> CFireworkBox_Producer2("FireworkBox", ZGEOM_FireworkBox_ClassInfo);
ZMessageResolver CFireworkGroupController::m_msgActivateGroup("MSG_ACTIVATEFIREWORKGROUP");
ZMessageResolver CFireworkBox::m_msgActivate("Activate");
ZMessageResolver CFireworkBox::m_msgActivateGroup("MSG_ACTIVATEFIREWORKGROUP");

// 0x002f5324: CFireworkGroupController::CFireworkGroupController (64 bytes)
CFireworkGroupController::CFireworkGroupController() {
    m_fActivationPeriod = 0.0f;
    m_bRunAtStartup = false;
    m_bFirstRun = false;
    m_fLastActivationTime = 0.0f;
}

// 0x002f5364: CFireworkGroupController::~CFireworkGroupController (36 bytes)
CFireworkGroupController::~CFireworkGroupController() {}

// 0x002f53c8: CFireworkGroupController::CopyData (8 bytes)
void CFireworkGroupController::CopyData(ZEventBase *pSource) {}

// 0x002f53d0: CFireworkGroupController::PostLoad (28 bytes)
// The controller has no post-load work of its own and defers to the event base.
bool CFireworkGroupController::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x002f53ec: CFireworkGroupController::Init (84 bytes)
void CFireworkGroupController::Init() {
    if (m_fActivationPeriod == 0.0f) {
        m_fActivationPeriod = 60.0f;
    }
    if (!m_bRunAtStartup) {
        m_fLastActivationTime = g_pSysInterface->FrameTime;
    }
    m_bFirstRun = false;
}

// 0x002f5440: CFireworkGroupController::FrameUpdate (148 bytes)
void CFireworkGroupController::FrameUpdate() {
    if (m_bRunAtStartup && !m_bFirstRun) {
        ActivateGroup();
        m_bFirstRun = true;
        return;
    }
    if (g_pSysInterface->FrameTime > m_fLastActivationTime + m_fActivationPeriod) {
        ActivateGroup();
    }
}

// 0x002f54d4: CFireworkGroupController::ActivateGroup (100 bytes)
void CFireworkGroupController::ActivateGroup() {
    static_cast<ZGROUP *>(m_pBaseGeom)->SendCommandRecursive(m_msgActivateGroup, 0, 0);
    m_fLastActivationTime = g_pSysInterface->FrameTime;
}

// 0x002f5538: CFireworkBox::CFireworkBox (88 bytes)
CFireworkBox::CFireworkBox() {
    m_rFireWorkEffectGroup = 0;
    m_fActivationPeriod = 0.0f;
    m_fLastActivationTime = 0.0f;
    m_nNumbeOfShots = 0;
    m_fConeAngle = 0.0f;
    m_fRandomHeight = 100.0f;
    m_nShotCounter = 0;
}

// 0x002f5590: CFireworkBox::~CFireworkBox (36 bytes)
CFireworkBox::~CFireworkBox() {}

// 0x002f55f4: CFireworkBox::CopyData (8 bytes)
void CFireworkBox::CopyData(ZEventBase *pSource) {}

// 0x002f55fc: CFireworkBox::PostLoad (28 bytes)
// The box has no post-load work of its own and defers to the event base.
bool CFireworkBox::PostLoad(ISerializerStream &stream) {
    return ZEventBase::PostLoad(stream);
}

// 0x002f5618: CFireworkBox::Init (124 bytes)
void CFireworkBox::Init() {
    ZGEOM *pEffectGroup = ZGEOM::RefToPtr(m_rFireWorkEffectGroup);
    if (pEffectGroup) {
        pEffectGroup->GetObjectId();
        if (pEffectGroup->Active()) {
            pEffectGroup->MakeInactive();
        }
    }
    DeactivateFrameUpdate();
}

// 0x002f5694: CFireworkBox::FrameUpdate (152 bytes)
void CFireworkBox::FrameUpdate() {
    if (m_fLastActivationTime != 0.0f) {
        if (!(g_pSysInterface->FrameTime > m_fLastActivationTime + m_fActivationPeriod)) {
            return;
        }
    }
    ActivateFirework();
    m_nShotCounter++;
    if (!(m_nShotCounter < m_nNumbeOfShots)) {
        DeactivateFrameUpdate();
    }
}

// 0x002f572c: CFireworkBox::Command (120 bytes)
int32 CFireworkBox::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivateGroup) {
        m_nShotCounter = 0;
        if (m_bShootAtActivation) {
            m_fLastActivationTime = 0.0f;
        } else {
            m_fLastActivationTime = g_pSysInterface->FrameTime;
        }
        if (m_nNumbeOfShots > 0) {
            ActivateFrameUpdate(false);
        }
    }
    return 0;
}

// 0x002f57a4: CFireworkBox::ActivateFirework (328 bytes)
void CFireworkBox::ActivateFirework() {
    ZGEOM *pVisBox = ZGEOM::RefToPtr(m_rVisibilityBox);
    if (pVisBox && !(pVisBox->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)) {
        return;
    }
    ZGEOM *pEffectGroup = ZGEOM::RefToPtr(m_rFireWorkEffectGroup);
    if (pEffectGroup) {
        M33 m0;
        V3 v0;
        V3 vRandomHeight;
        m_pBaseGeom->GetRootTM(m0, v0);
        CalculateRandomCone(m0);
        float fRandomHeight = g_pSysInterface->FRand(0, 0) * m_fRandomHeight;
        zmath::vset(vRandomHeight, 0.0f, fRandomHeight, 0.0f);
        vmmul(vRandomHeight, vRandomHeight, m0);
        vadd(v0, vRandomHeight);
        pEffectGroup->DuplicateInit(m_pBaseGeom->m_pBaseGeom->GetOwnerRoom(), m0, v0, 0, true);
    }
    m_fLastActivationTime = g_pSysInterface->FrameTime;
}

// 0x002f58ec: CFireworkBox::CalculateRandomCone (276 bytes)
void CFireworkBox::CalculateRandomCone(float *m0) {
    float fAlpha = g_pSysInterface->FRand(0, 0) * DegToRad(90.0f);
    float cosa = fast_cos(fAlpha);
    float sina = fast_sin(fAlpha);
    float fAngle = g_pSysInterface->FRand(0, 0) * (m_fConeAngle * 2.0f) - m_fConeAngle;
    M33 mrot;
    mreset(mrot);
    mrotaxis(fAngle, sina, 0.0f, cosa, mrot);
    M33 mTemp;
    mreset(mTemp);
    mmmul(mTemp, m0, mrot);
    mcpy(m0, mTemp);
}
// 0x002f5a00: __static_initialization_and_destruction_0 (1240 bytes)

// 0x002f5ed8: global constructors keyed to ZGROUP_FireworkGroupController_ClassInfo (28 bytes)

// 0x002f5ef4: global destructors keyed to ZGROUP_FireworkGroupController_ClassInfo (28 bytes)

// 0x0045f668: CFireworkGroupController::GetProperties (12 bytes)
const ZPropertyInfo &CFireworkGroupController::GetProperties() const {
    return Info;
}

// 0x0045f674: CFireworkBox::GetProperties (12 bytes)
const ZPropertyInfo &CFireworkBox::GetProperties() const {
    return Info;
}

// 0x0045f680: ZFactoryProducer<CFireworkGroupController>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CFireworkGroupController>::Create(ZROUTCLASSINFO &);

// 0x0045f6dc: ZFactoryProducer<CFireworkBox>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CFireworkBox>::Create(ZROUTCLASSINFO &);


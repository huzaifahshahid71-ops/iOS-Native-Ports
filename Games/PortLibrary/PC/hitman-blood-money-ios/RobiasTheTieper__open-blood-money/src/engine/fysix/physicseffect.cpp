#include "engine/fysix/physicseffect.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/shared/v3copy.h"
#include "engine/fysix/boneextend.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZLNKOBJ_PhysicsEffect_ClassInfo("ZLNKOBJ_PhysicsEffect", sizeof(ZPhysicsEffect), 0, "PhysicsEffect", "ZLNKOBJ", 10,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZPhysicsEffect> ZPhysicsEffect_Producer("ZLNKOBJ_PhysicsEffect", ZLNKOBJ_PhysicsEffect_ClassInfo);
ZFactoryProducer<ZPhysicsEffect> ZPhysicsEffect_Producer2("PhysicsEffect", ZLNKOBJ_PhysicsEffect_ClassInfo);
ZMessageResolver ZPhysicsEffect::m_msgActivate("Activate");
ZMessageResolver ZPhysicsEffect::m_msgDeactivate("Deactivate");
ZMessageResolver ZPhysicsEffect::m_msgChangeWindSpeed("ChangeWindSpeed");
ZMessageResolver ZPhysicsEffect::m_msgChangeWindStrength("ChangeWindStrength");
ZMessageResolver ZPhysicsEffect::m_msgChangeBlowProbability("ChangeBlowProbability");

// 0x00256280: ZPhysicsEffect::ZPhysicsEffect (64 bytes)
ZPhysicsEffect::ZPhysicsEffect() {
    m_pDynamicsExtend = 0;
    m_lBody = 0;
    m_bActive = true;
}

// 0x002562c0: ZPhysicsEffect::~ZPhysicsEffect (36 bytes)
ZPhysicsEffect::~ZPhysicsEffect() {}

// 0x002562e4: ZPhysicsEffect::~ZPhysicsEffect (64 bytes)

// 0x00256324: ZPhysicsEffect::Init (84 bytes)
void ZPhysicsEffect::Init() {
    if (!m_pBaseGeom->FindEvent(ZPhysicsBasedAnimated::NAME))
        Remove();
}

// 0x00256378: ZPhysicsEffect::Init2 (92 bytes)
void ZPhysicsEffect::Init2() {
    ZPhysicsBasedAnimated *pAnimated = static_cast<ZPhysicsBasedAnimated *>(m_pBaseGeom->FindEvent(ZPhysicsBasedAnimated::NAME));
    m_pDynamicsExtend = pAnimated ? pAnimated->BoneExtend(m_lBody) : 0;
}

// 0x002563d4: ZPhysicsEffect::FrameUpdate (56 bytes)
void ZPhysicsEffect::FrameUpdate() {
    if (Usable()) {
        BlowWind();
    }
}

// 0x0025640c: ZPhysicsEffect::Command (208 bytes)
int32 ZPhysicsEffect::Command(ZMSG Msg, void *pData) {
    if (m_pDynamicsExtend) {
        if (m_msgActivate == Msg) {
            m_bActive = true;
        } else if (m_msgDeactivate == Msg) {
            m_bActive = false;
        }
        if (Usable()) {
            if (m_msgChangeWindSpeed == Msg && pData) {
                CopyV3(m_WindSpeed, static_cast<const float *>(pData));
            } else if (m_msgChangeBlowProbability == Msg && pData) {
                m_fBlow = *static_cast<const float *>(pData);
            } else if (m_msgChangeWindStrength == Msg && pData) {
                m_Strength = *static_cast<const Strength *>(pData);
            }
        }
    }
    return 0;
}

// 0x002564dc: ZPhysicsEffect::CopyData (76 bytes)
void ZPhysicsEffect::CopyData(ZEventBase *pSource) {
    ZPhysicsEffect *pEffect = static_cast<ZPhysicsEffect *>(pSource);
    m_pDynamicsExtend = pEffect->m_pDynamicsExtend;
    m_lBody = pEffect->m_lBody;
    m_bActive = pEffect->m_bActive;
    m_Strength = pEffect->m_Strength;
    m_fBlow = pEffect->m_fBlow;
    CopyV3(m_WindSpeed, pEffect->m_WindSpeed);
}

// 0x00256528: ZPhysicsEffect::BlowWind (288 bytes)
bool ZPhysicsEffect::BlowWind() {
    V3 wind;
    float fStrength;
    if (m_fBlow <= 0.0f || vlen2(m_WindSpeed) < 0.000001f)
        return false;
    if (m_fBlow - g_pSysInterface->FRand(0, 0) < 0.0f)
        return false;
    fStrength = 1.0f;
    if (m_Strength != CONSTANT) {
        float fRandom = g_pSysInterface->FRand(0, 0);
        fStrength = fRandom;
        if (m_Strength == RANDOM_SQUARED)
            fStrength = fRandom * fRandom;
    }
    vscalar(wind, m_WindSpeed, fStrength * g_pSysInterface->DeltaFrameTime);
    m_pDynamicsExtend->Push(m_lBody, wind);
    return true;
}

// 0x00256648: __static_initialization_and_destruction_0 (1020 bytes)

// 0x00256a44: global constructors keyed to ZLNKOBJ_PhysicsEffect_ClassInfo (28 bytes)

// 0x00256a60: global destructors keyed to ZLNKOBJ_PhysicsEffect_ClassInfo (28 bytes)

// 0x0045220c: ZPhysicsEffect::GetProperties (12 bytes)
const ZPropertyInfo &ZPhysicsEffect::GetProperties() const {
    return Info;
}

template ZBaseConRout *ZFactoryProducer<ZPhysicsEffect>::Create(ZROUTCLASSINFO &);


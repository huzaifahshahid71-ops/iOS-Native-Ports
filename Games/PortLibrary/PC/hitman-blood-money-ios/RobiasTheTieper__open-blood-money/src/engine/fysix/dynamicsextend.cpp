#include "engine/fysix/dynamicsextend.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"

ZMessageResolver ZDynamicsExtend::m_msgCollision("Collision");
ZMessageResolver ZDynamicsExtend::m_msgFracture("Fracture");

const uint16 ZDynamicsExtend::m_wMaxFrames;
const float ZDynamicsExtend::m_fSyncPhysics;
const float ZDynamicsExtend::m_fMaxSteps;

// 0x00252674: ZDynamicsExtend::ZDynamicsExtend (68 bytes)
ZDynamicsExtend::ZDynamicsExtend()
    : m_pMapper(0), m_pProps(0), m_wMappings(0) {
    m_fSleepEnergy = 0.0f;
}

// 0x002526b8: ZDynamicsExtend::~ZDynamicsExtend (72 bytes)
ZDynamicsExtend::~ZDynamicsExtend() {
    delete[] m_pProps;
}

// 0x00252794: ZDynamicsExtend::Create (224 bytes)
bool ZDynamicsExtend::Create(const Fysix::PP_ *pp, const SGenericMapper *mpr, uint16 mappings) {
    if (m_pMapper)
        return true;
    if (!CreateMapper(mpr, mappings))
        return false;
    if (m_kConSys.Init(*pp)) {
        uint16 wBodyCount = m_kConSys.GetBodyCount();
        m_pProps = wBodyCount ? new SBodyProperty[wBodyCount] : 0;
    } else
        DestroyMapper();
    return m_pMapper != 0;
}

// 0x00252874: ZDynamicsExtend::Init (236 bytes)
bool ZDynamicsExtend::Init(uint16 body, const ZGEOM *geom) {
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    M33 m0;
    V3 p0;
    V3 tp0;
    geom->GetRootTM(m0, p0);
    vcopy(tp0, geom->m_pBaseGeom->Cen());
    vmmul(tp0, m0);
    vadd(tp0, tp0, p0);
    pBody->SetReferencePosition(tp0);
    pBody->Stabilize(true, m_wMaxFrames);
    return true;
}

// 0x00252960: ZDynamicsExtend::Save (128 bytes)
void ZDynamicsExtend::Save(uint16 body, SBodyLoadSave &info) const {
    m_kConSys.GetBody(body)->Save(info.info);
    const SBodyProperty &bp = m_pProps[body];
    info.active = bp.active;
}

// 0x002529e0: ZDynamicsExtend::Load (92 bytes)
void ZDynamicsExtend::Load(uint16 body, const SBodyLoadSave &info) {
    SBodyProperty &bp = m_pProps[body];
    bp.active = info.active;
    m_kConSys.GetBody(body)->Load(info.info);
}

// 0x00252a3c: ZDynamicsExtend::Move (544 bytes)
bool ZDynamicsExtend::Move(uint16 body, ZGEOM *geom, const float &dt) {
    SBodyProperty &bp = m_pProps[body];
    if (!bp.active)
        return false;

    M33 m0;
    V3 p0;
    V3 tp0;
    geom->GetRootTM(m0, p0);
    vcopy(tp0, geom->m_pBaseGeom->Cen());
    vmmul(tp0, m0);
    vadd(tp0, tp0, p0);

    bp.syncFrame += dt;
    if (bp.syncFrame > m_fMaxSteps)
        bp.syncFrame = m_fMaxSteps;

    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    while (bp.syncFrame >= m_fSyncPhysics) {
        bp.syncFrame -= m_fSyncPhysics;
        const REFTAB *pFaces = GetCollisionFaces(body, geom);
        const Fysix::SSimResult res = pBody->Simulate(tp0, pFaces);
        if (res.collision)
            Collision(body, geom);
        if (res.fracture)
            Fracture(body, geom);
        if (m_fSleepEnergy == 0.0f) {
            bp.sleepFrame = 0;
            continue;
        }
        if (res.energy < m_fSleepEnergy) {
            if (++bp.sleepFrame <= m_wMaxFrames)
                continue;
            m_pProps[body].active = false;
            break;
        }
        bp.sleepFrame = 0;
    }
    return true;
}

// 0x00252c5c: ZDynamicsExtend::WakeUp (52 bytes)
void ZDynamicsExtend::WakeUp(uint16 body) {
    SBodyProperty *pProperty = &m_pProps[body];
    if (!pProperty->active) {
        pProperty->syncFrame = 0.0f;
        pProperty->sleepFrame = 0;
        pProperty->active = true;
    }
}

// 0x00252c90: ZDynamicsExtend::Stabilize (76 bytes)
bool ZDynamicsExtend::Stabilize(uint16 body, uint16 iterations) {
    return m_kConSys.GetBody(body)->Stabilize(false, iterations);
}

// 0x00252cdc: __static_initialization_and_destruction_0 (200 bytes)

// 0x00252da4: global constructors keyed to ZDynamicsExtend::m_msgCollision (28 bytes)

// 0x00252dc0: global destructors keyed to ZDynamicsExtend::m_msgCollision (28 bytes)


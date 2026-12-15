#include "engine/system/debugbreak.h"
#include "engine/fysix/plant.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgeomvalidator.h"

uint32 LinkZPlant;
TypeID ZPlant::m_Id = 0;
TypeID ZPlant::m_Mask = 0;
ZFactoryProducer<ZPlant> ZPlant_Producer(0x2000fd,
    ZGEOMCLASSINFO("ZPlant", sizeof(ZPlant), 0, 0x2000fd, 0, "ZCloth",
        ZGeomValidator<ZPlant>::SetTypeIDAndMask, &ZPlant::m_Id, &ZPlant::m_Mask));
ZGEOMCLASSINFO &ZPlant::m_OldClassInfo = ZPlant_Producer.m_Data;
ZMessageResolver ZPlant::m_msgChangeCurvature("ChangeCurvature");

// 0x0025b3fc: ZPlant::ZPlant (48 bytes)
ZPlant::ZPlant(const char *pName, ZBaseGeom *pBaseGeom)
    : ZCloth(pName, pBaseGeom) {
}

// 0x0025b42c: ZPlant::~ZPlant (36 bytes)
ZPlant::~ZPlant() {}

// 0x0025b484: ZPlant::ClassCommand (88 bytes)
int32 ZPlant::ClassCommand(ZMSG Msg, void *pData) {
    ZCloth::ClassCommand(Msg, pData);
    if (Msg == m_msgChangeCurvature)
        m_fCurvature = *static_cast<float *>(pData);
    return 0;
}

// 0x0025b4dc: ZPlant::ClassInit (20 bytes)
void ZPlant::ClassInit() {
    ZCloth::ClassInit();
}

// 0x0025b4f0: ZPlant::HandleTensions (108 bytes)
void ZPlant::HandleTensions(endian_float *pPositions) {
    for (int32 i = 0; i < m_lNrTensionContraints; i++)
        HandleTension(&m_pPlantTensionContraints[i], pPositions);
}

// 0x0025b55c: ZPlant::HandleTension (528 bytes)
void ZPlant::HandleTension(const PlantTensionConstraint *pTension, endian_float *pPositions) {
    const int32 iVertex1 = pTension->m_ix1 * 3;
    const int32 iVertex2 = pTension->m_ix2 * 3;
    const int32 iVertex3 = pTension->m_ix3 * 3;
    endian_float *x1 = &pPositions[iVertex1];
    endian_float *x2 = &pPositions[iVertex2];
    endian_float *x3 = &pPositions[iVertex3];
    V3 x5;
    vscalar(x5, x1, pTension->m_c1);
    vaddscalar(x5, x2, pTension->m_c2);
    V3 diff;
    vsub(diff, x5, x3);
    if (vlen2(diff) > m_fCurvature * m_fCurvature) {
        const float fGenInvMass1 = pTension->m_c1 * pTension->m_c1 * m_pParticlesInvMass[pTension->m_ix1];
        const float fGenInvMass2 = pTension->m_c2 * pTension->m_c2 * m_pParticlesInvMass[pTension->m_ix2];
        const float fGenInvMass = fGenInvMass1 + fGenInvMass2 + m_pParticlesInvMass[pTension->m_ix3];
        if (fGenInvMass != 0.0f) {
            const float fTime = (vnorm(diff) - m_fCurvature) / fGenInvMass;
            vaddscalar(x1, diff, -fTime * pTension->m_c1 * m_pParticlesInvMass[pTension->m_ix1]);
            vaddscalar(x2, diff, -fTime * pTension->m_c2 * m_pParticlesInvMass[pTension->m_ix2]);
            vaddscalar(x3, diff, fTime * m_pParticlesInvMass[pTension->m_ix3]);
        }
    }
}

// 0x0025b76c: ZPlant::GetTensionConstraints (12 bytes)
void ZPlant::GetTensionConstraints(uint32 &tension) {
    ZDebugBreak();
}

// 0x0025b778: ZPlant::SetTensionConstraints (100 bytes)
void ZPlant::SetTensionConstraints(const uint32 &tension) {
    if (tension == 0) {
        m_lNrTensionContraints = 0;
        m_pPlantTensionContraints = 0;
        return;
    }
    const PlantTensionConstraintBlock *pBlock = static_cast<const PlantTensionConstraintBlock *>(
        const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(tension)));
    m_lNrTensionContraints = pBlock->m_lCount;
    m_pPlantTensionContraints = const_cast<PlantTensionConstraint *>(pBlock->m_aConstraints);
}

// 0x0025b7dc: __static_initialization_and_destruction_0 (444 bytes)

// 0x0025b998: global constructors keyed to LinkZPlant (28 bytes)

// 0x0025b9b4: global destructors keyed to LinkZPlant (28 bytes)

// 0x00452434: ZPlant::GetProperties (12 bytes)
const ZPropertyInfo &ZPlant::GetProperties() const {
    return Info;
}

// 0x00452440: ZPlant::GetObjectId (12 bytes)
TypeID ZPlant::GetObjectId() const {
    return m_Id;
}

// 0x0045244c: ZPlant::GetObjectIdAndMask (28 bytes)
void ZPlant::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452468: ZPlant::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPlant::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00452474: ZGeomValidator<ZPlant>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZPlant>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZPlant>::Create(ZGEOMCLASSINFO &);

template ZPlant *znew_placement<ZPlant, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


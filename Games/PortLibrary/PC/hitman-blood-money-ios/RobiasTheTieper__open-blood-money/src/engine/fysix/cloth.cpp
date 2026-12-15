#include "engine/system/_ps2/addscaled.h"
#include "openblood/replaceable.h"
#include "engine/system/debugbreak.h"
#include "engine/fysix/cloth.h"
#include "engine/system/scratchpad.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/_ps2/prefetch.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

extern "C" void Cloth_ApplyGravity(float *pPositions, float *pInvMass, float *gravityVect, uint32 uOffs, float fCoeff);
extern "C" void Cloth_ApplyWind(SApplyWind *pArgs, uint32 lNrTriangles, const float *windVect);
extern "C" void Cloth_UpdatePrims(float *pPositions, uint16 *pTriangles, uint32 lNrTriangles, uint32 lNrParticles, uint16 *pCopyList, uint32 lCopyListLen);

// The serialized blocks store their 32 bit values in target byte order; the
// original assembles each one from its four bytes instead of loading a word.
#define ReadBlockUint32(pData) \
    (uint32((pData)[3]) << 24 | uint32((pData)[2]) << 16 | uint32((pData)[1]) << 8 | (pData)[0])

uint32 LinkZCloth = 0;

uint32 *permutationTable = 0;
float *gradientTable3d = 0;
bool initialized = false;

TypeID ZCloth::m_Id = 0;
TypeID ZCloth::m_Mask = 0;
ZFactoryProducer<ZCloth> ZCloth_Producer(0x2000f6,
    ZGEOMCLASSINFO("ZCloth", sizeof(ZCloth), 0, 0x2000f6, 0, "ZSTDOBJ",
        ZGeomValidator<ZCloth>::SetTypeIDAndMask, &ZCloth::m_Id, &ZCloth::m_Mask));
ZGEOMCLASSINFO &ZCloth::m_OldClassInfo = ZCloth_Producer.m_Data;
ZMessageResolver ZCloth::m_msgChangeWindSpeed("ChangeWindSpeed");
ZMessageResolver ZCloth::m_msgChangeElasticity("ChangeElasticity");

TypeID ZTie::m_Id = 0;
TypeID ZTie::m_Mask = 0;
ZFactoryProducer<ZTie> ZTie_Producer(0x20011c,
    ZGEOMCLASSINFO("ZTie", sizeof(ZTie), 0, 0x20011c, 0, "ZCloth",
        ZGeomValidator<ZTie>::SetTypeIDAndMask, &ZTie::m_Id, &ZTie::m_Mask));
ZGEOMCLASSINFO &ZTie::m_OldClassInfo = ZTie_Producer.m_Data;

// 0x00258404: ZCloth::ZCloth (56 bytes)
ZCloth::ZCloth(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    m_pBoxes = 0;
    m_pCollisionPlanes = 0;
}

// 0x00258474: ZCloth::~ZCloth (112 bytes)
ZCloth::~ZCloth() {
    delete[] m_pBoxes;
    delete[] m_pCollisionPlanes;
    delete[] m_pCollisionPlanes2;
}

// 0x002585c8: ZCloth::ClassInit (36 bytes)
void ZCloth::ClassInit() {
    Initialize(true);
}

// 0x002585ec: ZCloth::ClassCommand (108 bytes)
int32 ZCloth::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgChangeWindSpeed) {
        vcopy(m_WindSpeed, static_cast<const float *>(pData));
        return 0;
    }
    if (Msg == m_msgChangeElasticity) {
        m_fElasticity = 1.0f - ZMAX(ZMIN(*static_cast<const float *>(pData), 1.0f), 0.0f);
    }
    return 0;
}

// 0x00258658: ZCloth::Initialize (888 bytes)
void ZCloth::Initialize(bool PureStartup) {
    uint32 i;
    vzero(m_OldPosition);
    if (*m_pDataBlockPtr == 1) {
        for (i = 0; i < m_lNrParticles; i++) {
            m_pParticlesMass[i] = 1.0f;
            m_pParticlesInvMass[i] = 1.0f;
        }
        int lNrPointsFrozen = 0;
        for (i = 0; i < m_lNrParticles; i++) {
            V3 orgPoint;
            vcopy(orgPoint, &m_pParticles[i * 3]);
            GetRootPoint(orgPoint);
            for (uint32 j = 0; j < m_lnrBoxes; j++) {
                V3 lp;
                vcopy(lp, orgPoint);
                ZGEOM *box = m_pBoxes[j];
                box->GetLocalPoint(lp);
                vsub(lp, box->m_pBaseGeom->m_vCen);
                if (box->CheckPointInsideBound(lp)) {
                    lNrPointsFrozen++;
                    m_pParticlesMass[i] = 1e31f;
                    m_pParticlesInvMass[i] = 0.0f;
                }
            }
        }
        for (i = 0; i < m_lNrParticles; i++) {
            V3 lp;
            vrand(lp);
            vscalar(lp, 0.1f);
            vadd(&m_pParticles[i * 3], lp);
        }
        for (i = 0; i < m_lNrConstraints; i++) {
            ClothConstraint *pConstraint = &m_pConstraints[i];
            float fMass1 = m_pParticlesMass[pConstraint->ix1];
            float fMass2 = m_pParticlesMass[pConstraint->ix2];
            pConstraint->m_fWeightedInvMassSum = fMass2 / (fMass1 + fMass2);
        }
        if (lNrPointsFrozen) {
            *m_pDataBlockPtr = 2;
        }
    }
    m_pCurClothPositionPtr = 0;
    m_iOrgPrim = m_pBaseGeom->GetPrimHandle();
    if (PureStartup) {
        m_fElasticity = 1.0f - ZMAX(ZMIN(m_fElasticity, 1.0f), 0.0f);
        m_fDamping = ZMAX(ZMIN(m_fDamping, 1.0f), 0.0f);
        m_rHero = g_pGameData->GetPlayer(0)->GetRef();
        if (m_rHero) {
            m_pHero = ZGEOM::RefToPtr(m_rHero)->m_pBaseGeom->ParentGroup();
        }
    }
    m_pCollisionPlanes2 = m_lNrCollisionPlanesInAll ? new SColiPlane[m_lNrCollisionPlanesInAll] : 0;
    m_fSyncTimeStep = 0.0f;
}

// 0x002589d0: ZCloth::PrepareCloth (604 bytes)
void ZCloth::PrepareCloth(uint32 iClothNumber, float *gravityVect) {
    float *pPositions = m_ppPositions[iClothNumber].m_pPositions;
    uint32 i;
    for (i = 0; i < m_lNrParticles; i++) {
        vcopy(pPositions + i * 3, m_pParticles + i * 3);
        vcopy(pPositions + (i + m_lNrParticles) * 3, m_pParticles + i * 3);
    }
    uint32 a;
    uint32 j;
    for (a = 0; a < 20; a++) {
        const float fTimeStep = 1.0f / 60.0f;
        ApplyGravity(pPositions, gravityVect, 0, fTimeStep);
        ApplyWind(pPositions, fTimeStep);
        for (j = 0; j < m_iIterations; j++) {
            ClothConstraint *pCur3 = m_pConstraints;
            for (i = 0; i < m_lNrConstraints; i++) {
                HandleConstraint(pCur3, pPositions);
                pCur3++;
            }
            HandleTensions(pPositions);
            for (i = 0; i < m_lNrParticles; i++) {
                if (m_pParticlesInvMass[i] == 0.0f)
                    vcopy(pPositions + i * 3, m_pParticles + i * 3);
            }
        }
        CollidePlanes();
        uint32 k = 0;
        for (i = 0; i < m_lCopyListLen; i += 2) {
            uint32 s = m_pCopyList[k++];
            uint32 d = m_pCopyList[k++];
            vcopy(pPositions + d * 3, pPositions + s * 3);
        }
    }
}

// 0x00258c2c: ZCloth::GetAnchorBoxes (12 bytes)
void ZCloth::GetAnchorBoxes(REFTAB32 &reftab) {
    ZDebugBreak();
}

// 0x00258c38: ZCloth::SetAnchorBoxes (156 bytes)
void ZCloth::SetAnchorBoxes(const REFTAB32 &reftab) {
    m_lnrBoxes = reftab.Count();
    m_pBoxes = new ZGEOM *[m_lnrBoxes];
    for (uint32 i = 0; i < m_lnrBoxes; i++) {
        m_pBoxes[i] = ref_cast<ZGEOM>(reftab.GetRefNr(i));
    }
}

// 0x00258cd4: ZCloth::GetCollisionPlanes (12 bytes)
void ZCloth::GetCollisionPlanes(REFTAB32 &reftab) {
    ZDebugBreak();
}

// 0x00258ce0: ZCloth::SetCollisionPlanes (576 bytes)

void ZCloth::SetCollisionPlanes(const REFTAB32 &reftab) {
    REFTAB32 candidates;
    uint32 lNrCandidates = reftab.Count();
    for (uint32 i = 0; i < lNrCandidates; i++) {
        ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(reftab.GetRefNr(i));
        if (IsGeomType<ZGROUP>(pBaseGeom)) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
            for (ZBaseGeom *pChild = pGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
                ZGEOM *pChildGeom = pChild->m_pExtraGeom;
                if (IsGeomType<ZSTDOBJ>(pChildGeom))
                    candidates.Add(pChildGeom->GetRef());
            }
            continue;
        }
        if (IsGeomType<ZSTDOBJ>(pBaseGeom))
            candidates.Add(pBaseGeom->m_pExtraGeom->GetRef());
    }
    m_lNrCollisionPlanes = candidates.Count();
    m_lNrCollisionPlanesInAll = m_lNrCollisionPlanes;
    if (m_lNrCollisionPlanes != 0) {
        m_pCollisionPlanes = new ZBaseGeom *[m_lNrCollisionPlanes];
        for (uint32 i = 0; i < m_lNrCollisionPlanes; i++) {
            m_pCollisionPlanes[i] = ZBaseGeom::RefToPtr(candidates.GetRefNr(i));
        }
    } else {
        m_pCollisionPlanes = 0;
    }
}

// 0x00258f20: ZCloth::GetClothConstraints (12 bytes)
void ZCloth::GetClothConstraints(uint32 &cloth) {
    ZDebugBreak();
}

#if !defined(OPENBLOOD_TARGET_PS2)
static ClothPositionPtr *SharedClothPositions(SClothPositionFileRecord *pRecords, uint32 lCount, bool bProcess) {
    ClothPositionPtr *pTable;
    if (!bProcess) {
        memcpy(&pTable, pRecords, sizeof(pTable));
        return pTable;
    }
    uint8 *pPositions = reinterpret_cast<uint8 *>(pRecords + lCount);
    pTable = new ClothPositionPtr[lCount];
    for (uint32 i = 0; i < lCount; i++) {
        pTable[i].m_pPositions = reinterpret_cast<float *>(pPositions + pRecords[i].m_lPositionsOffset);
        pTable[i].m_Prim = pRecords[i].m_Prim;
        pTable[i].m_pOwner = 0;
        pTable[i].LastUsedTime = pRecords[i].LastUsedTime;
    }
    memcpy(pRecords, &pTable, sizeof(pTable));
    return pTable;
}
#endif

// 0x00258f2c: ZCloth::SetClothConstraints (576 bytes)
void ZCloth::SetClothConstraints(const uint32 &cloth) {
    if (!cloth)
        return;
    uint8 *data8 = static_cast<uint8 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(cloth)));
    m_pDataBlockPtr = data8;
    bool process = false;
    if (*data8 == 0) {
        *data8 = 1;
        process = true;
    }
    data8 += 4;
    m_pGroupActiveTime = reinterpret_cast<float *>(data8);
    const uint8 *pCounters = data8 + 4;
    m_lNrClothPrims = ReadBlockUint32(pCounters);
    m_lNrParticles = ReadBlockUint32(pCounters + 4);
    m_lNrConstraints = ReadBlockUint32(pCounters + 8);
    m_lCopyListLen = ReadBlockUint32(pCounters + 12);
    m_lNrTriangles = ReadBlockUint32(pCounters + 16);
    // Skip the group active time and the five counts.
    data8 += 0x18;
    m_pPrimIndex = reinterpret_cast<uint32 *>(data8);
    data8 += m_lNrClothPrims * 8;
    m_pParticles = reinterpret_cast<float *>(data8);
    data8 += m_lNrParticles * 12;
    m_pParticlesMass = reinterpret_cast<float *>(data8);
    data8 += m_lNrParticles * 4;
    m_pParticlesInvMass = reinterpret_cast<float *>(data8);
    data8 += m_lNrParticles * 4;
    m_pConstraints = reinterpret_cast<ClothConstraint *>(data8);
    data8 += m_lNrConstraints * 16;
    m_pCopyList = reinterpret_cast<uint16 *>(data8);
    data8 += m_lCopyListLen * 2;
    m_pTriangles = reinterpret_cast<uint16 *>(data8);
    data8 += m_lNrTriangles * 6;
    // The position table starts at the block offset rounded up by the low two
    // bits of its own address, exactly as the shipped build computes it.
    data8 += reinterpret_cast<uintptr>(data8) & 3;
#if defined(OPENBLOOD_TARGET_PS2)
    m_ppPositions = reinterpret_cast<ClothPositionPtr *>(data8);
    data8 += m_iMaxNrVisible * sizeof(ClothPositionPtr);
    endian_float *pPositions = reinterpret_cast<endian_float *>(data8);
    if (process) {
        for (uint32 i = 0; i < m_iMaxNrVisible; i++) {
            uint32 v = ReadBlockUint32(reinterpret_cast<const uint8 *>(&m_ppPositions[i]));
            m_ppPositions[i].m_pPositions = reinterpret_cast<endian_float *>(v + reinterpret_cast<uintptr>(pPositions));
        }
    }
#else
    m_ppPositions = SharedClothPositions(reinterpret_cast<SClothPositionFileRecord *>(data8), m_iMaxNrVisible, process);
#endif
    if (m_ppPositions && m_ppPositions->m_Prim)
        m_pBaseGeom->SetPrim(m_ppPositions->m_Prim);
}

// 0x0025916c: ZCloth::PostLoad (36 bytes)
bool ZCloth::PostLoad(ISerializerStream &stream) {
    const uint32 minimum = 1;
    if (m_iMaxNrVisible == 0)
        m_iMaxNrVisible = minimum;
    if (m_iIterations == 0)
        m_iIterations = minimum;
    return true;
}

// 0x00259190: ZCloth::HandleConstraint (280 bytes)
void ZCloth::HandleConstraint(ClothConstraint *pCur3, float *pPositions) {
    const uint32 i1 = pCur3->ix1 * 3;
    const uint32 i2 = pCur3->ix2 * 3;
    float *P1x = pPositions + i1;
    float *P2x = pPositions + i2;
    V3 delta;
    vsub(delta, P2x, P1x);
    float fDot = ZDot(delta, delta);
    float s = 1.0f - pCur3->m_fDoubleSquare / (fDot + pCur3->m_fSquare);
    s *= m_fElasticity;
    float t = s * pCur3->m_fWeightedInvMassSum;
    ZAddScaled(P1x, P1x, delta, t);
    t -= s;
    ZAddScaled(P2x, P2x, delta, t);
}

// 0x002592a8: ZCloth::ApplyWind (416 bytes)
void ZCloth::ApplyWind(float *pPositions, float fTimeStep) {
    if (m_iUseWind == NO)
        return;
    const float sync = fTimeStep * 50.0f;
    V3 windVect;
    switch (m_iUseWind) {
    case STATIC:
    case MOVEMENTBASED: {
        float factor = g_pSysInterface->FRand(0, 0);
        factor = 1.0f - factor * factor;
        vscalar(windVect, m_WindSpeed, factor * sync);
        break;
    }
    case PERLIN: {
        V3 v0;
        float noiseAngle;
        float angle[3];
        float fWindScale = 0.25f;
        vreset(v0);
        GetRootPoint(v0);
        vscalar(v0, 0.0001f);
        noiseAngle = PerlinNoise(v0);
        v0[0] += 1000.0f;
        v0[1] += 1000.0f;
        v0[2] += 1000.0f;
        zmath::vset(angle, 0.0f, noiseAngle * 12.566371f, 0.0f);
        vrot(windVect, angle);
        windVect[1] = m_WindSpeed[1];
        vscalar(windVect, fWindScale);
        break;
    }
    }
    GetLocalVect(windVect);
    SApplyWind tArgs;
    tArgs.pParticlesInvMass = m_pParticlesInvMass;
    tArgs.pPositions = pPositions;
    tArgs.pTriangles = m_pTriangles;
    Cloth_ApplyWind(&tArgs, m_lNrTriangles, windVect);
}

// 0x00259448: ZCloth::ApplyGravity (204 bytes)
void ZCloth::ApplyGravity(float *pPositions, float *gravityVect, float *movementVect, float fTimeStep) {
    V3 diff;
    V3 newGravityVect;
    const float fGravity = m_fGravity * fTimeStep * fTimeStep;
    vscalar(newGravityVect, gravityVect, fGravity);
    if (movementVect) {
        vsub(newGravityVect, movementVect);
    }
    const float coeff = 1.0f - m_fDamping;
    uint32 uOffs = m_lNrParticles * 3;
    Cloth_ApplyGravity(pPositions, m_pParticlesInvMass, newGravityVect, (uOffs << 16) | m_lNrParticles, coeff);
}

// 0x00259514: ZCloth::DrawUpdate (92 bytes)
void ZCloth::DrawUpdate() {
    if (m_pBaseGeom->m_lControl & BASEGEOM_OwnerDraw)
        return;
    M33 m0;
    V3 p0;
    GetRootTM(m0, p0);
    DrawIt(m0, p0);
}

// For non-negative floats the IEEE-754 bit pattern orders exactly like the
// value, and zmath's inline magnitude and sign tests compare those patterns
// directly instead of using the FPU compare instructions.
static inline int32 FloatBits(float fValue) {
    return *reinterpret_cast<const int32 *>(&fValue);
}

static inline int32 IsNegative(float fValue) {
    return FloatBits(fValue) < 0;
}

static inline int32 IsShorterThan(float fValue, float fLimit) {
    return FloatBits(fValue) < FloatBits(fLimit);
}

static inline bool IsWithinExtent(float fValue, float fLimit) {
    return FloatBits(fValue) - FloatBits(fLimit) < 0;
}

// 0x00259570: ZCloth::HandleObstacle (264 bytes)
void ZCloth::HandleObstacle(ZGEOM *pObstacle, float fRadius) {
    if (!pObstacle)
        return;
    M33 m0;
    V3 p0;
    pObstacle->GetRootTM(m0, p0);
    M33 m1;
    V3 p1;
    GetRootTM(m1, p1);
    const float fCutOffDist = m_pBaseGeom->m_fRadius + fRadius;
    vsub(p0, p0, p1);
    V3 v0;
    v0[1] = 0.0f;
    v0[0] = p0[0];
    v0[2] = p0[2];
    const float fVlen2 = vlen2(v0);
    if (IsShorterThan(fCutOffDist * fCutOffDist, fVlen2))
        return;
    vmtmul(p0, m1);
    mmtmul(m0, m1);
    CollideWithTris(m0, p0, fRadius);
}

static bool DistPointLineVar2(float *a, float *b1, float *b2, float &t, float &fMinDist, float &fDist, float *vDir);

// 0x00259678: DistPointLineVar2 (508 bytes)
static bool DistPointLineVar2(float *a, float *b1, float *b2, float &t, float &fMinDist, float &fDist, float *vDir) {
    V3 v0;
    V3 v1;
    float fLenSq;
    float fDistSq;
    float fMinSq;
    vsub(v0, a, b1);
    vsub(v1, b2, b1);
    fLenSq = ZDot(v1, v1);
    t = ZDot(v0, v1);
    if (IsNegative(t)) {
        t = 0.0f;
        vsub(vDir, a, b1);
    } else if (IsShorterThan(fLenSq, t)) {
        t = 1.0f;
        vsub(vDir, a, b2);
    } else {
        t = t / fLenSq;
        V3 p2;
        vaddscalar(p2, b1, v1, t);
        vsub(vDir, a, p2);
    }
    fDistSq = vlen2(vDir);
    fMinSq = fMinDist * fMinDist;
    if (IsShorterThan(fMinSq, fDistSq))
        return false;
    fDist = ZSqrt(fDistSq);
    if (IsShorterThan(0.000001f, fDist)) {
        vscalar(vDir, 1.0f / fDist);
    } else {
        RandomUnitVector(vDir);
    }
    return true;
}

// 0x00259874: ZCloth::CollideWithTris (368 bytes)
void ZCloth::CollideWithTris(float *mMat, float *vPos, float fRadius) {
    V3 dir;
    vscalar(dir, &mMat[3], 190.0f);
    V3 avCylVerts[2];
    v3copy(avCylVerts[1], vPos);
    vaddscalar(avCylVerts[1], &mMat[3], fRadius + 5.0f);
    vadd(avCylVerts[0], vPos, dir);
    vaddscalar(avCylVerts[0], &mMat[3], -fRadius);
    float *pPositions = m_pCurClothPositionPtr->m_pPositions;
    V3 vDir;
    float t;
    float fMinDist;
    float fDist;
    for (uint32 i = 0; i < m_lNrParticles; i++) {
        fMinDist = fRadius;
        if (DistPointLineVar2(pPositions + i * 3, avCylVerts[0], avCylVerts[1], t, fMinDist, fDist, vDir))
            vaddscalar(pPositions + i * 3, vDir, fRadius - fDist);
    }
}

enum {
    NOISE_LATTICE_SIZE = 256,
    NOISE_LATTICE_MASK = NOISE_LATTICE_SIZE - 1,
    NOISE_WRAP_ENTRIES = NOISE_LATTICE_SIZE + 2,
    NOISE_TABLE_ENTRIES = NOISE_LATTICE_SIZE + NOISE_WRAP_ENTRIES,
    NOISE_GRADIENT_COMPONENTS = sizeof(V3) / sizeof(float)
};

static const float NOISE_COORDINATE_BIAS = 4096.0f;

// 0x002599e4: generateLookupTables (388 bytes)
void generateLookupTables() {
    uint32 gradientIndex;
    uint32 component;
    uint32 shuffleIndex;
    permutationTable = new uint32[NOISE_TABLE_ENTRIES];
    gradientTable3d = new float[NOISE_TABLE_ENTRIES * NOISE_GRADIENT_COMPONENTS];
    for (gradientIndex = 0; gradientIndex < NOISE_LATTICE_SIZE; gradientIndex++) {
        permutationTable[gradientIndex] = gradientIndex;
        for (component = 0; component < NOISE_GRADIENT_COMPONENTS; component++)
            gradientTable3d[gradientIndex * NOISE_GRADIENT_COMPONENTS + component] = g_pSysInterface->FRand(0, 0);
        vnorm(&gradientTable3d[gradientIndex * NOISE_GRADIENT_COMPONENTS]);
    }
    for (shuffleIndex = 0; shuffleIndex < NOISE_LATTICE_SIZE; shuffleIndex++) {
        const uint32 swapWith = rand() & NOISE_LATTICE_MASK;
        const uint32 previousIndex = permutationTable[shuffleIndex];
        permutationTable[shuffleIndex] = permutationTable[swapWith];
        permutationTable[swapWith] = previousIndex;
    }
    for (gradientIndex = 0; gradientIndex < NOISE_WRAP_ENTRIES; gradientIndex++) {
        permutationTable[gradientIndex + NOISE_LATTICE_SIZE] = permutationTable[gradientIndex];
        for (component = 0; component < NOISE_GRADIENT_COMPONENTS; component++)
            gradientTable3d[(gradientIndex + NOISE_LATTICE_SIZE) * NOISE_GRADIENT_COMPONENTS + component] = gradientTable3d[gradientIndex * NOISE_GRADIENT_COMPONENTS + component];
    }
    initialized = true;
}

// 0x00259b68: noise3d (788 bytes)
float noise3d(float *pos) {
    if (!initialized) {
        generateLookupTables();
    }
    float t = pos[0] + NOISE_COORDINATE_BIAS;
    int gridPointL = static_cast<int>(t) & NOISE_LATTICE_MASK;
    int gridPointR = (gridPointL + 1) & NOISE_LATTICE_MASK;
    float distFromL = t - static_cast<int>(t);
    float distFromR = distFromL - 1.0f;
    t = pos[1] + NOISE_COORDINATE_BIAS;
    int gridPointD = static_cast<int>(t) & NOISE_LATTICE_MASK;
    int gridPointU = (gridPointD + 1) & NOISE_LATTICE_MASK;
    float distFromD = t - static_cast<int>(t);
    float distFromU = distFromD - 1.0f;
    t = pos[2] + NOISE_COORDINATE_BIAS;
    int gridPointB = static_cast<int>(t) & NOISE_LATTICE_MASK;
    int gridPointF = (gridPointB + 1) & NOISE_LATTICE_MASK;
    float distFromB = t - static_cast<int>(t);
    float distFromF = distFromB - 1.0f;
    int i = permutationTable[gridPointL];
    int j = permutationTable[gridPointR];
    int indexLD = permutationTable[i + gridPointD];
    int indexRD = permutationTable[j + gridPointD];
    int indexLU = permutationTable[i + gridPointU];
    int indexRU = permutationTable[j + gridPointU];
    float sX = distFromL * distFromL * (3.0f - 2.0f * distFromL);
    float sY = distFromD * distFromD * (3.0f - 2.0f * distFromD);
    float sZ = distFromB * distFromB * (3.0f - 2.0f * distFromB);
    const float *pGradient;
    float fLeftDot;
    float fRightDot;
    float fLowerRow;
    float fUpperRow;
    float fBackSlice;
    float fFrontSlice;
    pGradient = &gradientTable3d[(indexLD + gridPointB) * NOISE_GRADIENT_COMPONENTS];
    fLeftDot = distFromL * pGradient[0] + distFromD * pGradient[1] + distFromB * pGradient[2];
    pGradient = &gradientTable3d[(indexRD + gridPointB) * NOISE_GRADIENT_COMPONENTS];
    fRightDot = distFromR * pGradient[0] + distFromD * pGradient[1] + distFromB * pGradient[2];
    fLowerRow = fLeftDot + sX * (fRightDot - fLeftDot);
    pGradient = &gradientTable3d[(indexLU + gridPointB) * NOISE_GRADIENT_COMPONENTS];
    fLeftDot = distFromL * pGradient[0] + distFromU * pGradient[1] + distFromB * pGradient[2];
    pGradient = &gradientTable3d[(indexRU + gridPointB) * NOISE_GRADIENT_COMPONENTS];
    fRightDot = distFromR * pGradient[0] + distFromU * pGradient[1] + distFromB * pGradient[2];
    fUpperRow = fLeftDot + sX * (fRightDot - fLeftDot);
    fBackSlice = fLowerRow + sY * (fUpperRow - fLowerRow);
    pGradient = &gradientTable3d[(indexLD + gridPointF) * NOISE_GRADIENT_COMPONENTS];
    fLeftDot = distFromL * pGradient[0] + distFromD * pGradient[1] + distFromF * pGradient[2];
    pGradient = &gradientTable3d[(indexRD + gridPointF) * NOISE_GRADIENT_COMPONENTS];
    fRightDot = distFromR * pGradient[0] + distFromD * pGradient[1] + distFromF * pGradient[2];
    fLowerRow = fLeftDot + sX * (fRightDot - fLeftDot);
    pGradient = &gradientTable3d[(indexLU + gridPointF) * NOISE_GRADIENT_COMPONENTS];
    fLeftDot = distFromL * pGradient[0] + distFromU * pGradient[1] + distFromF * pGradient[2];
    pGradient = &gradientTable3d[(indexRU + gridPointF) * NOISE_GRADIENT_COMPONENTS];
    fRightDot = distFromR * pGradient[0] + distFromU * pGradient[1] + distFromF * pGradient[2];
    fUpperRow = fLeftDot + sX * (fRightDot - fLeftDot);
    fFrontSlice = fLowerRow + sY * (fUpperRow - fLowerRow);
    return fBackSlice + sZ * (fFrontSlice - fBackSlice);
}

// 0x00259e7c: ZCloth::PerlinNoise (92 bytes)
float ZCloth::PerlinNoise(float *point) {
    g_pSysInterface->FrameTime * 0.1f;
    return ZAbs(noise3d(point));
}

#if !defined(OPENBLOOD_TARGET_PS2)
static float PlaneAxisDistance(const float *pAxis, const float *vOffset) {
    return vdot(pAxis, vOffset);
}

static void PlaneOffset(float *vOffset, const SColiPlane *pPlane, const float *pPosition) {
    vsub(vOffset, pPosition, pPlane->pos);
}

static bool PlaneContainsParticle(const SColiPlane *pPlane, const float *pPosition, float &fDist) {
    V3 vOffset;
    PlaneOffset(vOffset, pPlane, pPosition);
    fDist = PlaneAxisDistance(&pPlane->mat[3], vOffset);
    if (!IsNegative(fDist))
        return false;
    if (!IsWithinExtent(ZAbs(PlaneAxisDistance(&pPlane->mat[6], vOffset)), pPlane->size[0]))
        return false;
    return IsWithinExtent(ZAbs(PlaneAxisDistance(&pPlane->mat[0], vOffset)), pPlane->size[2]);
}

static void ProjectParticleOntoPlane(const SColiPlane *pPlane, float *pPosition, float *pOldPosition) {
    const float *pNormal = &pPlane->mat[3];
    V3 vOffset;
    V3 vProjected;
    V3 vOld;
    PlaneOffset(vOffset, pPlane, pPosition);
    float fDepth = 0.0f - vOffset[0] * pNormal[0] - vOffset[1] * pNormal[1] - vOffset[2] * pNormal[2];
    for (int i = 0; i < 3; i++) {
        vProjected[i] = pPosition[i] + pNormal[i] * fDepth;
        vOld[i] = pOldPosition[i] - vProjected[i];
    }
    for (int i = 0; i < 3; i++) {
        pPosition[i] = vProjected[i];
        pOldPosition[i] = vProjected[i] + vOld[i] * 0.5f;
    }
}

static void SolveConstraint(const ClothConstraint *pConstraint, float *pPositions, float fElasticity) {
    float *a = &pPositions[pConstraint->ix1 * 3];
    float *b = &pPositions[pConstraint->ix2 * 3];
    V3 vDelta;
    vsub(vDelta, b, a);
    float fRatio = pConstraint->m_fDoubleSquare
        / (vdot(vDelta, vDelta) + pConstraint->m_fSquare);
    float fWeightA = pConstraint->m_fWeightedInvMassSum * fElasticity;
    float fWeightB = 0.0f - fElasticity + pConstraint->m_fWeightedInvMassSum * fElasticity;
    fWeightA = fWeightA - fWeightA * fRatio;
    fWeightB = fWeightB - fWeightB * fRatio;
    for (int i = 0; i < 3; i++) {
        a[i] = a[i] + vDelta[i] * fWeightA;
    }
    for (int i = 0; i < 3; i++) {
        b[i] = b[i] + vDelta[i] * fWeightB;
    }
}
#endif

// 0x00259ed8: ZCloth::CollidePlanes (892 bytes)
void ZCloth::CollidePlanes() {
    uint32 lPlane = 0;
    for (uint32 i = 0; i < m_lNrCollisionPlanes; i++) {
        m_pCollisionPlanes[i]->GetRootTM(m_pCollisionPlanes2[lPlane].mat, m_pCollisionPlanes2[lPlane].pos);
        GetLocalMatPos(m_pCollisionPlanes2[lPlane].mat, m_pCollisionPlanes2[lPlane].pos);
        v3copy(m_pCollisionPlanes2[lPlane].size, m_pCollisionPlanes[i]->m_vSize);
        lPlane++;
    }
    float *pPositions = m_pCurClothPositionPtr->m_pPositions;
    uint32 uOffs = m_lNrParticles * 3;
    float *pPositions2 = &pPositions[uOffs];
    for (uint32 j = 0; j < m_lNrParticles; j++, pPositions += 3, pPositions2 += 3) {
        int min_i = -1;
        ZPrefetch(pPositions + 3);
        if (m_pParticlesInvMass[j] == 0.0f)
            continue;
        float fMinDist = -500.0f;
        for (uint32 k = 0; k < m_lNrCollisionPlanesInAll; k++) {
            float dist;
            bool bRes;
#if defined(OPENBLOOD_TARGET_PS2)
            __asm__(
                ".set noreorder\n\t"
                "lwc1 $f29, 0x0(%[pPos])\n\t"
                "lwc1 $f26, 0x0(%[pPositions])\n\t"
                "lwc1 $f30, 0x4(%[pPos])\n\t"
                "lwc1 $f27, 0x4(%[pPositions])\n\t"
                "lwc1 $f31, 0x8(%[pPos])\n\t"
                "lwc1 $f28, 0x8(%[pPositions])\n\t"
                "daddu %[bRes], $0, $0\n\t"
                "lwc1 $f23, 0x18(%[pMat])\n\t"
                "lwc1 $f24, 0x1C(%[pMat])\n\t"
                "lwc1 $f25, 0x20(%[pMat])\n\t"
                "sub.s $f29, $f26, $f29\n\t"
                "sub.s $f30, $f27, $f30\n\t"
                "sub.s $f31, $f28, $f31\n\t"
                "lwc1 $f26, 0xC(%[pMat])\n\t"
                "lwc1 $f27, 0x10(%[pMat])\n\t"
                "lwc1 $f28, 0x14(%[pMat])\n\t"
                "mula.s $f23, $f29\n\t"
                "madda.s $f24, $f30\n\t"
                "lw $8, 0x0(%[pSize])\n\t"
                "madd.s $f21, $f25, $f31\n\t"
                "lw $9, 0x8(%[pSize])\n\t"
                "mula.s $f26, $f29\n\t"
                "madda.s $f27, $f30\n\t"
                "madd.s $f22, $f28, $f31\n\t"
                "abs.s $f21, $f21\n\t"
                "lwc1 $f23, 0x0(%[pMat])\n\t"
                "lwc1 $f24, 0x4(%[pMat])\n\t"
                "mfc1 $11, $f22\n\t"
                "mfc1 $10, $f21\n\t"
                "bgez $11, 1f\n\t"
                "lwc1 $f25, 0x8(%[pMat])\n\t"
                "sub $10, $10, $8\n\t"
                "mula.s $f23, $f29\n\t"
                "bgez $10, 1f\n\t"
                "madda.s $f24, $f30\n\t"
                "madd.s $f21, $f25, $f31\n\t"
                "abs.s $f21, $f21\n\t"
                "mfc1 $10, $f21\n\t"
                "sub $10, $10, $9\n\t"
                "bgez $10, 1f\n\t"
                "mov.s %[dist], $f22\n\t"
                "addiu %[bRes], $0, 0x1\n\t"
                "1:\n\t"
                ".set reorder"
                : [bRes] "=&r"(bRes), [dist] "=&f"(dist)
                : [pMat] "r"(m_pCollisionPlanes2[k].mat), [pPos] "r"(m_pCollisionPlanes2[k].pos),
                [pSize] "r"(m_pCollisionPlanes2[k].size), [pPositions] "r"(pPositions)
                : "$8", "$9", "$10", "$11",
                "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
#else
            bRes = PlaneContainsParticle(&m_pCollisionPlanes2[k], pPositions, dist);
#endif
            if (bRes && IsShorterThan(dist, fMinDist)) {
                fMinDist = dist;
                min_i = k;
            }
        }
        if (min_i == -1)
            continue;
#if defined(OPENBLOOD_TARGET_PS2)
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "lwc1 $f29, 0x0(%[pPos])\n\t"
            "lwc1 $f26, 0x0(%[pPositions])\n\t"
            "lwc1 $f30, 0x4(%[pPos])\n\t"
            "lwc1 $f27, 0x4(%[pPositions])\n\t"
            "lwc1 $f31, 0x8(%[pPos])\n\t"
            "lwc1 $f28, 0x8(%[pPositions])\n\t"
            "lwc1 $f23, 0xC(%[pMat])\n\t"
            "lwc1 $f24, 0x10(%[pMat])\n\t"
            "lwc1 $f25, 0x14(%[pMat])\n\t"
            "sub.s $f29, $f26, $f29\n\t"
            "sub.s $f30, $f27, $f30\n\t"
            "sub.s $f31, $f28, $f31\n\t"
            "suba.s $f26, $f26\n\t"
            "msuba.s $f29, $f23\n\t"
            "msuba.s $f30, $f24\n\t"
            "msub.s $f31, $f31, $f25\n\t"
            "mtc1 $0, $f19\n\t"
            "lwc1 $f20, 0x0(%[pPositions2])\n\t"
            "lwc1 $f21, 0x4(%[pPositions2])\n\t"
            "lwc1 $f22, 0x8(%[pPositions2])\n\t"
            "adda.s $f26, $f19\n\t"
            "madd.s $f26, $f23, $f31\n\t"
            "adda.s $f27, $f19\n\t"
            "madd.s $f27, $f24, $f31\n\t"
            "adda.s $f28, $f19\n\t"
            "madd.s $f28, $f25, $f31\n\t"
            "sub.s $f29, $f20, $f26\n\t"
            "sub.s $f30, $f21, $f27\n\t"
            "lui $8, 0x3F00\n\t"
            "mtc1 $8, $f20\n\t"
            "sub.s $f31, $f22, $f28\n\t"
            "swc1 $f26, 0x0(%[pPositions])\n\t"
            "swc1 $f27, 0x4(%[pPositions])\n\t"
            "swc1 $f28, 0x8(%[pPositions])\n\t"
            "adda.s $f26, $f19\n\t"
            "madd.s $f26, $f29, $f20\n\t"
            "adda.s $f27, $f19\n\t"
            "madd.s $f27, $f30, $f20\n\t"
            "adda.s $f28, $f19\n\t"
            "madd.s $f28, $f31, $f20\n\t"
            "swc1 $f26, 0x0(%[pPositions2])\n\t"
            "swc1 $f27, 0x4(%[pPositions2])\n\t"
            "swc1 $f28, 0x8(%[pPositions2])\n\t"
            ".set reorder"
            :
            : [pMat] "r"(m_pCollisionPlanes2[min_i].mat), [pPos] "r"(m_pCollisionPlanes2[min_i].pos),
            [pPositions] "r"(pPositions), [pPositions2] "r"(pPositions2)
            : "$8", "$f19", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29",
            "$f30", "$f31");
#else
        ProjectParticleOntoPlane(&m_pCollisionPlanes2[min_i], pPositions, pPositions2);
#endif
    }
}

// 0x0025a254: ZCloth::DrawIt (3136 bytes)
OBM_FN void ZCloth::DrawIt(const float *m0, const float *p0) {
    if (!m_lNrParticles)
        return;
    if (g_pSysInterface->DeltaFrameTime <= 0.0f)
        return;
    bool simulate = true;
    if (m_pCurClothPositionPtr) {
        if (ZAbs(static_cast<float>(g_pSysInterface->FrameTime - m_pCurClothPositionPtr->LastUsedTime)) < 0.000001f)
            simulate = false;
    }
    if (simulate) {
        m_fSyncTimeStep += g_pSysInterface->DeltaFrameTime;
        if (m_fSyncTimeStep > 0.12499999f)
            m_fSyncTimeStep = 0.12499999f;
        while (m_fSyncTimeStep >= 1.0f / 40.0f) {
            m_fSyncTimeStep -= 1.0f / 40.0f;
            V3 gravityVect = { 0.0f, -1.0f, 0.0f };
            uint32 i;
            uint32 j;
            vmtmul(gravityVect, m0);
            if (g_pSysInterface->WindowFirst->GetInCutSequence()) {
                ZPlayer *pHero = static_cast<ZPlayer *>(ZGEOM::RefToPtr(m_rHero));
                if (pHero && (pHero->m_CurrentStatus & PLAYER_STATUS_Dead)) {
                    zmath::vset(gravityVect, 0.0f, -1.0f, 0.0f);
                    GetLocalVect(gravityVect);
                }
            }
            if (!m_pCurClothPositionPtr) {
                if (g_pSysInterface->PreFrameTime >= m_pGroupActiveTime[0]) {
                    for (uint32 i = 0; i < m_iMaxNrVisible; i++) {
                        if (m_ppPositions[i].m_pOwner && g_pSysInterface->PreFrameTime > m_ppPositions[i].LastUsedTime) {
                            m_ppPositions[i].m_pOwner->m_pCurClothPositionPtr = 0;
                            m_ppPositions[i].m_pOwner = 0;
                            BaseGeom()->SetPrim(m_iOrgPrim);
                        }
                    }
                    m_pGroupActiveTime[0] = g_pSysInterface->FrameTime;
                }
                for (uint32 i = 0; i < m_iMaxNrVisible; i++) {
                    if (!m_ppPositions[i].m_pOwner) {
                        m_pCurClothPositionPtr = &m_ppPositions[i];
                        m_ppPositions[i].m_pOwner = this;
                        m_ppPositions[i].LastUsedTime = g_pSysInterface->FrameTime;
                        PrepareCloth(i, gravityVect);
                        BaseGeom()->m_lControl = (BaseGeom()->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
                        BaseGeom()->SetPrim(m_pCurClothPositionPtr->m_Prim);
                        return;
                    }
                }
            }
            if (!m_pCurClothPositionPtr)
                return;
            M33 tm0;
            V3 tp0;
            V3 sz;
            V3 movement;
            float l2;
            endian_float *pPositions;
            m_pCurClothPositionPtr->LastUsedTime = g_pSysInterface->FrameTime;
            mreset(tm0);
            vcopy(tp0, m_pBaseGeom->Cen());
            vmmul(tp0, m0);
            vadd(tp0, p0);
            sz[2] = sz[1] = sz[0] = m_pBaseGeom->Radius();
            if (m_OldPosition[0] == 0.0f && m_OldPosition[1] == 0.0f && m_OldPosition[2] == 0.0f)
                vcopy(m_OldPosition, tp0);
            vsub(movement, tp0, m_OldPosition);
            vcopy(m_OldPosition, tp0);
            vmtmul(movement, m0);
            l2 = vlen2(movement);
            if (l2 > 10000.0f) {
                if (!IsGeomType<ZTie>(this)) {
                    endian_float *pPositions = m_pCurClothPositionPtr->m_pPositions;
                    for (i = 0; i < m_lNrParticles; i++) {
                        vcopy(pPositions + i * 3, m_pParticles + i * 3);
                        vcopy(pPositions + (i + m_lNrParticles) * 3, m_pParticles + i * 3);
                    }
                }
                vreset(movement);
            } else if (l2 > 225.0f) {
                vscalar(movement, 1.0f / ZSqrt(l2));
            } else {
                vscalar(movement, 1.0f / 15.0f);
            }
            if (m_iUseWind == MOVEMENTBASED)
                vscalar(m_WindSpeed, movement, 0.125f);
            pPositions = m_pCurClothPositionPtr->m_pPositions;
            if (m_iUseWind != MOVEMENTBASED)
                ApplyGravity(pPositions, gravityVect, movement, 0.025f);
            else
                ApplyGravity(pPositions, gravityVect, 0, 0.025f);
            ApplyWind(pPositions, 0.025f);
            ZBaseGeom *list[4];
            uint32 lNrDynamicGeoms = 0;
            if (m_iActorCollision == ALL)
                lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
                    list, list + 4, GT_StdObjs, tm0, tp0, sz, COLIMASK_Background, false, true, true);
            for (j = 0; j < m_iIterations; j++) {
                ClothConstraint *pCur3 = m_pConstraints;
                endian_float *myPos;
                endian_float *myPars;
                int32 *zeroTest;
                for (i = 0; i < m_lNrConstraints; i++, pCur3++) {
#if defined(OPENBLOOD_TARGET_PS2)
                    __asm__ __volatile__(
                        ".set noreorder\n\t"
                        "sll $8, %[ix1], 1\n\t"
                        "sll $9, %[ix2], 1\n\t"
                        "add $8, $8, %[ix1]\n\t"
                        "add $9, $9, %[ix2]\n\t"
                        "sll $8, $8, 2\n\t"
                        "sll $9, $9, 2\n\t"
                        "add $8, $8, %[pPositions]\n\t"
                        "add $9, $9, %[pPositions]\n\t"
                        "lwc1 $f26, 0x0($8)\n\t"
                        "lwc1 $f29, 0x0($9)\n\t"
                        "lwc1 $f27, 0x4($8)\n\t"
                        "lwc1 $f30, 0x4($9)\n\t"
                        "lwc1 $f28, 0x8($8)\n\t"
                        "lwc1 $f31, 0x8($9)\n\t"
                        "sub.s $f23, $f29, $f26\n\t"
                        "sub.s $f24, $f30, $f27\n\t"
                        "lui $10, 0x3F80\n\t"
                        "sub.s $f25, $f31, $f28\n\t"
                        "mtc1 $10, $f22\n\t"
                        "mula.s $f23, $f23\n\t"
                        "madda.s $f24, $f24\n\t"
                        "madda.s $f25, $f25\n\t"
                        "madd.s $f21, %[fSquare], $f22\n\t"
                        "div.s $f21, %[fDoubleSquare], $f21\n\t"
                        "mtc1 $0, $f22\n\t"
                        "mul.s $f19, %[fWeightedInvMassSum], %[fElasticity]\n\t"
                        "suba.s $f22, %[fElasticity]\n\t"
                        "madd.s $f20, %[fWeightedInvMassSum], %[fElasticity]\n\t"
                        "adda.s $f19, $f22\n\t"
                        "msub.s $f19, $f19, $f21\n\t"
                        "adda.s $f20, $f22\n\t"
                        "msub.s $f20, $f20, $f21\n\t"
                        "adda.s $f26, $f22\n\t"
                        "madd.s $f26, $f23, $f19\n\t"
                        "adda.s $f27, $f22\n\t"
                        "madd.s $f27, $f24, $f19\n\t"
                        "adda.s $f28, $f22\n\t"
                        "madd.s $f28, $f25, $f19\n\t"
                        "adda.s $f29, $f22\n\t"
                        "madd.s $f29, $f23, $f20\n\t"
                        "adda.s $f30, $f22\n\t"
                        "madd.s $f30, $f24, $f20\n\t"
                        "adda.s $f31, $f22\n\t"
                        "madd.s $f31, $f25, $f20\n\t"
                        "swc1 $f26, 0x0($8)\n\t"
                        "swc1 $f27, 0x4($8)\n\t"
                        "swc1 $f28, 0x8($8)\n\t"
                        "swc1 $f29, 0x0($9)\n\t"
                        "swc1 $f30, 0x4($9)\n\t"
                        "swc1 $f31, 0x8($9)\n\t"
                        ".set reorder"
                        :
                        : [ix1] "r"(pCur3->ix1), [ix2] "r"(pCur3->ix2), [fDoubleSquare] "f"(pCur3->m_fDoubleSquare), [fSquare] "f"(pCur3->m_fSquare), [fWeightedInvMassSum] "f"(pCur3->m_fWeightedInvMassSum), [pPositions] "r"(pPositions), [fElasticity] "f"(m_fElasticity)
                        : "$8", "$9", "$10", "$f19", "$f20", "$f21", "$f22",
                        "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
#else
                    SolveConstraint(pCur3, pPositions, m_fElasticity);
#endif
                }
                HandleTensions(pPositions);
                myPos = pPositions;
                myPars = m_pParticles;
                zeroTest = reinterpret_cast<int32 *>(m_pParticlesInvMass);
                for (i = 0; i < m_lNrParticles; i++) {
                    if (*zeroTest == 0) {
                        myPos[0] = myPars[0];
                        myPos[1] = myPars[1];
                        myPos[2] = myPars[2];
                    }
                    zeroTest++;
                    myPos += 3;
                    myPars += 3;
                }
                if (m_iUseWind != NO) {
                    switch (m_iActorCollision) {
                    case NONE:
                        break;
                    case HERO:
                        HandleObstacle(m_pHero, 30.0f);
                        break;
                    case ALL:
                        for (i = 0; i < lNrDynamicGeoms; i++) {
                            if (IsGeomType<ZSTDOBJ>(list[i]))
                                HandleObstacle(list[i]->GetGeom(), 35.0f);
                        }
                        break;
                    }
                }
            }
            if (m_iUseWind == NO) {
                switch (m_iActorCollision) {
                case NONE:
                    break;
                case HERO:
                    HandleObstacle(m_pHero, 30.0f);
                    break;
                case ALL:
                    for (i = 0; i < lNrDynamicGeoms; i++) {
                        if (IsGeomType<ZSTDOBJ>(list[i]))
                            HandleObstacle(list[i]->GetGeom(), 35.0f);
                    }
                    break;
                }
            }
            CollidePlanes();
            for (uint32 k = 0; k < m_lCopyListLen;) {
                uint32 s = m_pCopyList[k++] * 3;
                uint32 d = m_pCopyList[k++] * 3;
                vcopy(pPositions + d, pPositions + s);
            }
        }
    }
    if (!m_pCurClothPositionPtr)
        return;
    endian_float *pPositions = m_pCurClothPositionPtr->m_pPositions;
    Cloth_UpdatePrims(pPositions, m_pTriangles, m_lNrTriangles,
        m_lNrParticles, m_pCopyList, m_lCopyListLen);
    uint32 lCurPrim = m_pCurClothPositionPtr->m_Prim;
#if defined(OPENBLOOD_TARGET_PS2)
    for (uint32 i = 0, lNormals = SPR_CLOTH_NORMALS; i < m_lNrClothPrims; i++) {
#else
    const unsigned char *lNormals = SPR_CLOTH_NORMALS;
    for (uint32 i = 0; i < m_lNrClothPrims; i++) {
#endif
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(
            lCurPrim, PRIMDATA_VERTICES, &m_pCurClothPositionPtr->m_pPositions[m_pPrimIndex[i * 2]],
            m_pPrimIndex[i * 2 + 1]);
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(
            lCurPrim, PRIMDATA_NORMALS, reinterpret_cast<const void *>(lNormals + m_pPrimIndex[i * 2] * 4),
            m_pPrimIndex[i * 2 + 1]);
        lCurPrim = g_pRenderDll->m_pPrimControl->GetSubPrim(lCurPrim, 1);
    }
    BaseGeom()->m_lControl = (BaseGeom()->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
}

// 0x0025ae94: ZCloth::CorrectOwnerDrawMatrix (184 bytes)
void ZCloth::CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId) {
    M33 m1;
    mcpy(m1, m0);
    vcopy(&m0[6], &m1[3]);
    vcopy(&m0[3], &m1[0]);
    vcopy(&m0[0], &m1[6]);
    vneg(m0);
    vneg(&m0[6]);
    DrawIt(m0, p0);
}

// 0x0025af4c: ZCloth::DrawBufferViewUpdate (8 bytes)
bool ZCloth::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId) {
    return true;
}

// 0x0025af54: ZCloth::DrawBufferViewUpdate (8 bytes)
bool ZCloth::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    return true;
}

// 0x0025af5c: ZTie::ZTie (56 bytes)
ZTie::ZTie(const char *pName, ZBaseGeom *pBaseGeom)
    : ZCloth(pName, pBaseGeom) {
    m_bHidden = false;
    m_bHiddenInMirror = false;
}

// 0x0025af94: ZTie::~ZTie (36 bytes)
ZTie::~ZTie() {}

// 0x0025afec: ZTie::HideTie (108 bytes)
void ZTie::HideTie(bool bHide) {
    if (m_bHidden != bHide) {
        g_pSysInterface->WindowFirst->GetDrawBase()->RemoveBaseGeom(m_pBaseGeom, true);
    }
    m_bHidden = bHide;
}

// 0x0025b058: ZTie::HideTieInMirror (108 bytes)
void ZTie::HideTieInMirror(bool bHide) {
    if (m_bHiddenInMirror != bHide) {
        g_pSysInterface->WindowFirst->GetDrawBase()->RemoveBaseGeom(m_pBaseGeom, true);
    }
    m_bHiddenInMirror = bHide;
}

// 0x0025b0c4: __static_initialization_and_destruction_0 (768 bytes)

// 0x0025b3c4: global constructors keyed to LinkZCloth (28 bytes)

// 0x0025b3e0: global destructors keyed to LinkZCloth (28 bytes)

// 0x00452274: ZCloth::GetProperties (12 bytes)
const ZPropertyInfo &ZCloth::GetProperties() const {
    return Info;
}

// 0x00452280: ZCloth::GetObjectId (12 bytes)
TypeID ZCloth::GetObjectId() const {
    return m_Id;
}

// 0x0045228c: ZCloth::GetObjectIdAndMask (28 bytes)
void ZCloth::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004522a8: ZCloth::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCloth::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004522b4: ZCloth::WantDrawBufferControl (8 bytes)
bool ZCloth::WantDrawBufferControl() { return true; }

// 0x004522bc: ZCloth::HandleTensions (8 bytes)
void ZCloth::HandleTensions(float *pPositions) {}

// 0x004522c4: ZTie::GetProperties (12 bytes)
const ZPropertyInfo &ZTie::GetProperties() const {
    return Info;
}

// 0x004522d0: ZTie::GetObjectId (12 bytes)
TypeID ZTie::GetObjectId() const {
    return m_Id;
}

// 0x004522dc: ZTie::GetObjectIdAndMask (28 bytes)
void ZTie::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004522f8: ZTie::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZTie::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00452304: ZTie::WantViewPrimHideUnhideRequest (8 bytes)
bool ZTie::WantViewPrimHideUnhideRequest() const {
    return true;
}

// 0x0045230c: ZTie::WantViewPrimHide (8 bytes)
bool ZTie::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    return m_bHidden;
}

// 0x00452314: ZTie::WantViewPrimHideMirrors (8 bytes)
bool ZTie::WantViewPrimHideMirrors(uint8 lLODControl) const {
    return m_bHiddenInMirror;
}

// 0x0045231c: ZGeomValidator<ZCloth>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCloth>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00452330: ZGeomValidator<ZTie>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZTie>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZCloth>::Create(ZGEOMCLASSINFO &);

template ZGEOM *ZFactoryProducer<ZTie>::Create(ZGEOMCLASSINFO &);

template ZCloth *znew_placement<ZCloth, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZTie *znew_placement<ZTie, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


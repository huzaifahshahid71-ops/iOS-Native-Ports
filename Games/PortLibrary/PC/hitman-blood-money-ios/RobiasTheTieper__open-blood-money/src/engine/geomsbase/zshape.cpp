#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zshape.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/minmaxoperator.h"

TypeID ZSHAPE::m_Id = 0;
TypeID ZSHAPE::m_Mask = 0;
ZFactoryProducer<ZSHAPE> ZSHAPE_Producer(0x4000022,
    ZGEOMCLASSINFO("ZSHAPE", sizeof(ZSHAPE), 0, 0x4000022, 0, "ZGEOM",
        ZGeomValidator<ZSHAPE>::SetTypeIDAndMask, &ZSHAPE::m_Id, &ZSHAPE::m_Mask));
ZGEOMCLASSINFO &ZSHAPE::m_OldClassInfo = ZSHAPE_Producer.m_Data;

// 0x00193028: ZSHAPE::PostLoad (32 bytes)
bool ZSHAPE::PostLoad(ISerializerStream &stream) {
    // Rebuild the spline after the shape data has been loaded.
    DefineBezierSpline();
    return true;
}

// 0x00193048: ZSHAPE::ZSHAPE (60 bytes)
ZSHAPE::ZSHAPE(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
    m_pShapeSegments = 0;
}

// 0x00193084: ZSHAPE::~ZSHAPE (92 bytes)
ZSHAPE::~ZSHAPE() {
    if (m_pShapeSegments && --m_pShapeSegments->m_iReferences == 0)
        delete m_pShapeSegments;
}

// 0x001930e0: ZSHAPE::~ZSHAPE (96 bytes)

// 0x00193140: ZSHAPE::CopyData (192 bytes)
void ZSHAPE::CopyData(const ZGEOM *pZGeom) {
    ZGEOM::CopyData(pZGeom);
    if ((pZGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZSHAPE *source = static_cast<const ZSHAPE *>(pZGeom);
        if (source->m_pShapeSegments) {
            m_pShapeSegments = source->m_pShapeSegments;
            if (!g_pEngineData->IsInStaticBuffer(source->m_pShapeSegments))
                ++m_pShapeSegments->m_iReferences;
        }
    }
}

// 0x00193200: ZSHAPE::DefineBezierSpline (260 bytes)
void ZSHAPE::DefineBezierSpline() {
    if (m_pShapeSegments) {
        if (--m_pShapeSegments->m_iReferences == 0)
            delete m_pShapeSegments;
        m_pShapeSegments = 0;
    }
    if (!PrimHandle())
        return;
    int lNrIndices = *GetIndices();
    if (!lNrIndices)
        return;
    int lNrSegments = lNrIndices - 1;
    m_pShapeSegments = reinterpret_cast<SShapeParametricCurve *>(
        new char[sizeof(SShapeParametricCurve) + lNrSegments * sizeof(ParametricCurve)]);
    m_pShapeSegments->m_iReferences = 1;
    ParametricCurve *pParametricCurve = m_pShapeSegments->m_pSegments;
    for (int i = 0; i != lNrSegments; i++)
        znew_placement<ParametricCurve>(pParametricCurve + i);
    float *pVerts = const_cast<float *>(GetVertices());
    m_S.DefineBezierSpline(m_pShapeSegments->m_pSegments, reinterpret_cast<float (*)[3]>(pVerts), lNrSegments, 0.1f);
    bool bNormalized = m_S.IsNormalized();
}

// 0x00193304: ZSHAPE::GetSegment (248 bytes)
const float *ZSHAPE::GetSegment(float t, float *t1) const {
    const float *vertices = GetVertices();
    if (t <= 0.0f)
        t = 0.0f;
    else
        t = ZMIN(t, 1.0f);
    int controlPointCount = *GetIndices();
    float segmentDuration = 1.0f / static_cast<float>(controlPointCount - 1);
    int segmentIndex = static_cast<int>(t / segmentDuration);
    if (controlPointCount - 2 < segmentIndex) {
        segmentIndex = controlPointCount - 2;
    }
    if (t < 1.0f)
        t = (t - segmentDuration * static_cast<float>(segmentIndex)) / segmentDuration;
    vertices += segmentIndex * 9;
    if (t1)
        *t1 = t;
    return vertices;
}

// 0x001933fc: ZSHAPE::GetSegmentTimeFromPos (132 bytes)
float ZSHAPE::GetSegmentTimeFromPos(float *pSegment, const float (&p0)[3]) const {
    float fTime = 0.0f;
    ParametricCurve curve;
    float vClosest[3];
    curve.DefineBezier(reinterpret_cast<const float (&)[3]>(pSegment[0]),
        reinterpret_cast<const float (&)[3]>(pSegment[3]),
        reinterpret_cast<const float (&)[3]>(pSegment[6]),
        reinterpret_cast<const float (&)[3]>(pSegment[9]), 0.1f);
    curve.GetClosestPoint(p0, fTime, vClosest, 10);
    return fTime;
}

// 0x00193480: ZSHAPE::GetSegmentStartTime (132 bytes)
float ZSHAPE::GetSegmentStartTime(float *pSegment) const {
    int32 lNrSegments = *GetIndices();
    const float *pVertices = GetVertices();
    for (int32 i = 0; i != lNrSegments; i++) {
        if (pSegment == pVertices)
            return static_cast<float>(i) / static_cast<float>(lNrSegments - 1);
        pVertices += 9;
    }
    return 0.0f;
}

// 0x00193504: ZSHAPE::GetTimeFromPos (364 bytes)
float ZSHAPE::GetTimeFromPos(const float (&p0)[3], float *pUseSegment) const {
    float *closestSegment = 0;
    int closestIndex = 0;
    float *vertices = const_cast<float *>(GetVertices());
    float bestDistance = 1.0e38f;
    int segmentCount = *GetIndices();
    if (pUseSegment) {
        for (int i = 0; i != segmentCount; i++, vertices += 9) {
            if (pUseSegment == vertices) {
                closestSegment = vertices;
                closestIndex = i;
                break;
            }
        }
        if (!closestSegment)
            ZDebugBreak();
    } else {
        for (int i = 0; i != segmentCount; i++) {
            float *segment = vertices;
            for (int point = 0; point != 3; point++, vertices += 3) {
                float distance = vdist2(vertices, p0);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    closestSegment = segment;
                    closestIndex = i;
                }
            }
        }
    }
    float segmentTime = GetSegmentTimeFromPos(closestSegment, p0);
    return static_cast<float>(closestIndex) / static_cast<float>(segmentCount - 1)
        + segmentTime / static_cast<float>(segmentCount - 1);
}

// 0x00193670: ZSHAPE::GetDistToSegment (136 bytes)
float ZSHAPE::GetDistToSegment(float (&vSegmentPos)[3], float *pSegment, const float (&p0)[3]) const {
    ParametricCurve curve;
    curve.DefineBezier(reinterpret_cast<const float (&)[3]>(pSegment[0]),
        reinterpret_cast<const float (&)[3]>(pSegment[3]),
        reinterpret_cast<const float (&)[3]>(pSegment[6]),
        reinterpret_cast<const float (&)[3]>(pSegment[9]), 0.1f);
    return curve.GetClosestPoint(p0, 0.0f, vSegmentPos, 10);
}

// 0x001936f8: ZSHAPE::GetSplinePosRoot (60 bytes)
void ZSHAPE::GetSplinePosRoot(float (&p)[3], float t) const {
    m_S.GetSplinePos(p, t);
    GetRootPoint(p);
}

// 0x00193734: ZSHAPE::GetSplineVelocityRoot (60 bytes)
void ZSHAPE::GetSplineVelocityRoot(float (&v)[3], float t) const {
    m_S.GetSplineVelocity(v, t);
    GetRootVect(v);
}

// 0x00193770: ZSHAPE::GetSplinePosVelocityRoot (84 bytes)
void ZSHAPE::GetSplinePosVelocityRoot(float (&p)[3], float (&v)[3], float t) const {
    m_S.GetSplinePosVelocity(p, v, t);
    GetRootPoint(p);
    GetRootVect(v);
}

// 0x001937c4: ZSHAPE::GetSplinePosVelocity (524 bytes)
float ZSHAPE::GetSplinePosVelocity(V3 &p0, V3 &v0, float t, V3 &vMove) const {
    V3 t0;
    V3 t1;
    V3 p1;
    m_S.GetSplinePosVelocity(p0, v0, t);
    v3copy(t0, v0);
    v3copy(t1, vMove);
    float fLength = vlen(vMove);
    float dt = 0.001f;
    if (0.0f < ZDot(vMove, v0))
        dt = -0.001f;
    float fTime;
    for (;;) {
        fTime = t - dt;
        if (fTime < 0.0f) {
            m_S.GetSplinePosVelocity(p0, v0, 0.0f);
            return 0.0f;
        }
        if (1.0f < fTime) {
            m_S.GetSplinePosVelocity(p0, v0, 1.0f);
            return 1.0f;
        }
        m_S.GetSplinePos(p1, fTime);
        if (fLength < vdist(p0, p1))
            break;
        dt *= 2.0f;
    }
    while (0.000001f < ZAbs(dt)) {
        t -= dt;
        m_S.GetSplinePos(p1, t);
        float fLengthDiff = vdist(p0, p1) - fLength;
        if (ZAbs(fLengthDiff) < 0.1f)
            break;
        if (0.0f < fLengthDiff)
            t += dt;
        dt *= 0.5f;
    }
    m_S.GetSplinePosVelocity(p0, v0, t);
    return t;
}

// 0x001939d0: ZSHAPE::GetClosestPoint (232 bytes)
float ZSHAPE::GetClosestPoint(const float (&vGlobalPoint)[3], float fStepSize) const {
    float bestTime = 0.0f;
    float bestDistance = 1.0e38f;
    float t = -fStepSize;
    while (t < 1.0f) {
        t += fStepSize;
        t = ZMIN(t, 1.0f);
        float point[3];
        m_S.GetSplinePos(point, t);
        GetRootPoint(point);
        float distance = vdist2(point, vGlobalPoint);
        if (distance < bestDistance) {
            bestDistance = distance;
            bestTime = t;
        }
    }
    return bestTime;
}

// 0x00193ab8: ZSHAPE::GetVertices (52 bytes)
const float *ZSHAPE::GetVertices() const {
    return g_pRenderDll->m_pPrimControl->GetPrimSplineVertices(PrimHandle());
}

// 0x00193aec: ZSHAPE::GetIndices (52 bytes)
const uint32 *ZSHAPE::GetIndices() const {
    return g_pRenderDll->m_pPrimControl->GetPrimSplineIndices(PrimHandle());
}

// 0x00193b20: __static_initialization_and_destruction_0 (340 bytes)

// 0x00193c74: global constructors keyed to ZSHAPE::m_Id (28 bytes)

// 0x00193c90: global destructors keyed to ZSHAPE::m_Id (28 bytes)

// 0x0044201c: znew_placement<ParametricCurve> (48 bytes)
template ParametricCurve *znew_placement<ParametricCurve>(void *);

// 0x0044204c: ZSHAPE::GetProperties (12 bytes)
const ZPropertyInfo &ZSHAPE::GetProperties() const {
    return Info;
}

// 0x00442058: ZSHAPE::GetObjectId (12 bytes)
TypeID ZSHAPE::GetObjectId() const {
    return m_Id;
}

// 0x00442064: ZSHAPE::GetObjectIdAndMask (28 bytes)
void ZSHAPE::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442080: ZSHAPE::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSHAPE::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044208c: ZSHAPE::CalcCenSize (28 bytes)
void ZSHAPE::CalcCenSize() {
    m_pBaseGeom->CalcCenSize(true);
}

// 0x004420a8: ZGeomValidator<ZSHAPE>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSHAPE>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004420bc: ZFactoryProducer<ZSHAPE>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSHAPE>::Create(ZGEOMCLASSINFO &);

template ZSHAPE *znew_placement<ZSHAPE, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


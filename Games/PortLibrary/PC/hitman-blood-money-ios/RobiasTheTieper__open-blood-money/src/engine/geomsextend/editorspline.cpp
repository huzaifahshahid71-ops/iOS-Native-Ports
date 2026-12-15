#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"
#include "engine/serializerlib/serializerstream.h"

#define ReadBigEndian32(pData) \
    (uint32((pData)[3]) << 24 | uint32((pData)[2]) << 16 | uint32((pData)[1]) << 8 | (pData)[0])

// 0x001c69fc: SSplineMover::LoadSave (136 bytes)
void SSplineMover::LoadSave(ISerializerStream &stream) {
    stream.Exchange("t", t);
    stream.Exchange("fDone", fDone);
    stream.Exchange("fLen", fLen);
    stream.Exchange("iCurve", iCurve);
    Curve.LoadSave(stream);
}

TypeID ZEditorSpline::m_Id = 0;
TypeID ZEditorSpline::m_Mask = 0;
ZFactoryProducer<ZEditorSpline> ZEditorSpline_Producer(0x2000cf,
    ZGEOMCLASSINFO("ZEditorSpline", sizeof(ZEditorSpline), 0, 0x2000cf, 0, "ZSTDOBJ",
        ZGeomValidator<ZEditorSpline>::SetTypeIDAndMask, &ZEditorSpline::m_Id, &ZEditorSpline::m_Mask));
ZGEOMCLASSINFO &ZEditorSpline::m_OldClassInfo = ZEditorSpline_Producer.m_Data;

// 0x001c6a84: CalculateBezierHelpers2 (280 bytes)
void CalculateBezierHelpers2(const V3 &vMiddle, const V3 &vPrev, const V3 &vNext, V3 *pv1, V3 *pv2) {
    vsub(*pv1, vPrev, vMiddle);
    vsub(*pv2, vNext, vMiddle);
    float fTangentLen1 = vnorm(*pv1);
    float fTangentLen2 = vnorm(*pv2);
    vsub(*pv1, *pv1, *pv2);
    V3 vNormal;
    vnorm(vNormal, *pv1);
    vscalar(*pv1, vNormal, fTangentLen1);
    vscalar(*pv2, vNormal, -fTangentLen2);
}

// 0x001c6b9c: CalculateBezierHelpers (220 bytes)
void CalculateBezierHelpers(const SPoint *pMiddle, const SPoint *pPrev, const SPoint *pNext, V3 *pv1, V3 *pv2) {
    if (pPrev) {
        if (pNext) {
            CalculateBezierHelpers2(pMiddle->vPosition, pPrev->vPosition, pNext->vPosition, pv1, pv2);
            return;
        }
        (*pv1)[0] = (pPrev->vPosition[0] - pMiddle->vPosition[0]) * 0.5f;
        (*pv1)[1] = (pPrev->vPosition[1] - pMiddle->vPosition[1]) * 0.5f;
        (*pv1)[2] = (pPrev->vPosition[2] - pMiddle->vPosition[2]) * 0.5f;
    }
    if (pNext) {
        (*pv2)[0] = (pNext->vPosition[0] - pMiddle->vPosition[0]) * 0.5f;
        (*pv2)[1] = (pNext->vPosition[1] - pMiddle->vPosition[1]) * 0.5f;
        (*pv2)[2] = (pNext->vPosition[2] - pMiddle->vPosition[2]) * 0.5f;
    } else {
        vset(*pv2, 0.0f, 0.0f, 0.0f);
    }
}

// 0x001c6c78: ZEditorSpline::ZEditorSpline (68 bytes)
ZEditorSpline::ZEditorSpline(const char *szName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(szName, pBaseGeom) {
    m_iNumPoints = 0;
    m_pPoints = 0;
    m_pTangents = 0;
    EnableDrawing(true);
}

// 0x001c6cbc: ZEditorSpline::EnableDrawing (8 bytes)
void ZEditorSpline::EnableDrawing(bool bEnable) {}

// 0x001c6cc4: ZEditorSpline::ResetMover (36 bytes)
void ZEditorSpline::ResetMover(SSplineMover *pMover) {
    MoveToPoint(pMover, 0);
}

// 0x001c6ce8: ZEditorSpline::MoveToPoint (44 bytes)
void ZEditorSpline::MoveToPoint(SSplineMover *pMover, uint32 iPoint) {
    pMover->t = 0.0f;
    pMover->fLen = 0.0f;
    pMover->fDone = 0.0f;
    pMover->iCurve = iPoint;
    GetCurve(&pMover->Curve, iPoint);
}

// 0x001c6d14: ZEditorSpline::MoveForward (600 bytes)
float ZEditorSpline::MoveForward(SSplineMover *pMover, float fDistance) {
    if (fDistance == 0.0f) {
        return 0.0f;
    }
    if (pMover->iCurve >= int32(GetNumPoints() - 1) || pMover->iCurve < 0) {
        return 0.0f;
    }
    float fSign = fDistance < 0.0f ? -1.0f : 1.0f;
    float fDistRequested = fDistance;
    float fStep;
    while ((fStep = fDistance / pMover->Curve.GetLen()) * fSign > 0.0001220703125f) {
        float fPrevLen = pMover->fLen;
        float t1 = pMover->Curve.ToSplineTimeFrom(pMover->fDone + fStep, pMover->fDone, pMover->t, pMover->fLen, 0.01f);
        pMover->t = t1;
        pMover->fDone += fStep;
        float fLen = pMover->fLen - fPrevLen;
        fDistance -= fLen;
        if (t1 <= 0.0f) {
            if (--pMover->iCurve < 0) {
                pMover->t = 0.0f;
                break;
            }
            pMover->t *= pMover->Curve.GetLen();
            GetCurve(&pMover->Curve, pMover->iCurve);
            pMover->t = pMover->t / pMover->Curve.GetLen() + 1.0f;
            pMover->fLen = pMover->t * pMover->Curve.GetLen();
            pMover->fDone = pMover->t;
        } else {
            while (pMover->t >= 1.0f) {
                ++pMover->iCurve;
                if (pMover->iCurve >= int32(GetNumPoints() - 1)) {
                    pMover->t = 1.0f;
                    break;
                }
                pMover->t -= 1.0f;
                pMover->t *= pMover->Curve.GetLen();
                GetCurve(&pMover->Curve, pMover->iCurve);
                pMover->fLen = pMover->t;
                pMover->t /= pMover->Curve.GetLen();
                pMover->fDone = pMover->t;
            }
        }
    }
    return (fDistRequested - fDistance) * fSign;
}

// 0x001c6f6c: ZEditorSpline::GetPos (36 bytes)
void ZEditorSpline::GetPos(SSplineMover *pMover, V3 &p0) {
    pMover->Curve.GetSplinePos(p0, pMover->t);
}

// 0x001c6f90: ZEditorSpline::GetSpeed (36 bytes)
void ZEditorSpline::GetSpeed(SSplineMover *pMover, V3 &v0) {
    pMover->Curve.GetSplineVelocity(v0, pMover->t);
}

// 0x001c6fb4: ZEditorSpline::~ZEditorSpline (76 bytes)
ZEditorSpline::~ZEditorSpline() {
    if (m_pPoints) {
        delete m_pPoints;
    }
    m_pPoints = 0;
}

// 0x001c7000: ZEditorSpline::~ZEditorSpline (80 bytes)

// 0x001c7050: ZEditorSpline::CopyData (184 bytes)
void ZEditorSpline::CopyData(const ZGEOM *pGeom) {
    ZSTDOBJ::CopyData(pGeom);
    const ZEditorSpline *pSource = static_cast<const ZEditorSpline *>(pGeom);
    m_iNumPoints = pSource->m_iNumPoints;
    m_pPoints = new SWayPoint[m_iNumPoints];
    m_eSplineMode = pSource->m_eSplineMode;
    memcpy(m_pPoints, pSource->m_pPoints, m_iNumPoints * sizeof(SWayPoint));
    if (m_eSplineMode == smManual) {
        m_pTangents = new V3[m_iNumPoints * 2 - 2];
        memcpy(m_pTangents, pSource->m_pTangents, (m_iNumPoints * 2 - 2) * sizeof(V3));
    }
}

// 0x001c7108: ZEditorSpline::GetNumPoints (36 bytes)
uint32 ZEditorSpline::GetNumPoints() const {
    if (m_eSplineMode == smAutoLooping) {
        return m_iNumPoints + 1;
    }
    return m_iNumPoints;
}

// 0x001c712c: ZEditorSpline::GetPointPtr (72 bytes)
SPoint *ZEditorSpline::GetPointPtr(int32 iIndex) {
    if (!m_pPoints) {
        return 0;
    }
    if (m_eSplineMode == smAutoLooping) {
        if (iIndex == int32(m_iNumPoints)) {
            return m_pPoints;
        }
        return m_pPoints + iIndex;
    } else {
        return m_pPoints + iIndex;
    }
}

// 0x001c7174: ZEditorSpline::GetPointPtr (20 bytes)
const SPoint *ZEditorSpline::GetPointPtr(int32 iIndex) const {
    return const_cast<ZEditorSpline *>(this)->GetPointPtr(iIndex);
}

// 0x001c7188: ZEditorSpline::GetPointIndex (32 bytes)
int32 ZEditorSpline::GetPointIndex(const SPoint *pPoint) const {
    return static_cast<const SWayPoint *>(pPoint) - m_pPoints;
}

// 0x001c71a8: ZEditorSpline::GetCurve (200 bytes)
void ZEditorSpline::GetCurve(ParametricCurve *pCurve, int32 iPoint) const {
    const SPoint *pStart = GetPointPtr(iPoint);
    const SPoint *pEnd = GetPointPtr(iPoint + 1);
    V3 vStartTangent;
    V3 vEndTangent;
    GetTangent(&vStartTangent, iPoint, 1);
    GetTangent(&vEndTangent, iPoint + 1, 0);
    vneg(vEndTangent);
    pCurve->DefineHermite(pStart->vPosition, pEnd->vPosition, vStartTangent, vEndTangent, 0.1f);
}

// 0x001c7270: ZEditorSpline::GetTangent (504 bytes)
void ZEditorSpline::GetTangent(V3 *pDest, int32 iPoint, int32 iTangentIndex) const {
    const SWayPoint *pPoint = static_cast<const SWayPoint *>(GetPointPtr(iPoint));
    const SPoint *pPrev = 0;
    const SPoint *pNext = 0;
    V3 vDummy;

    switch (m_eSplineMode) {
    case smLines:
        vreset(*pDest);
        break;
    case smAutoLooping:
        if (iPoint == 0) {
            pPrev = GetPointPtr(m_iNumPoints - 1);
        }
        if (iPoint == int32(GetNumPoints() - 1)) {
            pNext = GetPointPtr(1);
        }
    case smAuto:
        if (iPoint > 0) {
            pPrev = GetPointPtr(iPoint - 1);
        }
        if (iPoint < int32(GetNumPoints() - 1)) {
            pNext = GetPointPtr(iPoint + 1);
        }
        if (iTangentIndex == 0) {
            CalculateBezierHelpers(pPoint, pPrev, pNext, pDest, &vDummy);
        } else {
            CalculateBezierHelpers(pPoint, pPrev, pNext, &vDummy, pDest);
        }
        break;
    case smManual: {
        V3 vDummy;
        uint32 iTangent = iPoint * 2 + iTangentIndex - 1;
        if (iTangent >= GetNumPoints() * 2 - 2) {
            if (iTangentIndex == 0) {
                CalculateBezierHelpers(pPoint, 0, GetPointPtr(iPoint + 1), pDest, &vDummy);
            } else {
                CalculateBezierHelpers(pPoint, GetPointPtr(iPoint - 1), 0, &vDummy, pDest);
            }
        } else if (iTangentIndex == 0) {
            v3copy(*pDest, m_pTangents[iTangent]);
        } else {
            v3copy(*pDest, m_pTangents[iTangent]);
        }
        break;
    }
    }
}

// 0x001c7468: ZEditorSpline::GetPointData (12 bytes)
void ZEditorSpline::GetPointData(ZRawData &data) {
    ZDebugBreak();
}

#if !defined(OPENBLOOD_TARGET_PS2)
struct SWayPointFileRecord {
    endian_uint32 lValues[5];
    endian_uint32 lNameOffset;
};

static SWayPoint *WidenWayPoints(const unsigned char *pData, uint32 lNumPoints, uint32 lDataSize) {
    uint32 lRecordsSize = lNumPoints * sizeof(SWayPointFileRecord);
    uint32 lTailSize = lDataSize - lRecordsSize;
    SWayPoint *pPoints = reinterpret_cast<SWayPoint *>(new char[lNumPoints * sizeof(SWayPoint) + lTailSize]);
    for (uint32 i = 0; i != lNumPoints; i++) {
        const unsigned char *pSrc = pData + i * sizeof(SWayPointFileRecord);
        uint32 *pDest = reinterpret_cast<uint32 *>(&pPoints[i]);
        pDest[0] = ReadBigEndian32(pSrc);
        pDest[1] = ReadBigEndian32(pSrc + 4);
        pDest[2] = ReadBigEndian32(pSrc + 8);
        pDest[3] = ReadBigEndian32(pSrc + 12);
        pDest[4] = ReadBigEndian32(pSrc + 16);
    }
    memcpy(pPoints + lNumPoints, pData + lRecordsSize, lTailSize);
    return pPoints;
}
#endif

// 0x001c7474: ZEditorSpline::SetPointData (772 bytes)
// The raw data is the editor's on-disk spline image: a big-endian header, one
// SWayPoint record per point whose szName is replaced by an offset into the
// trailing name table, then the manual tangents.
void ZEditorSpline::SetPointData(const ZRawData &data) {
    if (data.m_Size == 0) {
        return;
    }
    SEditorSplineFileHeader *pHeader = static_cast<SEditorSplineFileHeader *>(data.m_Data);
    const unsigned char *pData = reinterpret_cast<const unsigned char *>(pHeader + 1);
    m_iNumPoints = ReadBigEndian32(reinterpret_cast<const unsigned char *>(&pHeader->iNumPoints));
#if defined(OPENBLOOD_TARGET_PS2)
    m_pPoints = reinterpret_cast<SWayPoint *>(new char[data.m_Size]);
    memcpy(m_pPoints, pData, data.m_Size - sizeof(SEditorSplineFileHeader));
    for (uint32 i = 0; i != m_iNumPoints; i++) {
        const unsigned char *pSrc = reinterpret_cast<const unsigned char *>(i * sizeof(SWayPoint) + reinterpret_cast<uintptr>(pData));
        uint32 *pDest = reinterpret_cast<uint32 *>(i * sizeof(SWayPoint) + reinterpret_cast<uintptr>(m_pPoints));
        pDest[0] = ReadBigEndian32(pSrc);
        pDest[1] = ReadBigEndian32(pSrc + 4);
        pDest[2] = ReadBigEndian32(pSrc + 8);
        pDest[3] = ReadBigEndian32(pSrc + 12);
        pDest[4] = ReadBigEndian32(pSrc + 16);
    }
#else
    m_pPoints = WidenWayPoints(pData, m_iNumPoints, data.m_Size - sizeof(SEditorSplineFileHeader));
#endif
    const char *szNames = reinterpret_cast<const char *>(m_pPoints + m_iNumPoints);
    for (uint32 i = 0; i < m_iNumPoints; i++) {
        m_pPoints[i].szName = szNames;
        szNames += strlen(szNames) + 1;
    }
    m_eSplineMode = static_cast<ESplineMode>(ReadBigEndian32(reinterpret_cast<const unsigned char *>(&pHeader->eSplineMode)));
    if (m_eSplineMode == smManual) {
        m_pTangents = reinterpret_cast<V3 *>(new char[(m_iNumPoints * 2 - 2) * sizeof(V3)]);
        for (uint32 i = 0; i != m_iNumPoints * 2 - 2; i++) {
            const unsigned char *pSrc = reinterpret_cast<const unsigned char *>(i * sizeof(V3) + reinterpret_cast<uintptr>(szNames));
            uint32 *pDest = reinterpret_cast<uint32 *>(i * sizeof(V3) + reinterpret_cast<uintptr>(m_pTangents));
            pDest[0] = ReadBigEndian32(pSrc);
            pDest[1] = ReadBigEndian32(pSrc + 4);
            pDest[2] = ReadBigEndian32(pSrc + 8);
        }
    }
}

// 0x001c7778: __static_initialization_and_destruction_0 (340 bytes)

// 0x001c78cc: global constructors keyed to SSplineMover::LoadSave(ISerializerStream&) (28 bytes)

// 0x001c78e8: global destructors keyed to SSplineMover::LoadSave(ISerializerStream&) (28 bytes)

// 0x00445514: ZEditorSpline::GetProperties (12 bytes)
const ZPropertyInfo &ZEditorSpline::GetProperties() const {
    return Info;
}

// 0x00445520: ZEditorSpline::GetObjectId (12 bytes)
TypeID ZEditorSpline::GetObjectId() const {
    return m_Id;
}

// 0x0044552c: ZEditorSpline::GetObjectIdAndMask (28 bytes)
void ZEditorSpline::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00445548: ZEditorSpline::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZEditorSpline::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00445554: ZGeomValidator<ZEditorSpline>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZEditorSpline>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00445568: ZFactoryProducer<ZEditorSpline>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZEditorSpline>::Create(ZGEOMCLASSINFO &);

// 0x004455b0: znew_placement<ZEditorSpline, char const*, ZBaseGeom*> (48 bytes)
template ZEditorSpline *znew_placement<ZEditorSpline, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


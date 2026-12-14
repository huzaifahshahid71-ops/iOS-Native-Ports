#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSHAPE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSHAPE_H

#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/parametriccurve.h"

class ISerializerStream;
class ParametricCurve;

// Reference-counted block of parametric curves stored behind ZSHAPE.
// The recorded layout starts with the reference count at 0x00 and the
// curve array at 0x04; the spline builder consumes the block, so the
// trailing array stays opaque here.
struct SShapeParametricCurve {
    uint32 m_iReferences;             // 0x00
    ParametricCurve m_pSegments[0];   // 0x04
};

class ZSaveGame;
class ZLoadGame;

class BasicShape {
public:
    BasicShape();
    ~BasicShape();
    virtual bool Save(ZSaveGame *pSaveGame);
    virtual bool Load(ZLoadGame *pLoadGame);
    void DefineBezierSpline(ParametricCurve *pSegments, float (*pVerts)[3], int lNrSegments, float fCalcLenStepSize);
    float GetLen() const;
    void GetSplinePos(float (&p0)[3], float t) const;
    void GetSplineVelocity(float (&v0)[3], float t) const;
    void GetSplinePosVelocity(float (&p0)[3], float (&v0)[3], float t) const;
    float CalcShapeLen() const;
    bool IsNormalized() const;

    mutable float m_fLen;             // 0x04
    float m_fMinSegLen;               // 0x08
    ParametricCurve *m_pSegments;     // 0x0c
    int m_lNrSegments;                // 0x10
};

typedef char check_basicshape_size[(sizeof(void *) != 4 || (sizeof(BasicShape) == 0x14)) ? 1 : -1];
typedef char check_basicshape_align[(sizeof(void *) != 4 || (__alignof__(BasicShape) == 4)) ? 1 : -1];

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZSHAPE : public ZGEOM {
public:
    ZSHAPE(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSHAPE();
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *pZGeom);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void DefineBezierSpline();
    void GetSplinePosRoot(float (&p0)[3], float t) const;
    void GetSplineVelocityRoot(float (&v0)[3], float t) const;
    void GetSplinePosVelocityRoot(float (&p0)[3], float (&v0)[3], float t) const;
    void GetSplinePos(V3 &p0, float t) const { m_S.GetSplinePos(p0, t); }
    void GetSplineVelocity(V3 &v0, float t) const { m_S.GetSplineVelocity(v0, t); }
    void GetSplinePosVelocity(V3 &p0, V3 &v0, float t) const {
        m_S.GetSplinePosVelocity(p0, v0, t);
    }
    float GetSplinePosVelocity(V3 &p0, V3 &v0, float t, V3 &vMove) const;
    float GetSegmentStartTime(float *pSegment) const;
    float GetSegmentTimeFromPos(float *pSegment, const float (&p0)[3]) const;
    float GetDistToSegment(float (&vSegmentPos)[3], float *pSegment, const float (&p0)[3]) const;
    const float *GetSegment(float t, float *t1) const;
    float GetTimeFromPos(const float (&p0)[3], float *pUseSegment) const;
    float GetClosestPoint(const float (&vGlobalPoint)[3], float fStepSize) const;
    const float *GetVertices() const;
    const uint32 *GetIndices() const;

    SShapeParametricCurve *m_pShapeSegments; // 0x10
    BasicShape m_S;                          // 0x14
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zshape_size[(sizeof(ZSHAPE) == 0x28) ? 1 : -1];
typedef char check_zshape_align[(__alignof__(ZSHAPE) == 4) ? 1 : -1];
typedef char check_zshape_shape_segments_offset[((unsigned int)&((ZSHAPE *)0)->m_pShapeSegments == 0x10) ? 1 : -1];
typedef char check_zshape_basic_shape_offset[((unsigned int)&((ZSHAPE *)0)->m_S == 0x14) ? 1 : -1];
#endif

#endif

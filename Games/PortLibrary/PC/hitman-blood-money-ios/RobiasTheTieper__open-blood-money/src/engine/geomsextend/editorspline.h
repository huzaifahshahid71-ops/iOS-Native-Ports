#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_EDITORSPLINE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_EDITORSPLINE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/parametriccurve.h"
#include "engine/geomsbase/zrawdata.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
struct ZBaseGeom;
struct ISerializerStream;

struct SPoint {
    V3 vPosition;
};

struct SWayPoint : SPoint {
    float fFacing;
    float fRadius;
    const char *szName;
};

enum ESplineMode {
    smLines = 0,
    smAuto = 1,
    smManual = 2,
    smAutoLooping = 3
};

struct SEditorSplineFileHeader {
    uint32 iMagic;            // 0x0
    uint32 iNumPoints;        // 0x4
    ESplineMode eSplineMode;  // 0x8
};

typedef char check_zeditorsplinefileheader_size[(sizeof(SEditorSplineFileHeader) == 0xc) ? 1 : -1];

struct SSplineMover {
    float t;                  // 0x00
    float fDone;              // 0x04
    float fLen;               // 0x08
    int32 iCurve;             // 0x0c
    ParametricCurve Curve;    // 0x10

    void LoadSave(ISerializerStream &stream);
};

typedef char check_ssplinemover_size[(sizeof(void *) != 4 || (sizeof(SSplineMover) == 0x48)) ? 1 : -1];

void CalculateBezierHelpers2(const V3 &vMiddle, const V3 &vPrev, const V3 &vNext, V3 *pv1, V3 *pv2);
void CalculateBezierHelpers(const SPoint *pMiddle, const SPoint *pPrev, const SPoint *pNext, V3 *pv1, V3 *pv2);

class ZEditorSpline : public ZSTDOBJ {
public:
    ZEditorSpline(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZEditorSpline();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZGEOM *pGeom);
    virtual int32 GetPointIndex(const SPoint *pPoint) const;
    virtual void ResetMover(SSplineMover *pMover);
    virtual float MoveForward(SSplineMover *pMover, float fDistance);
    virtual void GetPos(SSplineMover *pMover, V3 &p0);
    virtual void GetSpeed(SSplineMover *pMover, V3 &v0);
    virtual void MoveToPoint(SSplineMover *pMover, uint32 iPoint);
    uint32 GetNumPoints() const;
    void GetCurve(ParametricCurve *pCurve, int32 iPoint) const;
    void GetTangent(V3 *pDest, int32 iPoint, int32 iTangentIndex) const;
    SPoint *GetPointPtr(int32 iIndex);
    const SPoint *GetPointPtr(int32 iIndex) const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void EnableDrawing(bool bEnable);
    void GetPointData(ZRawData &data);
    void SetPointData(const ZRawData &data);
    void SetDebugObject(const REF &rObj);
    void GetDebugObject(REF &rObj);

private:
    uint32 m_iNumPoints;      // 0x10
    SWayPoint *m_pPoints;     // 0x14
    ESplineMode m_eSplineMode; // 0x18
    V3 *m_pTangents;          // 0x1c
};

typedef char check_zeditorspline_size[(sizeof(void *) != 4 || (sizeof(ZEditorSpline) == 0x20)) ? 1 : -1];

#endif

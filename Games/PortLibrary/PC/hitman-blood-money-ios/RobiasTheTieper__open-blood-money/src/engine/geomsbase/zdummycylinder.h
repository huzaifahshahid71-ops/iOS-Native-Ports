#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMYCYLINDER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMYCYLINDER_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "engine/geomsbase/zdummy.h"

class ZDummyCylinder : public ZSTDOBJ {
public:
    ZDummyCylinder(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZDummyCylinder();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckBoxInside(const float *m0, const float *p0, const float *s0);
    virtual void CopyData(const ZGEOM *Source);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    void vdiv(float *out, float *in, float factor);

    uint32 m_oldType;                   // 0x10
    float m_Height;                     // 0x14
    float m_Radius;                     // 0x18
    eType m_Type;                       // 0x1c
    V3 m_vScale;                        // 0x20
};

typedef char check_zdummycylinder_size[(sizeof(void *) != 4 || (sizeof(ZDummyCylinder) == 0x2c)) ? 1 : -1];

#endif

#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMY_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMY_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

enum eType {
    COVERBOX = 0,
    COVERCYLINDER = 1
};

class ZDummy : public ZSTDOBJ {
public:
    ZDummy(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZDummy();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckBoxInside(const float *, const float *, const float *);
    virtual void CopyData(const ZGEOM *Source);
    virtual void SetDimensions(const float *_vec);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static V3 default_dimensions;
    void vdiv(float *out, float *in, float factor);

    uint32 m_oldType;                   // 0x10
    V3 m_vDimensions;                   // 0x14
    eType m_Type;                       // 0x20
    V3 m_vScale;                        // 0x24
};

typedef char check_zdummy_size[(sizeof(void *) != 4 || (sizeof(ZDummy) == 0x30)) ? 1 : -1];

#endif

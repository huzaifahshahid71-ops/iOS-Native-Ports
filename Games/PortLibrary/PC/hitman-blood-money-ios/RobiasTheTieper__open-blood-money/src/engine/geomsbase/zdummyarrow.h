#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMYARROW_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZDUMMYARROW_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "engine/geomsbase/zdummy.h"

class ZDummyArrow : public ZSTDOBJ {
public:
    ZDummyArrow(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZDummyArrow();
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
    eType m_Type;                       // 0x14
};

typedef char check_zdummyarrow_size[(sizeof(void *) != 4 || (sizeof(ZDummyArrow) == 0x18)) ? 1 : -1];

#endif

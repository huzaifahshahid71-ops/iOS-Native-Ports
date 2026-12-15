#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_Z2DOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_Z2DOBJ_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

class Z2DOBJ : public ZSTDOBJ {
    friend struct cProperties;
public:
    Z2DOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~Z2DOBJ();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *pZGeom);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    void SetRollAlign(bool bRollAlign);
    bool GetRollAlign() const;
protected:
    bool m_bRollAlign;                  // 0xf
};

typedef char check_z2dobj_size[(sizeof(void *) != 4 || (sizeof(Z2DOBJ) == 0x10)) ? 1 : -1];

#endif

#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_SHADOWMESHOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_SHADOWMESHOBJ_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

class ZLIGHT;

class ZSHADOWMESHOBJ : public ZSTDOBJ {
public:
    ZSHADOWMESHOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSHADOWMESHOBJ();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool DisableParentBoundAdjust();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pZGeom);
    virtual bool GetParentBox(float *Cen1, float *Size1);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

    int m_iFlags;                       // 0x10
    REF m_rLight;                       // 0x14
    ZLIGHT *m_pLight;                   // 0x18
};

typedef char check_zshadowmeshobj_size[(sizeof(void *) != 4 || (sizeof(ZSHADOWMESHOBJ) == 0x1c)) ? 1 : -1];

#endif

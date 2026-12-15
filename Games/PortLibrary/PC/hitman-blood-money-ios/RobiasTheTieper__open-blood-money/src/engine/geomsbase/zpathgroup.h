#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPATHGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPATHGROUP_H

#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "engine/zstdlib/reftab.h"

class ZPATHGROUP : public ZGROUP {
public:
    ZPATHGROUP(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZPATHGROUP();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void CreatePath();
    virtual void RemovePath();
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

    REFTAB *m_prtLines;                 // 0x4c
};

typedef char check_zpathgroup_size[(sizeof(void *) != 4 || (sizeof(ZPATHGROUP) == 0x50)) ? 1 : -1];

#endif

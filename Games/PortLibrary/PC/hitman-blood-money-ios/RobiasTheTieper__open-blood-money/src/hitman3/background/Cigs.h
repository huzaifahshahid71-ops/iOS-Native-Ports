#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CIGS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CIGS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsextend/allocmany.h"

class ZCigs : public ZAllocMany {
public:
    ZCigs(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZCigs();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    REF GetCig(REF &rSmoke);
    void FreeCig(REF r);

    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
};

typedef char check_zcigs_size[(sizeof(void *) != 4 || (sizeof(ZCigs) == 0x68)) ? 1 : -1];

#endif

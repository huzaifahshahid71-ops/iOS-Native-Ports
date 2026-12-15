#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZSAILING_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZSAILING_H

#include "engine/shared/vehicles/zvehicle.h"

class ZSailing : public ZVehicle {
public:
    ZSailing(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZSailing() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CopyData(const ZGEOM *pSrcGeom);
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
};

typedef char check_zsailing_size[(sizeof(void *) != 4 || (sizeof(ZSailing) == 0x1d0)) ? 1 : -1];

#endif

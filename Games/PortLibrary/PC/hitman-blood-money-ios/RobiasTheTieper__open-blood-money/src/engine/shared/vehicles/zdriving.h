#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZDRIVING_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZDRIVING_H

#include "engine/shared/vehicles/zvehicle.h"

class ZDriving : public ZVehicle {
public:
    ZDriving(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZDriving() {}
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

typedef char check_zdriving_size[(sizeof(void *) != 4 || (sizeof(ZDriving) == 0x1d0)) ? 1 : -1];

#endif

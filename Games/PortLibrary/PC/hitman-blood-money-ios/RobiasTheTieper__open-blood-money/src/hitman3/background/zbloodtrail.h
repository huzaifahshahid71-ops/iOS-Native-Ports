#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZBLOODTRAIL_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZBLOODTRAIL_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZBloodTrail : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZBloodTrail(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZBloodTrail();
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void ClassInit();
    void ClassInit2();
    void PostClassInit2();
    void CopyData(const ZGEOM *pZSourceGeom);

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    int32 m_iTrailIndex;
    int32 m_iElementNr;
    bool m_bIsRegistered;
};

typedef char check_zbloodtrail_size[(sizeof(void *) != 4 || (sizeof(ZBloodTrail) == 0x1c)) ? 1 : -1];

#endif

#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_WANTEDPOSTER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_WANTEDPOSTER_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/pathfinder4/pf4interface.h"

class ZWantedPoster : public ZSTDOBJ {
public:
    ZWantedPoster(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZWantedPoster();
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void ClassInit2();

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    PF4::ZLocation GetLocation() const { return m_MapLocation; }

private:
    PF4::ZLocation m_MapLocation;
};

typedef char check_zwantedposter_size[(sizeof(void *) != 4 || (sizeof(ZWantedPoster) == 0x24)) ? 1 : -1];

#endif

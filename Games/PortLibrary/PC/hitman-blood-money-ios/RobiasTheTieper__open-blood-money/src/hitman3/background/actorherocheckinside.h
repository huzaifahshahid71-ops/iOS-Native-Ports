#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ACTORHEROCHECKINSIDE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ACTORHEROCHECKINSIDE_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/pathfinder4/pf4interface.h"

class ZActorHeroCheckInside : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZActorHeroCheckInside();
    virtual ~ZActorHeroCheckInside();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
    void CheckNearbyActors();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;

private:
    bool IsInside(ZGEOM *pGeom);

    REF m_rReceiver;
    float m_fCheckDist;
    PF4::ZLocation m_MapLocation;
    PF4::ZInterface::ZResult m_aResults[32];
    uint32 m_iNumberOfResults;
    uint32 m_iCurrentCheckIndex;
    uint32 m_iActorType;
    uint32 m_iHitmanType;
};

typedef char check_zactorherocheckinside_size[(sizeof(void *) != 4 || (sizeof(ZActorHeroCheckInside) == 0x15c)) ? 1 : -1];

#endif

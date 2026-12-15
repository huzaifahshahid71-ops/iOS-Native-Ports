#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/wantedposter.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/fysix/fysix_vector.h"

TypeID ZWantedPoster::m_Id = 0;
TypeID ZWantedPoster::m_Mask = 0;
ZFactoryProducer<ZWantedPoster> ZWantedPoster_Producer(0x20045d,
    ZGEOMCLASSINFO("ZWantedPoster", sizeof(ZWantedPoster), 0, 0x20045d, 0, "ZSTDOBJ",
        ZGeomValidator<ZWantedPoster>::SetTypeIDAndMask, &ZWantedPoster::m_Id, &ZWantedPoster::m_Mask));
ZGEOMCLASSINFO &ZWantedPoster::m_OldClassInfo = ZWantedPoster_Producer.m_Data;

// 0x003032fc: ZWantedPoster::ZWantedPoster (72 bytes)
ZWantedPoster::ZWantedPoster(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {}

// 0x00303344: ZWantedPoster::ClassInit2 (272 bytes)
void ZWantedPoster::ClassInit2() {
    M33 m;
    V3 v;
    V3 vUsePos;

    GetRootTM(m, v);
    vaddscalar(vUsePos, v, &m[3], 50.0f);
    vaddscalar(vUsePos, m, -100.0f);
    if (g_pEngineData->m_pPathfinder4Data->MapLocation(vUsePos, m_MapLocation)) {
        GetHM3GameData()->AddWantedPoster(GetRef());
    } else {
        vaddscalar(vUsePos, m, -50.0f);
        if (g_pEngineData->m_pPathfinder4Data->MapLocation(vUsePos, m_MapLocation)) {
            GetHM3GameData()->AddWantedPoster(GetRef());
        }
    }
}

// 0x00303454: __static_initialization_and_destruction_0 (340 bytes)

// 0x003035a8: global constructors keyed to ZWantedPoster::m_Id (28 bytes)

// 0x003035c4: global destructors keyed to ZWantedPoster::m_Id (28 bytes)

// 0x00460c28: ZWantedPoster::~ZWantedPoster (36 bytes)
ZWantedPoster::~ZWantedPoster() {}

// 0x00460c80: ZWantedPoster::GetProperties (12 bytes)
const ZPropertyInfo &ZWantedPoster::GetProperties() const {
    return Info;
}

// 0x00460c8c: ZWantedPoster::GetObjectId (12 bytes)
TypeID ZWantedPoster::GetObjectId() const {
    return m_Id;
}

// 0x00460c98: ZWantedPoster::GetObjectIdAndMask (28 bytes)
void ZWantedPoster::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00460cb4: ZWantedPoster::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWantedPoster::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00460cc0: ZGeomValidator<ZWantedPoster>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWantedPoster>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00460cd4: ZFactoryProducer<ZWantedPoster>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWantedPoster>::Create(ZGEOMCLASSINFO &);

// 0x00460d1c: znew_placement<ZWantedPoster, char const*, ZBaseGeom*> (48 bytes)
template ZWantedPoster *znew_placement<ZWantedPoster, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


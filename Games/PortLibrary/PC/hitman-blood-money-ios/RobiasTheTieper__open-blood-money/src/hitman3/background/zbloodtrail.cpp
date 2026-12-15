#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/zbloodtrail.h"
#include "hitman3/background/trailcontrol.h"
#include "hitman3/hitman3/hm3gamedata.h"

TypeID ZBloodTrail::m_Id = 0;
TypeID ZBloodTrail::m_Mask = 0;
ZFactoryProducer<ZBloodTrail> ZBloodTrail_Producer(0x200456,
    ZGEOMCLASSINFO("ZBloodTrail", sizeof(ZBloodTrail), 0, 0x200456, 0, "ZSTDOBJ",
        ZGeomValidator<ZBloodTrail>::SetTypeIDAndMask, &ZBloodTrail::m_Id, &ZBloodTrail::m_Mask));
ZGEOMCLASSINFO &ZBloodTrail::m_OldClassInfo = ZBloodTrail_Producer.m_Data;

// 0x00300dfc: ZBloodTrail::ZBloodTrail (52 bytes)
ZBloodTrail::ZBloodTrail(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_bIsRegistered = false;
}

// 0x00300e30: ZBloodTrail::ClassInit (8 bytes)
void ZBloodTrail::ClassInit() {}

// 0x00300e38: ZBloodTrail::ClassInit2 (92 bytes)
void ZBloodTrail::ClassInit2() {
    ZBaseGeom *pParent = m_pBaseGeom->m_pParent;
    if (!pParent->Active()) {
        pParent->MakeActive();
    }
    MakeActive();
}

// 0x00300e94: ZBloodTrail::PostClassInit2 (68 bytes)
void ZBloodTrail::PostClassInit2() {
    if (!m_bIsRegistered) {
        GetHM3GameData()->GetTrailControl()->RegisterItem(this);
        m_bIsRegistered = true;
    }
}

// 0x00300ed8: ZBloodTrail::CopyData (20 bytes)
void ZBloodTrail::CopyData(const ZGEOM *pZSourceGeom) {
    ZGEOM::CopyData(pZSourceGeom);
}

// 0x00300eec: __static_initialization_and_destruction_0 (340 bytes)

// 0x00301040: global constructors keyed to ZBloodTrail::m_Id (28 bytes)

// 0x0030105c: global destructors keyed to ZBloodTrail::m_Id (28 bytes)

// 0x00460978: ZBloodTrail::~ZBloodTrail (36 bytes)
ZBloodTrail::~ZBloodTrail() {}

// 0x004609d0: ZBloodTrail::GetProperties (12 bytes)
const ZPropertyInfo &ZBloodTrail::GetProperties() const {
    return Info;
}

// 0x004609dc: ZBloodTrail::GetObjectId (12 bytes)
TypeID ZBloodTrail::GetObjectId() const {
    return m_Id;
}

// 0x004609e8: ZBloodTrail::GetObjectIdAndMask (28 bytes)
void ZBloodTrail::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00460a04: ZBloodTrail::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBloodTrail::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00460a10: ZGeomValidator<ZBloodTrail>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBloodTrail>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00460a24: ZFactoryProducer<ZBloodTrail>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBloodTrail>::Create(ZGEOMCLASSINFO &);

// 0x00460a6c: znew_placement<ZBloodTrail, char const*, ZBaseGeom*> (48 bytes)
template ZBloodTrail *znew_placement<ZBloodTrail, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


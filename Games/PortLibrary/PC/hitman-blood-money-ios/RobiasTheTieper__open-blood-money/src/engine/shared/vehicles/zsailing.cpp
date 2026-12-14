#include "engine/shared/vehicles/zsailing.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZSailing::m_Id = 0;
TypeID ZSailing::m_Mask = 0;
ZFactoryProducer<ZSailing> ZSailing_Producer(0x200bc1,
    ZGEOMCLASSINFO("ZSailing", sizeof(ZSailing), 0, 0x200bc1, 0, "ZVehicle",
        ZGeomValidator<ZSailing>::SetTypeIDAndMask, &ZSailing::m_Id, &ZSailing::m_Mask));
ZGEOMCLASSINFO &ZSailing::m_OldClassInfo = ZSailing_Producer.m_Data;

// 0x00264364: ZSailing::ZSailing (56 bytes)
ZSailing::ZSailing(const char *szName, ZBaseGeom *pBaseGeom) : ZVehicle(szName, pBaseGeom) {}

// 0x0026439c: ZSailing::ZSailing (56 bytes)

// 0x002643d4: ZSailing::CopyData (20 bytes)
void ZSailing::CopyData(const ZGEOM *pSrcGeom) {
    ZVehicle::CopyData(pSrcGeom);
}

// 0x002643e8: __static_initialization_and_destruction_0 (340 bytes)

// 0x0026453c: global constructors keyed to ZSailing::m_Id (28 bytes)

// 0x00264558: global destructors keyed to ZSailing::m_Id (28 bytes)

// 0x00452ddc: ZSailing::GetProperties (12 bytes)
const ZPropertyInfo &ZSailing::GetProperties() const {
    return Info;
}

// 0x00452de8: ZSailing::GetObjectId (12 bytes)
TypeID ZSailing::GetObjectId() const {
    return m_Id;
}

// 0x00452df4: ZSailing::GetObjectIdAndMask (28 bytes)
void ZSailing::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452e10: ZSailing::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSailing::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZSailing>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZSailing>::Create(ZGEOMCLASSINFO &);

template ZSailing *znew_placement<ZSailing, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

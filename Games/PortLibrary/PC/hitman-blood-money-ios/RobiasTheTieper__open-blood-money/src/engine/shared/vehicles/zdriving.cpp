#include "engine/shared/vehicles/zdriving.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZDriving::m_Id = 0;
TypeID ZDriving::m_Mask = 0;
ZFactoryProducer<ZDriving> ZDriving_Producer(0x200bbe,
    ZGEOMCLASSINFO("ZDriving", sizeof(ZDriving), 0, 0x200bbe, 0, "ZVehicle",
        ZGeomValidator<ZDriving>::SetTypeIDAndMask, &ZDriving::m_Id, &ZDriving::m_Mask));
ZGEOMCLASSINFO &ZDriving::m_OldClassInfo = ZDriving_Producer.m_Data;

// 0x00261e94: ZDriving::ZDriving (56 bytes)
ZDriving::ZDriving(const char *szName, ZBaseGeom *pBaseGeom) : ZVehicle(szName, pBaseGeom) {}

// 0x00261ecc: ZDriving::ZDriving (56 bytes)

// 0x00261f04: ZDriving::CopyData (20 bytes)
void ZDriving::CopyData(const ZGEOM *pSrcGeom) {
    ZVehicle::CopyData(pSrcGeom);
}

// 0x00261f18: __static_initialization_and_destruction_0 (340 bytes)

// 0x0026206c: global constructors keyed to ZDriving::m_Id (28 bytes)

// 0x00262088: global destructors keyed to ZDriving::m_Id (28 bytes)

// 0x004527e4: ZDriving::GetProperties (12 bytes)
const ZPropertyInfo &ZDriving::GetProperties() const {
    return Info;
}

// 0x004527f0: ZDriving::GetObjectId (12 bytes)
TypeID ZDriving::GetObjectId() const {
    return m_Id;
}

// 0x004527fc: ZDriving::GetObjectIdAndMask (28 bytes)
void ZDriving::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452818: ZDriving::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZDriving::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZDriving>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZDriving>::Create(ZGEOMCLASSINFO &);

template ZDriving *znew_placement<ZDriving, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

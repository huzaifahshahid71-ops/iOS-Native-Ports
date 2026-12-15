#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/skipsavegroup.h"

TypeID ZSkipSaveGroup::m_Id = 0;
TypeID ZSkipSaveGroup::m_Mask = 0;
ZFactoryProducer<ZSkipSaveGroup> ZSkipSaveGroup_Producer(0x101770,
    ZGEOMCLASSINFO("ZSkipSaveGroup", sizeof(ZSkipSaveGroup), 0, 0x101770, 0, "ZGROUP",
        ZGeomValidator<ZSkipSaveGroup>::SetTypeIDAndMask, &ZSkipSaveGroup::m_Id, &ZSkipSaveGroup::m_Mask));
ZGEOMCLASSINFO &ZSkipSaveGroup::m_OldClassInfo = ZSkipSaveGroup_Producer.m_Data;

// 0x001c9384: ZSkipSaveGroup::ZSkipSaveGroup (48 bytes)
ZSkipSaveGroup::ZSkipSaveGroup(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {}

// 0x001c93b4: ZSkipSaveGroup::LoadSave (8 bytes)
void ZSkipSaveGroup::LoadSave(ISerializerStream &stream, const bool saving) {}

// 0x001c93bc: __static_initialization_and_destruction_0 (340 bytes)

// 0x001c9510: global constructors keyed to ZSkipSaveGroup::m_Id (28 bytes)

// 0x001c952c: global destructors keyed to ZSkipSaveGroup::m_Id (28 bytes)

// 0x00445988: ZSkipSaveGroup::~ZSkipSaveGroup (36 bytes)
ZSkipSaveGroup::~ZSkipSaveGroup() {}

// 0x004459ac: ZSkipSaveGroup::~ZSkipSaveGroup (52 bytes)

// 0x004459e0: ZSkipSaveGroup::GetProperties (12 bytes)
const ZPropertyInfo &ZSkipSaveGroup::GetProperties() const {
    return Info;
}

// 0x004459ec: ZSkipSaveGroup::GetObjectId (12 bytes)
TypeID ZSkipSaveGroup::GetObjectId() const {
    return m_Id;
}

// 0x004459f8: ZSkipSaveGroup::GetObjectIdAndMask (28 bytes)
void ZSkipSaveGroup::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00445a14: ZSkipSaveGroup::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSkipSaveGroup::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00445a20: ZGeomValidator<ZSkipSaveGroup>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSkipSaveGroup>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00445a34: ZFactoryProducer<ZSkipSaveGroup>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSkipSaveGroup>::Create(ZGEOMCLASSINFO &);

// 0x00445a7c: znew_placement<ZSkipSaveGroup, char const*, ZBaseGeom*> (48 bytes)
template ZSkipSaveGroup *znew_placement<ZSkipSaveGroup, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


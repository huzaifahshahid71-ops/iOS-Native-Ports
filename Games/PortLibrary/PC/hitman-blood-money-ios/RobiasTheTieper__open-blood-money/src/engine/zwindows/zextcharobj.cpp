#include "engine/zwindows/zextcharobj.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZExtCharObj::m_Id = 0;
TypeID ZExtCharObj::m_Mask = 0;
ZFactoryProducer<ZExtCharObj> ZExtCharObj_Producer(0x200039,
    ZGEOMCLASSINFO("ZExtCharObj", sizeof(ZExtCharObj), 0, 0x200039, 0, "ZCHAROBJ",
        ZGeomValidator<ZExtCharObj>::SetTypeIDAndMask, &ZExtCharObj::m_Id, &ZExtCharObj::m_Mask));
ZGEOMCLASSINFO &ZExtCharObj::m_OldClassInfo = ZExtCharObj_Producer.m_Data;

// 0x0020af2c: __static_initialization_and_destruction_0 (340 bytes)

// 0x0020b080: global constructors keyed to ZExtCharObj::m_Id (28 bytes)

// 0x0020b09c: global destructors keyed to ZExtCharObj::m_Id (28 bytes)

// 0x0044cb50: ZGeomValidator<ZExtCharObj>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZExtCharObj>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044cb64: ZFactoryProducer<ZExtCharObj>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZExtCharObj>::Create(ZGEOMCLASSINFO &);

// 0x0044cbac: znew_placement<ZExtCharObj, char const*, ZBaseGeom*> (68 bytes)
template ZExtCharObj *znew_placement<ZExtCharObj, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044cbf0: ZExtCharObj::~ZExtCharObj (36 bytes)

// 0x0044cc14: ZExtCharObj::~ZExtCharObj (52 bytes)

// 0x0044cc48: ZExtCharObj::GetProperties (12 bytes)
const ZPropertyInfo &ZExtCharObj::GetProperties() const {
    return Info;
}

// 0x0044cc54: ZExtCharObj::GetObjectId (12 bytes)
TypeID ZExtCharObj::GetObjectId() const {
    return m_Id;
}

// 0x0044cc60: ZExtCharObj::GetObjectIdAndMask (28 bytes)
void ZExtCharObj::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cc7c: ZExtCharObj::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZExtCharObj::GetOldClassInfo() const {
    return &m_OldClassInfo;
}


#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zloader_sequence_setup.h"

TypeID ZLoader_Sequence_Setup::m_Id = 0;
TypeID ZLoader_Sequence_Setup::m_Mask = 0;
ZFactoryProducer<ZLoader_Sequence_Setup> ZLoader_Sequence_Setup_Producer(GEOMCLASS_LoaderSequenceSetup,
    ZGEOMCLASSINFO("ZLoader_Sequence_Setup", sizeof(ZLoader_Sequence_Setup), 0, GEOMCLASS_LoaderSequenceSetup, 0, "ZSTDOBJ",
        ZGeomValidator<ZLoader_Sequence_Setup>::SetTypeIDAndMask, &ZLoader_Sequence_Setup::m_Id, &ZLoader_Sequence_Setup::m_Mask));
ZGEOMCLASSINFO &ZLoader_Sequence_Setup::m_OldClassInfo = ZLoader_Sequence_Setup_Producer.m_Data;

// 0x0019b29c: ZLoader_Sequence_Setup::ZLoader_Sequence_Setup (56 bytes)
ZLoader_Sequence_Setup::ZLoader_Sequence_Setup(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom), m_Loader_Script_File() {
}

// 0x0019b2d4: ZLoader_Sequence_Setup::~ZLoader_Sequence_Setup (144 bytes)
ZLoader_Sequence_Setup::~ZLoader_Sequence_Setup() {
}

// 0x0019b364: ZLoader_Sequence_Setup::~ZLoader_Sequence_Setup (148 bytes)

// 0x0019b3f8: ZLoader_Sequence_Setup::CopyData (20 bytes)
void ZLoader_Sequence_Setup::CopyData(const ZGEOM *pZSourceGeom) {
    ZSTDOBJ::CopyData(pZSourceGeom);
}

// 0x0019b40c: ZLoader_Sequence_Setup::ClassInit (20 bytes)
void ZLoader_Sequence_Setup::ClassInit() {
    ZSTDOBJ::ClassInit();
}

// 0x0019b420: ZLoader_Sequence_Setup::ClassInit2 (20 bytes)
void ZLoader_Sequence_Setup::ClassInit2() {
    ZSTDOBJ::ClassInit2();
}

// 0x0019b434: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019b588: global constructors keyed to ZLoader_Sequence_Setup::m_Id (28 bytes)

// 0x0019b5a4: global destructors keyed to ZLoader_Sequence_Setup::m_Id (28 bytes)

// 0x00442978: ZLoader_Sequence_Setup::GetProperties (12 bytes)
const ZPropertyInfo &ZLoader_Sequence_Setup::GetProperties() const {
    return Info;
}

// 0x00442984: ZLoader_Sequence_Setup::GetObjectId (12 bytes)
TypeID ZLoader_Sequence_Setup::GetObjectId() const {
    return m_Id;
}

// 0x00442990: ZLoader_Sequence_Setup::GetObjectIdAndMask (28 bytes)
void ZLoader_Sequence_Setup::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004429ac: ZLoader_Sequence_Setup::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLoader_Sequence_Setup::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004429b8: ZGeomValidator<ZLoader_Sequence_Setup>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLoader_Sequence_Setup>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004429cc: ZFactoryProducer<ZLoader_Sequence_Setup>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLoader_Sequence_Setup>::Create(ZGEOMCLASSINFO &);

// 0x00442a14: znew_placement<ZLoader_Sequence_Setup, char const*, ZBaseGeom*> (48 bytes)
template ZLoader_Sequence_Setup *znew_placement<ZLoader_Sequence_Setup, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


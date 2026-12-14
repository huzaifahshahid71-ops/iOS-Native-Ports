#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zinstance.h"
#include "engine/system/debugbreak.h"

TypeID ZTemplate::m_Id = 0;
TypeID ZTemplate::m_Mask = 0;
ZFactoryProducer<ZTemplate> ZTemplate_Producer(0x1000e9,
    ZGEOMCLASSINFO("ZTemplate", sizeof(ZTemplate), 0, 0x1000e9, 0, "ZGROUP",
        ZGeomValidator<ZTemplate>::SetTypeIDAndMask, &ZTemplate::m_Id, &ZTemplate::m_Mask));
ZGEOMCLASSINFO &ZTemplate::m_OldClassInfo = ZTemplate_Producer.m_Data;
TypeID ZInstance::m_Id = 0;
TypeID ZInstance::m_Mask = 0;
ZFactoryProducer<ZInstance> ZInstance_Producer(0x1000ea,
    ZGEOMCLASSINFO("ZInstance", sizeof(ZInstance), 0, 0x1000ea, 0, "ZGROUP",
        ZGeomValidator<ZInstance>::SetTypeIDAndMask, &ZInstance::m_Id, &ZInstance::m_Mask));
ZGEOMCLASSINFO &ZInstance::m_OldClassInfo = ZInstance_Producer.m_Data;

// 0x001837e0: ZTemplate::ZTemplate (48 bytes)
ZTemplate::ZTemplate(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
}

// 0x00183810: ZTemplate::~ZTemplate (36 bytes)
ZTemplate::~ZTemplate() {}

// 0x00183834: ZTemplate::~ZTemplate (52 bytes)

// 0x00183868: ZTemplate::CopyData (52 bytes)
void ZTemplate::CopyData(const ZGEOM *Source) {
    ZGROUP::CopyData(Source);
    Source->GetObjectId();
}

// 0x0018389c: ZTemplate::ClassInit (32 bytes)
void ZTemplate::ClassInit() {
    ZGROUP::ClassInit();
    ZDebugBreak();
}

// 0x001838bc: ZTemplate::ClassInit2 (56 bytes)
void ZTemplate::ClassInit2() {
    ZGEOM::ClassInit2();
    ZDebugBreak();
    MakeInactive();
}

// 0x001838f4: ZInstance::ZInstance (52 bytes)
ZInstance::ZInstance(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
    m_rTemplate = 0;
}

// 0x00183928: ZInstance::~ZInstance (36 bytes)
ZInstance::~ZInstance() {}

// 0x0018394c: ZInstance::~ZInstance (52 bytes)

// 0x00183980: ZInstance::CopyData (100 bytes)
void ZInstance::CopyData(const ZGEOM *pZSourceGeom) {
    ZGROUP::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id)
        m_rTemplate = static_cast<const ZInstance *>(pZSourceGeom)->m_rTemplate;
}

// 0x001839e4: ZInstance::ClassInit (28 bytes)
// The reference frame carries a 0x80-byte local slot that the shipped code
// never references; pinned GCC retains such a declared array and, because of
// it, emits the normal call instead of a sibling tail call. The original
// local's name and debug purpose are not recoverable.
void ZInstance::ClassInit() {
    unsigned char unreferencedFrameBuffer[128];
    ZGROUP::ClassInit();
}

// 0x00183a00: __static_initialization_and_destruction_0 (608 bytes)

// 0x00183c60: global constructors keyed to ZTemplate::m_Id (28 bytes)

// 0x00183c7c: global destructors keyed to ZTemplate::m_Id (28 bytes)

// 0x00440788: ZTemplate::GetProperties (12 bytes)
const ZPropertyInfo &ZTemplate::GetProperties() const {
    return Info;
}

// 0x00440794: ZTemplate::GetObjectId (12 bytes)
TypeID ZTemplate::GetObjectId() const {
    return m_Id;
}

// 0x004407a0: ZTemplate::GetObjectIdAndMask (28 bytes)
void ZTemplate::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004407bc: ZTemplate::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZTemplate::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004407c8: ZInstance::GetProperties (12 bytes)
const ZPropertyInfo &ZInstance::GetProperties() const {
    return Info;
}

// 0x004407d4: ZInstance::GetObjectId (12 bytes)
TypeID ZInstance::GetObjectId() const {
    return m_Id;
}

// 0x004407e0: ZInstance::GetObjectIdAndMask (28 bytes)
void ZInstance::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004407fc: ZInstance::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZInstance::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZTemplate>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044081c: ZGeomValidator<ZInstance>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZInstance>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440830: ZFactoryProducer<ZTemplate>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZTemplate>::Create(ZGEOMCLASSINFO &);

// 0x00440878: ZFactoryProducer<ZInstance>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZInstance>::Create(ZGEOMCLASSINFO &);

template ZTemplate *znew_placement<ZTemplate, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZInstance *znew_placement<ZInstance, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


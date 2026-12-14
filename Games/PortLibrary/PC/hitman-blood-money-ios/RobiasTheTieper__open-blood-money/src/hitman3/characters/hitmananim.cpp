#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/hitmananim.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/string_memory_manager.h"

TypeID ZHitmanAnim::m_Id = 0;
TypeID ZHitmanAnim::m_Mask = 0;
ZFactoryProducer<ZHitmanAnim> ZHitmanAnim_Producer(0x200448,
    ZGEOMCLASSINFO("ZHitmanAnim", sizeof(ZHitmanAnim), 0, 0x200448, 0, "ZSTDOBJ",
        ZGeomValidator<ZHitmanAnim>::SetTypeIDAndMask, &ZHitmanAnim::m_Id, &ZHitmanAnim::m_Mask));
ZGEOMCLASSINFO &ZHitmanAnim::m_OldClassInfo = ZHitmanAnim_Producer.m_Data;

// 0x00399cfc: ZHitmanAnim::ZHitmanAnim (180 bytes)
ZHitmanAnim::ZHitmanAnim(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_pHMAnimFileName.m_StringObject = 0;
    m_pHMAnimFileName.m_StringObject = ZStringMemoryManager::Instance().GetStringObject(0);
    m_pHMAnimFileName.AddRef();
}

// 0x00399db0: ZHitmanAnim::~ZHitmanAnim (136 bytes)
ZHitmanAnim::~ZHitmanAnim() {
}

// 0x00399ec4: ZHitmanAnim::CopyData (272 bytes)
void ZHitmanAnim::CopyData(const ZSTDOBJ *pZSourceGeom) {
    const ZHitmanAnim *source = static_cast<const ZHitmanAnim *>(pZSourceGeom);
    ZRTString &destinationName = m_pHMAnimFileName;
    const ZRTString &sourceName = source->m_pHMAnimFileName;
    if ((source->GetObjectId() & m_Mask) == m_Id) {
        if (destinationName.m_StringObject != sourceName.m_StringObject) {
            destinationName.Cleanup();
            destinationName.m_StringObject = sourceName.m_StringObject;
            if (destinationName.m_StringObject) {
                ZRefAndSize &reference = destinationName.m_StringObject->m_RefOrSize;
                reference.m_Data = (reference.m_Data & ~ZRefAndSize::RefCounterMask) | (((reference.m_Data & ZRefAndSize::RefCounterMask) + (1 << ZRefAndSize::RefCounterShift)) & ZRefAndSize::RefCounterMask);
            }
        }
    }
    ZGEOM::CopyData(pZSourceGeom);
}

// 0x00399fd4: ZHitmanAnim::PostLoad (284 bytes)
bool ZHitmanAnim::PostLoad(ISerializerStream &stream) {
    if (m_pHMAnimFileName.GetString() && *m_pHMAnimFileName.GetStringData()) {
        GetHM3GameData()->GetHitman()->SetAnimCollectionProperty(m_pHMAnimFileName);
    }
    m_pHMAnimFileName = 0;
    return true;
}

// 0x0039a0f0: __static_initialization_and_destruction_0 (340 bytes)

// 0x0039a244: __tcf_0 (28 bytes)

// 0x0039a260: global constructors keyed to ZHitmanAnim::m_Id (28 bytes)

// 0x0039a27c: global destructors keyed to ZHitmanAnim::m_Id (28 bytes)

// 0x00467904: ZHitmanAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZHitmanAnim::GetProperties() const {
    return Info;
}

// 0x00467910: ZHitmanAnim::GetObjectId (12 bytes)
TypeID ZHitmanAnim::GetObjectId() const {
    return m_Id;
}

// 0x0046791c: ZHitmanAnim::GetObjectIdAndMask (28 bytes)
void ZHitmanAnim::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00467938: ZHitmanAnim::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHitmanAnim::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00467944: ZGeomValidator<ZHitmanAnim>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHitmanAnim>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00467958: ZFactoryProducer<ZHitmanAnim>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHitmanAnim>::Create(ZGEOMCLASSINFO &);

// 0x004679a0: znew_placement<ZHitmanAnim, char const*, ZBaseGeom*> (48 bytes)
template ZHitmanAnim *znew_placement<ZHitmanAnim, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

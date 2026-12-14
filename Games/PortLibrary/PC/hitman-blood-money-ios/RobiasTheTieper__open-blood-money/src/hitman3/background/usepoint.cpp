#include "hitman3/background/usepoint.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"

TypeID ZUsePoint::m_Id = 0;
TypeID ZUsePoint::m_Mask = 0;
ZFactoryProducer<ZUsePoint> ZUsePoint_Producer(0x200445,
    ZGEOMCLASSINFO("ZUsePoint", sizeof(ZUsePoint), 0, 0x200445, 0, "ZSTDOBJ",
        ZGeomValidator<ZUsePoint>::SetTypeIDAndMask, &ZUsePoint::m_Id, &ZUsePoint::m_Mask));
ZGEOMCLASSINFO &ZUsePoint::m_OldClassInfo = ZUsePoint_Producer.m_Data;

// 0x002f0bd8: ZUsePoint::ZUsePoint (76 bytes)
ZUsePoint::ZUsePoint(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_bLocked = false;
    m_rRelocBox = 0;
    m_fProbability = 1.0f;
    m_pRelocBox = 0;
}

// 0x002f0c24: ZUsePoint::~ZUsePoint (36 bytes)
ZUsePoint::~ZUsePoint() {}

// 0x002f0c7c: ZUsePoint::PostLoad (48 bytes)
bool ZUsePoint::PostLoad(ISerializerStream &stream) {
    m_pRelocBox = RefToPtr(m_rRelocBox);
    return true;
}

// 0x002f0cac: ZUsePoint::CopyData (100 bytes)
void ZUsePoint::CopyData(const ZGEOM *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZUsePoint *pSource = static_cast<const ZUsePoint *>(pZSourceGeom);
        m_fProbability = pSource->m_fProbability;
    }
    ZGEOM::CopyData(pZSourceGeom);
}

// 0x002f0d10: ZUsePoint::Relocate (244 bytes)
void ZUsePoint::Relocate() {
    if (m_pRelocBox) {
        V3 size;
        m_pRelocBox->GetSize(size);
        V3 pos;
        m_pRelocBox->GetWorldPosition(pos);
        float newx = pos[0] - size[0] * 0.5f + g_pSysInterface->FRand(0, 0) * size[0];
        float newz = pos[2] - size[1] * 0.5f + g_pSysInterface->FRand(0, 0) * size[2];
        V3 newpos;
        zmath::vset(newpos, newx, pos[1], newz);
        SetWorldPosition(newpos);
    }
}

// 0x002f0e04: __static_initialization_and_destruction_0 (340 bytes)

// 0x002f0f58: global constructors keyed to ZUsePoint::m_Id (28 bytes)

// 0x002f0f74: global destructors keyed to ZUsePoint::m_Id (28 bytes)

// 0x0045f184: ZUsePoint::GetProperties (12 bytes)
const ZPropertyInfo &ZUsePoint::GetProperties() const {
    return Info;
}

// 0x0045f190: ZUsePoint::GetObjectId (12 bytes)
TypeID ZUsePoint::GetObjectId() const {
    return m_Id;
}

// 0x0045f19c: ZUsePoint::GetObjectIdAndMask (28 bytes)
void ZUsePoint::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045f1b8: ZUsePoint::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZUsePoint::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045f1c4: ZGeomValidator<ZUsePoint>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZUsePoint>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045f1d8: ZFactoryProducer<ZUsePoint>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZUsePoint>::Create(ZGEOMCLASSINFO &);

// 0x0045f220: znew_placement<ZUsePoint, char const*, ZBaseGeom*> (48 bytes)
template ZUsePoint *znew_placement<ZUsePoint, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


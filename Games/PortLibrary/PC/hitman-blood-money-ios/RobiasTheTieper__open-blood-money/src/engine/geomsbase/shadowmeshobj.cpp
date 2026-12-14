#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/shadowmeshobj.h"
#include "engine/geomsbase/zlight.h"

TypeID ZSHADOWMESHOBJ::m_Id = 0;
TypeID ZSHADOWMESHOBJ::m_Mask = 0;
ZFactoryProducer<ZSHADOWMESHOBJ> ZSHADOWMESHOBJ_Producer(0x200110,
    ZGEOMCLASSINFO("ZSHADOWMESHOBJ", sizeof(ZSHADOWMESHOBJ), 0, 0x200110, 0, "ZSTDOBJ",
        ZGeomValidator<ZSHADOWMESHOBJ>::SetTypeIDAndMask, &ZSHADOWMESHOBJ::m_Id, &ZSHADOWMESHOBJ::m_Mask));
ZGEOMCLASSINFO &ZSHADOWMESHOBJ::m_OldClassInfo = ZSHADOWMESHOBJ_Producer.m_Data;

// 0x0019ab24: ZSHADOWMESHOBJ::ZSHADOWMESHOBJ (52 bytes)
ZSHADOWMESHOBJ::ZSHADOWMESHOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_iFlags = 0;
}

// 0x0019ab58: ZSHADOWMESHOBJ::~ZSHADOWMESHOBJ (36 bytes)
ZSHADOWMESHOBJ::~ZSHADOWMESHOBJ() {}

// 0x0019ab7c: ZSHADOWMESHOBJ::~ZSHADOWMESHOBJ (52 bytes)

// 0x0019abb0: ZSHADOWMESHOBJ::CopyData (68 bytes)
void ZSHADOWMESHOBJ::CopyData(const ZGEOM *pZGeom) {
    pZGeom->GetObjectId();
    ZGEOM::CopyData(pZGeom);
}

// 0x0019abf4: ZSHADOWMESHOBJ::GetParentBox (8 bytes)
bool ZSHADOWMESHOBJ::GetParentBox(float *Cen1, float *Size1) {
    // A shadow mesh reports no parent box and leaves both output arrays untouched.
    return false;
}

// 0x0019abfc: ZSHADOWMESHOBJ::DisableParentBoundAdjust (8 bytes)
bool ZSHADOWMESHOBJ::DisableParentBoundAdjust() {
    return true;
}

// 0x0019ac04: ZSHADOWMESHOBJ::ClassInit (44 bytes)
void ZSHADOWMESHOBJ::ClassInit() {
    m_pLight = static_cast<ZLIGHT *>(RefToPtr(m_rLight));
}

// 0x0019ac30: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019ad84: global constructors keyed to ZSHADOWMESHOBJ::m_Id (28 bytes)

// 0x0019ada0: global destructors keyed to ZSHADOWMESHOBJ::m_Id (28 bytes)

// 0x004427e0: ZSHADOWMESHOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZSHADOWMESHOBJ::GetProperties() const {
    return Info;
}

// 0x004427ec: ZSHADOWMESHOBJ::GetObjectId (12 bytes)
TypeID ZSHADOWMESHOBJ::GetObjectId() const {
    return m_Id;
}

// 0x004427f8: ZSHADOWMESHOBJ::GetObjectIdAndMask (28 bytes)
void ZSHADOWMESHOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442814: ZSHADOWMESHOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSHADOWMESHOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00442820: ZGeomValidator<ZSHADOWMESHOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSHADOWMESHOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442834: ZFactoryProducer<ZSHADOWMESHOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSHADOWMESHOBJ>::Create(ZGEOMCLASSINFO &);

template ZSHADOWMESHOBJ *znew_placement<ZSHADOWMESHOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


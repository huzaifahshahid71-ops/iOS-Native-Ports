#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zbound.h"

TypeID ZBOUND::m_Id = 0;
TypeID ZBOUND::m_Mask = 0;
ZFactoryProducer<ZBOUND> ZBOUND_Producer(0x20001c,
    ZGEOMCLASSINFO("ZBOUND", sizeof(ZBOUND), 0, 0x20001c, 0, "ZSTDOBJ",
        ZGeomValidator<ZBOUND>::SetTypeIDAndMask, &ZBOUND::m_Id, &ZBOUND::m_Mask));
ZGEOMCLASSINFO &ZBOUND::m_OldClassInfo = ZBOUND_Producer.m_Data;

// 0x001776cc: ZBOUND::PostLoad (40 bytes)
// Bounds suppress drawing and clear the base collision bits; the serializer
// stream is unused by the shipped body.
bool ZBOUND::PostLoad(ISerializerStream &stream) {
    m_pBaseGeom->SetControl(BASEGEOM_NoDraw, 0x3);
    return true;
}

// 0x001776f4: ZBOUND::ZBOUND (48 bytes)
ZBOUND::ZBOUND(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
}

// 0x00177724: ZBOUND::~ZBOUND (36 bytes)
ZBOUND::~ZBOUND() {}

// 0x00177748: ZBOUND::~ZBOUND (52 bytes)

// 0x0017777c: ZBOUND::GetBoundTreeType (8 bytes)
eGlobalTreeType ZBOUND::GetBoundTreeType() {
    return GT_None;
}

// 0x00177784: ZBOUND::Draw (8 bytes)
// The body is the return and its delay slot only, so a bound volume emits no
// drawing commands of its own.
void ZBOUND::Draw(ZDrawBuffer *pDrawBuffer, ZCAMERA *pZCamera, const float *m0, const float *p0) {
}

// 0x0017778c: __static_initialization_and_destruction_0 (340 bytes)

// 0x001778e0: global constructors keyed to ZBOUND::m_Id (28 bytes)

// 0x001778fc: global destructors keyed to ZBOUND::m_Id (28 bytes)

// 0x00440028: ZBOUND::GetProperties (12 bytes)
const ZPropertyInfo &ZBOUND::GetProperties() const {
    return Info;
}

// 0x00440034: ZBOUND::GetObjectId (12 bytes)
TypeID ZBOUND::GetObjectId() const {
    return m_Id;
}

// 0x00440040: ZBOUND::GetObjectIdAndMask (28 bytes)
void ZBOUND::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044005c: ZBOUND::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBOUND::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440068: ZGeomValidator<ZBOUND>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBOUND>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044007c: ZFactoryProducer<ZBOUND>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBOUND>::Create(ZGEOMCLASSINFO &);

template ZBOUND *znew_placement<ZBOUND, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


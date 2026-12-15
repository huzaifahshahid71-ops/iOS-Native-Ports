#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/ZPathfinderDoorMarker.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"

TypeID ZPathfinderDoorMarker::m_Id = 0;
TypeID ZPathfinderDoorMarker::m_Mask = 0;
ZFactoryProducer<ZPathfinderDoorMarker> ZPathfinderDoorMarker_Producer(0x200108,
    ZGEOMCLASSINFO("ZPathfinderDoorMarker", sizeof(ZPathfinderDoorMarker), 0, 0x200108, 0, "ZSTDOBJ",
        ZGeomValidator<ZPathfinderDoorMarker>::SetTypeIDAndMask, &ZPathfinderDoorMarker::m_Id, &ZPathfinderDoorMarker::m_Mask));
ZGEOMCLASSINFO &ZPathfinderDoorMarker::m_OldClassInfo = ZPathfinderDoorMarker_Producer.m_Data;
const float ZPathfinderDoorMarker::DefaultScale[3] = { 10.0f, 10.0f, 10.0f };

// 0x0018dfc8: ZPathfinderDoorMarker::PostLoad (40 bytes)
bool ZPathfinderDoorMarker::PostLoad(ISerializerStream &stream) {
    Display(true);
    return true;
}

// 0x0018dff0: ZPathfinderDoorMarker::ZPathfinderDoorMarker (76 bytes)
ZPathfinderDoorMarker::ZPathfinderDoorMarker(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    float *vScale = m_vScale;
    zmath::vset(vScale, 10.0f, 10.0f, 10.0f);
}

// 0x0018e03c: ZPathfinderDoorMarker::CalcCenSize (76 bytes)
void ZPathfinderDoorMarker::CalcCenSize() {
    SetSize(m_vScale);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x0018e088: ZPathfinderDoorMarker::CheckPointInside (96 bytes)
bool ZPathfinderDoorMarker::CheckPointInside(const float *p0, float fDotDist) const {
    bool bResult;
    if (ZAbs(p0[0]) <= m_vScale[0] - fDotDist && ZAbs(p0[1]) <= m_vScale[1] - fDotDist && ZAbs(p0[2]) <= m_vScale[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x0018e0e8: ZPathfinderDoorMarker::CheckBoxInside (136 bytes)
bool ZPathfinderDoorMarker::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    V3 center;
    vreset(center);
    M33 mat;
    mreset(mat);
    return rectBoxColi(mat, center, m_vScale, m0, p0, s0);
}

// 0x0018e170: ZPathfinderDoorMarker::CopyData (112 bytes)
void ZPathfinderDoorMarker::CopyData(const ZSTDOBJ *Source) {
    ZGEOM::CopyData(Source);
    vcopy(m_vScale, static_cast<const ZPathfinderDoorMarker *>(Source)->m_vScale);
    SetSize(m_vScale);
    Display(true);
}

// 0x0018e1e0: __static_initialization_and_destruction_0 (340 bytes)

// 0x0018e334: global constructors keyed to ZPathfinderDoorMarker::m_Id (28 bytes)

// 0x0018e350: global destructors keyed to ZPathfinderDoorMarker::m_Id (28 bytes)

// 0x0044191c: ZPathfinderDoorMarker::~ZPathfinderDoorMarker (36 bytes)
ZPathfinderDoorMarker::~ZPathfinderDoorMarker() {}

// 0x00441940: ZPathfinderDoorMarker::~ZPathfinderDoorMarker (52 bytes)

// 0x00441974: ZPathfinderDoorMarker::GetProperties (12 bytes)
const ZPropertyInfo &ZPathfinderDoorMarker::GetProperties() const {
    return Info;
}

// 0x00441980: ZPathfinderDoorMarker::GetObjectId (12 bytes)
TypeID ZPathfinderDoorMarker::GetObjectId() const {
    return m_Id;
}

// 0x0044198c: ZPathfinderDoorMarker::GetObjectIdAndMask (28 bytes)
void ZPathfinderDoorMarker::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004419a8: ZPathfinderDoorMarker::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPathfinderDoorMarker::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZPathfinderDoorMarker>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004419c8: ZFactoryProducer<ZPathfinderDoorMarker>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZPathfinderDoorMarker>::Create(ZGEOMCLASSINFO &);

template ZPathfinderDoorMarker *znew_placement<ZPathfinderDoorMarker, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


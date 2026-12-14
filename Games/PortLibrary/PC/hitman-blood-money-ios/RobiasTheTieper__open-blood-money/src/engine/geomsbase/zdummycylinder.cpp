#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zdummycylinder.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"

TypeID ZDummyCylinder::m_Id = 0;
TypeID ZDummyCylinder::m_Mask = 0;
ZFactoryProducer<ZDummyCylinder> ZDummyCylinder_Producer(0x20010e,
    ZGEOMCLASSINFO("ZDummyCylinder", sizeof(ZDummyCylinder), 0, 0x20010e, 0, "ZSTDOBJ",
        ZGeomValidator<ZDummyCylinder>::SetTypeIDAndMask, &ZDummyCylinder::m_Id, &ZDummyCylinder::m_Mask));
ZGEOMCLASSINFO &ZDummyCylinder::m_OldClassInfo = ZDummyCylinder_Producer.m_Data;

// 0x0019a7a4: ZDummyCylinder::ZDummyCylinder (48 bytes)
ZDummyCylinder::ZDummyCylinder(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
}

// 0x0019a7d4: ZDummyCylinder::CopyData (92 bytes)
void ZDummyCylinder::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    const ZDummyCylinder *pSource = static_cast<const ZDummyCylinder *>(Source);
    m_Height = pSource->m_Height;
    m_Radius = pSource->m_Radius;
    m_oldType = pSource->m_oldType;
    Display(true);
}

// 0x0019a830: ZDummyCylinder::CalcCenSize (108 bytes)
void ZDummyCylinder::CalcCenSize() {
    V3 vSize = { -m_Radius, m_Height, m_Radius };
    SetSize(vSize);
    SetRadius(m_Radius + 1.0f);
}

// 0x0019a89c: ZDummyCylinder::CheckPointInside (92 bytes)
bool ZDummyCylinder::CheckPointInside(const float *p0, float fDotDist) const {
    float fRadius = m_Radius - fDotDist;
    bool bResult;
    if (ZAbs(p0[0]) <= fRadius && ZAbs(p0[1]) <= m_Height - fDotDist && ZAbs(p0[2]) <= fRadius) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x0019a8f8: ZDummyCylinder::CheckBoxInside (160 bytes)
bool ZDummyCylinder::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    V3 center;
    vreset(center);
    V3 vSize = { -m_Radius, m_Height, m_Radius };
    M33 mat;
    mreset(mat);
    return rectBoxColi(mat, center, vSize, m0, p0, s0);
}

// 0x0019a998: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019aaec: global constructors keyed to ZDummyCylinder::m_Id (28 bytes)

// 0x0019ab08: global destructors keyed to ZDummyCylinder::m_Id (28 bytes)

// 0x004426bc: ZDummyCylinder::~ZDummyCylinder (36 bytes)
ZDummyCylinder::~ZDummyCylinder() {}

// 0x004426e0: ZDummyCylinder::~ZDummyCylinder (52 bytes)

// 0x00442714: ZDummyCylinder::GetProperties (12 bytes)
const ZPropertyInfo &ZDummyCylinder::GetProperties() const {
    return Info;
}

// 0x00442720: ZDummyCylinder::GetObjectId (12 bytes)
TypeID ZDummyCylinder::GetObjectId() const {
    return m_Id;
}

// 0x0044272c: ZDummyCylinder::GetObjectIdAndMask (28 bytes)
void ZDummyCylinder::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442748: ZDummyCylinder::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZDummyCylinder::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZDummyCylinder>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442768: ZFactoryProducer<ZDummyCylinder>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZDummyCylinder>::Create(ZGEOMCLASSINFO &);

template ZDummyCylinder *znew_placement<ZDummyCylinder, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zdummy.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"

TypeID ZDummy::m_Id = 0;
TypeID ZDummy::m_Mask = 0;
ZFactoryProducer<ZDummy> ZDummy_Producer(0x200109,
    ZGEOMCLASSINFO("ZDummy", sizeof(ZDummy), 0, 0x200109, 0, "ZSTDOBJ",
        ZGeomValidator<ZDummy>::SetTypeIDAndMask, &ZDummy::m_Id, &ZDummy::m_Mask));
ZGEOMCLASSINFO &ZDummy::m_OldClassInfo = ZDummy_Producer.m_Data;

// 0x00199eec: ZDummy::vdiv (64 bytes)
void ZDummy::vdiv(float *out, float *in, float factor) {
    out[0] = in[0] / factor;
    out[1] = in[1] / factor;
    out[2] = in[2] / factor;
}

// 0x00199f2c: ZDummy::ZDummy (48 bytes)
ZDummy::ZDummy(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
}

// 0x00199f5c: ZDummy::CopyData (128 bytes)
void ZDummy::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    const ZDummy *pSource = static_cast<const ZDummy *>(Source);
    vcopy(m_vDimensions, pSource->m_vDimensions);
    SetDimensions(m_vDimensions);
    m_oldType = pSource->m_oldType;
    Display(true);
}

// 0x00199fdc: ZDummy::SetDimensions (60 bytes)
void ZDummy::SetDimensions(const float *_vec) {
    vcopy(m_vDimensions, _vec);
    CalcCenSize();
}

// 0x0019a018: ZDummy::CalcCenSize (204 bytes)
void ZDummy::CalcCenSize() {
    M33 mat;
    V3 pos;
    V3 size;
    GetRootTM(mat, pos);
    pos[1] += m_vDimensions[1] * 0.5f;
    SetRootTM(mat, pos);
    vdiv(size, m_vDimensions, 2.0f);
    SetSize(size);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x0019a0e4: ZDummy::CheckPointInside (96 bytes)
bool ZDummy::CheckPointInside(const float *p0, float fDotDist) const {
    bool bResult;
    if (ZAbs(p0[0]) <= m_vDimensions[0] - fDotDist && ZAbs(p0[1]) <= m_vDimensions[1] - fDotDist && ZAbs(p0[2]) <= m_vDimensions[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x0019a144: ZDummy::CheckBoxInside (136 bytes)
bool ZDummy::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    V3 center;
    vreset(center);
    M33 mat;
    mreset(mat);
    return rectBoxColi(mat, center, m_vDimensions, m0, p0, s0);
}

// 0x0019a1cc: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019a320: global constructors keyed to ZDummy::m_Id (28 bytes)

// 0x0019a33c: global destructors keyed to ZDummy::m_Id (28 bytes)

// 0x00442474: ZDummy::~ZDummy (36 bytes)
ZDummy::~ZDummy() {}

// 0x00442498: ZDummy::~ZDummy (52 bytes)

// 0x004424cc: ZDummy::GetProperties (12 bytes)
const ZPropertyInfo &ZDummy::GetProperties() const {
    return Info;
}

// 0x004424d8: ZDummy::GetObjectId (12 bytes)
TypeID ZDummy::GetObjectId() const {
    return m_Id;
}

// 0x004424e4: ZDummy::GetObjectIdAndMask (28 bytes)
void ZDummy::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442500: ZDummy::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZDummy::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZDummy>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442520: ZFactoryProducer<ZDummy>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZDummy>::Create(ZGEOMCLASSINFO &);

template ZDummy *znew_placement<ZDummy, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


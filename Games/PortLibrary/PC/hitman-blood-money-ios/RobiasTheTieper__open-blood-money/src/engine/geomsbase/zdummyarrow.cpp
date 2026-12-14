#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zdummyarrow.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"

TypeID ZDummyArrow::m_Id = 0;
TypeID ZDummyArrow::m_Mask = 0;
ZFactoryProducer<ZDummyArrow> ZDummyArrow_Producer(0x20010a,
    ZGEOMCLASSINFO("ZDummyArrow", sizeof(ZDummyArrow), 0, 0x20010a, 0, "ZSTDOBJ",
        ZGeomValidator<ZDummyArrow>::SetTypeIDAndMask, &ZDummyArrow::m_Id, &ZDummyArrow::m_Mask));
ZGEOMCLASSINFO &ZDummyArrow::m_OldClassInfo = ZDummyArrow_Producer.m_Data;

// 0x0019a358: ZDummyArrow::vdiv (64 bytes)
void ZDummyArrow::vdiv(float *out, float *in, float factor) {
    out[0] = in[0] / factor;
    out[1] = in[1] / factor;
    out[2] = in[2] / factor;
}

// 0x0019a398: ZDummyArrow::ZDummyArrow (48 bytes)
ZDummyArrow::ZDummyArrow(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
}

// 0x0019a3c8: ZDummyArrow::CopyData (76 bytes)
void ZDummyArrow::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    m_oldType = static_cast<const ZDummyArrow *>(Source)->m_oldType;
    Display(true);
}

// 0x0019a414: ZDummyArrow::CalcCenSize (236 bytes)
void ZDummyArrow::CalcCenSize() {
    M33 mat;
    V3 pos;
    GetRootTM(mat, pos);
    V3 dimensions = { 10.0f, 10.0f, 10.0f };
    V3 size;
    pos[1] += dimensions[1] * 0.5f;
    SetRootTM(mat, pos);
    vdiv(size, dimensions, 2.0f);
    SetSize(size);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x0019a500: ZDummyArrow::CheckPointInside (128 bytes)
bool ZDummyArrow::CheckPointInside(const float *p0, float fDotDist) const {
    V3 vScale = { 10.0f, 10.0f, 10.0f };
    bool bResult;
    if (ZAbs(p0[0]) <= vScale[0] - fDotDist && ZAbs(p0[1]) <= vScale[1] - fDotDist && ZAbs(p0[2]) <= vScale[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x0019a580: ZDummyArrow::CheckBoxInside (152 bytes)
bool ZDummyArrow::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    V3 center;
    vreset(center);
    V3 dimensions = { 10.0f, 10.0f, 10.0f };
    M33 mat;
    mreset(mat);
    return rectBoxColi(mat, center, dimensions, m0, p0, s0);
}

// 0x0019a618: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019a76c: global constructors keyed to ZDummyArrow::m_Id (28 bytes)

// 0x0019a788: global destructors keyed to ZDummyArrow::m_Id (28 bytes)

// 0x00442598: ZDummyArrow::~ZDummyArrow (36 bytes)
ZDummyArrow::~ZDummyArrow() {}

// 0x004425bc: ZDummyArrow::~ZDummyArrow (52 bytes)

// 0x004425f0: ZDummyArrow::GetProperties (12 bytes)
const ZPropertyInfo &ZDummyArrow::GetProperties() const {
    return Info;
}

// 0x004425fc: ZDummyArrow::GetObjectId (12 bytes)
TypeID ZDummyArrow::GetObjectId() const {
    return m_Id;
}

// 0x00442608: ZDummyArrow::GetObjectIdAndMask (28 bytes)
void ZDummyArrow::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442624: ZDummyArrow::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZDummyArrow::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZDummyArrow>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442644: ZFactoryProducer<ZDummyArrow>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZDummyArrow>::Create(ZGEOMCLASSINFO &);

template ZDummyArrow *znew_placement<ZDummyArrow, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


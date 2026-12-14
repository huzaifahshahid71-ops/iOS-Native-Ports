#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/sysinterface.h"

TypeID ZBoxPrimitive::m_Id = 0;
TypeID ZBoxPrimitive::m_Mask = 0;
ZFactoryProducer<ZBoxPrimitive> ZBoxPrimitive_Producer(0x2000e1,
    ZGEOMCLASSINFO("ZBoxPrimitive", sizeof(ZBoxPrimitive), 0, 0x2000e1, 0, "ZSTDOBJ",
        ZGeomValidator<ZBoxPrimitive>::SetTypeIDAndMask, &ZBoxPrimitive::m_Id, &ZBoxPrimitive::m_Mask));
ZGEOMCLASSINFO &ZBoxPrimitive::m_OldClassInfo = ZBoxPrimitive_Producer.m_Data;

// 0x0018d97c: ZBoxPrimitive::PostLoad (40 bytes)
bool ZBoxPrimitive::PostLoad(ISerializerStream &stream) {
    Display(true);
    return true;
}

// 0x0018d9a4: ZBoxPrimitive::ZBoxPrimitive (76 bytes)
ZBoxPrimitive::ZBoxPrimitive(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    float *vScale = m_vScale;
    zmath::vset(vScale, 10.0f, 10.0f, 10.0f);
}

// 0x0018d9f0: ZBoxPrimitive::ZBoxPrimitive (76 bytes)

// 0x0018da3c: ZBoxPrimitive::CalcCenSize (76 bytes)
void ZBoxPrimitive::CalcCenSize() {
    SetSize(m_vScale);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x0018da88: ZBoxPrimitive::CheckPointInside (96 bytes)
bool ZBoxPrimitive::CheckPointInside(const float *p0, float fDotDist) const {
    bool bResult;
    if (ZAbs(p0[0]) <= m_vScale[0] - fDotDist && ZAbs(p0[1]) <= m_vScale[1] - fDotDist && ZAbs(p0[2]) <= m_vScale[2] - fDotDist) {
        bResult = true;
    } else {
        bResult = false;
    }
    return bResult;
}

// 0x0018dae8: ZBoxPrimitive::CheckBoxInside (136 bytes)
bool ZBoxPrimitive::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    V3 center;
    vreset(center);
    M33 mat;
    mreset(mat);
    return rectBoxColi(mat, center, m_vScale, m0, p0, s0);
}

// 0x0018db70: ZBoxPrimitive::GetClosestPosDirInBox (300 bytes)
bool ZBoxPrimitive::GetClosestPosDirInBox(float *vTarget, float edgeDist, float *pos, float *dir) {
    V3 innerScale;
    V3 signs;
    const float *scale = m_vScale;
    float x = scale[0] - edgeDist;
    float y = scale[1] - edgeDist;
    float z = scale[2] - edgeDist;
    innerScale[0] = x;
    innerScale[1] = y;
    innerScale[2] = z;
    vset(dir, 0.0f, 0.0f, 0.0f);
    for (int axis = 0; axis < 3; ++axis) {
        if (vTarget[axis] < 0.0f)
            signs[axis] = -1.0f;
        else
            signs[axis] = 1.0f;
        if (innerScale[axis] < vTarget[axis] * signs[axis]) {
            pos[axis] = signs[axis] * innerScale[axis];
            dir[axis] = signs[axis];
        } else {
            pos[axis] = vTarget[axis];
        }
    }
    CheckPointInside(pos, 0.0f);
    vnorm(dir);
    GetRootPoint(pos);
    GetRootVect(dir);
    return true;
}

// 0x0018dc9c: ZBoxPrimitive::CalcPositionInBox (260 bytes)
void ZBoxPrimitive::CalcPositionInBox(V3 &pos) {
    float x = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
    float y = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
    float z = 2.0f * g_pSysInterface->FRand(0, 0) - 1.0f;
    V3 randomPosition;
    randomPosition[0] = x;
    randomPosition[1] = y;
    randomPosition[2] = z;
    for (int i = 0; i < 3; ++i)
        pos[i] = randomPosition[i] * m_vScale[i];
    GetRootPoint(pos);
}

// 0x0018dda0: ZBoxPrimitive::CopyData (112 bytes)
void ZBoxPrimitive::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    vcopy(m_vScale, static_cast<const ZBoxPrimitive *>(Source)->m_vScale);
    SetSize(m_vScale);
    Display(true);
}

// 0x0018de10: ZBoxPrimitive::Setscale (44 bytes)
void ZBoxPrimitive::Setscale(float x, float y, float z) {
    m_vScale[0] = x;
    m_vScale[1] = y;
    m_vScale[2] = z;
    CalcCenSize();
}

// 0x0018de3c: __static_initialization_and_destruction_0 (340 bytes)

// 0x0018df90: global constructors keyed to ZBoxPrimitive::m_Id (28 bytes)

// 0x0018dfac: global destructors keyed to ZBoxPrimitive::m_Id (28 bytes)

// 0x00441830: ZBoxPrimitive::GetProperties (12 bytes)
const ZPropertyInfo &ZBoxPrimitive::GetProperties() const {
    return Info;
}

// 0x0044183c: ZBoxPrimitive::GetObjectId (12 bytes)
TypeID ZBoxPrimitive::GetObjectId() const {
    return m_Id;
}

// 0x00441848: ZBoxPrimitive::GetObjectIdAndMask (28 bytes)
void ZBoxPrimitive::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441864: ZBoxPrimitive::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBoxPrimitive::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441870: ZBoxPrimitive::Getscale (32 bytes)
void ZBoxPrimitive::Getscale(V3 &scale) const {
    const float *vScale = m_vScale;
    float x = vScale[0];
    float y = vScale[1];
    float z = vScale[2];
    scale[0] = x;
    scale[1] = y;
    scale[2] = z;
}

template void ZGeomValidator<ZBoxPrimitive>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004418a4: ZFactoryProducer<ZBoxPrimitive>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBoxPrimitive>::Create(ZGEOMCLASSINFO &);

template ZBoxPrimitive *znew_placement<ZBoxPrimitive, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


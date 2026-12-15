#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/z2dobj.h"
#include "engine/system/minmaxoperator.h"

TypeID Z2DOBJ::m_Id = 0;
TypeID Z2DOBJ::m_Mask = 0;
ZFactoryProducer<Z2DOBJ> Z2DOBJ_Producer(0x20000b,
    ZGEOMCLASSINFO("Z2DOBJ", sizeof(Z2DOBJ), 0, 0x20000b, 0, "ZSTDOBJ",
        ZGeomValidator<Z2DOBJ>::SetTypeIDAndMask, &Z2DOBJ::m_Id, &Z2DOBJ::m_Mask));
ZGEOMCLASSINFO &Z2DOBJ::m_OldClassInfo = Z2DOBJ_Producer.m_Data;

// 0x001762e0: Z2DOBJ::Z2DOBJ (52 bytes)
Z2DOBJ::Z2DOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_bRollAlign = false;
}

// 0x00176314: Z2DOBJ::~Z2DOBJ (36 bytes)
Z2DOBJ::~Z2DOBJ() {}

// 0x00176338: Z2DOBJ::~Z2DOBJ (52 bytes)

// 0x0017636c: Z2DOBJ::CopyData (100 bytes)
void Z2DOBJ::CopyData(const ZGEOM *pZGeom) {
    if ((pZGeom->GetObjectId() & m_Mask) == m_Id)
        m_bRollAlign = static_cast<const Z2DOBJ *>(pZGeom)->m_bRollAlign;
    ZGEOM::CopyData(pZGeom);
}

// 0x001763d0: Z2DOBJ::CalcCenSize (88 bytes)
void Z2DOBJ::CalcCenSize() {
    ZSTDOBJ::CalcCenSize();
    const float *size = m_pBaseGeom->m_vSize;
    float widest = ZMAX(ZMAX(size[0], size[1]), size[2]);
    V3 square = { widest, widest, widest };
    SetSize(square);
}

// 0x00176428: __static_initialization_and_destruction_0 (340 bytes)

// 0x0017657c: global constructors keyed to Z2DOBJ::m_Id (28 bytes)

// 0x00176598: global destructors keyed to Z2DOBJ::m_Id (28 bytes)

// 0x0043fce4: Z2DOBJ::GetProperties (12 bytes)
const ZPropertyInfo &Z2DOBJ::GetProperties() const {
    return Info;
}

// 0x0043fcf0: Z2DOBJ::GetObjectId (12 bytes)
TypeID Z2DOBJ::GetObjectId() const {
    return m_Id;
}

// 0x0043fcfc: Z2DOBJ::GetObjectIdAndMask (28 bytes)
void Z2DOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0043fd18: Z2DOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *Z2DOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<Z2DOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0043fd38: ZFactoryProducer<Z2DOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<Z2DOBJ>::Create(ZGEOMCLASSINFO &);

template Z2DOBJ *znew_placement<Z2DOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


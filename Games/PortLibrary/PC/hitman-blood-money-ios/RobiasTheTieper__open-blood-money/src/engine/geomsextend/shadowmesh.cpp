#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/shadowmesh.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/zstdlib/zmath.h"

TypeID ZShadowMesh::m_Id = 0;
TypeID ZShadowMesh::m_Mask = 0;
ZFactoryProducer<ZShadowMesh> ZShadowMesh_Producer(0x2000d1,
    ZGEOMCLASSINFO("ZShadowMesh", sizeof(ZShadowMesh), 0, 0x2000d1, 0, "ZSTDOBJ",
        ZGeomValidator<ZShadowMesh>::SetTypeIDAndMask, &ZShadowMesh::m_Id, &ZShadowMesh::m_Mask));
ZGEOMCLASSINFO &ZShadowMesh::m_OldClassInfo = ZShadowMesh_Producer.m_Data;

// 0x001c6764: ZShadowMesh::ZShadowMesh (48 bytes)
ZShadowMesh::ZShadowMesh(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {}

// 0x001c6794: ZShadowMesh::~ZShadowMesh (36 bytes)
ZShadowMesh::~ZShadowMesh() {}

// 0x001c67b8: ZShadowMesh::~ZShadowMesh (52 bytes)

// 0x001c67ec: ZShadowMesh::CalcCenSize (132 bytes)
void ZShadowMesh::CalcCenSize() {
    const SPrimShadowMesh *pPrim = static_cast<const SPrimShadowMesh *>(
        g_pRenderDll->m_pPrimControl->GetPrimData(PrimHandle()));
    SetCen(pPrim->vCen);
    SetSize(pPrim->vSize);
    SetRadius(vlen(pPrim->vSize) + 1.0f);
}

// 0x001c6870: __static_initialization_and_destruction_0 (340 bytes)

// 0x001c69c4: global constructors keyed to ZShadowMesh::m_Id (28 bytes)

// 0x001c69e0: global destructors keyed to ZShadowMesh::m_Id (28 bytes)

// 0x00445448: ZShadowMesh::GetProperties (12 bytes)
const ZPropertyInfo &ZShadowMesh::GetProperties() const {
    return Info;
}

// 0x00445454: ZShadowMesh::GetObjectId (12 bytes)
TypeID ZShadowMesh::GetObjectId() const {
    return m_Id;
}

// 0x00445460: ZShadowMesh::GetObjectIdAndMask (28 bytes)
void ZShadowMesh::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044547c: ZShadowMesh::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZShadowMesh::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00445488: ZGeomValidator<ZShadowMesh>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZShadowMesh>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044549c: ZFactoryProducer<ZShadowMesh>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZShadowMesh>::Create(ZGEOMCLASSINFO &);

// 0x004454e4: znew_placement<ZShadowMesh, char const*, ZBaseGeom*> (48 bytes)
template ZShadowMesh *znew_placement<ZShadowMesh, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


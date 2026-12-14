#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/scatterobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"

TypeID ZScatterObj::m_Id = 0;
TypeID ZScatterObj::m_Mask = 0;
ZFactoryProducer<ZScatterObj> ZScatterObj_Producer(0x2000ce,
    ZGEOMCLASSINFO("ZScatterObj", sizeof(ZScatterObj), 0, 0x2000ce, 0, "ZSTDOBJ",
        ZGeomValidator<ZScatterObj>::SetTypeIDAndMask, &ZScatterObj::m_Id, &ZScatterObj::m_Mask));
ZGEOMCLASSINFO &ZScatterObj::m_OldClassInfo = ZScatterObj_Producer.m_Data;

// 0x001c6460: ZScatterObj::ZScatterObj (48 bytes)
ZScatterObj::ZScatterObj(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {}

// 0x001c6490: ZScatterObj::~ZScatterObj (36 bytes)
ZScatterObj::~ZScatterObj() {}

// 0x001c64b4: ZScatterObj::~ZScatterObj (52 bytes)

// 0x001c64e8: ZScatterObj::CalcCenSize (240 bytes)
void ZScatterObj::CalcCenSize() {
    if (!PrimHandle()) {
        V3 c;
        V3 s = { 50.0f, 50.0f, 50.0f };
        FillV3(c, 0.0f);
        SetCen(c);
        SetSize(s);
        SetRadius(51.0f);
    } else {
        const SScatterHeader *pHeader = static_cast<const SScatterHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(PrimHandle()));
        SetCen(pHeader->vCen);
        SetSize(pHeader->vSize);
        SetRadius(vlen(pHeader->vSize) + 1.0f);
    }
}

// 0x001c65d8: __static_initialization_and_destruction_0 (340 bytes)

// 0x001c672c: global constructors keyed to ZScatterObj::m_Id (28 bytes)

// 0x001c6748: global destructors keyed to ZScatterObj::m_Id (28 bytes)

// 0x0044537c: ZScatterObj::GetProperties (12 bytes)
const ZPropertyInfo &ZScatterObj::GetProperties() const {
    return Info;
}

// 0x00445388: ZScatterObj::GetObjectId (12 bytes)
TypeID ZScatterObj::GetObjectId() const {
    return m_Id;
}

// 0x00445394: ZScatterObj::GetObjectIdAndMask (28 bytes)
void ZScatterObj::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004453b0: ZScatterObj::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZScatterObj::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004453bc: ZGeomValidator<ZScatterObj>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZScatterObj>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004453d0: ZFactoryProducer<ZScatterObj>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZScatterObj>::Create(ZGEOMCLASSINFO &);

// 0x00445418: znew_placement<ZScatterObj, char const*, ZBaseGeom*> (48 bytes)
template ZScatterObj *znew_placement<ZScatterObj, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


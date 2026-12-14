#include "engine/collision/treecommon.h"
#include "engine/system/_ps2/leadingbits.h"
#include "engine/collision/old/zcollisionboxold.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/geombuffer.h"

// 0x00157b64: TreeGetAllCallBack (52 bytes)
bool TreeGetAllCallBack(uint32 lID, SOctreeChk *pDat) {
    static_cast<STreeGetAll *>(pDat)->Geoms->Add(lID);
    return true;
}

// 0x00157b98: TreeGetRightTypeCallBack (140 bytes)
bool TreeGetRightTypeCallBack(uint32 lID, SOctreeChk *pDat) {
    STreeGetRightType *pDat2 = static_cast<STreeGetRightType *>(pDat);
    ZGeomBuffer *pBuffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *pBaseGeom = pBuffer->GeomRefToBasePtr(lID);
    if (!pBaseGeom)
        return false;
    int32 lOnBits = pDat2->lGeomConMask;
    if (!(pBaseGeom->m_lControl & lOnBits))
        return false;
    if (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))
        return false;
    if (pDat2->pGeomList + pDat2->lNrGeomsInList < pDat2->pGeomListEnd) {
        pDat2->pGeomList[pDat2->lNrGeomsInList] = pBaseGeom;
        pDat2->lNrGeomsInList++;
    }
    return true;
}

// 0x00157c24: SRecurseInfoCompiled::SRecurseInfoCompiled (12 bytes)
SRecurseInfoCompiled::SRecurseInfoCompiled(SExtendedImpactInfo *pImp) {
    fResT = pImp->fPercent;
}

// 0x00157c30: SRecurseInfoCompiled::SRecurseInfoCompiled (20 bytes)
SRecurseInfoCompiled::SRecurseInfoCompiled() {
    fResT = 1.0f;
}

// 0x00157c44: Log2 (24 bytes)
int Log2(uint32 iVal) {
    return ~(ZCountLeadingSignBits(iVal) + 1) & 31;
}


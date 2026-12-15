#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/geombuffer.h"

int g_iDrawStandardObjects;
TypeID ZSTDOBJ::m_Id = 0;
TypeID ZSTDOBJ::m_Mask = 0;
ZFactoryProducer<ZSTDOBJ> ZSTDOBJ_Producer(GEOMCLASS_StdObj,
    ZGEOMCLASSINFO("ZSTDOBJ", sizeof(ZSTDOBJ), 0, GEOMCLASS_StdObj, 0, "ZGEOM",
        ZGeomValidator<ZSTDOBJ>::SetTypeIDAndMask, &ZSTDOBJ::m_Id, &ZSTDOBJ::m_Mask));
ZGEOMCLASSINFO &ZSTDOBJ::m_OldClassInfo = ZSTDOBJ_Producer.m_Data;

// 0x00196a60: ZSTDOBJ::SetInvisible (8 bytes)
// The body is the return and its delay slot only, so the request is ignored.
void ZSTDOBJ::SetInvisible(const bool &invisible) {
}

// 0x00196a68: ZSTDOBJ::GetInvisible (8 bytes)
void ZSTDOBJ::GetInvisible(bool &invisible) {
}

// 0x00196a70: ZSTDOBJ::ZSTDOBJ (48 bytes)
ZSTDOBJ::ZSTDOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
}

// 0x00196aa0: ZSTDOBJ::ZSTDOBJ (48 bytes)

// 0x00196ad0: ZSTDOBJ::~ZSTDOBJ (36 bytes)
ZSTDOBJ::~ZSTDOBJ() {}

// 0x00196af4: ZSTDOBJ::~ZSTDOBJ (36 bytes)

// 0x00196b18: ZSTDOBJ::~ZSTDOBJ (52 bytes)

// 0x00196b4c: ZSTDOBJ::GetBoundTreeType (8 bytes)
eGlobalTreeType ZSTDOBJ::GetBoundTreeType() {
    return GT_StdObjs;
}

// 0x00196b54: ZSTDOBJ::RequestCustomDraw (80 bytes)
bool ZSTDOBJ::RequestCustomDraw() {
    if (GetObjectId() != m_Id)
        m_lGeomControl |= GEOMCTRL_CustomDraw;
    return ZGEOM::RequestCustomDraw();
}

// 0x00196ba4: ZSTDOBJ::DispBound (64 bytes)
void ZSTDOBJ::DispBound(bool OnOff) {
    ZSTDOBJ::Select(OnOff);
    uint16 temp = m_lGeomControl;
    if (!(temp & GEOMCTRL_Shown))
        m_lGeomControl &= ~GEOMCTRL_Display;
}

// 0x00196be4: ZSTDOBJ::Select (64 bytes)
void ZSTDOBJ::Select(bool OnOff) {
    ZGEOM::Select(OnOff);
    uint16 temp = m_lGeomControl;
    if (!(temp & GEOMCTRL_Shown))
        m_lGeomControl &= ~GEOMCTRL_Display;
}

// 0x00196c24: ZSTDOBJ::ChkLineColi (252 bytes)
bool ZSTDOBJ::ChkLineColi(COLI *pColi, bool bWantInvisible) {
    V3 vLineStart;
    V3 vLineDirection;
    SExtendedImpactInfo Impact;

    v3copy(vLineStart, pColi->lp);
    v3copy(vLineDirection, pColi->ln);
    Impact.fPercent = 1.0f;
    Impact.m_HitCache.lIdHi = 0;
    Impact.m_HitCache.lIdLo = 0;
    Impact.m_iColiMaterialDescId = 0;
    if (!ZCollisionBase::s_pCollisionBase->CalcLineCollision(&Impact, BaseGeom(), vLineStart, vLineDirection, pColi->m_bBothSides, -1))
        return false;
    REF rColiRef = ZGeomBuffer::m_Instance->GeomPtrToRef(Impact.pBaseGeom);
    pColi->t = Impact.fPercent;
    v3copy(pColi->cp, Impact.vPosition);
    pColi->ColiRef = rColiRef;
    pColi->m_HitCache.lIdLo = Impact.m_HitCache.lIdLo;
    pColi->m_HitCache.lIdHi = Impact.m_HitCache.lIdHi;
    return true;
}

// 0x00196d20: ZSTDOBJ::ClassInit (56 bytes)
void ZSTDOBJ::ClassInit() {
    if (m_pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent)
        m_pBaseGeom->SetControl(BASEGEOM_UpdateLight, 0);
}

// 0x00196d58: ZSTDOBJ::CalcCenSize (28 bytes)
void ZSTDOBJ::CalcCenSize() {
    m_pBaseGeom->CalcCenSize(true);
}

// 0x00196d74: ZSTDOBJ::CheckBoxInside (72 bytes)
bool ZSTDOBJ::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    return g_pRenderDll->m_pPrimControl->CheckBoxInsidePrim(PrimHandle(), m0, p0, s0);
}

// 0x00196dbc: ZSTDOBJ::CheckPointInside (60 bytes)
bool ZSTDOBJ::CheckPointInside(const float *p0, float fDotDist) const {
    return g_pRenderDll->m_pPrimControl->CheckPointInsidePrim(PrimHandle(), p0, fDotDist);
}

// 0x00196df8: __static_initialization_and_destruction_0 (340 bytes)

// 0x00196f4c: global constructors keyed to g_iDrawStandardObjects (28 bytes)

// 0x00196f68: global destructors keyed to g_iDrawStandardObjects (28 bytes)

// 0x0044231c: ZGeomValidator<ZSTDOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSTDOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442330: ZFactoryProducer<ZSTDOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSTDOBJ>::Create(ZGEOMCLASSINFO &);

template ZSTDOBJ *znew_placement<ZSTDOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


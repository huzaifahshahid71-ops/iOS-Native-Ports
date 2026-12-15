#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/zfactoryproducerpure.h"
#include "engine/geomsbase/zlight.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

template <class T> T *ref_cast(REF ref);
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/listuser.h"

TypeID ZLIGHT::m_Id = 0;
TypeID ZLIGHT::m_Mask = 0;
ZFactoryProducerPure<ZLIGHT> ZLIGHT_Producer(0x80800004,
    ZGEOMCLASSINFO("ZLIGHT", sizeof(ZLIGHT), 0, 0x80800004, 0, "ZGEOM",
        ZGeomValidator<ZLIGHT>::SetTypeIDAndMask, &ZLIGHT::m_Id, &ZLIGHT::m_Mask));
ZGEOMCLASSINFO &ZLIGHT::m_OldClassInfo = ZLIGHT_Producer.m_Data;
TypeID ZSPOTLIGHT::m_Id = 0;
TypeID ZSPOTLIGHT::m_Mask = 0;
ZFactoryProducer<ZSPOTLIGHT> ZSPOTLIGHT_Producer(0x800023,
    ZGEOMCLASSINFO("ZSPOTLIGHT", sizeof(ZSPOTLIGHT), 0, 0x800023, 0, "ZLIGHT",
        ZGeomValidator<ZSPOTLIGHT>::SetTypeIDAndMask, &ZSPOTLIGHT::m_Id, &ZSPOTLIGHT::m_Mask));
ZGEOMCLASSINFO &ZSPOTLIGHT::m_OldClassInfo = ZSPOTLIGHT_Producer.m_Data;
TypeID ZSPOTLIGHTSQUARE::m_Id = 0;
TypeID ZSPOTLIGHTSQUARE::m_Mask = 0;
ZFactoryProducer<ZSPOTLIGHTSQUARE> ZSPOTLIGHTSQUARE_Producer(0x800020,
    ZGEOMCLASSINFO("ZSPOTLIGHTSQUARE", sizeof(ZSPOTLIGHTSQUARE), 0, 0x800020, 0, "ZLIGHT",
        ZGeomValidator<ZSPOTLIGHTSQUARE>::SetTypeIDAndMask, &ZSPOTLIGHTSQUARE::m_Id, &ZSPOTLIGHTSQUARE::m_Mask));
ZGEOMCLASSINFO &ZSPOTLIGHTSQUARE::m_OldClassInfo = ZSPOTLIGHTSQUARE_Producer.m_Data;
TypeID ZOMNILIGHT::m_Id = 0;
TypeID ZOMNILIGHT::m_Mask = 0;
ZFactoryProducer<ZOMNILIGHT> ZOMNILIGHT_Producer(GEOMCLASS_OmniLight,
    ZGEOMCLASSINFO("ZOMNILIGHT", sizeof(ZOMNILIGHT), 0, GEOMCLASS_OmniLight, 0, "ZLIGHT",
        ZGeomValidator<ZOMNILIGHT>::SetTypeIDAndMask, &ZOMNILIGHT::m_Id, &ZOMNILIGHT::m_Mask));
ZGEOMCLASSINFO &ZOMNILIGHT::m_OldClassInfo = ZOMNILIGHT_Producer.m_Data;
TypeID ZUSERLIGHT::m_Id = 0;
TypeID ZUSERLIGHT::m_Mask = 0;
ZFactoryProducer<ZUSERLIGHT> ZUSERLIGHT_Producer(0x8000e6,
    ZGEOMCLASSINFO("ZUSERLIGHT", sizeof(ZUSERLIGHT), 0, 0x8000e6, 0, "ZLIGHT",
        ZGeomValidator<ZUSERLIGHT>::SetTypeIDAndMask, &ZUSERLIGHT::m_Id, &ZUSERLIGHT::m_Mask));
ZGEOMCLASSINFO &ZUSERLIGHT::m_OldClassInfo = ZUSERLIGHT_Producer.m_Data;
TypeID ZGateLightOmni::m_Id = 0;
TypeID ZGateLightOmni::m_Mask = 0;
ZFactoryProducer<ZGateLightOmni> ZGateLightOmni_Producer(0x8000f5,
    ZGEOMCLASSINFO("ZGateLightOmni", sizeof(ZGateLightOmni), 0, 0x8000f5, 0, "ZOMNILIGHT",
        ZGeomValidator<ZGateLightOmni>::SetTypeIDAndMask, &ZGateLightOmni::m_Id, &ZGateLightOmni::m_Mask));
ZGEOMCLASSINFO &ZGateLightOmni::m_OldClassInfo = ZGateLightOmni_Producer.m_Data;
TypeID ZGateLightSpot::m_Id = 0;
TypeID ZGateLightSpot::m_Mask = 0;
ZFactoryProducer<ZGateLightSpot> ZGateLightSpot_Producer(0x8000f9,
    ZGEOMCLASSINFO("ZGateLightSpot", sizeof(ZGateLightSpot), 0, 0x8000f9, 0, "ZSPOTLIGHT",
        ZGeomValidator<ZGateLightSpot>::SetTypeIDAndMask, &ZGateLightSpot::m_Id, &ZGateLightSpot::m_Mask));
ZGEOMCLASSINFO &ZGateLightSpot::m_OldClassInfo = ZGateLightSpot_Producer.m_Data;
TypeID ZGateLightSpotSquare::m_Id = 0;
TypeID ZGateLightSpotSquare::m_Mask = 0;
ZFactoryProducer<ZGateLightSpotSquare> ZGateLightSpotSquare_Producer(0x8000f2,
    ZGEOMCLASSINFO("ZGateLightSpotSquare", sizeof(ZGateLightSpotSquare), 0, 0x8000f2, 0, "ZSPOTLIGHTSQUARE",
        ZGeomValidator<ZGateLightSpotSquare>::SetTypeIDAndMask, &ZGateLightSpotSquare::m_Id, &ZGateLightSpotSquare::m_Mask));
ZGEOMCLASSINFO &ZGateLightSpotSquare::m_OldClassInfo = ZGateLightSpotSquare_Producer.m_Data;

// 0x00183c98: ZLIGHT::GetParentBound (20 bytes)
void ZLIGHT::GetParentBound(bool &parent_bound) {
    // The stored control word is uint32; the original extracts this flag with
    // an arithmetic shift, so the word is interpreted as signed here only.
    parent_bound = (static_cast<int>(m_lLightCon) >> LIGHT_PARENT_BOUND_BIT) & 1;
}

// 0x00183cac: ZLIGHT::SetParentBound (36 bytes)
void ZLIGHT::SetParentBound(const bool &parent_bound) {
    if (parent_bound) {
        m_lLightCon |= LIGHT_PARENT_BOUND;
    } else {
        m_lLightCon &= ~LIGHT_PARENT_BOUND;
    }
}

// 0x00183cd0: ZLIGHT::PostLoad (32 bytes)
// A loaded light refreshes the bounds of the geometry it wraps and reports
// that post-load handling succeeded.
bool ZLIGHT::PostLoad(ISerializerStream &stream) {
    m_pBaseGeom->CalcMaxMin();
    return true;
}

// 0x00183cf0: ZLIGHT::ZLIGHT (92 bytes)
ZLIGHT::ZLIGHT(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
    m_lLightCon = 0;
    m_pExcludeList = 0;
    m_pStaticShadowList = 0;
    if (g_pEngineData->m_bLightDisplay)
        m_lGeomControl |= GEOMCTRL_Display;
}

// 0x00183d4c: ZLIGHT::~ZLIGHT (72 bytes)
ZLIGHT::~ZLIGHT() {
    ActivateStaticShadows(false);
    m_pBaseGeom->LightNotifyPotentialDetachment(false);
}

// 0x00183d94: ZLIGHT::~ZLIGHT (72 bytes)

// 0x00183ddc: ZLIGHT::~ZLIGHT (76 bytes)

// 0x00183e28: ZLIGHT::Activate (244 bytes)
void ZLIGHT::Activate(bool bActive) {
    ZGEOM::Activate(bActive);
    m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    if (m_pBaseGeom->m_uListID) {
        if (bActive) {
            m_pBaseGeom->SetControl(BASEGEOM_UpdateLight | BASEGEOM_LightDirty, BASEGEOM_Inactive);
            CListUser *listUser = g_pEngineData->m_pListUser;
            if (listUser)
                listUser->NotifyAllMembers(m_pBaseGeom);
            ActivateStaticShadows(true);
        } else {
            m_pBaseGeom->SetControl(BASEGEOM_LightDirty | BASEGEOM_Inactive, 0);
            CListUser *listUser = g_pEngineData->m_pListUser;
            if (listUser) {
                m_pBaseGeom->LightNotifyPotentialDetachment(false);
                listUser->NotifyAllMembers(m_pBaseGeom);
            }
            ActivateStaticShadows(false);
        }
    }
}

// 0x00183f1c: ZLIGHT::Enable (68 bytes)
void ZLIGHT::Enable() {
    m_pBaseGeom->SetControl(0, BASEGEOM_LIGHT_OFF);
    m_lLightCon = (m_lLightCon & ~LIGHT_DISABLED) | LIGHT_ATTRIBUTE_CHANGED;
}

// 0x00183f60: ZLIGHT::Disable (60 bytes)
void ZLIGHT::Disable() {
    m_pBaseGeom->SetControl(BASEGEOM_LIGHT_OFF, 0);
    m_lLightCon |= LIGHT_DISABLED | LIGHT_ATTRIBUTE_CHANGED;
}

// 0x00183f9c: ZLIGHT::CopyData (76 bytes)
void ZLIGHT::CopyData(const ZGEOM *Source) {
    m_lLightCon = static_cast<const ZLIGHT *>(Source)->m_lLightCon;
    ZGEOM::CopyData(Source);
    if (g_pEngineData->m_bLightDisplay)
        m_lGeomControl |= GEOMCTRL_Display;
}

// 0x00183fe8: binarySearch (80 bytes)
int binarySearch(const uint32 *sortedArray, int first, int last, REF key) {
    while (first <= last) {
        const int middle = (first + last) / 2;
        if (sortedArray[middle] < key) {
            first = middle + 1;
        } else if (sortedArray[middle] > key) {
            last = middle - 1;
        } else {
            return middle;
        }
    }
    return ~first;
}

// 0x00184038: ZLIGHT::IsGeomExcluded (64 bytes)
bool ZLIGHT::IsGeomExcluded(REF rGeom) const {
    if (m_pExcludeList == 0) {
        return false;
    }
    const uint32 excludedCount = m_pExcludeList[0];
    return binarySearch(m_pExcludeList + 1, 0, excludedCount - 1, rGeom) >= 0;
}

// 0x00184078: ZLIGHT::GetExcludeList (8 bytes)
void ZLIGHT::GetExcludeList(REFTAB32 &rtExcludeList) {
}

// 0x00184080: CmpUint32 (32 bytes)
int CmpUint32(const void *p1, const void *p2) {
    const uint32 left = *static_cast<const uint32 *>(p1);
    const uint32 right = *static_cast<const uint32 *>(p2);
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

// 0x001840a0: ZLIGHT::SetExcludeList (268 bytes)
void ZLIGHT::SetExcludeList(const REFTAB32 &rtExcludeList) {
    uint32 lCount = rtExcludeList.Count();
    if (lCount) {
        m_pExcludeList = new uint32[lCount + 1];
        RefRun run;
        rtExcludeList.RunInitNxtRef(&run);
        REF rGeom = rtExcludeList.RunNxtRef(&run);
        uint32 lIndex = 1;
        while (run._RunPtr) {
            if (ref_cast<ZGEOM>(rGeom)) {
                m_pExcludeList[lIndex++] = rGeom;
            } else {
                lCount--;
            }
            rGeom = rtExcludeList.RunNxtRef(&run);
        }
        m_pExcludeList[0] = lCount;
        qsort(m_pExcludeList + 1, lCount, sizeof(uint32), CmpUint32);
    }
}

// 0x001841ac: ZLIGHT::ActivateStaticShadows (164 bytes)
void ZLIGHT::ActivateStaticShadows(bool bActive) {
    if (m_pStaticShadowList) {
        uint32 lNrShadows = m_pStaticShadowList[0];
        for (uint32 i = 0; i < lNrShadows; i++) {
            ZGEOM *pShadow = ZGEOM::RefToPtr(m_pStaticShadowList[1 + i]);
            if (pShadow) {
                if (bActive) {
                    pShadow->MakeActive();
                } else {
                    pShadow->MakeInactive();
                }
            }
        }
    }
}

// 0x00184250: ZLIGHT::GetStaticShadowList (8 bytes)
void ZLIGHT::GetStaticShadowList(REFTAB32 &rtStaticShadowList) {
}

// 0x00184258: ZLIGHT::SetStaticShadowList (228 bytes)
void ZLIGHT::SetStaticShadowList(const REFTAB32 &rtStaticShadowList) {
    uint32 lCount = rtStaticShadowList.Count();
    if (lCount) {
        uint32 *pList = new uint32[lCount + 1];
        pList[0] = lCount;
        m_pStaticShadowList = pList;
        RefRun run;
        rtStaticShadowList.RunInitNxtRef(&run);
        REF rGeom = rtStaticShadowList.RunNxtRef(&run);
        uint32 lIndex = 1;
        while (run._RunPtr) {
            if (ref_cast<ZGEOM>(rGeom)) {
                m_pStaticShadowList[lIndex++] = rGeom;
            }
            rGeom = rtStaticShadowList.RunNxtRef(&run);
        }
    }
}

// 0x0018433c: ZLIGHT::ClassInit (188 bytes)
void ZLIGHT::ClassInit() {
    m_rMasterLight = 0;
    if (m_pExcludeList) {
        ZBaseGeom *pbgLight = m_pBaseGeom;
        uint32 lCount = m_pExcludeList[0];
        CListUser *pListUser = g_pEngineData->m_pListUser;
        for (uint32 i = 0; i < lCount; i++) {
            REF rGeom = m_pExcludeList[i + 1];
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom) {
                pListUser->DisconnectNodeFromNode(pbgLight, pGeom->m_pBaseGeom);
            }
        }
    }
}

// 0x001843f8: ZLIGHT::DisableParentBoundAdjust (16 bytes)
// A light whose parent-bound flag is clear needs no parent bound adjustment.
// The masked value is compared as a whole because the pinned compiler lowers
// a direct boolean negation of the bit test to a different code sequence.
bool ZLIGHT::DisableParentBoundAdjust() {
    const unsigned int parentBound = m_lLightCon & LIGHT_PARENT_BOUND;
    return parentBound == 0;
}

// 0x00184408: ZLIGHT::CalcCenSize (136 bytes)
void ZLIGHT::CalcCenSize() {
    if (PrimHandle()) {
        g_pRenderDll->m_pPrimControl->CalcPrimCenSize(PrimHandle(), m_pBaseGeom->m_vCen, m_pBaseGeom->m_vSize, true);
        SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
    }
}

// 0x00184490: ZLIGHT::GetBoundTreeType (8 bytes)
eGlobalTreeType ZLIGHT::GetBoundTreeType() {
    return GT_Lights;
}

// 0x00184498: ZLIGHT::MakeLightUnique (136 bytes)
void ZLIGHT::MakeLightUnique() {
    if (!g_pRenderDll->m_pPrimControl->IsPrimUnique(PrimHandle()))
        m_pBaseGeom->SetPrim(g_pRenderDll->m_pPrimControl->CopyPrim(PrimHandle(), 0));
}

// 0x00184520: ZSPOTLIGHT::ZSPOTLIGHT (48 bytes)
ZSPOTLIGHT::ZSPOTLIGHT(const char *Name, ZBaseGeom *pBaseGeom) : ZLIGHT(Name, pBaseGeom) {
}

// 0x00184550: ZSPOTLIGHT::ZSPOTLIGHT (48 bytes)

// 0x00184580: ZSPOTLIGHT::~ZSPOTLIGHT (36 bytes)
ZSPOTLIGHT::~ZSPOTLIGHT() {}

// 0x001845a4: ZSPOTLIGHT::~ZSPOTLIGHT (36 bytes)

// 0x001845c8: ZSPOTLIGHT::~ZSPOTLIGHT (52 bytes)

// 0x001845fc: ZSPOTLIGHT::CopyData (52 bytes)
void ZSPOTLIGHT::CopyData(const ZGEOM *Source) {
    ZLIGHT::CopyData(Source);
    Source->GetObjectId();
}

// 0x00184630: ZSPOTLIGHT::CalcCenSize (300 bytes)
void ZSPOTLIGHT::CalcCenSize() {
    float vMax[3];
    float vMin[3];
    SPrimLightSpot light;
    float vCen[3];
    if (PrimHandle()) {
        g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
        float fCos = fast_cos(light.fFallOff);
        float fRange = light.fFarRange * fCos;
        float fRadius = tanf(light.fFallOff) * fRange;
        zmath::vset(vMax, fRadius, fRadius, light.fFarRange);
        zmath::vset(vMin, -fRadius, -fRadius, 0.0f);
        vCen[0] = vMax[0] + vMin[0];
        vCen[1] = vMax[1] + vMin[1];
        vCen[2] = vMax[2];
        vscalar(vCen, 0.5f);
        SetCen(vCen);
        vsub(vCen, vMax, vCen);
        SetRadius(vlen(vCen) + 1.0f);
        SetSize(vCen);
    }
}

// 0x0018475c: ZSPOTLIGHT::SetMultiplier (160 bytes)
void ZSPOTLIGHT::SetMultiplier(const float fMultiplier) {
    MakeLightUnique();
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    if (light.fMultiplier != fMultiplier) {
        light.fMultiplier = fMultiplier;
        g_pRenderDll->m_pPrimControl->ModifySpotLight(PrimHandle(), &light);
        m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    }
}

// 0x001847fc: ZSPOTLIGHT::SetDiffuseColor (160 bytes)
void ZSPOTLIGHT::SetDiffuseColor(uint32 dwColor) {
    MakeLightUnique();
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    if (light.lDiffuseColor != dwColor) {
        light.lDiffuseColor = dwColor;
        g_pRenderDll->m_pPrimControl->ModifySpotLight(PrimHandle(), &light);
        m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    }
}

// 0x0018489c: ZSPOTLIGHT::GetHotSpotAngle (60 bytes)
float ZSPOTLIGHT::GetHotSpotAngle() const {
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    return light.fHotSpot;
}

// 0x001848d8: ZSPOTLIGHT::GetFallOffAngle (60 bytes)
float ZSPOTLIGHT::GetFallOffAngle() const {
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    return light.fFallOff;
}

// 0x00184914: ZSPOTLIGHT::GetNearRange (60 bytes)
float ZSPOTLIGHT::GetNearRange() const {
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    return light.fNearRange;
}

// 0x00184950: ZSPOTLIGHT::GetFarRange (60 bytes)
float ZSPOTLIGHT::GetFarRange() const {
    SPrimLightSpot light;
    g_pRenderDll->m_pPrimControl->GetSpotLightData(PrimHandle(), &light);
    return light.fFarRange;
}

// 0x0018498c: ZSPOTLIGHTSQUARE::ZSPOTLIGHTSQUARE (48 bytes)
ZSPOTLIGHTSQUARE::ZSPOTLIGHTSQUARE(const char *Name, ZBaseGeom *pBaseGeom) : ZLIGHT(Name, pBaseGeom) {
}

// 0x001849bc: ZSPOTLIGHTSQUARE::ZSPOTLIGHTSQUARE (48 bytes)

// 0x001849ec: ZSPOTLIGHTSQUARE::~ZSPOTLIGHTSQUARE (36 bytes)
ZSPOTLIGHTSQUARE::~ZSPOTLIGHTSQUARE() {}

// 0x00184a10: ZSPOTLIGHTSQUARE::~ZSPOTLIGHTSQUARE (36 bytes)

// 0x00184a34: ZSPOTLIGHTSQUARE::~ZSPOTLIGHTSQUARE (52 bytes)

// 0x00184a68: ZSPOTLIGHTSQUARE::CopyData (52 bytes)
void ZSPOTLIGHTSQUARE::CopyData(const ZGEOM *Source) {
    ZLIGHT::CopyData(Source);
    Source->GetObjectId();
}

// 0x00184a9c: ZSPOTLIGHTSQUARE::CalcCenSize (300 bytes)
void ZSPOTLIGHTSQUARE::CalcCenSize() {
    float vMax[3];
    float vMin[3];
    SPrimLightSpotSquare light;
    float vCen[3];
    if (PrimHandle()) {
        g_pRenderDll->m_pPrimControl->GetSpotLightSquareData(PrimHandle(), &light);
        float fCos = fast_cos(light.fFallOff);
        float fRange = light.fFarRange * fCos;
        float fRadius = tanf(light.fFallOff) * fRange;
        zmath::vset(vMax, fRadius, fRadius, light.fFarRange);
        zmath::vset(vMin, -fRadius, -fRadius, 0.0f);
        vCen[0] = vMax[0] + vMin[0];
        vCen[1] = vMax[1] + vMin[1];
        vCen[2] = vMax[2];
        vscalar(vCen, 0.5f);
        SetCen(vCen);
        vsub(vCen, vMax, vCen);
        SetRadius(vlen(vCen) + 1.0f);
        SetSize(vCen);
    }
}

// 0x00184bc8: ZSPOTLIGHTSQUARE::SetMultiplier (160 bytes)
void ZSPOTLIGHTSQUARE::SetMultiplier(const float fMultiplier) {
    MakeLightUnique();
    SPrimLightSpotSquare light;
    g_pRenderDll->m_pPrimControl->GetSpotLightSquareData(PrimHandle(), &light);
    if (light.fMultiplier != fMultiplier) {
        light.fMultiplier = fMultiplier;
        g_pRenderDll->m_pPrimControl->ModifySpotLightSquare(PrimHandle(), &light);
        m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    }
}

// 0x00184c68: ZSPOTLIGHTSQUARE::SetDiffuseColor (160 bytes)
void ZSPOTLIGHTSQUARE::SetDiffuseColor(uint32 dwColor) {
    MakeLightUnique();
    SPrimLightSpotSquare light;
    g_pRenderDll->m_pPrimControl->GetSpotLightSquareData(PrimHandle(), &light);
    if (light.lDiffuseColor != dwColor) {
        light.lDiffuseColor = dwColor;
        g_pRenderDll->m_pPrimControl->ModifySpotLightSquare(PrimHandle(), &light);
        m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    }
}

// 0x00184d08: ZOMNILIGHT::ZOMNILIGHT (48 bytes)
ZOMNILIGHT::ZOMNILIGHT(const char *Name, ZBaseGeom *pBaseGeom) : ZLIGHT(Name, pBaseGeom) {
}

// 0x00184d38: ZOMNILIGHT::ZOMNILIGHT (48 bytes)

// 0x00184d68: ZOMNILIGHT::~ZOMNILIGHT (36 bytes)
ZOMNILIGHT::~ZOMNILIGHT() {}

// 0x00184d8c: ZOMNILIGHT::~ZOMNILIGHT (36 bytes)

// 0x00184db0: ZOMNILIGHT::~ZOMNILIGHT (52 bytes)

// 0x00184de4: ZOMNILIGHT::SetMultiplier (160 bytes)
void ZOMNILIGHT::SetMultiplier(const float fMultiplier) {
    MakeLightUnique();
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    if (light.fMultiplier != fMultiplier) {
        light.fMultiplier = fMultiplier;
        g_pRenderDll->m_pPrimControl->ModifyOmniLight(PrimHandle(), &light);
        m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
    }
}

// 0x00184e84: ZOMNILIGHT::SetDiffuseColor (148 bytes)
void ZOMNILIGHT::SetDiffuseColor(uint32 dwColor) {
    MakeLightUnique();
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    if (light.lDiffuseColor != dwColor) {
        light.lDiffuseColor = dwColor;
        g_pRenderDll->m_pPrimControl->ModifyOmniLight(PrimHandle(), &light);
    }
}

// 0x00184f18: ZOMNILIGHT::SetNearRange (148 bytes)
void ZOMNILIGHT::SetNearRange(const float fNearRange) {
    MakeLightUnique();
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    if (light.fNearRange != fNearRange) {
        light.fNearRange = fNearRange;
        g_pRenderDll->m_pPrimControl->ModifyOmniLight(PrimHandle(), &light);
    }
}

// 0x00184fac: ZOMNILIGHT::SetFarRange (148 bytes)
void ZOMNILIGHT::SetFarRange(const float fFarRange) {
    MakeLightUnique();
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    if (light.fFarRange != fFarRange) {
        light.fFarRange = fFarRange;
        g_pRenderDll->m_pPrimControl->ModifyOmniLight(PrimHandle(), &light);
    }
}

// 0x00185040: ZOMNILIGHT::GetNearRange (60 bytes)
float ZOMNILIGHT::GetNearRange() const {
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    return light.fNearRange;
}

// 0x0018507c: ZOMNILIGHT::GetFarRange (60 bytes)
float ZOMNILIGHT::GetFarRange() const {
    SPrimLightOmni light;
    g_pRenderDll->m_pPrimControl->GetOmniLightData(PrimHandle(), &light);
    return light.fFarRange;
}

// 0x001850b8: ZUSERLIGHT::ZUSERLIGHT (48 bytes)
ZUSERLIGHT::ZUSERLIGHT(const char *Name, ZBaseGeom *pBaseGeom) : ZLIGHT(Name, pBaseGeom) {
}

// 0x001850e8: ZUSERLIGHT::~ZUSERLIGHT (36 bytes)
ZUSERLIGHT::~ZUSERLIGHT() {}

// 0x0018510c: ZUSERLIGHT::~ZUSERLIGHT (52 bytes)

// 0x00185140: ZUSERLIGHT::CalcCenSize (232 bytes)
void ZUSERLIGHT::CalcCenSize() {
    if (PrimHandle()) {
        float vMax[3];
        float vMin[3];
        float vCen[3];
        zmath::vset(vMax, m_fFarRange, m_fFarRange, m_fFarRange);
        zmath::vset(vMin, -m_fFarRange, -m_fFarRange, -m_fFarRange);
        vadd(vCen, vMax, vMin);
        vscalar(vCen, 0.5f);
        SetCen(vCen);
        vsub(vCen, vMax, vCen);
        SetRadius(vlen(vCen) + 1.0f);
        SetSize(vCen);
    }
}

// 0x00185228: ZGateLightOmni::ZGateLightOmni (104 bytes)
ZGateLightOmni::ZGateLightOmni(const char *Name, ZBaseGeom *pBaseGeom) : ZOMNILIGHT(Name, pBaseGeom), m_RoomsFilter(1, 0), m_Slaves(4, 0), m_Gates(4, 0) {
    m_lType = CLONES;
    m_lFilterType = EXCLUDE;
}

// 0x00185290: ZGateLightOmni::~ZGateLightOmni (180 bytes)
ZGateLightOmni::~ZGateLightOmni() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pSlave = ZGEOM::RefToPtr(rSlave);
            if (pSlave) {
                pSlave->Delete();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x00185400: ZGateLightOmni::ClassInit2 (168 bytes)
void ZGateLightOmni::ClassInit2() {
    REF rMasterLight = GetRef();
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave && pSlave->m_pBaseGeom != m_pBaseGeom) {
                pSlave->m_rMasterLight = rMasterLight;
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x001854a8: ZGateLightOmni::CopyData (464 bytes)
void ZGateLightOmni::CopyData(const ZGEOM *pZSourceGeom) {
    m_lType = CLONES;
    m_lFilterType = EXCLUDE;
    m_RoomsFilter.Clear();
    m_Slaves.Clear();
    m_Gates.Clear();
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        ZGateLightOmni *pSource = static_cast<ZGateLightOmni *>(const_cast<ZGEOM *>(pZSourceGeom));
        m_lType = pSource->m_lType;
        m_lFilterType = pSource->m_lFilterType;
        if (&pSource->m_RoomsFilter) {
            RefRun run;
            pSource->GetRoomsFilter()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_RoomsFilter.Add(rGeom);
                rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            }
        }
        if (&pSource->m_Slaves) {
            RefRun run;
            pSource->GetSlaves()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_Slaves.Add(rGeom);
                rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            }
        }
        if (&pSource->m_Gates) {
            RefRun run;
            pSource->GetGates()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetGates()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_Gates.Add(rGeom);
                rGeom = pSource->GetGates()->RunNxtRef(&run);
            }
        }
    }
    ZOMNILIGHT::CopyData(pZSourceGeom);
}

// 0x00185678: ZGateLightOmni::SetMultiplier (172 bytes)
void ZGateLightOmni::SetMultiplier(const float fMultiplier) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->SetMultiplier(fMultiplier);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZOMNILIGHT::SetMultiplier(fMultiplier);
}

// 0x00185724: ZGateLightOmni::Activate (164 bytes)
void ZGateLightOmni::Activate(bool bActive) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Activate(bActive);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Activate(bActive);
}

// 0x001857c8: ZGateLightOmni::Enable (152 bytes)
void ZGateLightOmni::Enable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Enable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Enable();
}

// 0x00185860: ZGateLightOmni::Disable (152 bytes)
void ZGateLightOmni::Disable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Disable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Disable();
}

// 0x001858f8: ZGateLightOmni::SetPos (20 bytes)
void ZGateLightOmni::SetPos(const float *p0) {
    ZGEOM::SetPos(p0);
}

// 0x0018590c: ZGateLightOmni::SetMat (20 bytes)
void ZGateLightOmni::SetMat(const float *m0) {
    ZGEOM::SetMat(m0);
}

// 0x00185920: ZGateLightOmni::SetMatPos (20 bytes)
void ZGateLightOmni::SetMatPos(const float *m0, const float *p0) {
    ZGEOM::SetMatPos(m0, p0);
}

// 0x00185934: ZGateLightOmni::Display (164 bytes)
void ZGateLightOmni::Display(bool OnOff) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pSlave = ZGEOM::RefToPtr(rSlave);
            if (pSlave) {
                pSlave->Display(OnOff);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZGEOM::Display(OnOff);
}

// 0x001859d8: ZGateLightSpot::ZGateLightSpot (88 bytes)
ZGateLightSpot::ZGateLightSpot(const char *Name, ZBaseGeom *pBaseGeom) : ZSPOTLIGHT(Name, pBaseGeom), m_RoomsFilter(1, 0), m_Slaves(4, 0) {
    m_lType = CLONES;
    m_lFilterType = EXCLUDE;
}

// 0x00185a30: ZGateLightSpot::~ZGateLightSpot (172 bytes)
ZGateLightSpot::~ZGateLightSpot() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pSlave = ZGEOM::RefToPtr(rSlave);
            if (pSlave) {
                pSlave->Delete();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x00185b90: ZGateLightSpot::ClassInit2 (168 bytes)
void ZGateLightSpot::ClassInit2() {
    REF rMasterLight = GetRef();
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave && pSlave->m_pBaseGeom != m_pBaseGeom) {
                pSlave->m_rMasterLight = rMasterLight;
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x00185c38: ZGateLightSpot::CopyData (316 bytes)
void ZGateLightSpot::CopyData(const ZGEOM *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        ZGateLightSpot *pSource = static_cast<ZGateLightSpot *>(const_cast<ZGEOM *>(pZSourceGeom));
        m_lType = pSource->m_lType;
        m_lFilterType = pSource->m_lFilterType;
        m_RoomsFilter.Clear();
        if (&pSource->m_RoomsFilter) {
            RefRun run;
            pSource->GetRoomsFilter()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_RoomsFilter.Add(rGeom);
                rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            }
        }
        m_Slaves.Clear();
        if (&pSource->m_Slaves) {
            RefRun run;
            pSource->GetSlaves()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_Slaves.Add(rGeom);
                rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            }
        }
    }
    ZSPOTLIGHT::CopyData(pZSourceGeom);
}

// 0x00185d74: ZGateLightSpot::SetMultiplier (172 bytes)
void ZGateLightSpot::SetMultiplier(const float fMultiplier) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->SetMultiplier(fMultiplier);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZSPOTLIGHT::SetMultiplier(fMultiplier);
}

// 0x00185e20: ZGateLightSpot::Activate (164 bytes)
void ZGateLightSpot::Activate(bool bActive) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Activate(bActive);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Activate(bActive);
}

// 0x00185ec4: ZGateLightSpot::Enable (152 bytes)
void ZGateLightSpot::Enable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Enable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Enable();
}

// 0x00185f5c: ZGateLightSpot::Disable (152 bytes)
void ZGateLightSpot::Disable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Disable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Disable();
}

// 0x00185ff4: ZGateLightSpot::SetPos (20 bytes)
void ZGateLightSpot::SetPos(const float *p0) {
    ZGEOM::SetPos(p0);
}

// 0x00186008: ZGateLightSpot::SetMat (20 bytes)
void ZGateLightSpot::SetMat(const float *m0) {
    ZGEOM::SetMat(m0);
}

// 0x0018601c: ZGateLightSpot::SetMatPos (20 bytes)
void ZGateLightSpot::SetMatPos(const float *m0, const float *p0) {
    ZGEOM::SetMatPos(m0, p0);
}

// 0x00186030: ZGateLightSpotSquare::ZGateLightSpotSquare (88 bytes)
ZGateLightSpotSquare::ZGateLightSpotSquare(const char *Name, ZBaseGeom *pBaseGeom) : ZSPOTLIGHTSQUARE(Name, pBaseGeom), m_RoomsFilter(1, 0), m_Slaves(4, 0) {
    m_lType = CLONES;
    m_lFilterType = EXCLUDE;
}

// 0x00186088: ZGateLightSpotSquare::~ZGateLightSpotSquare (172 bytes)
ZGateLightSpotSquare::~ZGateLightSpotSquare() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pSlave = ZGEOM::RefToPtr(rSlave);
            if (pSlave) {
                pSlave->Delete();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x001861e8: ZGateLightSpotSquare::ClassInit2 (168 bytes)
void ZGateLightSpotSquare::ClassInit2() {
    REF rMasterLight = GetRef();
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave && pSlave->m_pBaseGeom != m_pBaseGeom) {
                pSlave->m_rMasterLight = rMasterLight;
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
}

// 0x00186290: ZGateLightSpotSquare::CopyData (316 bytes)
void ZGateLightSpotSquare::CopyData(const ZGEOM *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        ZGateLightSpotSquare *pSource = static_cast<ZGateLightSpotSquare *>(const_cast<ZGEOM *>(pZSourceGeom));
        m_lType = pSource->m_lType;
        m_lFilterType = pSource->m_lFilterType;
        m_RoomsFilter.Clear();
        if (&pSource->m_RoomsFilter) {
            RefRun run;
            pSource->GetRoomsFilter()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_RoomsFilter.Add(rGeom);
                rGeom = pSource->GetRoomsFilter()->RunNxtRef(&run);
            }
        }
        m_Slaves.Clear();
        if (&pSource->m_Slaves) {
            RefRun run;
            pSource->GetSlaves()->RunInitNxtRef(&run);
            REF rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            while (run._RunPtr) {
                m_Slaves.Add(rGeom);
                rGeom = pSource->GetSlaves()->RunNxtRef(&run);
            }
        }
    }
    ZSPOTLIGHTSQUARE::CopyData(pZSourceGeom);
}

// 0x001863cc: ZGateLightSpotSquare::SetMultiplier (172 bytes)
void ZGateLightSpotSquare::SetMultiplier(const float fMultiplier) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->SetMultiplier(fMultiplier);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZSPOTLIGHTSQUARE::SetMultiplier(fMultiplier);
}

// 0x00186478: ZGateLightSpotSquare::Activate (164 bytes)
void ZGateLightSpotSquare::Activate(bool bActive) {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Activate(bActive);
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Activate(bActive);
}

// 0x0018651c: ZGateLightSpotSquare::Enable (152 bytes)
void ZGateLightSpotSquare::Enable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Enable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Enable();
}

// 0x001865b4: ZGateLightSpotSquare::Disable (152 bytes)
void ZGateLightSpotSquare::Disable() {
    if (&m_Slaves) {
        RefRun run;
        GetSlaves()->RunInitNxtRef(&run);
        REF rSlave = GetSlaves()->RunNxtRef(&run);
        while (run._RunPtr) {
            ZLIGHT *pSlave = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(rSlave));
            if (pSlave) {
                pSlave->Disable();
            }
            rSlave = GetSlaves()->RunNxtRef(&run);
        }
    }
    ZLIGHT::Disable();
}

// 0x0018664c: ZGateLightSpotSquare::SetPos (20 bytes)
void ZGateLightSpotSquare::SetPos(const float *p0) {
    ZGEOM::SetPos(p0);
}

// 0x00186660: ZGateLightSpotSquare::SetMat (20 bytes)
void ZGateLightSpotSquare::SetMat(const float *m0) {
    ZGEOM::SetMat(m0);
}

// 0x00186674: ZGateLightSpotSquare::SetMatPos (20 bytes)
void ZGateLightSpotSquare::SetMatPos(const float *m0, const float *p0) {
    ZGEOM::SetMatPos(m0, p0);
}

// 0x00186688: __static_initialization_and_destruction_0 (2072 bytes)

// 0x00186ea0: global constructors keyed to ZLIGHT::m_Id (28 bytes)

// 0x00186ebc: global destructors keyed to ZLIGHT::m_Id (28 bytes)

// 0x00440920: ZLIGHT::GetProperties (12 bytes)
const ZPropertyInfo &ZLIGHT::GetProperties() const {
    return Info;
}

// 0x0044092c: ZLIGHT::GetObjectId (12 bytes)
TypeID ZLIGHT::GetObjectId() const {
    return m_Id;
}

// 0x00440938: ZLIGHT::GetObjectIdAndMask (28 bytes)
void ZLIGHT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440954: ZLIGHT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLIGHT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440960: ZLIGHT::SetMultiplier (8 bytes)
// The base light stores no multiplier of its own; lights that can change
// their intensity override this virtual method.
void ZLIGHT::SetMultiplier(const float fMultiplier) {
}

// 0x00440968: ZLIGHT::SetDiffuseColor (8 bytes)
// The base light stores no diffuse color of its own; lights that keep a
// color override this virtual method.
void ZLIGHT::SetDiffuseColor(uint32 dwColor) {
}

// 0x00440970: ZSPOTLIGHT::GetProperties (12 bytes)
const ZPropertyInfo &ZSPOTLIGHT::GetProperties() const {
    return Info;
}

// 0x0044097c: ZSPOTLIGHT::GetObjectId (12 bytes)
TypeID ZSPOTLIGHT::GetObjectId() const {
    return m_Id;
}

// 0x00440988: ZSPOTLIGHT::GetObjectIdAndMask (28 bytes)
void ZSPOTLIGHT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004409a4: ZSPOTLIGHT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSPOTLIGHT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004409b0: ZSPOTLIGHTSQUARE::GetProperties (12 bytes)
const ZPropertyInfo &ZSPOTLIGHTSQUARE::GetProperties() const {
    return Info;
}

// 0x004409bc: ZSPOTLIGHTSQUARE::GetObjectId (12 bytes)
TypeID ZSPOTLIGHTSQUARE::GetObjectId() const {
    return m_Id;
}

// 0x004409c8: ZSPOTLIGHTSQUARE::GetObjectIdAndMask (28 bytes)
void ZSPOTLIGHTSQUARE::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004409e4: ZSPOTLIGHTSQUARE::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSPOTLIGHTSQUARE::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004409f0: ZOMNILIGHT::GetProperties (12 bytes)
const ZPropertyInfo &ZOMNILIGHT::GetProperties() const {
    return Info;
}

// 0x004409fc: ZOMNILIGHT::GetObjectId (12 bytes)
TypeID ZOMNILIGHT::GetObjectId() const {
    return m_Id;
}

// 0x00440a08: ZOMNILIGHT::GetObjectIdAndMask (28 bytes)
void ZOMNILIGHT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440a24: ZOMNILIGHT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZOMNILIGHT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440a30: ZUSERLIGHT::GetProperties (12 bytes)
const ZPropertyInfo &ZUSERLIGHT::GetProperties() const {
    return Info;
}

// 0x00440a3c: ZUSERLIGHT::GetObjectId (12 bytes)
TypeID ZUSERLIGHT::GetObjectId() const {
    return m_Id;
}

// 0x00440a48: ZUSERLIGHT::GetObjectIdAndMask (28 bytes)
void ZUSERLIGHT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440a64: ZUSERLIGHT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZUSERLIGHT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440a70: ZGateLightOmni::GetProperties (12 bytes)
const ZPropertyInfo &ZGateLightOmni::GetProperties() const {
    return Info;
}

// 0x00440a7c: ZGateLightOmni::GetObjectId (12 bytes)
TypeID ZGateLightOmni::GetObjectId() const {
    return m_Id;
}

// 0x00440a88: ZGateLightOmni::GetObjectIdAndMask (28 bytes)
void ZGateLightOmni::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440aa4: ZGateLightOmni::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGateLightOmni::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440ab0: ZGateLightSpot::GetProperties (12 bytes)
const ZPropertyInfo &ZGateLightSpot::GetProperties() const {
    return Info;
}

// 0x00440abc: ZGateLightSpot::GetObjectId (12 bytes)
TypeID ZGateLightSpot::GetObjectId() const {
    return m_Id;
}

// 0x00440ac8: ZGateLightSpot::GetObjectIdAndMask (28 bytes)
void ZGateLightSpot::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440ae4: ZGateLightSpot::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGateLightSpot::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440af0: ZGateLightSpotSquare::GetProperties (12 bytes)
const ZPropertyInfo &ZGateLightSpotSquare::GetProperties() const {
    return Info;
}

// 0x00440afc: ZGateLightSpotSquare::GetObjectId (12 bytes)
TypeID ZGateLightSpotSquare::GetObjectId() const {
    return m_Id;
}

// 0x00440b08: ZGateLightSpotSquare::GetObjectIdAndMask (28 bytes)
void ZGateLightSpotSquare::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440b24: ZGateLightSpotSquare::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGateLightSpotSquare::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440b30: ZGeomValidator<ZLIGHT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLIGHT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440b44: ZGeomValidator<ZSPOTLIGHT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSPOTLIGHT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440b58: ZGeomValidator<ZSPOTLIGHTSQUARE>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSPOTLIGHTSQUARE>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440b6c: ZGeomValidator<ZOMNILIGHT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZOMNILIGHT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440b80: ZGeomValidator<ZUSERLIGHT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZUSERLIGHT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440b94: ZGeomValidator<ZGateLightOmni>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGateLightOmni>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440ba8: ZGeomValidator<ZGateLightSpot>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGateLightSpot>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440bbc: ZGeomValidator<ZGateLightSpotSquare>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGateLightSpotSquare>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440bd0: ZFactoryProducerPure<ZLIGHT>::Create (8 bytes)
template ZGEOM *ZFactoryProducerPure<ZLIGHT>::Create(ZGEOMCLASSINFO &);

// 0x00440bd8: ZFactoryProducer<ZSPOTLIGHT>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSPOTLIGHT>::Create(ZGEOMCLASSINFO &);

// 0x00440c20: ZFactoryProducer<ZSPOTLIGHTSQUARE>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSPOTLIGHTSQUARE>::Create(ZGEOMCLASSINFO &);

// 0x00440c68: ZFactoryProducer<ZOMNILIGHT>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZOMNILIGHT>::Create(ZGEOMCLASSINFO &);

// 0x00440cb0: ZFactoryProducer<ZUSERLIGHT>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZUSERLIGHT>::Create(ZGEOMCLASSINFO &);

// 0x00440cf8: ZFactoryProducer<ZGateLightOmni>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZGateLightOmni>::Create(ZGEOMCLASSINFO &);

// 0x00440d40: ZFactoryProducer<ZGateLightSpot>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZGateLightSpot>::Create(ZGEOMCLASSINFO &);

// 0x00440d88: ZFactoryProducer<ZGateLightSpotSquare>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZGateLightSpotSquare>::Create(ZGEOMCLASSINFO &);

template ZSPOTLIGHT *znew_placement<ZSPOTLIGHT, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZSPOTLIGHTSQUARE *znew_placement<ZSPOTLIGHTSQUARE, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZOMNILIGHT *znew_placement<ZOMNILIGHT, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZUSERLIGHT *znew_placement<ZUSERLIGHT, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00440e90: znew_placement<ZGateLightOmni, char const*, ZBaseGeom*> (48 bytes)
template ZGateLightOmni *znew_placement<ZGateLightOmni, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00440ec0: znew_placement<ZGateLightSpot, char const*, ZBaseGeom*> (48 bytes)
template ZGateLightSpot *znew_placement<ZGateLightSpot, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00440ef0: znew_placement<ZGateLightSpotSquare, char const*, ZBaseGeom*> (48 bytes)
template ZGateLightSpotSquare *znew_placement<ZGateLightSpotSquare, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


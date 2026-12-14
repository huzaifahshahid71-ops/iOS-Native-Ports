#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/replaceable.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

TypeID ZENVIRONMENT::m_Id = 0;
TypeID ZENVIRONMENT::m_Mask = 0;
ZFactoryProducer<ZENVIRONMENT> ZENVIRONMENT_Producer(0x80000d,
    ZGEOMCLASSINFO("ZENVIRONMENT", sizeof(ZENVIRONMENT), 0, 0x80000d, 0, "ZLIGHT",
        ZGeomValidator<ZENVIRONMENT>::SetTypeIDAndMask, &ZENVIRONMENT::m_Id, &ZENVIRONMENT::m_Mask));
ZGEOMCLASSINFO &ZENVIRONMENT::m_OldClassInfo = ZENVIRONMENT_Producer.m_Data;

// 0x00179e68: ZENVIRONMENT::GetAmbientEnable (20 bytes)
void ZENVIRONMENT::GetAmbientEnable(bool &p) {
    // The stored control word is uint32; the original extracts this flag with
    // an arithmetic shift, so the word is interpreted as signed here only.
    p = (static_cast<int>(m_lLightCon) >> LIGHT_AMBIENT_ENABLE_BIT) & 1;
}

// 0x00179e7c: ZENVIRONMENT::SetAmbientEnable (36 bytes)
void ZENVIRONMENT::SetAmbientEnable(const bool &enabled) {
    if (enabled)
        m_lLightCon |= 1 << LIGHT_AMBIENT_ENABLE_BIT;
    else
        m_lLightCon &= ~(1 << LIGHT_AMBIENT_ENABLE_BIT);
}

// 0x00179ea0: ZENVIRONMENT::GetFogEnable (20 bytes)
void ZENVIRONMENT::GetFogEnable(bool &p) {
    // Fetched with an arithmetic shift on the uint32 control word, so the
    // word is read as signed for this flag extraction only.
    p = (static_cast<int>(m_lLightCon) >> LIGHT_FOG_ENABLE_BIT) & 1;
}

// 0x00179eb4: ZENVIRONMENT::SetFogEnable (36 bytes)
void ZENVIRONMENT::SetFogEnable(const bool &enabled) {
    if (enabled)
        m_lLightCon |= 1 << LIGHT_FOG_ENABLE_BIT;
    else
        m_lLightCon &= ~(1 << LIGHT_FOG_ENABLE_BIT);
}

// 0x00179ed8: ZENVIRONMENT::_GetCharacterLight (20 bytes)
void ZENVIRONMENT::_GetCharacterLight(bool &p) {
    // Extracted with an arithmetic shift like the other light flags, so the
    // uint32 control word is read as signed for this test only.
    p = (static_cast<int>(m_lLightCon) >> LIGHT_CHARACTER_LIGHT_BIT) & 1;
}

// 0x00179eec: ZENVIRONMENT::_SetCharacterLight (36 bytes)
void ZENVIRONMENT::_SetCharacterLight(const bool &enabled) {
    if (enabled)
        m_lLightCon |= 1 << LIGHT_CHARACTER_LIGHT_BIT;
    else
        m_lLightCon &= ~(1 << LIGHT_CHARACTER_LIGHT_BIT);
}

// 0x00179f10: ZENVIRONMENT::_GetCharacterShadow (20 bytes)
void ZENVIRONMENT::_GetCharacterShadow(bool &p) {
    // Shadow is the next light-control flag after character light and is
    // extracted the same way, with an arithmetic shift on the stored word.
    p = (static_cast<int>(m_lLightCon) >> LIGHT_CHARACTER_SHADOW_BIT) & 1;
}

// 0x00179f24: ZENVIRONMENT::_SetCharacterShadow (48 bytes)
void ZENVIRONMENT::_SetCharacterShadow(const bool &enabled) {
    if (enabled)
        m_lLightCon |= 1 << LIGHT_CHARACTER_SHADOW_BIT;
    else
        m_lLightCon &= ~(1 << LIGHT_CHARACTER_SHADOW_BIT);
}

// 0x00179f54: ZENVIRONMENT::ZENVIRONMENT (64 bytes)
ZENVIRONMENT::ZENVIRONMENT(const char *Name, ZBaseGeom *pBaseGeom) : ZLIGHT(Name, pBaseGeom) {
    m_lLightCon = (1 << LIGHT_AMBIENT_ENABLE_BIT) | (1 << LIGHT_FOG_ENABLE_BIT);
    m_pCharacterLight = this;
    m_pCharacterShadow = this;
}

// 0x00179f94: ZENVIRONMENT::~ZENVIRONMENT (36 bytes)
ZENVIRONMENT::~ZENVIRONMENT() {}

// 0x00179fb8: ZENVIRONMENT::~ZENVIRONMENT (52 bytes)

// 0x00179fec: ZENVIRONMENT::CopyData (20 bytes)
void ZENVIRONMENT::CopyData(const ZGEOM *Source) {
    ZLIGHT::CopyData(Source);
}

// 0x0017a000: ZENVIRONMENT::ClassInit (360 bytes)
OBM_FN void ZENVIRONMENT::ClassInit() {
    if (!(m_lLightCon & ((1 << LIGHT_CHARACTER_LIGHT_BIT) | (1 << LIGHT_CHARACTER_SHADOW_BIT)))) {
        ZGEOM *pEnvLight;
        ZBaseGeom *pContinue = 0;

        while ((pEnvLight = Parent()->FindGeom("*_env_character*", pContinue)) != 0) {
            if (pEnvLight->Parent() == Parent() && (pEnvLight->GetObjectId() & m_Mask) == m_Id) {
                ZENVIRONMENT *pEnvironment = static_cast<ZENVIRONMENT *>(pEnvLight);
                if (pEnvironment->m_lLightCon & (1 << LIGHT_CHARACTER_LIGHT_BIT))
                    m_pCharacterLight = pEnvironment;
                if (pEnvironment->m_lLightCon & (1 << LIGHT_CHARACTER_SHADOW_BIT))
                    m_pCharacterShadow = pEnvironment;
            }
            pContinue = pEnvLight->BaseGeom();
        }
        if (!m_OnColor || !m_OffColor) {
            SPrimLightEnvironment PrimLight;
            g_pRenderDll->m_pPrimControl->GetEnvironmentLightData(PrimHandle(), &PrimLight);
            if (!m_OnColor)
                m_OnColor = PrimLight.lDiffuseColor;
            if (!m_OnBackColor)
                m_OnBackColor = PrimLight.lDiffuseColorBack;
            if (!m_OffColor)
                m_OffColor = PrimLight.lDiffuseColor;
            if (!m_OffBackColor)
                m_OffBackColor = PrimLight.lDiffuseColorBack;
        }
    }
}

// 0x0017a168: ZENVIRONMENT::DisableParentBoundAdjust (8 bytes)
bool ZENVIRONMENT::DisableParentBoundAdjust() {
    return false;
}

// 0x0017a170: ZENVIRONMENT::CalcCenSize (88 bytes)
void ZENVIRONMENT::CalcCenSize() {
    V3 zero;
    vreset(zero);
    SetCen(zero);
    SetSize(zero);
    SetRadius(0.0f);
}

// 0x0017a1c8: ZENVIRONMENT::SetMultiplier (148 bytes)
void ZENVIRONMENT::SetMultiplier(const float fMultiplier) {
    MakeLightUnique();
    SPrimLightEnvironment light;
    g_pRenderDll->m_pPrimControl->GetEnvironmentLightData(PrimHandle(), &light);
    light.fMultiplier = fMultiplier;
    g_pRenderDll->m_pPrimControl->ModifyEnvironment(PrimHandle(), &light);
    m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
}

// 0x0017a25c: ZENVIRONMENT::SetDiffuseColor (148 bytes)
void ZENVIRONMENT::SetDiffuseColor(uint32 dwColor) {
    MakeLightUnique();
    SPrimLightEnvironment light;
    g_pRenderDll->m_pPrimControl->GetEnvironmentLightData(PrimHandle(), &light);
    light.lDiffuseColor = dwColor;
    g_pRenderDll->m_pPrimControl->ModifyEnvironment(PrimHandle(), &light);
    m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
}

// 0x0017a2f0: ZENVIRONMENT::SetDiffuseColor (184 bytes)
void ZENVIRONMENT::SetDiffuseColor(uint32 dwColor, uint32 dwBackColor) {
    MakeLightUnique();
    SPrimLightEnvironment light;
    memset(&light, 0, sizeof(light));
    g_pRenderDll->m_pPrimControl->GetEnvironmentLightData(PrimHandle(), &light);
    light.lDiffuseColor = dwColor;
    light.lDiffuseColorBack = dwBackColor;
    g_pRenderDll->m_pPrimControl->ModifyEnvironment(PrimHandle(), &light);
    m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
}

// 0x0017a3a8: ZENVIRONMENT::ToggleColor (48 bytes)
void ZENVIRONMENT::ToggleColor(bool bOn) {
    if (bOn)
        SetDiffuseColor(m_OnColor, m_OnBackColor);
    else
        SetDiffuseColor(m_OffColor, m_OffBackColor);
}

// 0x0017a3d8: __static_initialization_and_destruction_0 (340 bytes)

// 0x0017a52c: global constructors keyed to ZENVIRONMENT::m_Id (28 bytes)

// 0x0017a548: global destructors keyed to ZENVIRONMENT::m_Id (28 bytes)

// 0x004402bc: ZENVIRONMENT::GetProperties (12 bytes)
const ZPropertyInfo &ZENVIRONMENT::GetProperties() const {
    return Info;
}

// 0x004402c8: ZENVIRONMENT::GetObjectId (12 bytes)
TypeID ZENVIRONMENT::GetObjectId() const {
    return m_Id;
}

// 0x004402d4: ZENVIRONMENT::GetObjectIdAndMask (28 bytes)
void ZENVIRONMENT::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004402f0: ZENVIRONMENT::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZENVIRONMENT::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004402fc: ZGeomValidator<ZENVIRONMENT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZENVIRONMENT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440310: ZFactoryProducer<ZENVIRONMENT>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZENVIRONMENT>::Create(ZGEOMCLASSINFO &);

template ZENVIRONMENT *znew_placement<ZENVIRONMENT, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


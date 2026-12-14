#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/infodisplay.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/hm3items.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/wingfx.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/osd.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/sounddefowner.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/replaceable.h"

ZROUTCLASSINFO ZWINGROUP_WeaponDisplay_ClassInfo("ZWINGROUP_WeaponDisplay", sizeof(ZWeaponDisplay), 0, "WeaponDisplay", "ZWINGROUP", 0, ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZWeaponDisplay> ZWeaponDisplay_Producer("ZWINGROUP_WeaponDisplay", ZWINGROUP_WeaponDisplay_ClassInfo);
ZFactoryProducer<ZWeaponDisplay> ZWeaponDisplay_Producer2("WeaponDisplay", ZWINGROUP_WeaponDisplay_ClassInfo);
ZROUTCLASSINFO ZWINGROUP_InfoDisplay_ClassInfo("ZWINGROUP_InfoDisplay", sizeof(ZInfoDisplay), 0, "InfoDisplay", "ZWINGROUP", 0, ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZInfoDisplay> ZInfoDisplay_Producer("ZWINGROUP_InfoDisplay", ZWINGROUP_InfoDisplay_ClassInfo);
ZFactoryProducer<ZInfoDisplay> ZInfoDisplay_Producer2("InfoDisplay", ZWINGROUP_InfoDisplay_ClassInfo);

template <>
void ISerializerStream::Exchange<ZCHAROBJ>(const char *name, ZCHAROBJ &data);
template <>
void ISerializerStream::Exchange<ZWINPIC>(const char *name, ZWINPIC &data);
template <>
void ISerializerStream::Exchange<ZCHAROBJ>(ZToken token, ZCHAROBJ &data);
template <>
void ISerializerStream::Exchange<ZWINPIC>(ZToken token, ZWINPIC &data);

// 0x003b27c0: ZSimpleDisplay::ZSimpleDisplay (104 bytes)
ZSimpleDisplay::ZSimpleDisplay() : m_bAutoFadeout(true) {
    m_fTargetVisibility = 0.0f;
    m_fCurrentVisibility = 0.0f;
    m_fDisplayTime = 0.0f;
    m_fShowTime = 0.0f;
    m_bShow = false;
    m_bFadingIn = false;
    m_bFadingOut = false;
    m_bClearing = false;
}

// 0x003b2828: ZSimpleDisplay::GetrText (12 bytes)
void ZSimpleDisplay::GetrText(REF &) {
    ZDebugBreak();
}

// 0x003b2834: ZSimpleDisplay::SetrText (12 bytes)
void ZSimpleDisplay::SetrText(const REF &ref) {
    m_rText = ref;
}

// 0x003b2840: ZSimpleDisplay::GetrTextOutline (12 bytes)
void ZSimpleDisplay::GetrTextOutline(REF &) {
    ZDebugBreak();
}

// 0x003b284c: ZSimpleDisplay::SetrTextOutline (12 bytes)
void ZSimpleDisplay::SetrTextOutline(const REF &ref) {
    m_rTextOutline = ref;
}

// 0x003b2858: ZSimpleDisplay::Init (40 bytes)
void ZSimpleDisplay::Init() {
    CWinEvent<ZWINGROUP>::Init();
    m_rSymbol = 0;
}

// 0x003b2880: ZSimpleDisplay::CopyData (20 bytes)
void ZSimpleDisplay::CopyData(ZEventBase *pSource) {
    ZSimpleDisplay *pDisplay = static_cast<ZSimpleDisplay *>(pSource);
    m_rText = pDisplay->m_rText;
    m_rTextOutline = pDisplay->m_rTextOutline;
}

// 0x003b2894: ZSimpleDisplay::Init2 (396 bytes)
void ZSimpleDisplay::Init2() {
    GetSystem()->GetGfxHandler();
    CComRead rFontsGroup(g_pEngineData->GetSceneCom(), "FontsGroup");
    ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rFontsGroup));
    pGroup->FindGeom("Text", 0);
    pGroup->FindGeom("Text", 0);
    m_pCurrentTextFront = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rText));
    m_pCurrentTextOutline = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rTextOutline));
    m_pCurrentTextFront->SetAlpha(0);
    m_pCurrentTextOutline->SetAlpha(0);
    m_pCurrentTextFront->SetPriority(0xd);
    m_pCurrentTextOutline->SetPriority(0xc);
    m_pCurrentTextFront->ClearScalePS2_512_448();
    m_pCurrentTextOutline->ClearScalePS2_512_448();
    m_szTargetText.clean();
    m_iTargetColor = 0;
    m_fTargetTime = 0.0f;
    pGroup = static_cast<ZGROUP *>(m_pBaseGeom);
    pGroup->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
}

// 0x003b2a20: ZSimpleDisplay::End (8 bytes)
void ZSimpleDisplay::End() {}

// 0x003b2a28: ZSimpleDisplay::FrameUpdate (256 bytes)
void ZSimpleDisplay::FrameUpdate() {
    if (UpdateFades(m_bFadingIn, m_bFadingOut, m_fDisplayTime, m_fShowTime, m_fTargetVisibility, m_fCurrentVisibility)) {
        m_pCurrentTextFront->SetAlpha(static_cast<uint8>(m_fCurrentVisibility * 254.0f));
        m_pCurrentTextOutline->SetAlpha(static_cast<uint8>(m_fCurrentVisibility * 254.0f));
    } else {
        m_pCurrentTextFront->Clear();
        m_pCurrentTextOutline->Clear();
    }
    if (AllClear()) {
        DeactivateFrameUpdate();
    }
}

// 0x003b2b28: ZSimpleDisplay::AllClear (48 bytes)
bool ZSimpleDisplay::AllClear() {
    if (m_fCurrentVisibility == 0.0f) {
        if (m_szTargetText.empty()) {
            return true;
        }
    }
    return false;
}

// 0x003b2b58: ZSimpleDisplay::UpdateFades (548 bytes)
OBM_FN bool ZSimpleDisplay::UpdateFades(bool &bFadingIn, bool &bFadingOut, float &fDisplayTime, float &fShowTime, float &fTargetVisibility, float &fCurrentVisibility) {
    if (fDisplayTime != 0.0f) {
        if (g_pSysInterface->FrameTime - fShowTime >= fDisplayTime) {
            fDisplayTime = 0.0f;
            bFadingIn = false;
            bFadingOut = true;
            fTargetVisibility = 0.0f;
        }
    }
    if (bFadingIn) {
        if (fCurrentVisibility < fTargetVisibility) {
            fCurrentVisibility += g_pSysInterface->m_fActualTimeDelta * 2.0f + fast_sin(fCurrentVisibility * 1.5707964f) * 0.1f;
            if (fTargetVisibility < fCurrentVisibility) {
                fCurrentVisibility = fTargetVisibility;
            }
        } else {
            bFadingIn = false;
            fTargetVisibility = 1.0f;
        }
        return true;
    }
    if (bFadingOut) {
        if (g_pSysInterface->FrameTime - fShowTime > 2) {
            if (fCurrentVisibility > fTargetVisibility) {
                fCurrentVisibility -= g_pSysInterface->m_fActualTimeDelta * 5.0f;
                if (fCurrentVisibility < fTargetVisibility) {
                    fCurrentVisibility = fTargetVisibility;
                }
            }
            if (fCurrentVisibility == fTargetVisibility) {
                bFadingOut = false;
                if (fTargetVisibility == 0.0f) {
                    if (m_szTargetText.empty()) {
                        return false;
                    }
                    SetColor(m_iTargetColor);
                    SetText(m_szTargetText.c_str(), m_fTargetTime);
                    m_fTargetTime = 0.0f;
                }
            }
        }
    }
    return true;
}

// 0x003b2d7c: ZSimpleDisplay::ChangeText (88 bytes)
void ZSimpleDisplay::ChangeText(zstring szText, int32 iColor, float fTime) {
    m_szTargetText = szText;
    m_iTargetColor = iColor;
    m_fTargetTime = fTime;
    ClearText();
    ActivateFrameUpdate(false);
}

// 0x003b2dd4: ZSimpleDisplay::SetText (260 bytes)
void ZSimpleDisplay::SetText(const char *pText, float fTime) {
    if (m_bShow) {
        if (pText == 0 || strcmp(pText, "") == 0) {
            m_fShowTime = 0.0f;
            m_fTargetVisibility = 0.0f;
            m_bFadingOut = true;
            return;
        }
    }
    m_bClearing = false;
    m_pCurrentTextFront->SetText(pText);
    m_pCurrentTextOutline->SetText(pText);
    m_fDisplayTime = fTime;
    m_fShowTime = g_pSysInterface->FrameTime;
    m_fCurrentVisibility = 0.0f;
    m_bShow = true;
    m_bFadingIn = true;
    m_fTargetVisibility = 1.0f;
    ActivateFrameUpdate(true);
}

// 0x003b2ed8: ZSimpleDisplay::ClearText (24 bytes)
void ZSimpleDisplay::ClearText() {
    m_bClearing = true;
    m_fShowTime = 0.0f;
    m_fTargetVisibility = 0.0f;
    m_bFadingOut = true;
}

// 0x003b2ef0: ZSimpleDisplay::SetColor (40 bytes)
void ZSimpleDisplay::SetColor(int32 lColor) {
    m_pCurrentTextFront->SetColor(lColor);
}

// 0x003b2f18: ZSimpleDisplay::Draw (196 bytes)
void ZSimpleDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    if (!m_bShow) {
        return;
    }
    float m[12];
    mreset(m);
    m_pCurrentTextFront->Draw(pDrawBuffer, pCameraSpace, m, p0);
    float v[3];
    v[0] = p0[0] + 1.0f;
    v[1] = p0[1] + 1.0f;
    v[2] = p0[2];
    m_pCurrentTextOutline->Draw(pDrawBuffer, pCameraSpace, m, v);
}

// 0x003b2fdc: ZSimpleDisplay::SetModified (52 bytes)
void ZSimpleDisplay::SetModified(bool bModified) {
    m_pCurrentTextFront->SetModified(bModified);
    m_pCurrentTextOutline->SetModified(bModified);
}

// 0x003b3010: ZWeaponDisplay::ZWeaponDisplay (72 bytes)
ZWeaponDisplay::ZWeaponDisplay() {
    m_bShowWeapon = false;
    m_bShowBulletInfo = false;
    m_lNumBullets = -1;
    m_lNumSpareBullets = -1;
    m_fBeltFeedAdd = 0.0f;
}

// 0x003b3058: ZWeaponDisplay::CopyData (72 bytes)
void ZWeaponDisplay::CopyData(ZEventBase *pSource) {
    ZSimpleDisplay::CopyData(pSource);
    ZWeaponDisplay *pDisplay = static_cast<ZWeaponDisplay *>(pSource);
    m_rBulletInfo = pDisplay->m_rBulletInfo;
    m_rBulletInfoOutline = pDisplay->m_rBulletInfoOutline;
    m_rItemFrameLarge = pDisplay->m_rItemFrameLarge;
}

// 0x003b30a0: ZWeaponDisplay::Init2 (308 bytes)
void ZWeaponDisplay::Init2() {
    ZSimpleDisplay::Init2();
    m_bAutoFadeout = false;
    m_pBulletInfoFront = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rBulletInfo));
    m_pBulletInfoOutline = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rBulletInfoOutline));
    m_pItemFrameLarge = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rItemFrameLarge));
    m_pBulletInfoFront->SetAlpha(0);
    m_pBulletInfoOutline->SetAlpha(0);
    m_pItemFrameLarge->SetAlpha(0xfe);
    m_pBulletInfoFront->SetPriority(0xd);
    m_pBulletInfoOutline->SetPriority(0xc);
    m_pBulletInfoFront->ClearScalePS2_512_448();
    m_pBulletInfoOutline->ClearScalePS2_512_448();
    m_pItemFrameLarge->ClearScalePS2_512_448();
    m_pCurrentTextFront->SetAlignment(ALIGNFLAG_RIGHT);
    m_pCurrentTextOutline->SetAlignment(ALIGNFLAG_RIGHT);
    m_pBulletInfoFront->SetAlignment(ALIGNFLAG_RIGHT);
    m_pBulletInfoOutline->SetAlignment(ALIGNFLAG_RIGHT);
}

// 0x003b31d4: ZWeaponDisplay::PostInit (8 bytes)
void ZWeaponDisplay::PostInit() {}

// 0x003b31dc: ZWeaponDisplay::FrameUpdate (128 bytes)
void ZWeaponDisplay::FrameUpdate() {
    ZSimpleDisplay::FrameUpdate();
    m_pBulletInfoFront->SetAlpha(static_cast<uint8>(m_fCurrentVisibility * 254.0f));
    m_pBulletInfoOutline->SetAlpha(static_cast<uint8>(m_fCurrentVisibility * 254.0f));
}

// 0x003b325c: ZWeaponDisplay::Draw (676 bytes)
OBM_FN void ZWeaponDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    if (!m_bShowWeapon) {
        return;
    }
    float m[12];
    mreset(m);
    V3 p1;
    p1[0] = p0[0] - 26.0f - 10.0f;
    p1[1] = p0[1] - 2.0f;
    p1[2] = p0[2];
    m_pItemFrameLarge->Draw(pDrawBuffer, pCameraSpace, m, p1);
    if (m_bShowBulletInfo) {
        V3 p2;
        p1[0] = p0[0] + 85.0f - 10.0f - m_fBeltFeedAdd;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pCurrentTextFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pCurrentTextOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
        p1[0] = p0[0] + 122.0f;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pBulletInfoFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pBulletInfoOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
    } else {
        V3 p2;
        p1[0] = p0[0] + 122.0f;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pCurrentTextFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pCurrentTextOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
    }
}

// 0x003b3500: ZWeaponDisplay::SetCurrentItem (304 bytes)
void ZWeaponDisplay::SetCurrentItem(EHM3ItemType itemType, bool bLarge) {
    char szName[256];
    sprintf(szName, "AllLevels/Items/%s/Shortname", ZHM3ItemTool::GetHM3ItemName(itemType));
    SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szName), 0.0f);
    m_bShowWeapon = true;
    m_fBeltFeedAdd = 0.0f;
    m_bShowBulletInfo = false;
    switch (itemType) {
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_HeartAttack_01:
    case eHM3CC_Syringe_Poison_01: {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            UpdateWeaponBullets(pLevelControl->GetSyringeUsed(itemType), 0);
        }
        break;
    }
    }
    if (ZHM3ItemTool::IsCustomWeapon(itemType)) {
        ZWeaponUpgradeUtils utils;
        if (utils.IsUpgradeEquipped(itemType, UT_BeltFeeding)) {
            m_fBeltFeedAdd = 10.0f;
        }
    }
}

// 0x003b3630: ZWeaponDisplay::UpdateWeaponBullets (192 bytes)
void ZWeaponDisplay::UpdateWeaponBullets(int32 lNumBullets, int32 lNumSpareBullets) {
    m_bShowBulletInfo = true;
    if (m_lNumBullets == lNumBullets && m_lNumSpareBullets == lNumSpareBullets) {
        return;
    }
    zstring szText;
    szText.format("%d/%d", lNumBullets, lNumSpareBullets);
    m_pBulletInfoFront->SetText(szText.c_str());
    m_pBulletInfoOutline->SetText(szText.c_str());
    m_lNumBullets = lNumBullets;
    m_lNumSpareBullets = lNumSpareBullets;
}

// 0x003b36f0: ZWeaponDisplay::ClearWeapon (44 bytes)
void ZWeaponDisplay::ClearWeapon() {
    ClearText();
    m_bShowWeapon = false;
    m_bShowBulletInfo = false;
}

// 0x003b371c: ZWeaponDisplay::SetModified (88 bytes)
void ZWeaponDisplay::SetModified(bool bModified) {
    ZSimpleDisplay::SetModified(true);
    m_pItemFrameLarge->SetModified();
    m_pBulletInfoFront->SetModified();
    m_pBulletInfoOutline->SetModified();
}

// 0x003b3774: ZSimpleDisplay::LoadSave (616 bytes)
void ZSimpleDisplay::LoadSave(ISerializerStream &stream, const bool isSaving) {
    stream.Exchange("m_pCurrentTextFront", *m_pCurrentTextFront);
    stream.Exchange("m_pCurrentTextOutline", *m_pCurrentTextOutline);
    stream.Exchange("m_bShow", m_bShow);
    stream.Exchange("m_fTargetVisibility", m_fTargetVisibility);
    stream.Exchange("m_bFadingOut", m_bFadingOut);
    stream.Exchange("m_bFadingIn", m_bFadingIn);
    stream.Exchange("m_fShowTime", m_fShowTime);
    stream.Exchange("m_bClearing", m_bClearing);
    stream.Exchange("m_fCurrentVisibility", m_fCurrentVisibility);
    stream.Exchange("m_fTargetVisibility", m_fTargetVisibility);
    stream.Exchange("m_iTargetColor", m_iTargetColor);
    stream.Exchange("m_fTargetTime", m_fTargetTime);
    stream.Exchange("m_rText", m_rText);
    stream.Exchange("m_rTextOutline", m_rTextOutline);
    stream.Exchange("m_rSymbol", m_rSymbol);
    stream.Exchange("m_bAutoFadeout", m_bAutoFadeout);
    const char *szText = m_szTargetText.c_str();
    stream.Exchange("m_szTargetText", szText);
    m_szTargetText = szText;
    szText = m_sTotalString.c_str();
    stream.Exchange("m_sTotalString", szText);
    m_sTotalString = szText;
    stream.Exchange("m_rFont", m_rFont);
    stream.Exchange("m_fDisplayTime", m_fDisplayTime);
}

// 0x003b39dc: ZWeaponDisplay::LoadSave (152 bytes)
void ZWeaponDisplay::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZSimpleDisplay::LoadSave(stream, isSaving);
    stream.Exchange("m_pBulletInfoFront", *m_pBulletInfoFront);
    stream.Exchange("m_pBulletInfoOutline", *m_pBulletInfoOutline);
    stream.Exchange("m_fCurrentVisibility", m_fCurrentVisibility);
    stream.Exchange("m_bShowWeapon", m_bShowWeapon);
    stream.Exchange("m_bShowBulletInfo", m_bShowBulletInfo);
}

// 0x003b3a74: ZInfoDisplay::ZInfoDisplay (152 bytes)
ZInfoDisplay::ZInfoDisplay() {
    m_bAddToQueue = true;
    m_InfoHistory.Clear();
    m_bIsShowingText = false;
    m_bExclamationFadingIn = false;
    m_bExclamationFadingOut = false;
    m_fExclamationTargetVisibility = 0.0f;
    m_fExclamationVisibility = 0.0f;
    m_fExclamationShowTime = 0.0f;
    m_fExclamationDisplayTime = 0.0f;
    m_bTickOffFadingIn = false;
    m_bTickOffFadingOut = false;
    m_fTickOffTargetVisibility = 0.0f;
    m_fTickOffVisibility = 0.0f;
    m_fTickOffShowTime = 0.0f;
    m_fTickOffDisplayTime = 0.0f;
}

// 0x003b3b0c: ZInfoDisplay::~ZInfoDisplay (84 bytes)
ZInfoDisplay::~ZInfoDisplay() {
    m_InfoHistory.Clear();
}

// 0x003b3b60: ZInfoDisplay::~ZInfoDisplay (100 bytes)

// 0x003b3bc4: ZInfoDisplay::Init2 (396 bytes)
void ZInfoDisplay::Init2() {
    ZSimpleDisplay::Init2();
    m_sInfoStr = "";
    m_sHintStr = "";
    m_sWarningStr = "";
    if (g_pEngineData->m_pLocaleResources->HasResource("/AllLevels/Info/Information")) {
        m_sInfoStr = g_pEngineData->m_pLocaleResources->GetResourceText("/AllLevels/Info/Information", "");
    }
    if (g_pEngineData->m_pLocaleResources->HasResource("/AllLevels/Info/Hint")) {
        m_sHintStr = g_pEngineData->m_pLocaleResources->GetResourceText("/AllLevels/Info/Hint", "");
    }
    if (g_pEngineData->m_pLocaleResources->HasResource("/AllLevels/Info/Warning")) {
        m_sWarningStr = g_pEngineData->m_pLocaleResources->GetResourceText("/AllLevels/Info/Warning", "");
    }
    m_pSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rSymbol));
    if (m_pSymbol) {
        m_pSymbol->SetAlpha(0);
        m_pSymbol->SetPriority(0xD);
    }
    m_pTickoffMark = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rTickoffMark));
    if (m_pTickoffMark) {
        m_pTickoffMark->SetAlpha(0);
        m_pTickoffMark->SetPriority(0xD);
    }
    m_pCurrentTextFront->SetSpacingAdd(-1);
    m_pCurrentTextOutline->SetSpacingAdd(-1);
}

// 0x003b3d50: ZInfoDisplay::FrameUpdate (212 bytes)
void ZInfoDisplay::FrameUpdate() {
    ZSimpleDisplay::FrameUpdate();
    if (UpdateFades(m_bTickOffFadingIn, m_bTickOffFadingOut, m_fTickOffDisplayTime, m_fTickOffShowTime, m_fTickOffTargetVisibility, m_fTickOffVisibility)) {
        m_pTickoffMark->SetAlpha(static_cast<uint8>(m_fTickOffVisibility * 254.0f));
    }
    if (UpdateFades(m_bExclamationFadingIn, m_bExclamationFadingOut, m_fExclamationDisplayTime, m_fExclamationShowTime, m_fExclamationTargetVisibility, m_fExclamationVisibility)) {
        m_pSymbol->SetAlpha(static_cast<uint8>(m_fExclamationVisibility * 254.0f));
    }
}

// 0x003b3e24: ZInfoDisplay::AllClear (72 bytes)
bool ZInfoDisplay::AllClear() {
    if (m_fTickOffVisibility != 0.0f || m_fExclamationVisibility != 0.0f) {
        return false;
    }
    return ZSimpleDisplay::AllClear();
}

// 0x003b3e6c: ZInfoDisplay::Draw (504 bytes)
OBM_FN void ZInfoDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0, char iParts) {
    if (m_bIsShowingText && iParts != 2) {
        ZSimpleDisplay::Draw(pDrawBuffer, pCameraSpace, m0, p0);
    }
    if (iParts == 1) {
        return;
    }
    float fYOffset = 25.0f;
    V3 p1;
    bool bOneVisible = true;
    if (m_fExclamationVisibility != 0.0f) {
        bOneVisible = false;
    }
    if (m_fTickOffVisibility == 0.0f) {
        bOneVisible = !bOneVisible;
    }
    if (bOneVisible) {
        vset(p1, p0[0], p0[1] + fYOffset, p0[2]);
    } else {
        vset(p1, p0[0] - 15.0f, p0[1] + fYOffset, p0[2]);
    }
    if (m_pSymbol) {
        if (m_fExclamationVisibility != 0.0f) {
            if (GetHM3GameData()->GetOSD()->IsM00AndConsole()) {
                p1[0] -= 33.0f;
                p1[1] -= 32.0f;
            }
            m_pSymbol->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    if (m_pTickoffMark) {
        if (m_fTickOffVisibility != 0.0f) {
            if (m_fExclamationVisibility != 0.0f) {
                vset(p1, p0[0] + 15.0f, p0[1] + fYOffset, p0[2]);
            }
            m_pTickoffMark->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
}

// 0x003b4064: ZInfoDisplay::AddInfo (132 bytes)
void ZInfoDisplay::AddInfo(const char *pText, float fTime, bool bShowExclamationMark) {
    if (bShowExclamationMark) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint);
    }
    m_bAddToQueue = true;
    Add(m_sInfoStr, pText, fTime, IT_Info, OSDELEM_ALL, bShowExclamationMark, 0);
}

// 0x003b40e8: ZInfoDisplay::AddWarning (132 bytes)
void ZInfoDisplay::AddWarning(const char *pText, float fTime, bool bShowExclamationMark) {
    if (bShowExclamationMark) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint);
    }
    m_bAddToQueue = true;
    Add(m_sWarningStr, pText, fTime, IT_Warning, OSDELEM_ALL, bShowExclamationMark, 0);
}

// 0x003b416c: ZInfoDisplay::AddHint (228 bytes)
void ZInfoDisplay::AddHint(const char *pText, float fTime, bool bAddToQueue, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey) {
    if (bShowExclamationMark && (bAddToQueue || m_fExclamationVisibility != 0.0f)) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint_ExclamationMark);
    } else {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint);
    }
    m_bAddToQueue = bAddToQueue;
    if (bAddToQueue) {
        m_bIsShowingText = strcmp(m_sTotalString.c_str(), "") != 0;
    } else {
        m_bIsShowingText = strcmp(pText, "") != 0;
    }
    Add(m_sHintStr, pText, fTime, IT_Hint, eOsdElement, bShowExclamationMark, pLocaleKey);
}

// 0x003b4250: ZInfoDisplay::ShowTickoffMark (192 bytes)
void ZInfoDisplay::ShowTickoffMark(bool bShow, float fTime) {
    if (bShow) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint);
        m_fTickOffDisplayTime = fTime;
        m_fTickOffShowTime = g_pSysInterface->FrameTime;
        m_fTickOffTargetVisibility = 1.0f;
        m_fTickOffVisibility = 0.01f;
        m_bTickOffFadingIn = true;
        ActivateFrameUpdate(false);
    } else {
        m_fTickOffTargetVisibility = 0.0f;
        m_fTickOffVisibility = 0.0f;
    }
}

// 0x003b4310: ZInfoDisplay::ShowExclamationMark (208 bytes)
void ZInfoDisplay::ShowExclamationMark(bool bShow, float fTime, bool bPIPSound) {
    if (bPIPSound) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Hint_PipDisabled);
    }
    if (bShow) {
        m_fExclamationDisplayTime = fTime;
        m_fExclamationTargetVisibility = 1.0f;
        m_fExclamationVisibility = 0.01f;
        m_fExclamationShowTime = g_pSysInterface->FrameTime;
        m_bExclamationFadingIn = true;
        ActivateFrameUpdate(true);
    } else {
        m_fExclamationTargetVisibility = 0.0f;
        m_fExclamationVisibility = 0.0f;
    }
}

// 0x003b43e0: ZInfoDisplay::Add (1776 bytes)
OBM_FN void ZInfoDisplay::Add(const char *pPreText, const char *pText, float fTime, eInfoType eType, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey) {
    const char *locText = pText;
    if (pText) {
        if (g_pEngineData->m_pLocaleResources->HasResource(pText)) {
            locText = g_pEngineData->m_pLocaleResources->GetResourceText(pText, "");
        }
    }
    if (m_bAddToQueue) {
        if (bShowExclamationMark) {
            if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() && strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00") == 0) {
                ShowExclamationMark(true, 0.0f, false);
            } else {
                ShowExclamationMark(true, 10.0f, false);
            }
        }
        sInfoStruct infoStruct;
        int8 i = 0;
        for (ZStackArray<30, sInfoStruct>::iterator it = m_InfoHistory.begin(); it != m_InfoHistory.end(); it++) {
            infoStruct = *it;
            if (strcmp(infoStruct.pText, locText) == 0) {
                m_InfoHistory.Remove(i);
                break;
            }
            i++;
        }
        if (m_InfoHistory.Count() == 30) {
            m_InfoHistory.Remove(29);
        }
        infoStruct.eType = eType;
        infoStruct.eActiveOsdElement = eOsdElement;
        strcpy(infoStruct.pText, locText);
        infoStruct.iSRef = 0;
        if (pLocaleKey) {
            const char *szPlatform = "_PS2";
            zstring szTotalKey = "m00/Tutorials/";
            szTotalKey += pLocaleKey;
            if (strcmp(g_pEngineData->m_pLocaleResources->GetResourceText(szTotalKey.c_str(), ""), "") == 0) {
                szTotalKey += szPlatform;
            }
            if (g_pEngineData->m_pLocaleResources->HasResource(szTotalKey.c_str())) {
                Resource Res;
                g_pEngineData->m_pLocaleResources->GetResource(szTotalKey.c_str(), &Res);
                infoStruct.iSRef = Res.GetSoundResourceId();
            }
        }
        infoStruct.timeAdded = g_pSysInterface->m_fActualTime;
        m_InfoHistory.Add(infoStruct, g_pSysInterface->m_fActualTime);
    } else {
        zstring szTmp;
        int32 iColor;
        switch (eType) {
        case IT_Info:
            iColor = 0xb8ff;
            szTmp = m_sInfoStr;
            szTmp += " ";
            break;
        case IT_Hint:
            iColor = 0xececec;
            if (m_bAddToQueue) {
                szTmp = m_sHintStr;
                szTmp += " ";
            }
            break;
        default:
            iColor = 0xdc2300;
            szTmp = m_sWarningStr;
            szTmp += " ";
            break;
        }
        szTmp += locText;
        m_sTotalString = szTmp;
        if (m_pCurrentTextFront->GetText()) {
            ZSimpleDisplay::ChangeText(szTmp, iColor, fTime);
        } else {
            m_szTargetText.clean();
            SetColor(iColor);
            SetText(szTmp.c_str(), fTime);
        }
    }
}
// 0x003b4ad0: ZInfoDisplay::LoadSave (644 bytes)
void ZInfoDisplay::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZSimpleDisplay::LoadSave(stream, isSaving);
    int i = 0;
    stream.Exchange("m_pSymbol", *m_pSymbol);
    stream.Exchange("m_pTickoffMark", *m_pTickoffMark);
    if (isSaving) {
        uint32 iCount = m_InfoHistory.Count();
        stream.Exchange("iInfoListSize", iCount);
        while (i < iCount) {
            sInfoStruct info = m_InfoHistory[i];
            char iTmp = info.eType;
            stream.Exchange("iInfoType", iTmp);
            stream.ExchangeRaw("str", info.pText, 512);
            stream.Exchange("isRef", info.iSRef);
            iTmp = info.eActiveOsdElement;
            stream.Exchange("ActiveOsdElement", iTmp);
            stream.Exchange("TimeAdded", info.timeAdded);
            i++;
        }
    } else {
        uint32 iCount;
        stream.Exchange("iInfoListSize", iCount);
        i = 0;
        while (i < iCount) {
            sInfoStruct info;
            char iTmp;
            stream.Exchange("iInfoType", iTmp);
            info.eType = static_cast<eInfoType>(iTmp);
            stream.ExchangeRaw("str", info.pText, 512);
            stream.Exchange("isRef", info.iSRef);
            stream.Exchange("ActiveOsdElement", iTmp);
            info.eActiveOsdElement = static_cast<OSD_ELEMENT>(iTmp);
            stream.Exchange("TimeAdded", info.timeAdded);
            m_InfoHistory.Add(info, TIMETYPE(info.timeAdded));
            i++;
        }
    }
}

// 0x003b4d54: __static_initialization_and_destruction_0 (1000 bytes)

// 0x003b513c: global constructors keyed to ZWINGROUP_WeaponDisplay_ClassInfo (28 bytes)

// 0x003b5158: global destructors keyed to ZWINGROUP_WeaponDisplay_ClassInfo (28 bytes)

// 0x0046a504: CWinEvent<ZWINGROUP>::Init (8 bytes)
template <> void CWinEvent<ZWINGROUP>::Init() {}

// 0x0046a50c: ISerializerStream::Exchange<ZCHAROBJ> (72 bytes)
template <>
void ISerializerStream::Exchange<ZCHAROBJ>(const char *name, ZCHAROBJ &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0046a554: ISerializerStream::Exchange<ZWINPIC> (72 bytes)
template <>
void ISerializerStream::Exchange<ZWINPIC>(const char *name, ZWINPIC &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0046a59c: ISerializerStream::Exchange<ZCHAROBJ> (100 bytes)
template <>
void ISerializerStream::Exchange<ZCHAROBJ>(ZToken token, ZCHAROBJ &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x0046a600: ISerializerStream::Exchange<ZWINPIC> (100 bytes)
template <>
void ISerializerStream::Exchange<ZWINPIC>(ZToken token, ZWINPIC &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x0046a664: ZWeaponDisplay::~ZWeaponDisplay (80 bytes)
ZWeaponDisplay::~ZWeaponDisplay() {}

// 0x0046a6b4: ZWeaponDisplay::~ZWeaponDisplay (96 bytes)

// 0x0046a7fc: ZSimpleDisplay::GetProperties (12 bytes)
const ZPropertyInfo &ZSimpleDisplay::GetProperties() const {
    return Info;
}

// 0x0046a808: ZWeaponDisplay::GetProperties (12 bytes)
const ZPropertyInfo &ZWeaponDisplay::GetProperties() const {
    return Info;
}

// 0x0046a814: ZInfoDisplay::GetProperties (12 bytes)
const ZPropertyInfo &ZInfoDisplay::GetProperties() const {
    return Info;
}

// 0x0046a820: ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE>::Add (308 bytes)
template uint32 ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE>::Add(
    const ZInfoDisplay::sInfoStruct &lValue, TIMETYPE SortValues);

// 0x0046a954: CWinEvent<ZWINGROUP>::OnWindowOpen (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnWindowOpen(REF rPrevWindow, bool bPush) { return false; }

// 0x0046a95c: ZFactoryProducer<ZWeaponDisplay>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZWeaponDisplay>::Create(ZROUTCLASSINFO &);

// 0x0046a9b8: ZFactoryProducer<ZInfoDisplay>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZInfoDisplay>::Create(ZROUTCLASSINFO &);

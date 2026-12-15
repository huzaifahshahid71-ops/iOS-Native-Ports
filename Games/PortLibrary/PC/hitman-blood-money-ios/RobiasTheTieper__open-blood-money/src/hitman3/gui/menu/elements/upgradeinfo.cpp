#include "hitman3/gui/menu/elements/upgradeinfo.h"
#include "hitman3/gui/menu/elements/weaponupgradeselector.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/gui/guitool.h"
#include "openblood/crt.h"

// 0x003c592c: ZUpgradeInfo::ZUpgradeInfo (156 bytes)
ZUpgradeInfo::ZUpgradeInfo() {
    m_pUpgradeIcon = 0;
    m_pTier = 0;
    m_pHeaderColorSet = 0;
    m_pBuyableColorSet = 0;
    m_pNonBuyableColorSet = 0;
    m_pUpgradeGroup = 0;
    m_iUpgradeInfoOffset = 250;
    m_fAngle = 0.0f;
    m_pUpgradeInterface = 0;
    m_bShowViewSpace = false;
    m_v2ViewPortSize[0] = 259.0f;
    m_v2ViewPortSize[1] = 100.0f;
    m_v2ViewPortPos[0] = -12.0f;
    m_v2ViewPortPos[1] = 40.0f;
}

// 0x003c59c8: ZUpgradeInfo::Update (184 bytes)
void ZUpgradeInfo::Update(bool bPushed) {
    int focus = m_pUpgradeInterface->m_iFocus;
    IUpgradeInterface::EState state = m_pUpgradeInterface->m_pWeaponUpgrade->GetState(focus);
    if (m_iUpgradeInFocus != focus || m_iUpgradeState != state) {
        m_iUpgradeState = state;
        m_iUpgradeInFocus = focus;
        SetupTextGraphic();
    }
    m_pUpgradeCam->ForceRotation(m_fAngle);
    m_fAngle += g_pSysInterface->m_fActualTimeDelta * 45.0f;
    if (m_fAngle > 360.0f) {
        m_fAngle -= 360.0f;
    }
}

// 0x003c5a80: ZUpgradeInfo::Setup (1088 bytes)
ZGUIElementLink ZUpgradeInfo::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pResourceManager = pResourceManager;
    m_pParent = pResourceManager->GetWingroup(pParent);
    m_pParent->SetPos(v2Pos[0], v2Pos[1], 0.0f);

    V2 av2Pos[NUM_OF_TEXTOBJ];
    av2Pos[NAME][0] = 60.0f;
    av2Pos[NAME][1] = 30.0f;
    av2Pos[DESCRIPTION_HEADER][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[DESCRIPTION_HEADER][1] = 30.0f;
    av2Pos[TIER][0] = 410.0f;
    av2Pos[TIER][1] = 30.0f;
    av2Pos[INFO1][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INFO1][1] = 53.0f;
    av2Pos[INFO2][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INFO2][1] = 73.0f;
    av2Pos[INF03][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INF03][1] = 93.0f;
    av2Pos[INFO4][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INFO4][1] = 113.0f;
    av2Pos[INFO5][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INFO5][1] = 133.0f;
    av2Pos[INFO6][0] = static_cast<float>(m_iUpgradeInfoOffset);
    av2Pos[INFO6][1] = 133.0f;
    av2Pos[INFO7][0] = 110.0f;
    av2Pos[INFO7][1] = 90.0f;

    for (int i = 0; i < NUM_OF_TEXTOBJ; ++i) {
        ZColorSet *pColorSet = m_pColorSet;
        ZResourceManager::EAlignment eAlignment = ZResourceManager::ELEFT;
        if (i < static_cast<unsigned int>(INFO1)) {
            pColorSet = m_pHeaderColorSet;
        }
        if (i == INFO7) {
            pColorSet = m_pNonBuyableColorSet;
            eAlignment = ZResourceManager::ECENTER;
        }
        m_apText[i] = pResourceManager->GetTextGroup(av2Pos[i], pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Normal, m_eFontType, m_bShadow, eAlignment);
    }

    m_iUpgradeInFocus = m_pUpgradeInterface->m_iFocus;
    m_iUpgradeState = m_pUpgradeInterface->m_pWeaponUpgrade->GetState(m_iUpgradeInFocus);

    zstring s3dGroup = m_pUpgradeInterface->m_pWeaponUpgrade->Get3dGroup();
    REF rGroup = CComRead(g_pEngineData->GetSceneCom(), s3dGroup.c_str());
    m_pUpgradeGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rGroup));
    m_pUpgradeCam = m_pResourceManager->GetMenu3DCam();

    V3 v3ParentPos;
    pParent->GetPos(v3ParentPos);
    V2 v2ViewPortPos = {
        v3ParentPos[0] + v2Pos[0] + m_v2ViewPortPos[0],
        v3ParentPos[1] + v2Pos[1] + m_v2ViewPortPos[1],
    };
    m_pUpgradeCam->SetViewPort(v2ViewPortPos, m_v2ViewPortSize);
    m_pUpgradeCam->ClearBackground(m_bShowViewSpace);
    m_pUpgradeCam->m_pCamera->GetPos(m_v3CamPos);
    m_pUpgradeCam->m_pCamera->GetMat(m_v3CamM33);

    m_apText[INFO7]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "NotAvailable"));
    zstring sText;
    g_pGameData->InsertIconsInText(sText, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "UpgradeDescription"), false);
    m_apText[DESCRIPTION_HEADER]->SetText(sText.c_str());

    SetupTextGraphic();

    return ZGUIElementLink(400.0f, 150.0f);
}

// 0x003c5ec0: ZUpgradeInfo::ReleaseResources (200 bytes)
void ZUpgradeInfo::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < NUM_OF_TEXTOBJ; ++i) {
        pResourceManager->ReleaseTextGroup(m_apText[i]);
        m_apText[i] = 0;
    }
    m_pUpgradeCam->m_pCamera->SetPos(m_v3CamPos);
    m_pUpgradeCam->m_pCamera->SetMat(m_v3CamM33);
    pResourceManager->ReleaseGraphic(m_pUpgradeIcon);
    pResourceManager->ReleaseWinGroup(m_pParent);
    pResourceManager->ReleaseGraphic(m_pTier);
    m_pUpgradeCam->DetachGeom(m_pUpgradeGroup);
    m_pUpgradeCam->SetReserved(false);
}

// 0x003c5f88: ZUpgradeInfo::SetupTextGraphic (2000 bytes)
void ZUpgradeInfo::SetupTextGraphic() {
    V2 v2Pos;
    m_pUpgradeCam->GetCamera()->SetPos(m_v3CamPos);
    m_pUpgradeCam->GetCamera()->SetMat(m_v3CamM33);
    m_pResourceManager->ReleaseGraphic(m_pTier);
    m_pUpgradeCam->DetachGeom(m_pUpgradeGroup);
    m_pTier = 0;
    zstring IconName = m_pUpgradeInterface->m_pWeaponUpgrade->GetSmallIcon(m_iUpgradeInFocus);
    m_pResourceManager->ReleaseGraphic(m_pUpgradeIcon);
    v2Pos[0] = 0.0f;
    v2Pos[1] = 0.0f;
    m_pUpgradeIcon = m_pResourceManager->GetGraphic(v2Pos, m_pColorSet, m_pParent, IconName.c_str(),
        ZResourceManager::ELEFT, -1);
    if (m_iUpgradeState == IUpgradeInterface::TIER_LOCKED) {
        for (int i = 0; i < NUM_OF_TEXTOBJ - TIER; i++) {
            m_apText[TIER + i]->SetText("");
        }
        const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "NotAvailable");
        m_apText[INFO7]->SetText(pszLocale);
        m_apText[NAME]->SetText(pszLocale);
        m_apText[INFO7]->Hide(false);
        zstring sText;
        g_pGameData->InsertIconsInText(sText, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "NotAvailable2"), false);
        m_apText[INFO1]->SetText(sText.c_str());
    } else {
        m_apText[INFO7]->Hide(true);
        if (m_pTier) {
            ChangeColor(m_pTier, m_pTierColorSet, ZColorSet::eFOCUS);
        }
        V3 v3Pos;
        zstring LocalePath = m_pUpgradeInterface->m_pWeaponUpgrade->GetLocalePath();
        LocalePath += m_pUpgradeInterface->m_pWeaponUpgrade->GetName(m_iUpgradeInFocus);
        m_apText[NAME]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Name"));
        char szInfo[6] = "Info1";
        int i;
        for (i = 0; i < 4; i++) {
            zstring sText;
            g_pGameData->InsertIconsInText(sText, g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), szInfo), false);
            m_apText[INFO1 + i]->SetText(sText.c_str());
            szInfo[4]++;
        }
        zstring sText;
        g_pGameData->InsertIconsInText(sText, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Price"), false);
        m_apText[INFO1 + i]->SetText(sText.c_str());
        GetRightPosOfTextGroup(m_apText[INFO1 + i], v3Pos, 5);
        m_apText[INFO2 + i]->SetPos(v3Pos);
        if (m_iUpgradeState == IUpgradeInterface::NOT_AVAILABLE) {
            zstring UpgradeCost;
            m_pUpgradeInterface->m_pWeaponUpgrade->GetPrice(UpgradeCost, m_iUpgradeInFocus);
            m_apText[INFO2 + i]->SetText(UpgradeCost.c_str());
            ZColorSet *pColorSet = m_pBuyableColorSet;
            if (!m_pUpgradeInterface->m_pWeaponUpgrade->IsAffordable(m_iUpgradeInFocus)) {
                pColorSet = m_pNonBuyableColorSet;
            }
            ChangeColorSet(m_apText[INFO2 + i], pColorSet);
        } else {
            SetColor(m_pColorSet->GetColor(ZColorSet::eNORMAL), m_apText[INFO2 + i], -1);
            m_apText[INFO2 + i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Purchased"));
        }
        zstring sUpgradeName = m_pUpgradeInterface->m_pWeaponUpgrade->GetName(m_iUpgradeInFocus);
        ZGEOM *pGeom = m_pUpgradeGroup->FindGeom(sUpgradeName.c_str(), 0);
        m_pUpgradeCam->AttachGeomToCamParent(pGeom);
        if (pGeom) {
            V3 v3GroupPos;
            ZGROUP *pGroup = static_cast<ZGROUP *>(pGeom);
            pGeom->GetPos(v3GroupPos);
            vsetzero(v3Pos);
            pGeom->SetPos(v3Pos);
            if (pGroup->m_NrAttachGeom) {
                pGeom = pGroup->m_pGroupFirst->GetGeom();
                pGeom->SetPos(v3Pos);
                ZGUITool::CenterGeom(pGeom);
                V3 v3Cen;
                V3 v3Size;
                ZGUITool::GetCenSize(pGeom, v3Cen, v3Size);
                ZGUITool::FitInFrustum(v3Pos, v3Size, m_pUpgradeCam->GetCamera(), m_v2ViewPortSize, 1.6f, true);
                v3GroupPos[2] = 0.0f;
                pGroup->SetPos(v3GroupPos);
                ZCAMERA *pCamera = m_pUpgradeCam->GetCamera();
                pCamera->GetPos(m_v3CamPos);
                pCamera->GetMat(m_v3CamM33);
                V3 v3CamPos;
                vsub(v3CamPos, m_v3CamPos, v3Pos);
                v3CamPos[1] += -v3CamPos[2] * tanf(DegToRad(10.0f));
                pCamera->SetPos(v3CamPos);
                V3 v3Dir;
                vsub(v3Dir, v3GroupPos, v3CamPos);
                V3 v3Up = { 0.0f, 1.0f, 0.0f };
                M33 m33;
                createmat(m33, v3Dir, v3Up);
                pCamera->SetMat(m33);
            }
        }
    }
}

// 0x003c6758: ZUpgradeInfo::readParams (392 bytes)
void ZUpgradeInfo::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    const char *color = GetAttr(atts, "HeaderColorSet", false);
    if (!color) {
        color = "Default";
    }
    m_pHeaderColorSet = pMenuElements->GetColorSet(color);
    color = GetAttr(atts, "NonBuyableColorSet", false);
    if (!color) {
        color = "Default";
    }
    m_pNonBuyableColorSet = pMenuElements->GetColorSet(color);
    color = GetAttr(atts, "BuyableColorSet", false);
    if (!color) {
        color = "Default";
    }
    m_pBuyableColorSet = pMenuElements->GetColorSet(color);
    color = GetAttr(atts, "TierColorSet", false);
    if (!color) {
        color = "Default";
    }
    m_pTierColorSet = pMenuElements->GetColorSet(color);
    char selectorName[64];
    if (ReadText(selectorName, "UpgradeSelector", atts)) {
        m_pUpgradeInterface = static_cast<ZUpgradeSelector *>(pMenuElements->GetGUIElement(selectorName));
    }
    ReadInt(m_iUpgradeInfoOffset, atts, "UpgradeInfoOffset");
    ReadV2(m_v2ViewPortSize, atts, "ViewPortSize");
    ReadV2(m_v2ViewPortPos, atts, "ViewPortPos");
    ReadBool(m_bShowViewSpace, atts, "ShowViewSpace", false);
}


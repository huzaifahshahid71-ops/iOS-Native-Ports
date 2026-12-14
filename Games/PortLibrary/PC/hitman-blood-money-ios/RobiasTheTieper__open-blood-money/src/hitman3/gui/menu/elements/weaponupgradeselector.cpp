#include "hitman3/gui/menu/elements/weaponupgradeselector.h"
#include "openblood/replaceable.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3weaponupgrade.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/sounddefowner.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "hitman3/gui/osdsound.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/levelcontrol/money.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/zlineobj.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"

static const float DISTANCE_BETWEEN_PICTURES = 92.0f;

void LowerPrio(ZWINGROUP *pWingroup, uint8 iLower);

// 0x003c68e0: ZUpgradeSelector::ZUpgradeSelector (256 bytes)
ZUpgradeSelector::ZUpgradeSelector()
    : m_iFocus(0),
      m_pResourceManager(0),
      m_pCurrentFocus(0),
      m_pButton(0),
      m_pWhiteBorder(0),
      m_pColorSetNonBuyable(0),
      m_pColorSetTier(0) {
    m_EaseIn.SetMirror(true);
    m_EaseIn.SetPolyDegree(2);
    m_EaseIn.SetTimeInterval(0.3f);
    m_EaseIn.SetRunWhenPaused(true);
    m_pWeaponUpgrade = new ZWeaponUpgrade();
    for (int i = 0; i < AVAILABLE_BACKUP_ITEMS; ++i) {
        m_abGotBackup[i] = false;
    }
}

// 0x003c69e0: ZUpgradeSelector::Setup (872 bytes)
OBM_FN ZGUIElementLink ZUpgradeSelector::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    if (static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetXMLGUISystem()->IsWindowPush()) {
        Backup();
        m_iFocus = 0;
    }
    ZWINGROUP *pBackgroundGroup = pResourceManager->GetBackgroundWinGroup();
    m_pResourceManager = pResourceManager;
    m_pParent = pResourceManager->GetWingroup(pParent);
    m_pParent->SetPos(v2Pos[0], v2Pos[1], 0.0f);
    m_pBackground = pResourceManager->GetWingroup(pBackgroundGroup);
    V3 v3BackgroundPos;
    pParent->GetPos(v3BackgroundPos);
    m_pBackground->SetPos(v3BackgroundPos[0] + v2Pos[0] - 52.0f, v3BackgroundPos[1] + v2Pos[1], 0.0f);
    m_pWeaponUpgrade->Setup();
    v2copy(m_v2CurrentPos, v2Pos);
    V2 v2ButtonPos = { 235.0f, 98.0f };
    m_pButton = pResourceManager->GetButton(v2ButtonPos, m_pColorSet, m_pParent, m_iIndex, 0, 0,
        ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, false, false);
    V2 v2WhiteBorderPos = { 224.0f, 0.0f };
    m_pWhiteBorder = m_pResourceManager->GetGraphic(v2WhiteBorderPos, m_pColorSet, m_pParent, "FrameWhite*",
        ZResourceManager::ELEFT, -1);
    V2 v2ArrowPos = { 44.0f, 25.0f };
    ZButtonGraphic *pButtonGraphic = g_pGameData->m_pMenuElements->GetButtonGraphic("ArrowLeft");
    m_pLeftButton = pResourceManager->GetButton(v2ArrowPos, m_pColorSet, m_pParent, GenerateSubId(1), 0, 0,
        ZResourceManager::ELEFT, pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    v2ArrowPos[0] = 476.0f;
    v2ArrowPos[1] = 25.0f;
    pButtonGraphic = g_pGameData->m_pMenuElements->GetButtonGraphic("ArrowRight");
    m_pRightButton = pResourceManager->GetButton(v2ArrowPos, m_pColorSet, m_pParent, GenerateSubId(2), 0, 0,
        ZResourceManager::ELEFT, pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    m_bAnimating = false;
    m_eLastMove = ENONE;
    SetupGraphics(ENONE);
    ZGUIElementLink link(230.0f, 230.0f, m_pButton);
    return link;
}

// 0x003c6d48: ZUpgradeSelector::ReleaseResources (196 bytes)
void ZUpgradeSelector::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < 6; ++i) {
        m_aWeaponUpgrades[i].ReleaseResources(pResourceManager);
    }
    pResourceManager->ReleaseButton(m_pButton);
    pResourceManager->ReleaseGraphic(m_pWhiteBorder);
    pResourceManager->ReleaseButton(m_pRightButton);
    pResourceManager->ReleaseButton(m_pLeftButton);
    pResourceManager->ReleaseWinGroup(m_pParent);
    pResourceManager->ReleaseWinGroup(m_pBackground);
    m_pButton = 0;
    m_pWhiteBorder = 0;
    m_pRightButton = 0;
    m_pLeftButton = 0;
    m_pParent = 0;
    m_pBackground = 0;
}

// 0x003c6e0c: ZUpgradeSelector::SetFocus (76 bytes)
bool ZUpgradeSelector::SetFocus(bool bForce) {
    m_pButton->GetSystem()->SetFocusedControl(m_pButton);
    return true;
}

// 0x003c6e58: ZUpgradeSelector::Click (264 bytes)
OBM_FN void ZUpgradeSelector::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_bAnimating) {
        return;
    }
    if (eEvent == eZW_LEFT) {
        MoveLeft();
    }
    if (eEvent == eZW_RIGHT) {
        MoveRight();
    }
    if (eEvent == eZW_SELECT) {
        Select();
    }
    if (eEvent == eZW_CANCEL) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetXMLGUISystem()->PopWindow();
    }
    if (!m_pWeaponUpgrade->HasDetails()) {
        return;
    }
    if (eEvent != eZW_SELECT2) {
        return;
    }
    if (m_pWeaponUpgrade->GetState(m_iFocus) == IUpgradeInterface::TIER_LOCKED) {
        return;
    }
    pGUI->OpenWindow("WeaponDetailsMenu", true, false);
}

// 0x003c6f60: ZUpgradeSelector::MoveRight (108 bytes)
void ZUpgradeSelector::MoveRight() {
    m_iFocus++;
    if (m_iFocus >= m_pWeaponUpgrade->GetSize()) {
        m_iFocus = 0;
    }
    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Weapon_Scroll);
    SetupGraphics(ELEFT);
}

// 0x003c6fcc: ZUpgradeSelector::MoveLeft (108 bytes)
void ZUpgradeSelector::MoveLeft() {
    m_iFocus--;
    if (m_iFocus < 0) {
        m_iFocus = m_pWeaponUpgrade->GetSize() - 1;
    }
    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Weapon_Scroll);
    SetupGraphics(ERIGHT);
}

// 0x003c7038: ZUpgradeSelector::Select (80 bytes)
void ZUpgradeSelector::Select() {
    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Select_Upgrade);
    m_pWeaponUpgrade->Select(m_iFocus);
    SetupGraphics(ENONE);
}

// 0x003c7088: ZUpgradeSelector::SetupGraphics (872 bytes)
void ZUpgradeSelector::SetupGraphics(EMovement eMovement) {
    int32 iStartIndex = m_iFocus - 2;
    if (eMovement != ENONE) {
        m_eLastMove = eMovement;
        m_bAnimating = true;
        float fDest = DISTANCE_BETWEEN_PICTURES;
        if (eMovement == ELEFT) {
            fDest = -DISTANCE_BETWEEN_PICTURES;
            iStartIndex = m_iFocus - 3;
        }
        m_EaseIn.SetDstVal(fDest);
        m_EaseIn.SetCurVal(0.0f);
    } else if (m_eLastMove == ELEFT) {
        iStartIndex = m_iFocus - 3;
    }
    V2 v2Pos = { 0.0f, 0.0f };
    for (int i = 0; i < NUM_OF_UPGRADES_ON_SCREEN; ++i) {
        v2Pos[0] += DISTANCE_BETWEEN_PICTURES;
        int32 iUpgradeTier = m_pWeaponUpgrade->GetTier(i + iStartIndex);
        zstring Tier;
        Tier.format("Tier%i*", iUpgradeTier + 1);
        m_aWeaponUpgrades[i].Setup(v2Pos, m_pWeaponUpgrade->GetBackGroundName(i + iStartIndex),
            m_pWeaponUpgrade->GetIconName(i + iStartIndex), m_pResourceManager,
            m_pBackground, Tier, false);
        m_aWeaponUpgrades[i].SetNumber(GetUpgradeNumber(i + iStartIndex));
        if (m_aWeaponUpgrades[i].GetTierGraphic() && m_pColorSetTier) {
            ChangeColor(m_aWeaponUpgrades[i].GetTierGraphic(), m_pColorSetTier, ZColorSet::eNORMAL);
        }
    }
    if (eMovement == ENONE) {
        ZWINGROUP *pTier = m_eLastMove == ELEFT ? m_aWeaponUpgrades[3].GetTierGraphic()
                                                : m_aWeaponUpgrades[2].GetTierGraphic();
        if (pTier && m_pColorSetTier) {
            ChangeColor(pTier, m_pColorSetTier, ZColorSet::eFOCUS);
        }
    }
    m_pButton->SetText(m_pWeaponUpgrade->GetButtonText(m_iFocus).c_str());
    ZColorSet *pColorSet = m_pColorSet;
    if (!m_pWeaponUpgrade->CanUseAction(m_iFocus)) {
        pColorSet = m_pColorSetNonBuyable;
    }
    ChangeColorSet(m_pButton, pColorSet);
    m_pWeaponUpgrade->SetDetailedUpgrade(m_iFocus);
    Update(false);
}

// 0x003c73f0: ZUpgradeSelector::GetUpgradeNumber (136 bytes)
int ZUpgradeSelector::GetUpgradeNumber(int iUpgrade) {
    if (iUpgrade >= m_pWeaponUpgrade->GetSize()) {
        iUpgrade -= m_pWeaponUpgrade->GetSize();
    }
    if (iUpgrade < 0) {
        iUpgrade += m_pWeaponUpgrade->GetSize();
    }
    return iUpgrade + 1;
}

// 0x003c7478: ZUpgradeSelector::readParams (148 bytes)
void ZUpgradeSelector::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    const char *colorSet = GetAttr(atts, "NonBuyableColorSet", false);
    if (colorSet) {
        m_pColorSetNonBuyable = pMenuElements->GetColorSet(colorSet);
    }
    colorSet = GetAttr(atts, "TierColorSet", false);
    if (colorSet) {
        m_pColorSetTier = pMenuElements->GetColorSet(colorSet);
    }
}

// 0x003c750c: ZUpgradeSelector::Update (300 bytes)
void ZUpgradeSelector::Update(bool bushed) {
    m_pCurrentFocus = m_pLeftButton->GetSystem()->GetFocusedControl();
    bool bAnimating = !m_EaseIn.FrameUpdate();
    if (m_bAnimating) {
        float fCurrentValue = static_cast<float>(static_cast<int32>(m_EaseIn.GetCurVal()));
        V2 v2Pos;
        v2Pos[0] = fCurrentValue;
        v2Pos[1] = 0.0f;
        if (m_eLastMove == ERIGHT) {
            v2Pos[0] = fCurrentValue - DISTANCE_BETWEEN_PICTURES;
        }
        for (int i = 0; i < NUM_OF_UPGRADES_ON_SCREEN; ++i) {
            v2Pos[0] += DISTANCE_BETWEEN_PICTURES;
            m_aWeaponUpgrades[i].SetPos(v2Pos);
        }
        if (!bAnimating) {
            ZWINGROUP *pTier = m_eLastMove == ERIGHT ? m_aWeaponUpgrades[2].GetTierGraphic()
                                                     : m_aWeaponUpgrades[3].GetTierGraphic();
            if (pTier) {
                ChangeColor(pTier, m_pColorSetTier, ZColorSet::eFOCUS);
            }
        }
    }
    m_bAnimating = bAnimating;
}

// 0x003c7638: ZUpgradeSelector::Invalidate (24 bytes)
void ZUpgradeSelector::Invalidate() {
    SetupGraphics(ENONE);
}

// 0x003c7650: ZUpgradeSelector::SWeaponUpgrade::SWeaponUpgrade (48 bytes)
ZUpgradeSelector::SWeaponUpgrade::SWeaponUpgrade() {
    for (int i = 0; i < NUM_OF_GRAPHIC_PARTS; i++) {
        m_apGraphic[i] = 0;
    }
    m_pParent = 0;
    m_pText = 0;
}

// 0x003c7680: ZUpgradeSelector::SWeaponUpgrade::ReleaseResources (128 bytes)
void ZUpgradeSelector::SWeaponUpgrade::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < NUM_OF_GRAPHIC_PARTS; ++i) {
        pResourceManager->ReleaseGraphic(m_apGraphic[i]);
        m_apGraphic[i] = 0;
    }
    pResourceManager->ReleaseWinGroup(m_pParent);
    m_pParent = 0;
    pResourceManager->ReleaseTextGroup(m_pText);
    m_pText = 0;
}

// 0x003c7700: LowerPrio (168 bytes)
void LowerPrio(ZWINGROUP *pWingroup, uint8 iLower) {
    if (!pWingroup) {
        return;
    }
    for (ZBaseGeom *pBaseGeom = pWingroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(pGeom);
            uint8 iPriority = pWinObj->m_iPriority;
            if (iPriority >= 5) {
                iPriority -= iLower;
                pWinObj->SetPriority(iPriority);
            }
        }
    }
}

// 0x003c77a8: ZUpgradeSelector::SWeaponUpgrade::Setup (760 bytes)
void ZUpgradeSelector::SWeaponUpgrade::Setup(float *v2Pos, zstring Background, zstring Icon,
    ZResourceManager *pResourceManager, ZWINGROUP *pParent,
    zstring Tier, bool bAddRedOverlay) {
    if (!m_pParent) {
        m_pParent = pResourceManager->GetWingroup(pParent);
        V3 v3Pos;
        zmath::vset(v3Pos, v2Pos[0], v2Pos[1]);
        m_pParent->SetPos(v3Pos);
    }
    ZColorSet ColorSet;
    if (!m_pText) {
        V2 v2TextPos = { 52.0f, -2.0f };
        m_pText = pResourceManager->GetTextGroup(v2TextPos, &ColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Normal,
            ZResourceManager::FT_MENU, false, ZResourceManager::ECENTER);
        for (ZBaseGeom *pBaseGeom = m_pText->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
            ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
            if (IsGeomType<ZLINEOBJ>(pGeom)) {
                static_cast<ZWINOBJ *>(pGeom)->SetPriority(8);
            }
        }
        LowerPrio(m_pText, 6);
    } else {
        m_pText->Hide(false);
    }
    V2 v2ObjPos = { 0.0f, 0.0f };
    pResourceManager->ReleaseGraphic(m_apGraphic[BACKGROUND]);
    pResourceManager->ReleaseGraphic(m_apGraphic[ICON]);
    pResourceManager->ReleaseGraphic(m_apGraphic[TIER]);
    pResourceManager->ReleaseGraphic(m_apGraphic[RED_OVERLAY]);
    m_apGraphic[BACKGROUND] = pResourceManager->GetGraphic(v2ObjPos, &ColorSet, m_pParent, Background.c_str(),
        ZResourceManager::ELEFT, -1);
    LowerPrio(m_apGraphic[BACKGROUND], 7);
    m_apGraphic[ICON] = pResourceManager->GetGraphic(v2ObjPos, &ColorSet, m_pParent, Icon.c_str(),
        ZResourceManager::ELEFT, -1);
    LowerPrio(m_apGraphic[ICON], 7);
    if (!m_apGraphic[FRAME]) {
        m_apGraphic[FRAME] = pResourceManager->GetGraphic(v2ObjPos, &ColorSet, m_pParent, "FrameGray*",
            ZResourceManager::ELEFT, -1);
    }
    LowerPrio(m_apGraphic[FRAME], 9);
    m_apGraphic[RED_OVERLAY] = 0;
    if (bAddRedOverlay) {
        m_apGraphic[RED_OVERLAY] = pResourceManager->GetGraphic(v2ObjPos, &ColorSet, m_pParent, "RedOverlay*",
            ZResourceManager::ELEFT, -1);
    }
    LowerPrio(m_apGraphic[RED_OVERLAY], 9);
    v2ObjPos[1] = 63.0f;
    v2ObjPos[0] = 22.0f;
    m_apGraphic[TIER] = pResourceManager->GetGraphic(v2ObjPos, &ColorSet, m_pParent, Tier.c_str(),
        ZResourceManager::ELEFT, -1);
    LowerPrio(m_apGraphic[TIER], 7);
}

// 0x003c7aa0: ZUpgradeSelector::SWeaponUpgrade::SetPos (68 bytes)
void ZUpgradeSelector::SWeaponUpgrade::SetPos(float *v2Pos) {
    V3 v3Pos;
    zmath::vset(v3Pos, v2Pos[0], v2Pos[1]);
    m_pParent->SetPos(v3Pos);
}

// 0x003c7ae4: ZUpgradeSelector::SWeaponUpgrade::SetNumber (116 bytes)
void ZUpgradeSelector::SWeaponUpgrade::SetNumber(int iNumber) {
    zstring text;
    text.format("%i", iNumber);
    m_pText->SetText(text.c_str());
}

// 0x003c7b58: ZUpgradeSelector::Backup (252 bytes)
void ZUpgradeSelector::Backup() {
    EHM3ItemType aeBackupItems[AVAILABLE_BACKUP_ITEMS] = {
        eHM3PainKillers,
        eHM3Binoculars,
        eHM3Lockpick,
        eHM3ItemVestKevlar,
        eHM3RemoteControl,
        eHM3Adrenaline,
        eHM3ItemVestKevlar,
        eHM3RemoteBomb,
        eHM3CC_FiberWire_01,
        eHM3Binoculars,
        eHM3Lockpick,
        eHM3Suitcase,
        eHM3ItemVestKevlar,
        eHM3CustomHardballer,
        eHM3CustomSniper,
        eHM3CustomSMG,
        eHM3CustomMG,
        eHM3CustomSG,
    };
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    for (int i = 0; i < AVAILABLE_BACKUP_ITEMS; ++i) {
        m_abGotBackup[i] = pLevelLinking->GetAvailableItem(aeBackupItems[i], m_aBackupSuitCases[i]) != -1;
    }
    m_iHitmanMoneyBackup = pLevelLinking->GetHitmanMoney();
}

// 0x003c7c54: ZUpgradeSelector::Cancel (192 bytes)
void ZUpgradeSelector::Cancel() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    for (int i = 0; i < AVAILABLE_BACKUP_ITEMS; ++i) {
        if (m_abGotBackup[i]) {
            pLevelLinking->AddAvailableItem(m_aBackupSuitCases[i], true);
        }
    }
    pLevelLinking->IncMoney(m_iHitmanMoneyBackup - pLevelLinking->GetHitmanMoney());
}

// 0x003c7d14: ZWeaponUpgrade::GetState (180 bytes)
IUpgradeInterface::EState ZWeaponUpgrade::GetState(int iUpgrade) {
    if (GetTier(iUpgrade) > GetHM3GameData()->GetMoneySystem()->GetCurrentTier()
        && !g_pSysInterface->GetOption("UnlockAllUpgrades", 0)) {
        return TIER_LOCKED;
    }
    EUpgradeState eUpgradeState = m_pWeaponUpgradeUtils->GetUpgradeState(GetUpgrade(iUpgrade));
    switch (eUpgradeState) {
    case ::EQUIPPED:
        return EQUIPPED;
    case ::UNEQUIPED:
        return UNEQUIPED;
    }
    return NOT_AVAILABLE;
}

// 0x003c7dc8: IUpgradeInterface::GetBackGroundName (172 bytes)
zstring IUpgradeInterface::GetBackGroundName(int iUpgrade) {
    EState eState = GetState(iUpgrade);
    const char *paszNames[4] = {
        "BackgroundGray*",
        "BackgroundBetter*",
        "BackgroundGreen*",
        "BackgroundRed*",
    };
    int iName = eState == TIER_LOCKED ? 0 : eState;
    zstring sName(paszNames[iName]);
    return sName;
}

// 0x003c7e74: IUpgradeInterface::AddIconState (132 bytes)
void IUpgradeInterface::AddIconState(zstring &sIcon, int iUpgrade) {
    EState state = GetState(iUpgrade);
    const char *suffix;
    if (state == TIER_LOCKED) {
        suffix = "Unattainable*";
    } else if (state == EQUIPPED) {
        suffix = "Enabled*";
    } else {
        suffix = "Disabled*";
    }
    sIcon += suffix;
}

// 0x003c7ef8: IUpgradeInterface::GetButtonText (252 bytes)
zstring IUpgradeInterface::GetButtonText(int iUpgrade) {
    const char *paszLocales[5] = {
        "UpgradeBuy",
        "ImprovedEquipped",
        "UpgradeUnequip",
        "UpgradeEquip",
        "NotAvailable",
    };
    zstring sText;
    const char *pszLocale = paszLocales[GetState(iUpgrade)];
    g_pGameData->InsertIconsInText(sText, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Buttons/", pszLocale), false);
    return sText;
}

// 0x003c7ff4: IUpgradeInterface::CanUseAction (124 bytes)
bool IUpgradeInterface::CanUseAction(int iUpgrade) {
    EState state = GetState(iUpgrade);
    bool canUse = false;
    if (IsAffordable(iUpgrade) || state != NOT_AVAILABLE) {
        canUse = state != TIER_LOCKED;
    }
    return canUse;
}

// 0x003c8070: ZWeaponUpgrade::IsAffordable (48 bytes)
bool ZWeaponUpgrade::IsAffordable(int iUpgrade) {
    return m_pWeaponUpgradeUtils->IsAffordable(GetUpgrade(iUpgrade));
}

// 0x003c80a0: ZWeaponUpgrade::GetIconName (208 bytes)
zstring ZWeaponUpgrade::GetIconName(int iUpgrade) {
    EUpgradeType eUpgradeType = GetUpgrade(iUpgrade);
    EUpgradeCatagory eUpgradeCatagory = m_pWeaponUpgradeUtils->GetUpgradeCatagory(eUpgradeType);
    const char *apzCatagoriName[4] = {
        "Sound",
        "Precision",
        "Capacity",
        "Damage",
    };
    zstring sIcon(apzCatagoriName[eUpgradeCatagory]);
    AddIconState(sIcon, iUpgrade);
    return sIcon;
}

// 0x003c8170: ZWeaponUpgrade::Setup (244 bytes)
void ZWeaponUpgrade::Setup() {
    m_vecUpgrades.m_iSize = 0;
    m_pWeaponUpgradeUtils = GetHM3GameData()->GetWeaponUpgradeUtils();
    m_eItem = m_pWeaponUpgradeUtils->GetCurrentSelectedItem();
    m_pWeaponUpgradeUtils->Clear(m_eItem);
    int iUpgradeCount = m_pWeaponUpgradeUtils->GetUpgradeCount();
    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i < iUpgradeCount; ++i) {
            ZHM3WeaponUpgrade *pUpgrade = m_pWeaponUpgradeUtils->GetAbsUpgrade(m_eItem, i);
            if (pUpgrade != 0 && pUpgrade->GetUpgradeType() != UT_Dummy
                && pUpgrade->GetUpgradeType() != UT_DefaultBarrel && pUpgrade->GetTier() == j) {
                m_vecUpgrades.push_back(pUpgrade->GetUpgradeType());
            }
        }
    }
}

// 0x003c8264: ZWeaponUpgrade::Select (340 bytes)
void ZWeaponUpgrade::Select(int iUpgrade) {
    EUpgradeType eUpgradeInFocus = GetUpgrade(iUpgrade);
    EState eState = GetState(iUpgrade);
    if (eUpgradeInFocus >= UT_ClipX2 && eUpgradeInFocus <= UT_ClipX4 && eState == EQUIPPED) {
        return;
    }
    if (!m_pWeaponUpgradeUtils->IsEnabled(m_eItem, eUpgradeInFocus)) {
        if (GetState(iUpgrade) == TIER_LOCKED) {
            return;
        }
        if (!m_pWeaponUpgradeUtils->IsAffordable(eUpgradeInFocus)) {
            return;
        }
        std::vectorS<EUpgradeType, 16> DependentUpgrades;
        DependentUpgrades.clear();
        m_pWeaponUpgradeUtils->GetNotBoughtDependentUpgrades(eUpgradeInFocus, DependentUpgrades);
        if (DependentUpgrades.m_iSize == 0) {
            m_pWeaponUpgradeUtils->Buy(eUpgradeInFocus);
            m_pWeaponUpgradeUtils->EnableUpgrade(m_eItem, eUpgradeInFocus);
            m_pWeaponUpgradeUtils->EquipUpgrade(m_eItem, eUpgradeInFocus);
        } else {
            m_pWeaponUpgradeUtils->SetCurrentUpgrade(eUpgradeInFocus);
            static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())
                ->GetXMLGUISystem()
                ->OpenWindow("UpgradeDependencyDialog", true, false);
        }
    } else {
        if (m_pWeaponUpgradeUtils->IsUpgradeEquipped(m_eItem, eUpgradeInFocus)) {
            m_pWeaponUpgradeUtils->UnequipUpgrade(m_eItem, eUpgradeInFocus);
        } else {
            m_pWeaponUpgradeUtils->EquipUpgrade(m_eItem, eUpgradeInFocus);
        }
    }
}

// 0x003c83b8: ZWeaponUpgrade::GetUpgrade (44 bytes)
EUpgradeType ZWeaponUpgrade::GetUpgrade(int i) {
    int32 iUpgradeCount = m_vecUpgrades.m_iSize;
    if (i >= iUpgradeCount) {
        i -= iUpgradeCount;
    }
    if (i < 0) {
        i += iUpgradeCount;
    }
    return m_vecUpgrades.m_Data[i];
}

// 0x003c83e4: ZWeaponUpgrade::GetTier (44 bytes)
int ZWeaponUpgrade::GetTier(int iUpgrade) {
    return m_pWeaponUpgradeUtils->GetUpgradeTier(GetUpgrade(iUpgrade));
}

// 0x003c8410: ZWeaponUpgrade::GetSmallIcon (180 bytes)
zstring ZWeaponUpgrade::GetSmallIcon(int iUpgrade) {
    EUpgradeType eUpgrade = GetUpgrade(iUpgrade);
    EUpgradeCatagory eUpgradeCatagory = m_pWeaponUpgradeUtils->GetUpgradeCatagory(eUpgrade);
    const char *apszIconNames[4] = {
        "SoundSmall",
        "PrecisionSmall",
        "CapacitySmall",
        "DamageSmall",
    };
    zstring sIcon(apszIconNames[eUpgradeCatagory]);
    return sIcon;
}

// 0x003c84c4: ZWeaponUpgrade::GetName (120 bytes)
zstring ZWeaponUpgrade::GetName(int iUpgrade) {
    zstring name(m_pWeaponUpgradeUtils->UpgradeTypeToName(GetUpgrade(iUpgrade)));
    return name;
}

// 0x003c853c: ZWeaponUpgrade::Get3dGroup (92 bytes)
zstring ZWeaponUpgrade::Get3dGroup() {
    zstring group(ZHM3ItemTool::GetHM3ItemName(m_eItem));
    return group;
}

// 0x003c8598: ZWeaponUpgrade::GetPrice (64 bytes)
void ZWeaponUpgrade::GetPrice(zstring &sPrice, int iUpgrade) {
    m_pWeaponUpgradeUtils->CreateCostString(sPrice, GetUpgrade(iUpgrade));
}

// 0x003c85d8: ZWeaponUpgrade::GetLocalePath (184 bytes)
zstring ZWeaponUpgrade::GetLocalePath() {
    zstring path("AllLevels/Upgrades/");
    const char *itemName = ZHM3ItemTool::GetHM3ItemName(m_eItem);
    path += itemName;
    const char *separator = "/";
    path += separator;
    return path;
}

// 0x003c8690: ZWeaponUpgrade::GetButtonText (268 bytes)
zstring ZWeaponUpgrade::GetButtonText(int iUpgrade) {
    zstring sButtonText = IUpgradeInterface::GetButtonText(iUpgrade);
    EUpgradeType eUpgrade = GetUpgrade(iUpgrade);
    EState eState = GetState(iUpgrade);
    if (eUpgrade >= UT_ClipX2 && eUpgrade <= UT_ClipX4 && eState == EQUIPPED) {
        sButtonText = "";
    }
    return sButtonText;
}

// 0x003c879c: ZWeaponUpgrade::SetDetailedUpgrade (128 bytes)
void ZWeaponUpgrade::SetDetailedUpgrade(int iUpgrade) {
    ZHM3MenuElements *pMenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    SCurrentDetailedWeapon CurrentDetailedUpgrade = SCurrentDetailedWeapon(pMenuElements->GetCurrentDetailedWeapon());
    CurrentDetailedUpgrade.iSingleUpgrade = GetUpgrade(iUpgrade);
    pMenuElements->SetCurrentDetailedWeapon(CurrentDetailedUpgrade);
}

// 0x003c881c: ZItemUpgrades::SItemUpgrade::SItemUpgrade (32 bytes)
ZItemUpgrades::SItemUpgrade::SItemUpgrade() {
    iBitShift = -1;
    iExcludedBy = 0;
    iTier = 0;
    pszName = 0;
    pInactivate = 0;
    eCatagory = KEY;
}

// 0x003c883c: ZItemUpgrades::ZItemUpgrades (472 bytes)
ZItemUpgrades::ZItemUpgrades() {
    m_aItemUpgrades[0].eItemType = eHM3PainKillers;
    m_aItemUpgrades[0].eCatagory = MEDICINE;
    m_aItemUpgrades[0].iBitShift = IU_PAINKILLERS;
    m_aItemUpgrades[0].pszName = "Painkillers";

    m_aItemUpgrades[1].eItemType = eHM3Binoculars;
    m_aItemUpgrades[1].eCatagory = EQUIPMENT;
    m_aItemUpgrades[1].iBitShift = IU_IMPROVED_BINOCULAR_OPTICS;
    m_aItemUpgrades[1].pszName = "ImprovedBinocularOptics";

    m_aItemUpgrades[2].eItemType = eHM3Lockpick;
    m_aItemUpgrades[2].eCatagory = KEY;
    m_aItemUpgrades[2].iBitShift = IU_IMPROVED_LOCKPICK;
    m_aItemUpgrades[2].iExcludedBy = 1 << IU_CRATT_SCHULTZ_LOCKPICK;
    m_aItemUpgrades[2].pszName = "ImprovedLockPick";

    m_aItemUpgrades[3].eItemType = eHM3ItemVestKevlar;
    m_aItemUpgrades[3].iTier = 1;
    m_aItemUpgrades[3].eCatagory = EQUIPMENT;
    m_aItemUpgrades[3].iBitShift = IU_KEVLARVEST;
    m_aItemUpgrades[3].iExcludedBy = (1 << IU_FLAK_VEST) | (1 << IU_FLEXIBLE_FLAK_VEST);
    m_aItemUpgrades[3].pszName = "KevlarVest";

    m_aItemUpgrades[4].eItemType = eHM3RemoteControl;
    m_aItemUpgrades[4].iTier = 1;
    m_aItemUpgrades[4].eCatagory = EQUIPMENT;
    m_aItemUpgrades[4].iBitShift = IU_ENHANCED_BOMB_REMOTE;
    m_aItemUpgrades[4].pszName = "EnhancedBombRemote";

    m_aItemUpgrades[5].eItemType = eHM3Adrenaline;
    m_aItemUpgrades[5].iTier = 2;
    m_aItemUpgrades[5].eCatagory = MEDICINE;
    m_aItemUpgrades[5].iBitShift = IU_ADRENALINE;
    m_aItemUpgrades[5].pszName = "Adrenaline";

    m_aItemUpgrades[6].eItemType = eHM3ItemVestKevlar;
    m_aItemUpgrades[6].iTier = 2;
    m_aItemUpgrades[6].eCatagory = EQUIPMENT;
    m_aItemUpgrades[6].iBitShift = IU_FLAK_VEST;
    m_aItemUpgrades[6].iExcludedBy = 1 << IU_FLEXIBLE_FLAK_VEST;
    m_aItemUpgrades[6].pszName = "FlakVest";

    m_aItemUpgrades[7].eItemType = eHM3RemoteBomb;
    m_aItemUpgrades[7].iTier = 2;
    m_aItemUpgrades[7].eCatagory = EQUIPMENT;
    m_aItemUpgrades[7].iBitShift = IU_EXTRA_BOMB;
    m_aItemUpgrades[7].pszName = "ExtraBomb";

    m_aItemUpgrades[8].eItemType = eHM3Lockpick;
    m_aItemUpgrades[8].iTier = 3;
    m_aItemUpgrades[8].eCatagory = KEY;
    m_aItemUpgrades[8].iBitShift = IU_CRATT_SCHULTZ_LOCKPICK;
    m_aItemUpgrades[8].pszName = "CrattSchultzLockPick";

    m_aItemUpgrades[9].eItemType = eHM3Suitcase;
    m_aItemUpgrades[9].iTier = 3;
    m_aItemUpgrades[9].eCatagory = EQUIPMENT;
    m_aItemUpgrades[9].iBitShift = IU_FOIL_PADDED_SUIT_CASE;
    m_aItemUpgrades[9].pszName = "FoilPaddedSafeSuitcase";

    m_aItemUpgrades[10].eItemType = eHM3ItemVestKevlar;
    m_aItemUpgrades[10].iTier = 4;
    m_aItemUpgrades[10].eCatagory = EQUIPMENT;
    m_aItemUpgrades[10].iBitShift = IU_FLEXIBLE_FLAK_VEST;
    m_aItemUpgrades[10].pszName = "FlexibleFlakVest";
}

// 0x003c8a14: ZItemUpgrades::GetTier (32 bytes)
int ZItemUpgrades::GetTier(int iUpgrade) {
    const SItemUpgrade *pItemUpgrade = GetUpgrade(iUpgrade);
    return pItemUpgrade->iTier;
}

// 0x003c8a34: ZItemUpgrades::GetState (216 bytes)
IUpgradeInterface::EState ZItemUpgrades::GetState(int iUpgrade) {
    if (GetTier(iUpgrade) > GetHM3GameData()->GetMoneySystem()->GetCurrentTier()
        && !g_pSysInterface->GetOption("UnlockAllUpgrades", 0)) {
        return TIER_LOCKED;
    }
    const SItemUpgrade *pItemUpgrade = GetUpgrade(iUpgrade);
    sSuitcaseItem availableSuitcaseItem;
    GetHM3GameData()->GetLevelLinking()->GetAvailableItem(pItemUpgrade->eItemType, availableSuitcaseItem);
    uint64 lBit = 1 << pItemUpgrade->iBitShift;
    if (availableSuitcaseItem.lUpgradesAvailable & pItemUpgrade->iExcludedBy) {
        return BETTER_EQUIPED;
    }
    if (availableSuitcaseItem.lUpgradesAvailable & lBit) {
        return EQUIPPED;
    }
    return NOT_AVAILABLE;
}

// 0x003c8b0c: ZItemUpgrades::GetIconName (192 bytes)
zstring ZItemUpgrades::GetIconName(int iUpgrade) {
    const SItemUpgrade *pItemUpgrade = GetUpgrade(iUpgrade);
    const char *apszIconNames[3] = {
        "Key",
        "Medicine",
        "Equipment",
    };
    zstring sIcon(apszIconNames[pItemUpgrade->eCatagory]);
    AddIconState(sIcon, iUpgrade);
    return sIcon;
}

// 0x003c8bcc: ZItemUpgrades::Select (340 bytes)
void ZItemUpgrades::Select(int iUpgrade) {
    EState eState = GetState(iUpgrade);
    if (eState == TIER_LOCKED) {
        return;
    }
    if (eState == BETTER_EQUIPED) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())
            ->GetXMLGUISystem()
            ->OpenWindow("ImprovedEquippedDialog", true, false);
        return;
    }
    const SItemUpgrade *pItemUpgrade = GetUpgrade(iUpgrade);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    sSuitcaseItem availableSuitcaseItem;
    pLevelLinking->GetAvailableItem(pItemUpgrade->eItemType, availableSuitcaseItem);
    uint64 lBit = 1 << pItemUpgrade->iBitShift;
    if (eState != NOT_AVAILABLE) {
        return;
    }
    if (!IsAffordable(iUpgrade)) {
        return;
    }
    int iUpgradePrice = GetHM3GameData()->GetMoneySystem()->UpgradePrice(pItemUpgrade->iTier);
    pLevelLinking->IncMoney(-iUpgradePrice);
    availableSuitcaseItem.lUpgradesAvailable |= lBit;
    availableSuitcaseItem.lUpgradeMask |= lBit;
    sSuitcaseItem *pSuitcaseItem = &availableSuitcaseItem;
    pLevelLinking->AddAvailableItem(*pSuitcaseItem, true);
}

// 0x003c8d20: ZItemUpgrades::IsAffordable (112 bytes)
bool ZItemUpgrades::IsAffordable(int iUpgrade) {
    int iUpgradePrice = GetHM3GameData()->GetMoneySystem()->UpgradePrice(GetTier(iUpgrade));
    return (GetHM3GameData()->GetLevelLinking()->GetHitmanMoney() < iUpgradePrice) == 0;
}

// 0x003c8d90: ZItemUpgrades::GetUpgrade (44 bytes)
const ZItemUpgrades::SItemUpgrade *ZItemUpgrades::GetUpgrade(int iUpgrade) {
    if (iUpgrade >= 11) {
        iUpgrade -= 11;
    }
    if (iUpgrade < 0) {
        iUpgrade += 11;
    }
    return &m_aItemUpgrades[iUpgrade];
}

// 0x003c8dbc: ZItemUpgrades::GetSmallIcon (152 bytes)
zstring ZItemUpgrades::GetSmallIcon(int iUpgrade) {
    const SItemUpgrade *upgrade = GetUpgrade(iUpgrade);
    const char *icons[3] = { "KeySmall", "MedicineSmall", "EquipmentSmall" };
    zstring icon(icons[upgrade->eCatagory]);
    return icon;
}

// 0x003c8e54: ZItemUpgrades::GetName (96 bytes)
zstring ZItemUpgrades::GetName(int iUpgrade) {
    zstring name(GetUpgrade(iUpgrade)->pszName);
    return name;
}

// 0x003c8eb4: ZItemUpgrades::Get3dGroup (88 bytes)
zstring ZItemUpgrades::Get3dGroup() {
    zstring group("Item_Upgrades");
    return group;
}

// 0x003c8f0c: ZItemUpgrades::GetPrice (96 bytes)
void ZItemUpgrades::GetPrice(zstring &sPrice, int iUpgrade) {
    ZMoneySystem *money = GetHM3GameData()->m_pMoneySystem;
    int price = money->UpgradePrice(GetTier(iUpgrade));
    sPrice.format("%i", price);
}

// 0x003c8f6c: ZItemUpgrades::GetLocalePath (88 bytes)
zstring ZItemUpgrades::GetLocalePath() {
    zstring path("AllLevels/Upgrades/ItemUpgrades/");
    return path;
}

// 0x003c8fc4: ZItemUpgrades::GetButtonText (240 bytes)
zstring ZItemUpgrades::GetButtonText(int iUpgrade) {
    zstring sButtonText = IUpgradeInterface::GetButtonText(iUpgrade);
    EState eState = GetState(iUpgrade);
    if (eState == EQUIPPED) {
        sButtonText = "";
    }
    return sButtonText;
}

// 0x003c90b4: ZBuyUpgrade::Click (164 bytes)
void ZBuyUpgrade::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent != m_iActivateButton) {
        return;
    }
    ZWeaponUpgradeUtils *pWeaponUpgradeUtils = GetHM3GameData()->GetWeaponUpgradeUtils();
    EUpgradeType eUpgrade = pWeaponUpgradeUtils->m_eCurrentUpgrade;
    EHM3ItemType eItem = pWeaponUpgradeUtils->m_eCurrentSelectedItem;
    pWeaponUpgradeUtils->Buy(eUpgrade);
    pWeaponUpgradeUtils->EnableUpgrade(eItem, eUpgrade);
    pWeaponUpgradeUtils->EquipUpgrade(eItem, eUpgrade);
    pGUI->CloseWindow(false);
    pGUI->GetTopWindow()->Invalidate();
}

// 0x0046ba04: IUpgradeInterface::SetDetailedUpgrade (8 bytes)
void IUpgradeInterface::SetDetailedUpgrade(int iUpgrade) {}

// 0x0046ba0c: ZWeaponUpgrade::GetSize (8 bytes)
int32 ZWeaponUpgrade::GetSize() {
    return m_vecUpgrades.m_iSize;
}

// 0x0046ba14: ZWeaponUpgrade::HasDetails (8 bytes)
bool ZWeaponUpgrade::HasDetails() const {
    return true;
}

// 0x0046ba1c: ZItemUpgrades::GetSize (8 bytes)
int32 ZItemUpgrades::GetSize() {
    return 11;
}

// 0x0046ba24: ZItemUpgrades::Setup (8 bytes)
void ZItemUpgrades::Setup() {}

// 0x0046ba2c: ZItemUpgrades::HasDetails (8 bytes)
bool ZItemUpgrades::HasDetails() const {
    return false;
}


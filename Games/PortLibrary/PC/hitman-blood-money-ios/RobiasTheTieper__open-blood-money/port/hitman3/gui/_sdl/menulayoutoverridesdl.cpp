// The menus' PC layout (pc_layout; pclayoutsdl.h), kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the briefing screens'
// rows, columns and line widths and the inventory description's width. Each function
// is a copy of the game's text whose changes test PortPcLayout(), so with the
// setting off it is the PS2 code. Setup is the key function of ZHM3Objectives
// and ZHM3ObjectivesBrief, so those two are members of port subclasses under the
// game members' names (portoverride.h).
//
// ZHM3BriefingDetail::Setup (PS2 0x3cefd8, PC 0x686c30) and
// ZHM3TrainingInfo::Invalidate (PS2 0x3d1758, PC 0x685e10) are not replaced: the
// PC's details column (x + 258), its 10 slider lines and its 540-wide training
// hints belong to the PC's own briefing windows (the <Platform PC> blocks of
// briefing.xml, laid out in a 640 x 480 template, with a 640-wide training
// window), and in the disc's windows, which the port shows, they run past the
// DETAILS panel, the screen's edge and the 460-wide training window
// (docs/guide/enhancements.md).
#include "hitman3/gui/menu/elements/briefingmenu.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/gui/menu/elements/textslider.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/gui/guitool.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/osd.h"
#include "engine/geomsextend/zitem.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/winsys.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/gui/_sdl/pclayoutsdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

typedef ZWINGROUP *PortWinGroups6[6];
OBM_PRIVATE_MEMBER(ObjectivesText, ZHM3Objectives, PortWinGroups6, m_apObjectiveText);
OBM_PRIVATE_MEMBER(ObjectivesCompletedText, ZHM3Objectives, PortWinGroups6, m_apCompletedText);
OBM_PRIVATE_MEMBER(ObjectivesArrow, ZHM3Objectives, PortWinGroups6, m_apArrow);
OBM_PRIVATE_MEMBER(ObjectivesParent, ZHM3Objectives, ZWINGROUP *, m_pParent);
OBM_PRIVATE_MEMBER(ObjectivesResourceManager, ZHM3Objectives, ZResourceManager *, m_pResourceManager);
OBM_PRIVATE_MEMBER(ObjectivesDefaultPos, ZHM3Objectives, V2, m_v2DefaultPos);
OBM_PRIVATE_MEMBER(ObjectivesBriefText, ZHM3ObjectivesBrief, PortWinGroups6, m_apObjectiveText);
OBM_PRIVATE_MEMBER(ObjectivesBriefParent, ZHM3ObjectivesBrief, ZWINGROUP *, m_pParent);
OBM_PRIVATE_MEMBER(ObjectivesBriefResourceManager, ZHM3ObjectivesBrief, ZResourceManager *, m_pResourceManager);

struct PortHM3Objectives : ZHM3Objectives {
    ZGUIElementLink PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
        OBM_SYMBOL(_ZN14ZHM3Objectives5SetupEPfP16ZResourceManagerP9ZWINGROUP);
};

struct PortHM3ObjectivesBrief : ZHM3ObjectivesBrief {
    ZGUIElementLink PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
        OBM_SYMBOL(_ZN19ZHM3ObjectivesBrief5SetupEPfP16ZResourceManagerP9ZWINGROUP);
};

// Port copy of 0x003cd754: ZHM3Objectives::Setup (1448 bytes) (src/hitman3/gui/menu/elements/briefingmenu.cpp)
//
// PC 0x00684b40: rows 18 apart (PS2 16), the objectives 8 to the right and the
// "Completed" column 220 from them (PS2 205). The arrow stays 20 left and 12 up
// from that column on both.
ZGUIElementLink PortHM3Objectives::PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
{
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    ZWINGROUP **m_apObjectiveText = this->*OBM_PRIVATE(ObjectivesText);
    ZWINGROUP **m_apCompletedText = this->*OBM_PRIVATE(ObjectivesCompletedText);
    ZWINGROUP **m_apArrow = this->*OBM_PRIVATE(ObjectivesArrow);
    ZWINGROUP *&m_pParent = this->*OBM_PRIVATE(ObjectivesParent);
    ZResourceManager *&m_pResourceManager = this->*OBM_PRIVATE(ObjectivesResourceManager);
    float *m_v2DefaultPos = this->*OBM_PRIVATE(ObjectivesDefaultPos);
    // Port: the PC layout's row spacing, indent and column.
    const bool bPcLayout = PortPcLayout();
    const int32 lRowSpacing = bPcLayout ? 18 : 16;
    zstring szLocaleKey;
    zstring szTmp;
    V2 v2OffsetPos;
    m_pParent = pParent;
    m_pResourceManager = pResourceManager;
    float fYOffset = -44.0f;
    v2copy(m_v2DefaultPos, v2Pos);
    ZColorSet *pColorSetGreen = g_pGameData->GetMenuElements()->GetColorSet("Green");
    ZColorSet *pColorSetWhite = g_pGameData->GetMenuElements()->GetColorSet("White");
    g_pGameData->GetMenuElements()->GetColorSet("UltraWhite");
    int j = 0;
    for (int i = 0; i < 6; i++) {
        if (pControl->ObjectiveExists(i + 1, false)) {
            v2OffsetPos[0] = bPcLayout ? 8.0f : 0.0f;
            v2OffsetPos[1] = fYOffset + static_cast<float>(j * lRowSpacing);
            j++;
            V2 v2LocalPos;
            v2add(v2LocalPos, v2Pos, v2OffsetPos);
            m_apObjectiveText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetGreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            v2LocalPos[0] += bPcLayout ? 220.0f : 205.0f;
            m_apCompletedText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetWhite, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            if (!*pControl->GetChangedObjectivePath(i + 1) && !*pControl->GetChangedObjectiveText(i + 1)) {
                szLocaleKey.format("/%s/MissionObjectives/%d/Objective", pLevelLinking->GetCurrentLevelName(), i + 1);
                szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            } else {
                if (*pControl->GetChangedObjectivePath(i + 1)) {
                    szLocaleKey.format("/%s/MissionObjectives/%s/Objective", pLevelLinking->GetCurrentLevelName(), pControl->GetChangedObjectivePath(i + 1));
                    szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
                }
                if (*pControl->GetChangedObjectiveText(i + 1)) {
                    szTmp = pControl->GetChangedObjectiveText(i + 1);
                }
            }
            zstring szResult;
            setlocale(0, "danish");
            GetHM3GameData()->ZStringToUpper(szResult, szTmp.c_str());
            setlocale(0, "C");
            m_apObjectiveText[i]->SetText(szResult.c_str());
            v2LocalPos[0] -= 20.0f;
            v2LocalPos[1] -= 12.0f;
            if (pControl->IsObjectiveCompleted(i + 1)) {
                m_apArrow[i] = m_pResourceManager->GetGraphic(v2LocalPos, pColorSetWhite, m_pParent, "BriefingCompletedArrow*", ZResourceManager::ELEFT, -1);
                m_apCompletedText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Completed"));
            } else {
                m_apArrow[i] = m_pResourceManager->GetGraphic(v2LocalPos, pColorSetWhite, m_pParent, "BriefingNotCompletedArrow*", ZResourceManager::ELEFT, -1);
                m_apCompletedText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "NotCompleted"));
            }
        } else {
            m_apArrow[i] = 0;
        }
    }
    return ElementLink;
}

// Port copy of 0x003cddd8: ZHM3ObjectivesBrief::Setup (768 bytes) (src/hitman3/gui/menu/elements/briefingmenu.cpp)
//
// PC 0x00685040: the list starts at y - 35 (PS2 - 37) with rows 18 apart (PS2 16);
// x is 155 on both.
ZGUIElementLink PortHM3ObjectivesBrief::PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
{
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    ZWINGROUP **m_apObjectiveText = this->*OBM_PRIVATE(ObjectivesBriefText);
    ZWINGROUP *&m_pParent = this->*OBM_PRIVATE(ObjectivesBriefParent);
    ZResourceManager *&m_pResourceManager = this->*OBM_PRIVATE(ObjectivesBriefResourceManager);
    // Port: the PC layout's start and row spacing.
    const bool bPcLayout = PortPcLayout();
    const int32 lRowSpacing = bPcLayout ? 18 : 16;
    zstring szLocaleKey;
    zstring szTmp;
    V2 v2OffsetPos;
    m_pParent = pParent;
    m_pResourceManager = pResourceManager;
    float fXOffset = 155.0f;
    float fYOffset = bPcLayout ? -35.0f : -37.0f;
    ZColorSet *pColorSetGreen = g_pGameData->m_pMenuElements->GetColorSet("Green");
    int j = 0;
    for (int i = 0; i < 6; i++) {
        if (pControl->ObjectiveExists(i + 1, false)) {
            v2OffsetPos[0] = fXOffset;
            v2OffsetPos[1] = fYOffset + static_cast<float>(j * lRowSpacing);
            j++;
            V2 v2LocalPos;
            v2add(v2LocalPos, v2Pos, v2OffsetPos);
            m_apObjectiveText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetGreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ECENTER);
            szLocaleKey.format("/%s/MissionObjectives/%d/Objective", pLevelLinking->GetCurrentLevelName(), i + 1);
            szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            zstring szResult;
            setlocale(0, "danish");
            GetHM3GameData()->ZStringToUpper(szResult, szTmp.c_str());
            setlocale(0, "C");
            m_apObjectiveText[i]->SetText(szResult.c_str());
        }
    }
    return ElementLink;
}

// Port copy of 0x003ce2c8: ZHM3InfoList::Setup (1092 bytes) (src/hitman3/gui/menu/elements/briefingmenu.cpp)
//
// PC 0x00685370: the list is at x + 70 (the short list at x + 10; PS2 x + 0), starts
// at y - 55 (the short list at y - 46; PS2 - 55 and - 45), has rows 18 apart (PS2
// 16) and lines 260 wide (PS2 330). The capitals go through zstring::to_upper,
// which pc_fixes replaces (zstringoverridesdl.cpp).
ZGUIElementLink ZHM3InfoList::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
{
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    float fYOffset = -55.0f;
    // Port: the PC layout's column, start, row spacing and line width.
    const bool bPcLayout = PortPcLayout();
    const int32 lRowSpacing = bPcLayout ? 18 : 16;
    const float fXOffset = !bPcLayout ? 0.0f : m_bShortList ? 10.0f
                                                            : 70.0f;
    GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowExclamationMark(false, 10.0f, false);
    GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowTickoffMark(false, 10.0f);
    if (m_bShortList) {
        fYOffset = bPcLayout ? -46.0f : -45.0f;
    }
    int8 i = 0;
    uint8 iCurrentInfoIdx = 0;
    for (; i < (m_bShortList && infoHistory.Count() != 0 ? 4 : 13); i++) {
        if (iCurrentInfoIdx == infoHistory.Count())
            break;
        V2 v2OffsetPos;
        v2OffsetPos[0] = fXOffset;
        v2OffsetPos[1] = fYOffset + static_cast<float>(i * lRowSpacing);
        V2 v2LocalPos;
        v2add(v2LocalPos, v2Pos, v2OffsetPos);
        ZInfoDisplay::sInfoStruct infoStruct = infoHistory[iCurrentInfoIdx];
        ZColorSet *pColorSet;
        switch (infoStruct.eType) {
        case ZInfoDisplay::IT_Info:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Info");
            break;
        case ZInfoDisplay::IT_Hint:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Hint");
            break;
        default:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Warning");
            break;
        }
        m_apInfoText[iCurrentInfoIdx] = pResourceManager->GetTextGroup(v2LocalPos, pColorSet, pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
        m_apInfoText[iCurrentInfoIdx]->SetLineSpacing(-8);
        SetLineWidth(m_apInfoText[iCurrentInfoIdx], bPcLayout ? 260 : 330);
        zstring szTmp = infoStruct.pText;
        szTmp.to_upper();
        m_apInfoText[iCurrentInfoIdx]->SetText(szTmp.c_str());
        int8 iNumLines = GetNumberOfLines(m_apInfoText[iCurrentInfoIdx]);
        if (iNumLines >= 2 && iNumLines <= 4) {
            if (m_bShortList && 4 - iNumLines < i) {
                m_apInfoText[iCurrentInfoIdx]->SetText("");
            }
            i += iNumLines - 1;
        }
        iCurrentInfoIdx++;
    }
    return ElementLink;
}

// Port copy of 0x003cac28: ZHM3InventoryMenu::UpdateItemInfo (2712 bytes) (src/hitman3/gui/menu/elements/inventorymenu.cpp)
//
// PC 0x006815f0: the item description is 300 wide (PS2 360), at the same (76, 36).
void ZHM3InventoryMenu::UpdateItemInfo()
{
    // ZHM3InventoryMenu::CalculateItemPositions skips m_fCurrentAngle for the
    // eHM3SECancel entry, leaving uninitialized stack bytes (e.g. 0xcdcdcdcd =
    // -4.316e+08f). In SpinCircle, garbage + fAdd == garbage in float32, so
    // UpdateItemView hits m_fCurrentAngle <= m_fNextAngle on the first frame
    // and snaps the carousel instead of animating. Setup calls UpdateItemInfo
    // right after InitInventoryList before setting m_bInitialized.
    if (!m_bInitialized) {
        const uint32 lCount = m_InventoryEntryList.Count();
        for (uint32 i = 0; i < lCount; i++) {
            sInventoryEntry &Entry = m_InventoryEntryList[i];
            if (Entry.m_eSpecEntry == eHM3SECancel) {
                const uint32 lOffset = (i + lCount - m_lCurrentFocused) % lCount;
                Entry.m_fCurrentAngle = 6.2831855f / lCount * lOffset + 1.5707964f;
                Entry.m_fNextAngle = Entry.m_fCurrentAngle;
            }
        }
    }
    sInventoryEntry *pEntry = 0;
    if (m_InventoryEntryList.Count() != 0) {
        pEntry = &m_InventoryEntryList[m_lCurrentFocused];
    }
    if (!pEntry) {
        return;
    }
    bool bIsShootingWeapon = ZHM3ItemTool::IsShootingWeapon(pEntry->m_eItemType);
    bool bHasDescription = false;
    zstring szLocale;
    zstring szType;
    const char *pszAllLevelsItems = "AllLevels/Items/";
    const char *pszAllLevelsInterface = "AllLevels/Interface/";
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        m_apText[i]->SetText("");
        if (i >= AMMOLEFT) {
            m_apTypeText[i - AMMOLEFT]->SetText("");
        }
        m_pDescription->SetText("");
    }
    ZHM3ItemWeapon *pWeapon = 0;
    if (bIsShootingWeapon) {
        if (IsGeomType<ZHM3ItemWeapon>(pEntry->m_pItem)) {
            pWeapon = static_cast<ZHM3ItemWeapon *>(pEntry->m_pItem);
        }
    }
    for (int i = 0; i < NUM_OF_TEXTOBJ; i++) {
        szLocale.clean();
        switch (i) {
        case ITEMNAME:
            if (pEntry->m_eSpecEntry == eHM3SECancel) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Cancel");
            } else {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Shortname");
                if (!g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                    szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Longname");
                }
            }
            break;
        case ITEMELABORATION:
            V3 pos;
            GetRightPosOfTextGroup(m_apText[ITEMNAME], pos, 5);
            m_apText[i]->SetPos(pos);
            if (pEntry->m_eSpecEntry == eHM3SEHolster) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Holster");
            } else if (pEntry->m_eSpecEntry == eHM3SEUse) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Use");
            } else if (pEntry->m_eSpecEntry == eHM3SESuitCase && IsGeomType<ZHM3ItemContainer>(pEntry->m_pItem)) {
                ZHM3ItemContainer *pContainer = static_cast<ZHM3ItemContainer *>(pEntry->m_pItem);
                const REFTAB *pRtContainedItems = pContainer->GetContainedItems();
                if (pRtContainedItems && pRtContainedItems->Count() != 0) {
                    szLocale.format("%s%s", pszAllLevelsInterface, "Unpack");
                }
            } else {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Type");
                if (!g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                    szLocale.clean();
                }
            }
            break;
        case AMMOLEFT:
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Description");
            if (g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                bHasDescription = true;
            } else {
                szType.clean();
                szLocale.clean();
                if (pWeapon) {
                    szType.format("%s%s", pszAllLevelsInterface, "AmmoLeft");
                    int32 iNumAmmo = 0;
                    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pEntry->m_pItem);
                    ZHM3ItemAmmo *pAmmo = GetHM3GameData()->GetHitman()->GetInventoryAmmoFor(pWeapon);
                    if (pAmmo) {
                        iNumAmmo = pAmmo->GetNrProjectiles();
                    }
                    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                    if (pHitman->IsDualWeaponsEquipped()) {
                        pWeapon = static_cast<ZHM3ItemWeapon *>(pHitman->GetRHandWeapon());
                        ZHM3ItemWeapon *pLeft = static_cast<ZHM3ItemWeapon *>(pHitman->GetLHandWeapon());
                        if (pWeapon) {
                            iNumAmmo += pWeapon->GetProjectilesInMagazine();
                        }
                        if (pLeft) {
                            iNumAmmo += pLeft->GetProjectilesInMagazine();
                        }
                    } else {
                        iNumAmmo += pWeapon->GetProjectilesInMagazine();
                    }
                    szLocale.format("%d", iNumAmmo);
                } else {
                    if (pEntry->m_eItemType == eHM3NoType) {
                        bHasDescription = false;
                    } else {
                        szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Longname");
                        if (g_pEngineData->m_pLocaleResources->HasResource(szLocale.c_str())) {
                            bHasDescription = true;
                        }
                    }
                }
            }
            break;
        case AMMO:
            szType.format("%s%s", pszAllLevelsInterface, "AmmoType");
            if (ZHM3ItemTool::IsCustomWeapon(pEntry->m_eItemType)) {
                ZWeaponUpgradeUtils upgradeUtils;
                EUpgradeType upgradeType;
                bool bFirst = true;
                while (upgradeUtils.GetNextEnabledUpgrade(pEntry->m_eItemType, upgradeType, bFirst)) {
                    bFirst = false;
                    if (striwcmp(upgradeUtils.UpgradeTypeToName(upgradeType), "Ammo*") != 0) {
                        continue;
                    }
                    szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), upgradeUtils.UpgradeTypeToName(upgradeType));
                    break;
                }
            }
            if (szLocale.empty()) {
                szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Caliber");
            }
            break;
        case CAPACITY:
            szType.format("%s%s", pszAllLevelsInterface, "Capacity");
            if (pWeapon) {
                if (pWeapon->GetAmmoTemplate()) {
                    szLocale.format("%d", pWeapon->GetProjectilesPerMagazine());
                }
            }
            break;
        case LENGTH:
            szType.format("%s%s", pszAllLevelsInterface, "Length");
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Length");
            break;
        case WEIGHT:
            szType.format("%s%s", pszAllLevelsInterface, "Weight");
            szLocale.format("%s%s/%s", pszAllLevelsItems, ZHM3ItemTool::GetHM3ItemName(pEntry->m_eItemType), "Weight");
            break;
        case CONCEALABLE:
            szType.format("%s%s", pszAllLevelsInterface, "Concealable");
            if (pWeapon->GetItemTemplate()->GetItemSize() == ITEMSIZE_SMALL) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Yes");
            } else {
                szLocale.format("%s%s", pszAllLevelsInterface, "No");
            }
            break;
        case TWOHANDED:
            szType.format("%s%s", pszAllLevelsInterface, "TwoHanded");
            if (pWeapon->GetItemTemplate()->GetItemHands() == IH_TWOHANDED || ZHM3ItemTool::GetHM3Type(pEntry->m_pItem) == eHM3CustomHardballerPickup) {
                szLocale.format("%s%s", pszAllLevelsInterface, "Yes");
            } else {
                szLocale.format("%s%s", pszAllLevelsInterface, "No");
            }
            break;
        }
        if (i >= AMMOLEFT && bIsShootingWeapon && !bHasDescription) {
            V3 pos;
            if (!szType.empty()) {
                m_apTypeText[i - AMMOLEFT]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szType.c_str()));
            } else {
                m_apTypeText[i - AMMOLEFT]->SetText("");
            }
            GetRightPosOfTextGroup(m_apTypeText[i - AMMOLEFT], pos, 5);
            m_apText[i]->SetPos(pos);
        }
        if (!szLocale.empty()) {
            if (bHasDescription) {
                V2 v2OffsetPos;
                V2 v2LocalPos;
                v2OffsetPos[0] = 76.0f;
                v2OffsetPos[1] = 36.0f;
                v2add(v2LocalPos, m_v2DefaultPos, v2OffsetPos);
                // Port: the PC layout's width.
                SetLineWidth(m_pDescription, PortPcLayout() ? 300 : 360);
                SetLineSpace(m_pDescription, -4);
                m_pDescription->SetPos(v2LocalPos[0], v2LocalPos[1], 0.0f);
                if (pEntry->m_eItemType == eHM3Binoculars) {
                    sSuitcaseItem suitcaseItem;
                    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(pEntry->m_eItemType, suitcaseItem) && (suitcaseItem.lUpgradeMask & (1 << IU_IMPROVED_BINOCULAR_OPTICS))) {
                        zstring szUpgrade;
                        szUpgrade.clean();
                        szUpgrade.format("%s%s/%s", pszAllLevelsItems, "Equip_ImprovedBinocularOptics", "Description");
                        if (g_pEngineData->m_pLocaleResources->HasResource(szUpgrade.c_str())) {
                            szLocale = szUpgrade;
                        }
                    }
                }
                m_pDescription->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale.c_str()));
            } else {
                m_apText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale.c_str()));
            }
        } else {
            m_apText[i]->SetText("");
        }
        if (i < AMMOLEFT) {
            continue;
        }
        if (bHasDescription || !bIsShootingWeapon) {
            break;
        }
    }
}

// The training hint's PREVIOUS and NEXT. Their window releases their buttons
// back to the resource manager's pool before it closes, so the focus can stay
// on a pooled button whose control id still names the element; the next menu
// key (scrolling the inventory after closing the hint) then reaches the
// element with no button. Port: a released element ignores the key.

// Port copy of 0x003d0cc4: ZHM3TrainingPrev::Click (336 bytes) (src/hitman3/gui/menu/elements/briefingmenu.cpp)
void ZHM3TrainingPrev::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
{
    if (!m_pButton || !m_pButton->IsEnabled())
        return;
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    if (eEvent != (!g_pSysInterface->m_bUseGameController ? eZW_SELECT : eZW_LEFT))
        return;
    if (++ZHM3NextPrev::m_iCurrentIdx == static_cast<int32>(infoHistory.m_lNrEntries) - 1) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->SetFocus();
        m_pButton->Disable();
        ZHM3NextPrev::m_bNextTakeFocus = true;
    }
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    GetHM3GameData()->GetBriefingControl()->SetCurrentHint(ZHM3NextPrev::m_iCurrentIdx);
    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

// Port copy of 0x003d1094: ZHM3TrainingNext::Click (240 bytes) (src/hitman3/gui/menu/elements/briefingmenu.cpp)
void ZHM3TrainingNext::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
{
    if (!m_pButton || !m_pButton->IsEnabled())
        return;
    if (eEvent != (!g_pSysInterface->m_bUseGameController ? eZW_SELECT : eZW_RIGHT))
        return;
    if (--ZHM3NextPrev::m_iCurrentIdx == 0) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->SetFocus();
        m_pButton->Disable();
        ZHM3NextPrev::m_bPrevTakeFocus = true;
    }
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    GetHM3GameData()->GetBriefingControl()->SetCurrentHint(ZHM3NextPrev::m_iCurrentIdx);
    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

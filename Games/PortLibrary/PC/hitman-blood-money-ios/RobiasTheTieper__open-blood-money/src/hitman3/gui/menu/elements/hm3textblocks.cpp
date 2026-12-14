#include "openblood/include_asm.h"
#include "hitman3/gui/menu/elements/hm3textblocks.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"
#include "hitman3/gui/menu/elements/loadsaveinterfaces.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/levelcontrol/money.h"
#include "hitman3/levelcontrol/rating.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"

// 0x003c0664: FormatDollar (864 bytes)
zstring FormatDollar(zstring Text, bool bMakeNegative) {
    int32 amount = atoi(Text.c_str());

    zstring reversedDigits;
    zstring::reverse_iterator reverseDigit;

    for (reverseDigit = Text.rbegin(); reverseDigit != Text.rend(); ++reverseDigit) {
        reversedDigits.push_back(*reverseDigit);
    }

    zstring reversedWithCommas;
    char *digit = reversedDigits.begin();
    int32 iDigits = 0;

    while (digit != reversedDigits.end()) {
        reversedWithCommas.push_back(*digit);
        ++digit;
        if (digit != reversedDigits.end()) {
            ++iDigits;
            if (iDigits == 3) {
                iDigits = 0;
                reversedWithCommas += ",";
            }
        }
    }

    Text.erase(Text.begin(), Text.end());
    if (bMakeNegative && amount) {
        Text += "-";
    }
    Text += "$";

    for (reverseDigit = reversedWithCommas.rbegin(); reverseDigit != reversedWithCommas.rend(); ++reverseDigit) {
        Text.push_back(*reverseDigit);
    }

    return Text;
}

// 0x003c09c4: ZTextSliderGeneric::readParams (264 bytes)
void ZTextSliderGeneric::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextSlider::readParams(atts, pMenuElements);

    char szID[256];
    ReadText(szID, "ID", atts);
    m_strID = szID;
    if (m_strID == "MessageFrom") {
        m_sText = "";
    }
}

// 0x003c0acc: ZTextSliderGeneric::Setup (224 bytes)
ZGUIElementLink ZTextSliderGeneric::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink link = ZTextSlider::Setup(v2Pos, pResourceManager, pParent);

    SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Online", "pleaseWaitDownloading"));

    return link;
}

// 0x003c0bac: ZTextSliderGeneric::Update (8 bytes)
void ZTextSliderGeneric::Update(bool bPushed) {}

// 0x003c0bb4: ZTextSliderGeneric::ReleaseResources (20 bytes)
void ZTextSliderGeneric::ReleaseResources(ZResourceManager *pResourceManager) {
    ZTextSlider::ReleaseResources(pResourceManager);
}

// 0x003c0bc8: ZTextBlockGeneric::readParams (132 bytes)
void ZTextBlockGeneric::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);

    char szID[256];
    ReadText(szID, "ID", atts);
    m_strID = szID;
}

// 0x003c0c4c: ZTextBlockGeneric::SetText (876 bytes)
void ZTextBlockGeneric::SetText() {
    zstring txt;
    txt = "UNKNOWN";
    if (m_strID == "LoginStatus") {
        txt = "...";
    }
    ZMoneySystem *pMoney = GetHM3GameData()->GetMoneySystem();
    if (pMoney) {
        if (m_strID == "BribesCivi") {
            txt.format("%d", pMoney->m_sPrices.iBribeInnocent);
            txt = FormatDollar(txt, false);
        }
        if (m_strID == "BribePolice") {
            txt.format("%d", pMoney->m_sPrices.iBribePolice);
            txt = FormatDollar(txt, false);
        }
        if (m_strID == "BribeIdentity") {
            txt.format("%d", pMoney->m_sPrices.iNewIdentity);
            txt = FormatDollar(txt, false);
        }
    }
    m_pWinGroupText->SetText(txt.c_str());
}

// 0x003c0fb8: ZTextBlockGeneric::Update (8 bytes)
void ZTextBlockGeneric::Update(bool bPushed) {}

// 0x003c0fc0: ZMissionBreakDown::readParams (132 bytes)
void ZMissionBreakDown::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);

    char szID[256];
    ReadText(szID, "ID", atts);
    m_strID = szID;
}

// Each comparison must destroy its temporary zstring before the next ID is tested.
static inline bool MatchesTextID(const zstring &id, const char *name) {
    return id == name;
}

// 0x003c1044: ZMissionBreakDown::Setup (704 bytes)
ZGUIElementLink ZMissionBreakDown::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_bObjectDone = false;
    if (MatchesTextID(m_strID, "ObjectiveText1") || MatchesTextID(m_strID, "Objective1")
        || MatchesTextID(m_strID, "ObjectiveText2") || MatchesTextID(m_strID, "Objective2")
        || MatchesTextID(m_strID, "ObjectiveText3") || MatchesTextID(m_strID, "Objective3")) {
        int32 iObjectNr = m_strID.c_str()[strlen(m_strID.c_str()) - 1] - '0';
        m_bObjectDone = GetHM3GameData()->GetBriefingControl()->IsObjectiveCompleted(iObjectNr);
        if (m_bObjectDone) {
            m_pColorSet = GetHM3GameData()->GetMenuElements()->GetColorSet("MegaGreen");
        } else {
            m_pColorSet = GetHM3GameData()->GetMenuElements()->GetColorSet("MegaRed");
        }
    }
    return ZTextBlock::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003c1304: ZMissionBreakDown::GetExpenses (144 bytes)
int32 ZMissionBreakDown::GetExpenses() {
    sStatStruct stats;
    GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);

    ZMoneySystem *pMoney = GetHM3GameData()->GetMoneySystem();
    uint32 iCiviliansKilled = ZMoneySystem::DamageControlCount(stats.lInnocentsKilled);
    uint32 iPolicemenKilled = ZMoneySystem::DamageControlCount(stats.lPoliceMenKilled);
    uint32 iCiviliansKilledPrice = pMoney->m_sPrices.iInnocentDamageControl;
    uint32 iPolicemenKilledPrice = pMoney->m_sPrices.iPoliceDamageControl;
    uint32 iCustomWeapons = stats.lCustomWeaponsLeftOnLevel;
    uint32 iCustomWeaponsPrice = pMoney->m_sPrices.iRetrieveWeapons;
    uint32 iSuits = stats.lSuitLeftOnLevel;
    uint32 iSuitPrice = pMoney->m_sPrices.iReplacementSuit;
    int32 lExp = iCiviliansKilled * iCiviliansKilledPrice
        + iPolicemenKilled * iPolicemenKilledPrice
        + iCustomWeapons * iCustomWeaponsPrice;
    lExp += iSuits ? iSuitPrice : 0;
    return lExp;
}

static inline void SetMissionTime(zstring &text, uint32 milliseconds) {
    int seconds = milliseconds / 1000;
    int hours = seconds / 3600;
    int minutes = (seconds - hours * 3600) / 60;
    seconds = seconds - hours * 3600 - minutes * 60;
    char buffer[100];
    sprintf(buffer, "%02i:%02i:%02i", hours, minutes, seconds);
    text = zstring(buffer);
}

static inline const char *GetMissionRatingName(ZRatingSystem &ratings, const sStatStruct &stats) {
    return ratings.GetRatingName(static_cast<EViolenceRating>(stats.eViolence),
        static_cast<ENoiseRating>(stats.eNoise), static_cast<ESpecialRating>(stats.eSpecial));
}

static inline uint32 GetMissionRatingMoney(ZRatingSystem &ratings, const sStatStruct &stats) {
    return ratings.GetRatingMoney(static_cast<EViolenceRating>(stats.eViolence),
        static_cast<ENoiseRating>(stats.eNoise), static_cast<ESpecialRating>(stats.eSpecial));
}

static inline int32 AbsoluteAmount(int32 amount) {
    if (amount < 0) {
        amount = -amount;
    }
    return amount;
}

// 0x003c1394: ZMissionBreakDown::SetText (4900 bytes)
void ZMissionBreakDown::SetText() {
    zstring Text;
    Text = "FIXME";

    sStatStruct stats;
    ZLevelLinking *pLevelLink = GetHM3GameData()->GetLevelLinking();
    ZRatingSystem *pRatingSystem = GetHM3GameData()->GetRatingSystem();
    pLevelLink->GetLastCompletedLevelStats(stats);

    if (m_strID == "Expenses") {
        if (GetExpenses()) {
            Text.format("-%d", GetExpenses());
        } else {
            Text = "0";
        }
    }
    if (m_strID == "LevelTime") {
        SetMissionTime(Text, stats.lTime);
    }
    if (m_strID == "Saves") {
        Text.format("%d", stats.lNumSaves);
    }
    if (m_strID == "txtTotalKills") {
        Text.format("%d", stats.lEnemiesKilled + (stats.lTargetsKilled + (stats.lInnocentsKilled + stats.lPoliceMenKilled)));
    }
    if (MatchesTextID(m_strID, "ShotsFired") || MatchesTextID(m_strID, "txtShotsFired")) {
        Text.format("%d", stats.lShotsFired);
    }
    if (m_strID == "txtShotsHit") {
        Text.format("%d", stats.lShotsHit);
    }
    if (m_strID == "txtAccidentKills") {
        Text.format("%d", stats.lAccidentKills);
    }
    if (m_strID == "txtHeadShots") {
        Text.format("%d", stats.lHeadShots);
    }
    if (m_strID == "txtCoversBlown") {
        Text.format("%d", stats.lCoverBlown);
    }
    if (m_strID == "txtWitnesses") {
        Text.format("%d", stats.lWitnesses);
    }
    if (m_strID == "txtCameraCaught") {
        Text.format("%s", g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", stats.lCaughtOnTape ? "Yes2" : "No2"));
    }
    if (m_strID == "Accuracy") {
        Text.format("%2.02f%", stats.lShotsFired ? stats.lShotsHit * 100.0f / stats.lShotsFired : 0.0f);
    }
    if (m_strID == "Enemies") {
        Text.format("%d", stats.lEnemiesKilled);
    }
    if (m_strID == "PoliceKills") {
        Text.format("%d", stats.lPoliceMenKilled);
    }
    if (m_strID == "CiviKills") {
        Text.format("%d", stats.lInnocentsKilled);
    }
    if (m_strID == "Changes") {
        Text.format("%d", stats.lDisguisesUsed);
    }
    if (MatchesTextID(m_strID, "BodieFound") || MatchesTextID(m_strID, "txtBodiesFound")) {
        Text.format("%d", stats.lBodiesFound + stats.lTargetBodiesFound);
    }
    if (MatchesTextID(m_strID, "CloseKills") || MatchesTextID(m_strID, "txtCombatKills")) {
        Text.format("%d", stats.lCloseCombatKills);
    }
    if (m_strID == "LevelRank") {
        Text = GetMissionRatingName(*pRatingSystem, stats);
    }
    if (m_strID == "NotorietyValue") {
        if (GetHM3GameData()->GetLevelLinking()) {
            Text.format("%d/100", GetHM3GameData()->GetLevelLinking()->GetNotoriety());
        } else {
            Text = "0/0";
        }
    }

    ZMoneySystem *pMoney = GetHM3GameData()->GetMoneySystem();
    int32 iLastLevel = pLevelLink->GetProfileHeader()->GetHeader()->lLastCompletedLevel;
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();

    if (pMoney && m_strID == "DamageControl") {
        int32 iVal = AbsoluteAmount(pMoney->CalculateDamageControlExpense(&stats));
        Text.format("%d", iVal);
        Text = FormatDollar(Text, true);
    }
    if (m_strID == "PrimaryTargets") {
        int32 iVal = AbsoluteAmount(
            stats.lMoney - GetMissionRatingMoney(*pRatingSystem, stats) + pMoney->CalculateExpenses(&stats));
        char buffer[100];
        sprintf(buffer, "%i", iVal);
        {
            zstring sVal(buffer);
            Text = sVal;
        }
        Text = FormatDollar(Text, false);
    }
    if (m_strID == "Gross") {
        Text = "600000";
    }
    if (m_strID == "RatingBonus") {
        Text.format("%d", GetMissionRatingMoney(*pRatingSystem, stats));
        Text = FormatDollar(Text, false);
    }
    if (m_strID == "SuitRetrieval") {
        int32 iVal = AbsoluteAmount(pMoney->CalculateReplacemenSuitExpense(&stats));
        Text.format("%d", iVal);
        Text = FormatDollar(Text, true);
    }
    if (m_strID == "CustomWeaponsRetrieval") {
        int32 iVal = AbsoluteAmount(pMoney->CalculateRetrieveWeaponsExpense(&stats));
        Text.format("%d", iVal);
        Text = FormatDollar(Text, true);
    }
    if (m_strID == "TotalPayment") {
        Text.format("%d", stats.lMoney);
        Text = FormatDollar(Text, false);
    }
    if (pMoney && pControl && m_strID == "Objective1") {
        if (!m_bObjectDone) {
            Text = "0";
        } else {
            Text.format("%d", pMoney->m_sPrices.iObjectivePrices[iLastLevel][1]);
        }
    }
    if (m_strID == "Time") {
        SetMissionTime(Text, stats.lTime);
    }
    if (m_strID == "Rating") {
        Text = GetMissionRatingName(*pRatingSystem, stats);
    }
    if (m_pWinGroupText) {
        m_pWinGroupText->SetText(Text.c_str());
    }
}

// 0x003c26b8: IsItemUpgradeOrDefault (120 bytes)
bool IsItemUpgradeOrDefault(EHM3ItemType eHM3Item) {
    switch (eHM3Item) {
    case eHM3Lockpick:
    case eHM3RemoteBomb:
    case eHM3RemoteControl:
    case eHM3CC_FiberWire_01:
    case eHM3CC_Syringe_Anastetic_01:
    case eHM3CC_Syringe_Poison_01:
    case eHM3Suitcase:
    case eHM3ItemVestKevlar:
    case eHM3PainKillers:
    case eHM3Binoculars:
    case eHM3Adrenaline:
    case eHM3ItemCoin:
        return true;
    }
    return false;
}

// 0x003c2730: ZShowVar::Update (308 bytes)
void ZShowVar::Update(bool bHasFocus) {
    if ((!striwcmp(m_sText.c_str(), "HitmanMoney*") && GetHM3GameData()->GetLevelLinking()->GetHitmanMoney() != m_iLastValue)
        || (!striwcmp(m_sText.c_str(), "BriefingMoney*") && GetHM3GameData()->GetLevelLinking()->GetHitmanMoney() != m_iLastValue)
        || (!striwcmp(m_sText.c_str(), "WeaponUpgrades") && GetHM3GameData()->GetWeaponUpgradeUtils()->GetCurrentSelectedItem() != m_iLastValue)) {
        SetText();
    } else if (!striwcmp(m_sText.c_str(), "WeaponDetails")) {
        SCurrentDetailedWeapon sDetailedWeapon = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetCurrentDetailedWeapon();
        if (sDetailedWeapon.iCurrentDetailedWeapon != m_iLastValue) {
            SetText();
        }
    }
}

// 0x003c2864: ZShowVar::SetText (2936 bytes)
void ZShowVar::SetText() {
    zstring Text;
    if (!striwcmp(m_sText.c_str(), "HitmanMoney*")) {
        m_iLastValue = GetHM3GameData()->GetLevelLinking()->GetHitmanMoney();
        Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "AvailableFunds"), m_iLastValue);
    }
    if (!striwcmp(m_sText.c_str(), "BriefingMoney*")) {
        if (!striwcmp(m_sText.c_str(), "BriefingMoney*")) {
            m_iLastValue = GetHM3GameData()->GetLevelLinking()->GetHitmanMoney();
            Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Dollars"), m_iLastValue);
        }
        for (int i = Text.size() - 3; i >= 3; i -= 3) {
            Text.insert(i, ",");
        }
    } else if (!striwcmp(m_sText.c_str(), "CostIntel*")) {
        zstring szIntelNumber = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetTopSubWindow()->GetName();
        const char *pStr = szIntelNumber.c_str();
        while (pStr && *pStr && (*pStr < '0' || '9' < *pStr)) {
            pStr++;
        }
        int lIntelNumber = atoi(pStr);
        if (GetHM3GameData()->GetLevelLinking()->IsIntelBought(static_cast<char>(lIntelNumber))) {
            Text = "";
        } else {
            if (!striwcmp(m_sText.c_str(), "CostIntel*")) {
                m_iLastValue = 3500;
                Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Dollars"), m_iLastValue);
            }
            for (int i = Text.size() - 3; i >= 3; i -= 3) {
                Text.insert(i, ",");
            }
        }
    } else if (!strcasecmp(m_sText.c_str(), "WeaponUpgrades")) {
        EHM3ItemType eSelectedItem = GetHM3GameData()->GetWeaponUpgradeUtils()->GetCurrentSelectedItem();
        m_iLastValue = eSelectedItem;
        zstring LocalePath;
        LocalePath.format("AllLevels/Items/%s", ZHM3ItemTool::GetHM3ItemName(eSelectedItem));
        const char *pszUpgrades = g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "UpgradeName");
        Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str()), pszUpgrades);
    } else if (!strcasecmp(m_sText.c_str(), "WeaponDetails")) {
        SCurrentDetailedWeapon sDetailedWeapon =
            static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetCurrentDetailedWeapon();
        EHM3ItemType eDetailedItem = static_cast<EHM3ItemType>(sDetailedWeapon.iCurrentDetailedWeapon);
        m_iLastValue = eDetailedItem;
        zstring LocalePath;
        LocalePath.format("AllLevels/Items/%s", ZHM3ItemTool::GetHM3ItemName(eDetailedItem));
        Text = g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname");
    } else if (!strcasecmp(m_sText.c_str(), "EquipDialog")) {
        ZWeaponUpgradeUtils *pUpgradeUtils = GetHM3GameData()->GetWeaponUpgradeUtils();
        EHM3ItemType eSelectedItem = pUpgradeUtils->GetCurrentSelectedItem();
        zstring sLocalePath("AllLevels/Upgrades/");
        const char *pszName = ZHM3ItemTool::GetHM3ItemName(eSelectedItem);
        sLocalePath += pszName;
        sLocalePath += "/";
        EUpgradeType eUpgrade = pUpgradeUtils->GetCurrentUpgrade();
        zstring sLocaleKey = pUpgradeUtils->UpgradeTypeToName(eUpgrade);
        sLocaleKey += "/Name";
        Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "EquipUpgrade"),
            g_pEngineData->m_pLocaleResources->GetResourceText(sLocalePath.c_str(), sLocaleKey.c_str()));
        std::vectorS<EUpgradeType, 16> Upgrades;
        pUpgradeUtils->GetNotBoughtDependentUpgrades(eUpgrade, Upgrades);
        int iSize = Upgrades.size();
        Text += " ";
        for (int i = 0; i < iSize; i++) {
            EUpgradeType eUpgrade2 = Upgrades[i];
            sLocaleKey = pUpgradeUtils->UpgradeTypeToName(eUpgrade2);
            sLocaleKey += "/Name";
            const char *pszUpgrade = g_pEngineData->m_pLocaleResources->GetResourceText(sLocalePath.c_str(), sLocaleKey.c_str());
            Text += pszUpgrade;
            if (i < iSize - 2) {
                Text.append(", ", ", " + strlen(", "), std::forward_iterator_tag());
            } else if (i < iSize - 1) {
                Text += " ";
                const char *pszAnd = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "and");
                Text += pszAnd;
                Text += " ";
            }
        }
        Text += ".";
        zstring sPrice;
        pUpgradeUtils->CreateCostString(sPrice, eUpgrade);
        zstring sPrice2;
        sPrice2.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "TotalUpgradePrice"), sPrice.c_str());
        Text += "\n";
        Text += sPrice2;
    } else if (!strcasecmp(m_sText.c_str(), "NonConcealable")) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        sSuitcaseItem suitcaseItem;
        pLevelLinking->GetSuitcaseItemReset();
        while (pLevelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
            if (ZHM3ItemTool::GetItemCategory(suitcaseItem.ItemType) == NONCONCEALABLE) {
                const char *pszName = ZHM3ItemTool::GetHM3ItemName(suitcaseItem.ItemType);
                zstring sLocaleKey;
                sLocaleKey.format("%s/Longname", pszName);
                Text.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Dialog", "NonConcealableWeaponDialog"),
                    g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Items", sLocaleKey.c_str()));
                break;
            }
        }
    } else if (!strcasecmp(m_sText.c_str(), "CorruptWarning")) {
        ZListDataInterface *pListInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetListDataInterface("ProfileList");
        if (static_cast<ZProfileList *>(pListInterface)->ContainsCorruptData()) {
            Text = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/XboxSaveLoad", "ProfileDamaged");
        }
    }
    zstring sText;
    g_pGameData->InsertIconsInText(sText, Text.c_str(), false);
    m_pWinGroupText->SetText(sText.c_str());
}

// 0x003c33dc: ZHeader::SetText (148 bytes)
void ZHeader::SetText() {
    if (!m_sText.empty()) {
        m_pWinGroupText->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str()));
    } else {
        m_pWinGroupText->SetText(g_pEngineData->m_pLocaleResources->GetResourceText(
            "AllLevels/Interface/Headers",
            static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetXMLGUISystem()->GetTopWindow()->GetName()));
    }
}

// 0x003c3470: ZProfileName::SetText (196 bytes)
void ZProfileName::SetText() {
    sProfileHeader *pProfile = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    if (strlen(pProfile->sProfileName) == 0) {
        return;
    }
    zstring sName("( ");
    sName += pProfile->sProfileName;
    sName += " )";
    m_pWinGroupText->SetText(sName.c_str());
}

// 0x003c3534: ZSaveGameSizeTextBlock::SetText (308 bytes)
void ZSaveGameSizeTextBlock::SetText() {
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    IHM3SaveInterface *pSaveInterface = pHM3MenuElements->GetSaveInterface();
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    int iSaveGameSize = pSaveInterface->GetSaveGameSize();
    int iStrLen = strlen(pszLocale);
    int iCount = 0;
    for (int i = 0; i < iStrLen; i++) {
        if (pszLocale[i] == '%') {
            iCount++;
        }
    }
    zstring szMessage(pszLocale);
    switch (iCount) {
    case 1:
        szMessage.format(pszLocale, iSaveGameSize);
        break;
    case 2:
        szMessage.format(pszLocale, iSaveGameSize, iSaveGameSize);
        break;
    }
    m_pWinGroupText->SetText(szMessage.c_str());
}

// 0x003c3668: ZMissingSpaceGameSizeTextBlock::SetText (264 bytes)
void ZMissingSpaceGameSizeTextBlock::SetText() {
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    IHM3SaveInterface *pSaveInterface = pHM3MenuElements->GetSaveInterface();
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    int iSaveGameSize = pSaveInterface->GetMissingSpace();
    zstring szMessage;
    szMessage.format(pszLocale, iSaveGameSize);
    zstring szResult;
    g_pGameData->InsertIconsInText(szResult, szMessage.c_str(), false);
    m_pWinGroupText->SetText(szResult.c_str());
}

// 0x003c3770: ZProfileTextBlock::SetText (168 bytes)
void ZProfileTextBlock::SetText() {
    sProfileHeader *pProfile = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    zstring szMessage;
    szMessage.format(pszLocale, pProfile->sProfileName);
    m_pWinGroupText->SetText(szMessage.c_str());
}

// 0x003c3818: ZMaxProfileTextBlock::SetText (192 bytes)
void ZMaxProfileTextBlock::SetText() {
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    IHM3SaveInterface *pSaveInterface = pHM3MenuElements->GetSaveInterface();
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    int iMaxNumberOfProfiles = pSaveInterface->GetMaxNumberOfProfiles();
    zstring szMessage;
    szMessage.format(pszLocale, iMaxNumberOfProfiles);
    m_pWinGroupText->SetText(szMessage.c_str());
}

// 0x003c38d8: ZSaveGameTextBlock::SetText (276 bytes)
void ZSaveGameTextBlock::SetText() {
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    IHM3SaveInterface *pSaveInterface = pHM3MenuElements->GetSaveInterface();
    int iSelectedSaveSlot = pSaveInterface->GetSaveGameSlot();
    ZListDataInterface *pSaveGameList = pHM3MenuElements->GetListDataInterface("SaveGameList");
    zstring sSaveGameName;
    pSaveGameList->GetText(iSelectedSaveSlot, 0, sSaveGameName);
    zstring szMessage;
    const char *pszLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    szMessage.format(pszLocale, sSaveGameName.c_str());
    m_pWinGroupText->SetText(szMessage.c_str());
}

// 0x003c39ec: ZLimitSaveGameTextBlock::SetText (360 bytes)
void ZLimitSaveGameTextBlock::SetText() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    int32 iDifficultyLevel = pLevelLinking->GetDifficulty();
    zstring sText;
    switch (iDifficultyLevel) {
    case eNORMAL:
        sText.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Dialog", "SaveLimit_Normal"), pLevelLinking->GetNumOfSaveGamesAllowed());
        break;
    case eEXPERT:
        sText.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Dialog", "SaveLimit_Expert"), pLevelLinking->GetNumOfSaveGamesAllowed());
        break;
    case ePROFESSIONAL:
        sText = zstring(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Dialog", "SaveLimit_Pro"));
        break;
    }
    m_pWinGroupText->SetText(sText.c_str());
}

// 0x003c3b54: ZSaveGameCountTextBlock::SetText (256 bytes)
void ZSaveGameCountTextBlock::SetText() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    int32 iDifficulty = pLevelLinking->GetDifficulty();
    if (iDifficulty == eROOKIE) {
        return;
    }
    if (iDifficulty == ePROFESSIONAL) {
        return;
    }
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    IHM3SaveInterface *pSaveInterface = pHM3MenuElements->GetSaveInterface();
    m_iNumOfSaveGames = pSaveInterface->GetNumOfSaves();
    zstring sText;
    sText.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str()),
        pSaveInterface->GetNumOfSaves(), pLevelLinking->GetNumOfSaveGamesAllowed());
    m_pWinGroupText->SetText(sText.c_str());
}

// 0x003c3c54: ZSaveGameCountTextBlock::Update (92 bytes)
void ZSaveGameCountTextBlock::Update(bool bPushed) {
    ZHM3MenuElements *pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
    if (m_iNumOfSaveGames != pHM3MenuElements->GetSaveInterface()->GetNumOfSaves()) {
        SetText();
    }
}

// 0x003c3cb0: ZSelectedWeapons::ZSelectedWeapons (52 bytes)
ZSelectedWeapons::ZSelectedWeapons() {
    m_iNumOfSelectedItems = 0;
}

// 0x003c3ce4: ZSelectedWeapons::SetText (424 bytes)
void ZSelectedWeapons::SetText() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    zstring SelectedItems(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "StandardEquipment"));
    sSuitcaseItem suitcaseItem;
    pLevelLinking->GetSuitcaseItemReset();
    while (pLevelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
        zstring LocalePath("AllLevels/Items/");
        if (!IsItemUpgradeOrDefault(suitcaseItem.ItemType)) {
            const char *pszItemName = ZHM3ItemTool::GetHM3ItemName(suitcaseItem.ItemType);
            LocalePath += pszItemName;
            zstring ItemName;
            ItemName.format("\n%s", g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname"));
            SelectedItems += ItemName;
        }
    }
    m_pWinGroupText->SetText(SelectedItems.c_str());
}

// 0x003c3e8c: ZSelectedWeapons::Update (36 bytes)
void ZSelectedWeapons::Update(bool bPushed) {
    SetText();
}

// 0x003c3eb0: ZBuildID::SetText (8 bytes)
void ZBuildID::SetText() {}

// 0x003c3eb8: ZGeneralTextBlock::SetText (80 bytes)
void ZGeneralTextBlock::SetText(const char *pString) {
    m_str = zstring(pString);
}

// 0x003c3f08: ZGeneralTextBlock::Update (48 bytes)
void ZGeneralTextBlock::Update(bool bPushed) {
    m_pWinGroupText->SetText(m_str.c_str());
}

// 0x003c3f38: ZMenuStatValueString::readParams (68 bytes)
void ZMenuStatValueString::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadInt(m_iId, atts, "Id");
}

// IDs read from the menu XML by ZMenuStatValueString::readParams.
enum EMenuStatId {
    MENU_STAT_TIME = 0,
    MENU_STAT_SAVES = 1,
    MENU_STAT_SHOTS_FIRED = 2,
    MENU_STAT_ACCURACY = 3,
    MENU_STAT_POLICE_KILLED = 4,
    MENU_STAT_CIVILIANS_KILLED = 5,
    MENU_STAT_DISGUISES = 6,
    MENU_STAT_ALARMS = 7,
    MENU_STAT_BODIES_FOUND = 8,
    MENU_STAT_FIBERWIRE_KILLS = 9,
    MENU_STAT_RANK = 10
};

// 0x003c3f7c: ZMenuStatValueString::Update (556 bytes)
void ZMenuStatValueString::Update(bool bPushed) {
    char buf[512];
    uint32 value;
    switch (m_iId) {
    case MENU_STAT_SAVES:
        value = ZHM3LevelControl::m_stats.lNumSaves;
        break;
    case MENU_STAT_SHOTS_FIRED:
        value = ZHM3LevelControl::m_stats.lShotsFired;
        break;
    case MENU_STAT_POLICE_KILLED:
        value = ZHM3LevelControl::m_stats.lPoliceMenKilled;
        break;
    case MENU_STAT_CIVILIANS_KILLED:
        value = ZHM3LevelControl::m_stats.lInnocentsKilled;
        break;
    case MENU_STAT_DISGUISES:
        value = ZHM3LevelControl::m_stats.lDisguisesUsed;
        break;
    case MENU_STAT_ALARMS:
        value = ZHM3LevelControl::m_stats.lAlarms;
        break;
    case MENU_STAT_BODIES_FOUND:
        value = ZHM3LevelControl::m_stats.lBodiesFound + ZHM3LevelControl::m_stats.lTargetBodiesFound;
        break;
    case MENU_STAT_FIBERWIRE_KILLS:
        value = ZHM3LevelControl::m_stats.lFiberwireKills;
        break;
    default:
        switch (m_iId) {
        case MENU_STAT_TIME:
            value = ZHM3LevelControl::m_stats.lTime;
            // This legacy display uses 1024 ticks per second and shows total seconds.
            sprintf(buf, "%02im%02i", value / (60 * 1024), value / 1024);
            break;
        case MENU_STAT_ACCURACY:
            if (ZHM3LevelControl::m_stats.lShotsFired != 0) {
                sprintf(buf, "%2.02f%",
                    static_cast<float>(ZHM3LevelControl::m_stats.lShotsHit) * 100.0f
                        / static_cast<float>(ZHM3LevelControl::m_stats.lShotsFired));
            } else {
                sprintf(buf, "0%");
            }
            break;
        case MENU_STAT_RANK:
            sprintf(buf, "Somerank");
            break;
        default:
            m_pWinGroupText->SetText("<Invalid Stat.ValueString>");
            break;
        }
        m_pWinGroupText->SetText(buf);
        return;
    }
    sprintf(buf, "%u", value);
    m_pWinGroupText->SetText(buf);
}

// 0x0046b744: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::insert<char const*> (524 bytes)
// Debug signature: void std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::insert<char const*>(/* s1 17 */ const basic_string<char,std::string_char_traits<char>,std::allocator<char> > *this, /* s4 20 */ char *__position, /* s6 22 */ const char *__first, /* s7 23 */ const char *__last)
// MATCH: 26.0% (34/131 instructions identical)
#ifdef NON_MATCHING
template <class CharT, class Traits, class Alloc>
template <class Iterator>
void std::basic_string<CharT, Traits, Alloc>::insert(CharT *__position, Iterator __first, Iterator __last, const std::forward_iterator_tag &) {
    if (__first == __last) {
        return;
    }
    const int __n = __last - __first;
    if (static_cast<int>(this->m_EndOfStorage.m_pData - this->m_pFinish) >= __n + 1) {
        const int __elemsAfter = this->m_pFinish - __position;
        if (__elemsAfter >= __n) {
            _S_copy_chars(this->m_pFinish + 1 - __n, this->m_pFinish + 1, this->m_pFinish + 1);
            this->m_pFinish += __n;
            _S_copy_chars(__position, __position + __elemsAfter - __n + 1, __position + __n);
            _S_copy_chars(__first, __last, __position);
        } else {
            Iterator __middle = __first + __elemsAfter + 1;
            _S_copy_chars(__middle, __last, this->m_pFinish + 1);
            this->m_pFinish += __n - __elemsAfter;
            _S_copy_chars(__position, __position + __elemsAfter + 1, __position + __n);
            this->m_pFinish += __elemsAfter;
            _S_copy_chars(__first, __middle, __position);
        }
        return;
    }
    const int __size = this->m_pFinish - this->m_pStart;
    const int __length = __size + max(__size, __n) + 1;
    CharT *__newStart = Alloc::allocate(__length);
    CharT *__newFinish = _S_copy_chars(this->m_pStart, __position, __newStart);
    __newFinish = _S_copy_chars(__first, __last, __newFinish);
    __newFinish = _S_copy_chars(__position, this->m_pFinish, __newFinish);
    *__newFinish = 0;
    this->_M_deallocate_block();
    this->m_pStart = __newStart;
    this->m_pFinish = __newFinish;
    this->m_EndOfStorage.m_pData = __newStart + __length;
}

template void std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::insert<char const *>(
    char *, const char *, const char *, const std::forward_iterator_tag &);
#else
INCLUDE_ASM("asm/nonmatchings/hitman3/gui/menu/elements/hm3textblocks/0046b744.s", ob_0046b744);
#endif

// 0x0046b950: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::insert (180 bytes)
template std::basic_string<char, std::string_char_traits<char>, std::allocator<char> > &
std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::insert(unsigned int, const char *);


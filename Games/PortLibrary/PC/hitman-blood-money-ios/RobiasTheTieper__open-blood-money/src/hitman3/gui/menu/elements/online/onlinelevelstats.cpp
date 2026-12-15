#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/money.h"

// 0x003bce34: ZOnlineLevelStats::Setup (8 bytes)
void ZOnlineLevelStats::Setup() {}

// 0x003bce3c: ZOnlineLevelStats::Click (8 bytes)
void ZOnlineLevelStats::Click(int32 iId) {}

enum EExpenseRow {
    EXPENSE_CIVILIANS,
    EXPENSE_POLICE,
    EXPENSE_CUSTOM_WEAPONS,
    EXPENSE_SUIT,
    EXPENSE_ROW_COUNT
};

enum EExpenseColumn { EXPENSE_DESCRIPTION,
    EXPENSE_COST };

// 0x003bce44: ZOnlineLevelStats::GetText (552 bytes)
void ZOnlineLevelStats::GetText(int32 iId, int32 iSubId, zstring& sText) {
    sStatStruct stats;
    GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);
    uint32 iCiviliansKilled = ZMoneySystem::DamageControlCount(stats.lInnocentsKilled);
    uint32 iCiviliansKilledPrice = GetHM3GameData()->GetMoneySystem()->m_sPrices.iInnocentDamageControl;
    uint32 iPolicemenKilled = ZMoneySystem::DamageControlCount(stats.lPoliceMenKilled);
    uint32 iPolicemenKilledPrice = GetHM3GameData()->GetMoneySystem()->m_sPrices.iPoliceDamageControl;
    uint32 iCustomWeapons = stats.lCustomWeaponsLeftOnLevel;
    uint32 iCustomWeaponsPrice = GetHM3GameData()->GetMoneySystem()->m_sPrices.iRetrieveWeapons;
    uint32 iSuits = stats.lSuitLeftOnLevel;
    uint32 iSuitPrice = GetHM3GameData()->GetMoneySystem()->m_sPrices.iReplacementSuit;
    switch (iSubId) {
    case EXPENSE_DESCRIPTION:
        switch (iId) {
        case EXPENSE_CIVILIANS:
            sText.format("%d CIVILIANS CLEANED UP", iCiviliansKilled);
            break;
        case EXPENSE_POLICE:
            sText.format("%d POLICEMEN CLEANED UP", iPolicemenKilled);
            break;
        case EXPENSE_CUSTOM_WEAPONS:
            sText.format("%d CUSTOM WEAPONS", iCustomWeapons);
            break;
        case EXPENSE_SUIT:
            if (iSuits != 0) {
                sText = "SUIT RETRIEVAL";
            } else {
                sText = "SUIT RETRIEVAL NOT NECESSARY";
            }
            break;
        }
        break;
    case EXPENSE_COST:
        switch (iId) {
        case EXPENSE_CIVILIANS:
            sText.format("%d", iCiviliansKilled * iCiviliansKilledPrice);
            break;
        case EXPENSE_POLICE:
            sText.format("%d", iPolicemenKilled * iPolicemenKilledPrice);
            break;
        case EXPENSE_CUSTOM_WEAPONS:
            sText.format("%d", iCustomWeapons * iCustomWeaponsPrice);
            break;
        case EXPENSE_SUIT:
            if (iSuits != 0) {
                sText.format("%d", iSuitPrice);
            } else {
                sText = "0";
            }
            break;
        }
        break;
    }
}

// 0x003bd06c: ZOnlineLevelStats::GetNumOfElements (8 bytes)
int32 ZOnlineLevelStats::GetNumOfElements() { return EXPENSE_ROW_COUNT; }

// 0x0046b610: ZOnlineLevelStats::~ZOnlineLevelStats (16 bytes)
ZOnlineLevelStats::~ZOnlineLevelStats() {}

// 0x0046b620: ZOnlineLevelStats::~ZOnlineLevelStats (32 bytes)

// 0x0046b640: ZListDataInterface::Click (48 bytes)
void ZListDataInterface::Click(int32 iId, eZWUserEvents eEvent) {
    if (eEvent == eZW_SELECT) {
        Click(iId);
    }
}

// 0x0046b670: ZListDataInterface::Enable (8 bytes)
void ZListDataInterface::Enable(int32 iId) {}

// 0x0046b678: ZListDataInterface::GetEnabled (8 bytes)
bool ZListDataInterface::GetEnabled(int32 iId) { return false; }

// 0x0046b680: ZListDataInterface::FocusChanged (8 bytes)
void ZListDataInterface::FocusChanged(int32 iId) {}

// 0x0046b688: ZListDataInterface::SetWindow (8 bytes)
void ZListDataInterface::SetWindow(zstring sText) {}

// 0x0046b690: ZListDataInterface::Close (8 bytes)
void ZListDataInterface::Close() {}

// 0x0046b698: ZListDataInterface::GetMaxNumOfButtons (8 bytes)
int32 ZListDataInterface::GetMaxNumOfButtons() { return 4; }

// 0x0046b6a0: ZListDataInterface::GetFocus (8 bytes)
int32 ZListDataInterface::GetFocus() { return 0; }

// 0x0046b6a8: ZListDataInterface::GetSelectedItem (8 bytes)
int32 ZListDataInterface::GetSelectedItem() { return -1; }

// 0x0046b6b0: ZListDataInterface::Cancel (8 bytes)
void ZListDataInterface::Cancel() {}

// 0x0046b6b8: ZListDataInterface::Update (8 bytes)
void ZListDataInterface::Update() {}

// 0x0046b6c0: ZListDataInterface::IgnoreLineInGUI (8 bytes)
bool ZListDataInterface::IgnoreLineInGUI(int32 iLineNumber) { return false; }

// 0x0046b6c8: ZListDataInterface::GetColorSet (8 bytes)
const char* ZListDataInterface::GetColorSet(int32 iId) { return 0; }

// 0x0046b6d0: ZListDataInterface::GetButtonGraphic (8 bytes)
const char* ZListDataInterface::GetButtonGraphic(int32 iId) { return 0; }

// 0x0046b6d8: ZListDataInterface::GetButtonGraphicMultiple (44 bytes)
const char* ZListDataInterface::GetButtonGraphicMultiple(int32 iId, int iSubId) {
    if (iSubId == 0) {
        return GetButtonGraphic(iId);
    }
    return 0;
}

// 0x0046b704: ZListDataInterface::~ZListDataInterface (16 bytes)

// 0x0046b714: ZListDataInterface::~ZListDataInterface (32 bytes)

// 0x0046b734: ZListDataInterface::Click (8 bytes)
void ZListDataInterface::Click(int32 iId) {}


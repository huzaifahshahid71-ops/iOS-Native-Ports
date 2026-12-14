#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_MONEY_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_MONEY_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levellinking.h"

struct sPricesStruct {
    uint32 iObjectivePrices[13][6];  // 0x000
    uint32 iTierPrices[5];           // 0x138
    uint32 iTierUpgradePrice[5];     // 0x14c
    uint32 iExtraBriefing;           // 0x160
    uint32 iAdditionalInfo;          // 0x164
    uint32 iPlaceClothbundle;        // 0x168
    uint32 iPlaceHandgun;            // 0x16c
    uint32 iPlaceSilencedHandgun;    // 0x170
    uint32 iPlaceSMG;                // 0x174
    uint32 iPlaceExtraSyringes;      // 0x178
    uint32 iDisablingAlarms;         // 0x17c
    uint32 iGuardsNotFrisking;       // 0x180
    uint32 iRetrieveWeapons;         // 0x184
    uint32 iReplacementSuit;         // 0x188
    uint32 iInnocentDamageControl;   // 0x18c
    uint32 iPoliceDamageControl;     // 0x190
    uint32 iRetrieveVideotapes;      // 0x194
    uint32 iBribeInnocent;           // 0x198
    uint32 iBribePolice;             // 0x19c
    uint32 iNewIdentity;             // 0x1a0
};

class ZMoneySystem {
public:
    ZMoneySystem();
    void LoadSettings();
    uint32 CalculateObjectiveMoney(sStatStruct *pStats);
    int GetCurrentTier();
    uint32 UpgradePrice(int iTier);
    uint32 CalculateExpenses(sStatStruct *pStats);
    uint32 CalculateDamageControlExpense(sStatStruct *pStats);
    uint32 CalculateRetrieveWeaponsExpense(sStatStruct *pStats);
    uint32 CalculateReplacemenSuitExpense(sStatStruct *pStats);

    // The mission breakdown and actual bill cap each category separately.
    static uint32 DamageControlCount(uint32 count) {
        if (count > 20) {
            count = 20;
        }
        return count;
    }

    // The text-block elements read the bribe prices straight out of the
    // recovered price table, so the struct is part of the public interface.
    sPricesStruct m_sPrices;
};

typedef char check_spricesstruct_size[(sizeof(void *) != 4 || (sizeof(sPricesStruct) == 0x1a4)) ? 1 : -1];
typedef char check_zmoneysystem_size[(sizeof(void *) != 4 || (sizeof(ZMoneySystem) == 0x1a4)) ? 1 : -1];

#include "engine/zstdlib/simplexml.h"

class ZMoneySystemXMLReader : public SimpleXML {
public:
    ZMoneySystemXMLReader(sPricesStruct *settings);
    virtual bool XMLParse(const char *pszFileName);
    virtual void startElement(const char *name, const char **atts);

private:
    sPricesStruct *m_pSettings;
    float ReadValue(const char **atts);
    int32 ReadLevelNumberAttribute(const char **atts);
    uint32 ReadNumberAttribute(const char **atts);
    void ReadObjective(const char **atts);
    int32 m_iCurrentLevel;
    int32 m_iCurrentTier;
};

typedef char check_zmoneysystemxmlreader_size[(sizeof(void *) != 4 || (sizeof(ZMoneySystemXMLReader) == 0x1b8)) ? 1 : -1];

#endif

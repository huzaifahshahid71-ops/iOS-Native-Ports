#include "engine/system/sysfile.h"
#include "common/basic/zfilepath.h"
#include "openblood/crt.h"
#include "hitman3/levelcontrol/money.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/minmaxoperator.h"

// 0x00405818: ZMoneySystem::ZMoneySystem (28 bytes)
ZMoneySystem::ZMoneySystem() {
    memset(&m_sPrices, 0, sizeof(m_sPrices));
}

// 0x00405834: ZMoneySystem::LoadSettings (112 bytes)
void ZMoneySystem::LoadSettings() {
    ZMoneySystemXMLReader XMLReader(&m_sPrices);
    ZFilePath FilePath;
    FilePath.Clear();
    FilePath.Append("Money.xml");
    XMLReader.XMLParse(FilePath.AsChar());
}

// 0x004058a4: ZMoneySystem::CalculateObjectiveMoney (192 bytes)
uint32 ZMoneySystem::CalculateObjectiveMoney(sStatStruct *pStats) {
    ZHM3BriefingControl *pBriefing = GetHM3GameData()->GetBriefingControl();
    uint32 lMoney = 0;
    int32 i = 0;
    int32 iObjective;
    do {
        iObjective = i + 1;
        if (!pBriefing->ObjectiveExists(iObjective, pStats->lCurrentLevel, true)) {
            break;
        }
        if (pBriefing->IsObjectiveCompleted(iObjective)) {
            lMoney += m_sPrices.iObjectivePrices[pStats->lCurrentLevel][i];
        }
        i = iObjective;
    } while (iObjective < 7);
    return lMoney;
}

// 0x00405964: ZMoneySystem::GetCurrentTier (104 bytes)
int ZMoneySystem::GetCurrentTier() {
    uint32 lTotalMoney = GetHM3GameData()->GetLevelLinking()->GetHitmanTotalMoney();
    int iTier = 0;
    while (lTotalMoney >= m_sPrices.iTierPrices[iTier + 1] && iTier < 4) {
        iTier++;
    }
    return iTier;
}

// 0x004059cc: ZMoneySystem::UpgradePrice (16 bytes)
uint32 ZMoneySystem::UpgradePrice(int iTier) {
    return m_sPrices.iTierUpgradePrice[iTier];
}

// 0x004059dc: ZMoneySystem::CalculateExpenses (96 bytes)
uint32 ZMoneySystem::CalculateExpenses(sStatStruct *pStats) {
    return CalculateDamageControlExpense(pStats) + CalculateRetrieveWeaponsExpense(pStats) + CalculateReplacemenSuitExpense(pStats);
}

// 0x00405a3c: ZMoneySystem::CalculateDamageControlExpense (72 bytes)
uint32 ZMoneySystem::CalculateDamageControlExpense(sStatStruct *pStats) {
    if (GetHM3GameData()->GetLevelLinking()->GetDifficulty() == 0) {
        return 0;
    }
    uint32 lInnocents = DamageControlCount(pStats->lInnocentsKilled);
    uint32 lPolice = DamageControlCount(pStats->lPoliceMenKilled);
    return lInnocents * m_sPrices.iInnocentDamageControl + lPolice * m_sPrices.iPoliceDamageControl;
}

// 0x00405a84: ZMoneySystem::CalculateRetrieveWeaponsExpense (40 bytes)
uint32 ZMoneySystem::CalculateRetrieveWeaponsExpense(sStatStruct *pStats) {
    if (GetHM3GameData()->GetLevelLinking()->GetDifficulty() == 0) {
        return 0;
    }
    return pStats->lCustomWeaponsLeftOnLevel * m_sPrices.iRetrieveWeapons;
}

// 0x00405aac: ZMoneySystem::CalculateReplacemenSuitExpense (40 bytes)
uint32 ZMoneySystem::CalculateReplacemenSuitExpense(sStatStruct *pStats) {
    if (GetHM3GameData()->GetLevelLinking()->GetDifficulty() == 0) {
        return 0;
    }
    return pStats->lSuitLeftOnLevel * m_sPrices.iReplacementSuit;
}

// 0x00405ad4: ZMoneySystemXMLReader::ZMoneySystemXMLReader (28 bytes)
ZMoneySystemXMLReader::ZMoneySystemXMLReader(sPricesStruct *settings) : m_pSettings(settings), m_iCurrentTier(-1) {}

// 0x00405af0: ZMoneySystemXMLReader::XMLParse (192 bytes)
bool ZMoneySystemXMLReader::XMLParse(const char *pszFileName) {
    int32 fileSize = g_pSysFile->GetSize(pszFileName, false);
    if (fileSize > 0) {
        char *buffer = static_cast<char *>(__builtin_alloca(fileSize));
        g_pSysFile->Load(pszFileName, buffer, fileSize, 0, false);
        XML_Parse(buffer, fileSize, 1);
        return true;
    }
    return false;
}

// 0x00405bb0: ZMoneySystemXMLReader::startElement (1212 bytes)
void ZMoneySystemXMLReader::startElement(const char *name, const char **atts) {
    if (strcmp("Money", name) == 0) {
        return;
    }
    if (strcmp("Level", name) == 0) {
        m_iCurrentLevel = ReadLevelNumberAttribute(atts);
        return;
    }
    if (strcmp("Objective", name) == 0) {
        ReadObjective(atts);
        return;
    }
    if (strcmp("Tier", name) == 0) {
        m_iCurrentTier = ReadNumberAttribute(atts);
        if (m_iCurrentTier != 0 && m_iCurrentTier < 6) {
            m_pSettings->iTierPrices[m_iCurrentTier - 1] = static_cast<int32>(ReadValue(atts));
        }
        return;
    }
    if (strcmp("UpgradePrice", name) == 0) {
        if (m_iCurrentTier != 0 && m_iCurrentTier < 6) {
            m_pSettings->iTierUpgradePrice[m_iCurrentTier - 1] = static_cast<int32>(ReadValue(atts));
        }
        return;
    }
    if (strcmp("ExtraBriefing", name) == 0) {
        m_pSettings->iExtraBriefing = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("AdditionalInfo", name) == 0) {
        m_pSettings->iAdditionalInfo = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PlaceClothbundle", name) == 0) {
        m_pSettings->iPlaceClothbundle = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PlaceHandgun", name) == 0) {
        m_pSettings->iPlaceHandgun = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PlaceSilencedHandgun", name) == 0) {
        m_pSettings->iPlaceSilencedHandgun = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PlaceSMG", name) == 0) {
        m_pSettings->iPlaceSMG = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PlaceExtraSyringes", name) == 0) {
        m_pSettings->iPlaceExtraSyringes = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("DisablingAlarms", name) == 0) {
        m_pSettings->iDisablingAlarms = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("GuardsNotFrisking", name) == 0) {
        m_pSettings->iGuardsNotFrisking = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("RetrieveWeapons", name) == 0) {
        m_pSettings->iRetrieveWeapons = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("ReplacementSuit", name) == 0) {
        m_pSettings->iReplacementSuit = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("InnocentDamageControl", name) == 0) {
        m_pSettings->iInnocentDamageControl = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("PoliceDamageControl", name) == 0) {
        m_pSettings->iPoliceDamageControl = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("RetrieveVideotapes", name) == 0) {
        m_pSettings->iRetrieveVideotapes = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("BribeInnocent", name) == 0) {
        m_pSettings->iBribeInnocent = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("BribePolice", name) == 0) {
        m_pSettings->iBribePolice = static_cast<int32>(ReadValue(atts));
        return;
    }
    if (strcmp("NewIdentity", name) == 0) {
        m_pSettings->iNewIdentity = static_cast<int32>(ReadValue(atts));
        return;
    }
}

// 0x0040606c: ZMoneySystemXMLReader::ReadLevelNumberAttribute (80 bytes)
int32 ZMoneySystemXMLReader::ReadLevelNumberAttribute(const char **atts) {
    const char *pszValue = GetAttr(atts, "name");
    if (pszValue) {
        int iLevelNum = GetHM3GameData()->GetLevelLinking()->LevelNameToNum(pszValue);
        int32 iLevel = -1;
        if (iLevelNum >= 0) {
            iLevel = iLevelNum;
        }
        return iLevel;
    }
    return -1;
}

// 0x004060bc: ZMoneySystemXMLReader::ReadNumberAttribute (52 bytes)
uint32 ZMoneySystemXMLReader::ReadNumberAttribute(const char **atts) {
    const char *number = GetAttr(atts, "number");
    if (number) {
        return atoi(number);
    }
    return 0;
}

// 0x004060f0: ZMoneySystemXMLReader::ReadObjective (184 bytes)
void ZMoneySystemXMLReader::ReadObjective(const char **atts) {
    if (m_iCurrentLevel >= 0) {
        uint32 objective = ReadNumberAttribute(atts) - 1;
        if (objective < 6) {
            const char *reward = GetAttr(atts, "reward");
            if (reward) {
                m_pSettings->iObjectivePrices[m_iCurrentLevel][objective] = atoi(reward);
            } else {
                m_pSettings->iObjectivePrices[m_iCurrentLevel][objective] = 0;
            }
        }
    }
}

// 0x004061a8: ZMoneySystemXMLReader::ReadValue (64 bytes)
float ZMoneySystemXMLReader::ReadValue(const char **atts) {
    const char *value = GetAttr(atts, "value");
    if (value) {
        return atof(value);
    }
    return 0.0f;
}


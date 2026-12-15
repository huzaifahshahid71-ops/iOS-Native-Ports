#include "engine/system/sysfile.h"
#include "common/basic/zfilepath.h"
#include "openblood/crt.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/hitman3/hm3gamedata.h"

// 0x004061e8: ZNotorietySystem::ZNotorietySystem (28 bytes)
ZNotorietySystem::ZNotorietySystem() {
    memset(&m_sNotorietyModifiers, 0, sizeof(m_sNotorietyModifiers));
}

// 0x00406204: ZNotorietySystem::LoadSettings (112 bytes)
void ZNotorietySystem::LoadSettings() {
    ZNotorietySystemXMLReader XMLReader(&m_sNotorietyModifiers);
    ZFilePath FilePath;
    FilePath.Clear();
    FilePath.Append("Notoriety.xml");
    XMLReader.XMLParse(FilePath.AsChar());
}

// 0x00406274: ZNotorietySystem::CalculateNotoriety (300 bytes)
uint32 ZNotorietySystem::CalculateNotoriety(sStatStruct *pStats) {
    if (GetHM3GameData()->GetLevelLinking()->GetDifficulty() == eROOKIE || pStats->lCurrentLevel == 0) {
        pStats->lNotoriety = 0;
        return 0;
    }
    if (pStats->lCaughtOnTape == 1) {
        pStats->lNotoriety += m_sNotorietyModifiers.iCaughtOnTapeDisguised;
    } else if (pStats->lCaughtOnTape == 2) {
        pStats->lNotoriety += m_sNotorietyModifiers.iCaughtOnTapeNotDisguised;
    }
    uint32 witnesses = pStats->lWitnesses;
    uint32 penalty = 0;
    if (witnesses) {
        penalty = m_sNotorietyModifiers.iWitness1;
        if (witnesses >= 2) {
            penalty += m_sNotorietyModifiers.iWitness2;
            if (witnesses >= 3) {
                penalty += m_sNotorietyModifiers.iWitness3;
                if (witnesses >= 4) {
                    penalty += m_sNotorietyModifiers.iWitness4;
                    if (witnesses >= 5) {
                        uint32 maxWitnesses;
                        int32 difficulty = GetHM3GameData()->GetLevelLinking()->GetDifficulty();
                        switch (difficulty) {
                        case eROOKIE:
                            break;
                        case eNORMAL:
                            maxWitnesses = m_sNotorietyModifiers.iMaxWitnessesNormal;
                            break;
                        case eEXPERT:
                            maxWitnesses = m_sNotorietyModifiers.iMaxWitnessesExpert;
                            break;
                        case ePROFESSIONAL:
                            maxWitnesses = m_sNotorietyModifiers.iMaxWitnessesProfessional;
                            break;
                        }
                        if (maxWitnesses < witnesses) {
                            penalty += m_sNotorietyModifiers.iWitnessx * (maxWitnesses - 4);
                        } else {
                            penalty += m_sNotorietyModifiers.iWitnessx * (witnesses - 4);
                        }
                    }
                }
            }
        }
    }
    pStats->lNotoriety += penalty;
    if (pStats->lNotoriety > 100) {
        pStats->lNotoriety = 100;
    }
    return pStats->lNotoriety;
}

// 0x004063a0: ZNotorietySystemXMLReader::ZNotorietySystemXMLReader (20 bytes)
ZNotorietySystemXMLReader::ZNotorietySystemXMLReader(sNotorietyModifiers *pNotorietyModifiers) : m_pNotorietyModifiers(pNotorietyModifiers) {}

// 0x004063b4: ZNotorietySystemXMLReader::XMLParse (192 bytes)
bool ZNotorietySystemXMLReader::XMLParse(const char *pszFileName) {
    int32 fileSize = g_pSysFile->GetSize(pszFileName, false);
    if (fileSize > 0) {
        char *buffer = static_cast<char *>(__builtin_alloca(fileSize));
        g_pSysFile->Load(pszFileName, buffer, fileSize, 0, false);
        XML_Parse(buffer, fileSize, 1);
        return true;
    }
    return false;
}

// 0x00406474: ZNotorietySystemXMLReader::startElement (644 bytes)
void ZNotorietySystemXMLReader::startElement(const char *name, const char **atts) {
    if (strcmp("Notoriety", name) == 0) {
        return;
    }
    if (strcmp("CaughtOnTapeDisguised", name) == 0) {
        m_pNotorietyModifiers->iCaughtOnTapeDisguised = ReadValue(atts);
        return;
    }
    if (strcmp("CaughtOnTapeNotDisguised", name) == 0) {
        m_pNotorietyModifiers->iCaughtOnTapeNotDisguised = ReadValue(atts);
        return;
    }
    if (strcmp("Witness1", name) == 0) {
        m_pNotorietyModifiers->iWitness1 = ReadValue(atts);
        return;
    }
    if (strcmp("Witness2", name) == 0) {
        m_pNotorietyModifiers->iWitness2 = ReadValue(atts);
        return;
    }
    if (strcmp("Witness3", name) == 0) {
        m_pNotorietyModifiers->iWitness3 = ReadValue(atts);
        return;
    }
    if (strcmp("Witness4", name) == 0) {
        m_pNotorietyModifiers->iWitness4 = ReadValue(atts);
        return;
    }
    if (strcmp("Witnessx", name) == 0) {
        m_pNotorietyModifiers->iWitnessx = ReadValue(atts);
        return;
    }
    if (strcmp("MaxWitnessesNormal", name) == 0) {
        m_pNotorietyModifiers->iMaxWitnessesNormal = ReadValue(atts);
        return;
    }
    if (strcmp("MaxWitnessesExpert", name) == 0) {
        m_pNotorietyModifiers->iMaxWitnessesExpert = ReadValue(atts);
        return;
    }
    if (strcmp("MaxWitnessesProfessional", name) == 0) {
        m_pNotorietyModifiers->iMaxWitnessesProfessional = ReadValue(atts);
        return;
    }
    if (strcmp("BribeInnocent", name) == 0) {
        m_pNotorietyModifiers->iBribeInnocent = ReadValue(atts);
        return;
    }
    if (strcmp("BribePolice", name) == 0) {
        m_pNotorietyModifiers->iBribePolice = ReadValue(atts);
        return;
    }
    if (strcmp("NewIdentity", name) == 0) {
        m_pNotorietyModifiers->iNewIdentity = ReadValue(atts);
        return;
    }
}

// 0x004066f8: ZNotorietySystemXMLReader::ReadValue (52 bytes)
uint32 ZNotorietySystemXMLReader::ReadValue(const char **atts) {
    const char *pszValue = GetAttr(atts, "value");
    if (pszValue) {
        return atoi(pszValue);
    }
    return 0;
}


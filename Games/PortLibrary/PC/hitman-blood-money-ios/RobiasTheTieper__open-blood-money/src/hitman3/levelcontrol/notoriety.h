#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_NOTORIETY_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_NOTORIETY_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levellinking.h"

struct sNotorietyModifiers {
    uint32 iCaughtOnTapeDisguised;       // 0x00
    uint32 iCaughtOnTapeNotDisguised;    // 0x04
    uint32 iWitness1;                    // 0x08
    uint32 iWitness2;                    // 0x0c
    uint32 iWitness3;                    // 0x10
    uint32 iWitness4;                    // 0x14
    uint32 iWitnessx;                    // 0x18
    uint32 iMaxWitnessesNormal;          // 0x1c
    uint32 iMaxWitnessesExpert;          // 0x20
    uint32 iMaxWitnessesProfessional;    // 0x24
    int32 iBribeInnocent;                // 0x28
    int32 iBribePolice;                  // 0x2c
    int32 iNewIdentity;                  // 0x30
};

class ZNotorietySystem {
public:
    ZNotorietySystem();
    void LoadSettings();
    uint32 CalculateNotoriety(sStatStruct *pStats);
    sNotorietyModifiers *GetModifiers() { return &m_sNotorietyModifiers; }

private:
    sNotorietyModifiers m_sNotorietyModifiers;
};

typedef char check_snotorietymodifiers_size[(sizeof(void *) != 4 || (sizeof(sNotorietyModifiers) == 0x34)) ? 1 : -1];
typedef char check_znotorietysystem_size[(sizeof(void *) != 4 || (sizeof(ZNotorietySystem) == 0x34)) ? 1 : -1];

#include "engine/zstdlib/simplexml.h"

class ZNotorietySystemXMLReader : public SimpleXML {
public:
    ZNotorietySystemXMLReader(sNotorietyModifiers *pNotorietyModifiers);
    virtual bool XMLParse(const char *pszFileName);
    virtual void startElement(const char *name, const char **atts);

private:
    sNotorietyModifiers *m_pNotorietyModifiers;
    uint32 ReadValue(const char **atts);
};

typedef char check_znotorietysystemxmlreader_size[(sizeof(void *) != 4 || (sizeof(ZNotorietySystemXMLReader) == 0x1b0)) ? 1 : -1];

#endif

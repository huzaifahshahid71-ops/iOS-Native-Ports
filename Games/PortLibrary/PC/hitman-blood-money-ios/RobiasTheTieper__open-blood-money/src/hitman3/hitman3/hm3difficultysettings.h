#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3DIFFICULTYSETTINGS_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3DIFFICULTYSETTINGS_H

#include "hitman3/levelcontrol/levelcontrolbase.h"

class ZHM3DifficultySettings {
public:
    ZHM3DifficultySettings();
    void SetDefaultValues();
    void LoadSettings();
    sDifficultySettings GetDifficultySettings(int level);

private:
    bool m_bSettingsLoaded;                        // 0x000
    sDifficultySettings difficultySettings[4];     // 0x004
};

typedef char check_zhm3difficultysettings_size[(sizeof(void *) != 4 || (sizeof(ZHM3DifficultySettings) == 0x294)) ? 1 : -1];

#include "engine/zstdlib/simplexml.h"

class ZDifficultySettingsXMLReader : public SimpleXML {
public:
    ZDifficultySettingsXMLReader(sDifficultySettings *settings);
    virtual bool XMLParse(const char *pszFileName);
    virtual void startElement(const char *name, const char **atts);

private:
    sDifficultySettings *m_pSettings;
    void ReadFloats(float *setting, const char **atts);
    void ReadInts(int *setting, const char **atts);
    void ReadBools(unsigned char *setting, const char **atts);
};

typedef char check_zdifficultysettingsxmlreader_size[(sizeof(void *) != 4 || (sizeof(ZDifficultySettingsXMLReader) == 0x1b0)) ? 1 : -1];

#endif

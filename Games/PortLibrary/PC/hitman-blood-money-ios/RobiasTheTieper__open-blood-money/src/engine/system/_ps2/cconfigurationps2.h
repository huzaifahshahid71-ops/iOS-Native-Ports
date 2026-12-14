#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_CCONFIGURATIONPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_CCONFIGURATIONPS2_H

// True while the stored sound settings are known to be valid.
#include "engine/system/cconfiguration.h"

extern bool g_bSoundSettingsOk;

class CConfigurationPS2 : public CConfiguration {
public:
    CConfigurationPS2();
    virtual bool WriteIniSettings();
    virtual void Load();
    virtual void ApplySound();
};

typedef char check_configurationps2_size[(sizeof(void *) != 4 || (sizeof(CConfigurationPS2) == 0xc4)) ? 1 : -1];
typedef char check_configurationps2_align[(sizeof(void *) != 4 || (__alignof__(CConfigurationPS2) == 4)) ? 1 : -1];

#endif

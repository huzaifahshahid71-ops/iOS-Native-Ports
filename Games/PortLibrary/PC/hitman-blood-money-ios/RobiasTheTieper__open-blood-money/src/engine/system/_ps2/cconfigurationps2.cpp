#include "engine/system/_ps2/cconfigurationps2.h"

bool g_bSoundSettingsOk = false;

// 0x002b8620: CConfigurationPS2::CConfigurationPS2 (48 bytes)
CConfigurationPS2::CConfigurationPS2() {}

// 0x002b8650: CConfigurationPS2::Load (20 bytes)
void CConfigurationPS2::Load() {
    CConfiguration::Load();
}

// 0x002b8664: CConfigurationPS2::WriteIniSettings (36 bytes)
// The PS2 configuration records that the sound settings were written and then
// delegates to the shared ini writer, returning its result.
bool CConfigurationPS2::WriteIniSettings() {
    g_bSoundSettingsOk = true;
    return CConfiguration::WriteIniSettings();
}

// 0x002b8688: CConfigurationPS2::ApplySound (20 bytes)
void CConfigurationPS2::ApplySound() {
    CConfiguration::ApplySound();
}


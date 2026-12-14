#include "engine/audio/soundengine/useroptions.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x00164978: TAudioOptionParameters<(EAudioOptions)0>::_FindAudioGroups (384 bytes)
void TAudioOptionParameters<GroupVolume>::_FindAudioGroups() {
    if (!g_pSysInterface->m_pSoundDll)
        return;
    uint32 iGroupCount = g_pSysInterface->m_pSoundDll->GetPackedObjectTypeCount(ZAudioTypes::Group);
    uint32 i = 0;
    while (i < iGroupCount) {
        ZPackedBase *pBase = g_pSysInterface->m_pSoundDll->GetPackedObjectTypeAt(ZAudioTypes::Group, i);
        i++;
        if (static_cast<ZGroupPacked *>(pBase)->m_ExposeToUser)
            m_pAudioGroups.push_back(static_cast<ZGroupPacked *>(pBase));
    }
}

// 0x00164af8: IAudioUserOptions::IAudioUserOptions (104 bytes)
IAudioUserOptions::IAudioUserOptions() {
    m_OptionParameters[GroupVolume] = new TAudioOptionParameters<GroupVolume>();
    m_OptionParameters[Channels] = new TAudioOptionParameters<Channels>();
}

// 0x00164b60: IAudioUserOptions::~IAudioUserOptions (80 bytes)
IAudioUserOptions::~IAudioUserOptions() {
    unsigned int option = 0;
    IAudioOptionParameters **parameters = m_OptionParameters;
    do {
        delete *parameters;
        ++option;
        ++parameters;
    } while (option < Last);
}

// 0x00164bb0: IAudioUserOptions::~IAudioUserOptions (96 bytes)


#include "audiolib/common/audiotypelist.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x002373d0: IAudioTypeList::_GetOffsetsAddress (44 bytes)
void *IAudioTypeList::_GetOffsetsAddress() const {
    const char *pData = g_pSysInterface->m_pSoundDll->GetPackedAddress();
    if (pData != 0) {
        return const_cast<char *>(pData) + m_EntryOffset;
    }
    return 0;
}


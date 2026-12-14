#include "engine/audio/soundengine/musiccontrollerbase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"

// 0x00164c10: ZMusicControllerBase::ZMusicControllerBase (72 bytes)
ZMusicControllerBase::ZMusicControllerBase() {
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->SetMusicController(this);
}

// 0x0043e694: ZMusicControllerBase::SetLocation (8 bytes)
void ZMusicControllerBase::SetLocation(uint32 lLocationID, bool bInside) {}


// The video player's port behaviour: the PC version's extra movie skip key.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/rendervideo/video.h"
#include "engine/rendervideo/_ps2/ps2video.h"
#include "engine/system/debugbreak.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/actions_new.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinput.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/cconfiguration.h"
#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The unit's state the copy uses (src/engine/rendervideo/video.cpp).
extern ZDVDSync g_DVDSync;
extern bool g_bCancelKeyDown; // OBM_STATIC in video.cpp

// Test hook for pc_text (docs/development/port/pc-assets.md#pc-text):
// OPENBLOOD_PCTEXT_TEST=outro starts the player whose subtitles are the
// M13 ending's (FMVSubtitles/Outro) once it has run OPENBLOOD_PCTEXT_OUTRO_FRAME
// updates (300 by default), with the subtitles option on, so a capture shows
// the outro's subtitles without playing the mission to its end. Without the variable nothing here runs.
// CConfiguration::m_bSubtitles is protected.
struct PortSubtitlesOn : CConfiguration {
    static void Set() { m_bSubtitles = true; }
};

static void OutroTest(ZVideoPlayer *pPlayer, uint32 &lFrames)
{
    static int s_lOn = -1;
    static uint32 s_lAt;
    if (s_lOn < 0) {
        const char *pszTest = SDL_getenv("OPENBLOOD_PCTEXT_TEST");
        s_lOn = pszTest && SDL_strcmp(pszTest, "outro") == 0;
        const char *pszAt = SDL_getenv("OPENBLOOD_PCTEXT_OUTRO_FRAME");
        s_lAt = pszAt && pszAt[0] ? static_cast<uint32>(SDL_atoi(pszAt)) : 300;
    }
    if (!s_lOn || !SDL_strstr(pPlayer->m_sSubtitleFolder, "Outro"))
        return;
    if (++lFrames != s_lAt)
        return;
    SDL_Log("pctext test: starting %s with subtitles %s", static_cast<const char *>(pPlayer->m_pszFilename),
        static_cast<const char *>(pPlayer->m_sSubtitleFolder));
    // The subtitles option is off until a profile turns it on.
    PortSubtitlesOn::Set();
    pPlayer->Command(0x80c, 0); // ZMSG_StartMovieWithActivator, no activator
}

// Port copy of ZVideoPlayer::FrameUpdate (src/engine/rendervideo/video.cpp, 0x0023fd18).
void ZVideoPlayer::FrameUpdate()
{
    static uint32 s_lOutroFrames;
    OutroTest(this, s_lOutroFrames);
    if (m_bStartMovieAfterEthernetMessage) {
        if (!g_pSysInterface->m_bEthernetCableMessageVisible) {
            m_bStartMovieAfterEthernetMessage = false;
            PreparePlaying();
        }
        return;
    }

    if (m_bPushSceneAfterEthernetMessage) {
        if (!g_pSysInterface->m_bEthernetCableMessageVisible) {
            m_bPushSceneAfterEthernetMessage = false;
            PushScene();
            return;
        }
    }

    if (m_bVideoHasPlayed && (m_eDisableRender & AFTER))
        g_pEngineData->m_lDontDrawFrame = 100;

    if (g_DVDSync.Ready(this))
        BeginPlaying();

    if (m_pPlayer) {
        g_pEngineData->m_lDontDrawFrame = 100;
        bool bCancelKeyDown = m_ahCancel.Digital() || InputVideoSkipKey();
        bool bCancel = bCancelKeyDown && !g_bCancelKeyDown;
        g_bCancelKeyDown = bCancelKeyDown;
        if (bCancel)
            Action::instance->DisableInputTimer(0.3f);

        if (!m_bMustFinish && bCancel) {
            InputConsumeVideoSkipKey();
            StopPlaying();
        } else {
            g_pEngineData->m_lDontDrawFrame = -1;
            m_pPlayer->ShowNextFrame();
            if (m_pPlayer->EndOfFile())
                StopPlaying();
        }
    }
}

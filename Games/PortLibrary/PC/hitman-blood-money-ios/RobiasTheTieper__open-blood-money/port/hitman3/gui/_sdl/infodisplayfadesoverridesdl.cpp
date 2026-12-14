// The on-screen texts' fade-in, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): as fast per second at any frame rate
// (docs/guide/frame-rate.md).
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/infodisplay.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/hm3items.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/wingfx.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/osd.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/sounddefowner.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/replaceable.h"
#include "engine/system/_sdl/frameratesdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"
// Port copy of ZSimpleDisplay::UpdateFades (src/hitman3/gui/infodisplay.cpp, 0x003b2b58).
bool ZSimpleDisplay::UpdateFades(bool &bFadingIn, bool &bFadingOut, float &fDisplayTime, float &fShowTime, float &fTargetVisibility, float &fCurrentVisibility)
{
    if (fDisplayTime != 0.0f) {
        if (g_pSysInterface->FrameTime - fShowTime >= fDisplayTime) {
            fDisplayTime = 0.0f;
            bFadingIn = false;
            bFadingOut = true;
            fTargetVisibility = 0.0f;
        }
    }
    if (bFadingIn) {
        if (fCurrentVisibility < fTargetVisibility) {
            // Port: the fade-in adds 2 per second and a sine term per frame; the
            // sine term is per 1/30 s here, so the texts do not fade in up to
            // three times faster above 30 frames a second (the PC, 0x66e6b0, adds
            // it per frame as well).
            fCurrentVisibility += g_pSysInterface->m_fActualTimeDelta * 2.0f + fast_sin(fCurrentVisibility * 1.5707964f) * 0.1f * PS2FrameFraction();
            if (fTargetVisibility < fCurrentVisibility) {
                fCurrentVisibility = fTargetVisibility;
            }
        } else {
            bFadingIn = false;
            fTargetVisibility = 1.0f;
        }
        return true;
    }
    if (bFadingOut) {
        if (g_pSysInterface->FrameTime - fShowTime > 2) {
            if (fCurrentVisibility > fTargetVisibility) {
                fCurrentVisibility -= g_pSysInterface->m_fActualTimeDelta * 5.0f;
                if (fCurrentVisibility < fTargetVisibility) {
                    fCurrentVisibility = fTargetVisibility;
                }
            }
            if (fCurrentVisibility == fTargetVisibility) {
                bFadingOut = false;
                if (fTargetVisibility == 0.0f) {
                    if (m_szTargetText.empty()) {
                        return false;
                    }
                    SetColor(m_iTargetColor);
                    SetText(m_szTargetText.c_str(), m_fTargetTime);
                    m_fTargetTime = 0.0f;
                }
            }
        }
    }
    return true;
}

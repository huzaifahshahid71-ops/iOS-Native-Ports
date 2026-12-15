// The binocular and sniper scope cameras' port behaviour: the sway decays by its factor
// every 1/30 s, however fast the port runs.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "hitman3/camera/hm3camerabinocular.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/audio/audioutils.h"
#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/system/minmaxoperator.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/system/zassert.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/frameratesdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

extern V2 g_SuperDuperInputVect;

// Port copy of ZHM3CameraBinocular::UpdatePerturbation (src/hitman3/camera/hm3camerabinocular.cpp, 0x0030e93c).
void ZHM3CameraBinocular::UpdatePerturbation(float *vInput)
{
    float fValX = vInput[0] / 1.5f;
    float fValY = vInput[1] / 1.125f;
    fValX = ZAbs(fValX);
    fValY = ZAbs(fValY);
    m_fPerturbationValue += (fValX < fValY ? fValY : fValX) * m_fPertubarionSteadiness;
    // The sway decays by this factor every 1/30 s.
    m_fPerturbationValue *= PS2FrameDecay(m_fPerturbationValueDecreaseSpeed);
    m_fPerturbationValue = ZMAX(ZMIN(m_fPerturbationValue, 12.0f), 2.0f);
}

// Port copy of ZHM3CameraScope::UpdatePerturbation (src/hitman3/camera/hm3camerascope.cpp, 0x0030d0b8).
void ZHM3CameraScope::UpdatePerturbation(float *vInput)
{
    float fLimit = g_pSysInterface->m_bUseGameController ? 0.7f : 20.0f;
    if (fLimit < ZAbs(g_SuperDuperInputVect[0]) || fLimit < ZAbs(g_SuperDuperInputVect[1])) {
        float fInputX = ZAbs(vInput[0] * 0.39999998f);
        float fInputY = ZAbs(vInput[1] / 1.875f);
        m_fPerturbationValue += (fInputX < fInputY ? fInputY : fInputX) * m_fPertubarionSteadiness;
    }
    // The sway decays by this factor every 1/30 s.
    m_fPerturbationValue *= PS2FrameDecay(m_fPerturbationValueDecreaseSpeed);
    float fMin = 1.0f;
    float fMax = 10.0f;
    if (Hitman()->IsCrouchSneakingMode(true)) {
        fMin = 0.75f;
        fMax = 7.5f;
    }
    m_fPerturbationValue = ZMAX(fMin, ZMIN(fMax, m_fPerturbationValue));
}

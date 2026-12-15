// The HUD's, the newspaper's and the training level's port behaviour for the PC
// version's tuning (Settings().bPcTuning, pc_tuning;
// docs/guide/enhancements.md#pc-version-tuning,
// docs/development/pc-differences/README.md#every-real-difference).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
// Each function is the game's text with the PC version's change marked "Port:";
// with the setting off it is the PS2 code.
#include "engine/zstdlib/zhash.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/statisticsscreen.h"
#include "hitman3/levelcontrol/levelcontrolm00.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/timetype.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"

// The PC version's newspaper zoom: powf(zoom, DeltaFrameTime * 8) (PC 0x65e080,
// constant 0x766208) where the PS2 has * 2.
static const float PC_NEWSPAPER_ZOOM_RATE = 8.0f;

// Port copy of 0x003a5d34: ZOSD::PIPTriedToStartUp (44 bytes) (src/hitman3/gui/osd.cpp)
void ZOSD::PIPTriedToStartUp(eEventCameraType eType)
{
    // Port: the PC version (0x660740) shows no exclamation mark in the training
    // level (level number 0, M00).
    if (Settings().bPcTuning && GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == 0) {
        return;
    }
    m_pInfoDisplay->ShowExclamationMark(true, 10.0f, true);
}

// Port copy of 0x003a15e4: ZStatisticsTest::ControlMoveSmooth (368 bytes) (src/hitman3/gui/statisticsscreen.cpp)
void ZStatisticsTest::ControlMoveSmooth()
{
    V3 vInput;
    GetMovementInput(vInput);
    vInput[0] *= g_pSysInterface->DeltaFrameTime * 5.0f / m_vZoomPanCurrent[2];
    vInput[1] *= g_pSysInterface->DeltaFrameTime * 5.0f / m_vZoomPanCurrent[2];
    // Port: the PC version zooms the newspaper four times as fast per second.
    const float fZoomRate = Settings().bPcTuning ? PC_NEWSPAPER_ZOOM_RATE : 2.0f;
    if (vInput[2] < 0.0f)
        vInput[2] = powf(vInput[2] * 0.5f + 1.0f, g_pSysInterface->DeltaFrameTime * fZoomRate);
    else if (vInput[2] > 0.0f)
        vInput[2] = powf(vInput[2] + 1.0f, g_pSysInterface->DeltaFrameTime * fZoomRate);
    else
        vInput[2] = 1.0f;
    V3 vTarget;
    vaddscalar(vTarget, m_vZoomPanCurrent, vInput, -100.0f);
    vTarget[2] = m_vZoomPanCurrent[2] * vInput[2];
    ZoomPanClamp(vTarget);
    SetZoomPan(vTarget, false);
    v3copy(m_vZoomPanCurrent, vTarget);
}

// Port copy of 0x003e57f4: ZHM3LevelControlM00::CaseFirstBriefing (260 bytes) (src/hitman3/levelcontrol/levelcontrolm00.cpp)
void ZHM3LevelControlM00::CaseFirstBriefing()
{
    TIMETYPE tZero(0);
    if (_p->m_tBriefingFirstTime.secs) {
        _p->m_tBriefingFirstTime = TIMETYPE(tZero);
        AddSplash("01_Control", true, false, OSDELEM_ALL);
        AddSplash("61_Splash_07", true, false, OSDELEM_EXCLAMATIONMARK);
        AddSplash("60_Splash_06", true, false, OSDELEM_HINT);
        // Port: the PC version (0x6b5750) adds an eighth splash for the compass,
        // which blinks while it shows. Its text is on the disc too
        // (M00/Tutorials/59_Splash_05, "Compass").
        if (Settings().bPcTuning) {
            AddSplash("59_Splash_05", true, false, OSDELEM_COMPASS);
        }
        AddSplash("58_Splash_04", true, false, OSDELEM_WEAPONDISPLAY);
        AddSplash("57_Splash_03", true, false, OSDELEM_HEALTH);
        AddSplash("56_Splash_02", true, false, OSDELEM_ACTIONDISPLAY);
        AddSplash("55_Splash_01", true, false, OSDELEM_ALL);
    }
}

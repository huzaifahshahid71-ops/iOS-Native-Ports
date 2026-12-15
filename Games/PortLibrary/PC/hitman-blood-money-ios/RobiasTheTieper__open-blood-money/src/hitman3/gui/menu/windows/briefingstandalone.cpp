#include "engine/system/sysinput.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/menu/windows/briefingstandalone.h"

// 0x003d8bec: ZBriefingStandalone::ZBriefingStandalone (52 bytes)
ZBriefingStandalone::ZBriefingStandalone(ZMenuElements *pMenuElements) : ZStandardWindow(pMenuElements) {
    m_bSoundPlayed = false;
}

// 0x003d8c20: ZBriefingStandalone::OpenWindow (268 bytes)
void ZBriefingStandalone::OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) {
    SysInput::instance->ResetTables(true);
    Action::instance->DisableInputTimer(0.3f);
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(false, true);
    GetHM3GameData()->GetBriefingControl()->HideObjectivesIfAny();
    ZStandardWindow::OpenWindow(pResourceManager, bPushWindow, pParent, bGrapFocus);
    if (!m_bSoundPlayed) {
        GetHM3GameData()->GetBriefingControl()->PlaySpeech(false);
        m_bSoundPlayed = true;
    }
}

// 0x003d8d2c: ZBriefingStandalone::CloseWindow (136 bytes)
void ZBriefingStandalone::CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow) {
    if (bPopWindow)
        GetHM3GameData()->GetBriefingControl()->StopSpeech();
    ZStandardWindow::CloseWindow(pResourceManager, bPopWindow);
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(true, false);
}


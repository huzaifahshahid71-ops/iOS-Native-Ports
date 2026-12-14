#include "hitman3/hitman3/hm3audioevents.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

SAudioEvent HM3AudioEvents[22] = {
    { 0, "None", 0.0f, 0, 0 },
    { 1, "Shot", 20.0f, 3, 10 },
    { 2, "ShotSilenced", 7.0f, 0, 10 },
    { 3, "ShotSilenced", 3.0f, 0, 10 },
    { 4, "Pain", 7.0f, 0, 10 },
    { 5, "Die", 7.0f, 0, 10 },
    { 6, "Strangulate", 5.0f, 0, 10 },
    { 7, "CutThroat", 5.0f, 0, 10 },
    { 8, "FootStep", 5.0f, 0, 1 },
    { 9, "WeaponDrawn", 3.0f, 0, 5 },
    { 10, "Weapon_Reload", 3.0f, 0, 4 },
    { 11, "BulletImpact", 4.0f, 0, 5 },
    { 12, "Alarm_local", 30.0f, 3, 10 },
    { 13, "Alarm_global", 30.0f, 3, 10 },
    { 14, "Explosion", 50.0f, 3, 10 },
    { 15, "HelpRequest", 5.0f, 3, 8 },
    { 16, "DOOR", 4.0f, 0, 3 },
    { 17, "DISTRACTION", 6.0f, 0, 3 },
    { 18, "Moaning", 3.0f, 0, 4 },
    { 19, "HitmanSuspicious", 5.0f, 0, 4 },
    { 20, "HitmanThreatening", 10.0f, 0, 4 },
    { 21, "ShotLowVelAmmo", 10.0f, 0, 10 }
};

SAudioEventNoiseLevel HM3NoiseLevels[6] = {
    { 0, 2.0f },
    { 1, 1.5f },
    { 2, 1.0f },
    { 3, 0.61f },
    { 4, 0.2f },
    { 5, 0.0f }
};

// 0x003da4e0: RegisterAudioEvents (180 bytes)
void RegisterAudioEvents() {
    sDifficultySettings difficultysettings;
    difficultysettings = GetHM3GameData()->GetDifficultySettings();
    HM3AudioEvents[1].fAudiableDistance = difficultysettings.fshothearingrange;
    HM3AudioEvents[4].fAudiableDistance = difficultysettings.fscreamhearingrange;
    HM3AudioEvents[5].fAudiableDistance = difficultysettings.fscreamhearingrange;
    HM3AudioEvents[8].fAudiableDistance = difficultysettings.fcheckfootstepsbehindrange;
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->RegisterAudioEvents(HM3AudioEvents, HM3NoiseLevels);
    }
}

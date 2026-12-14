#include "hitman3/levelcontrol/levelcontrolm04.h"
#include "engine/globals/globals.h"

// 0x00411f18: M04Levelcontrol__Isglobeopen (52 bytes)
unsigned char M04Levelcontrol__Isglobeopen() {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl)
        return static_cast<ZHM3LevelControlM04 *>(pLevelControl)->IsGlobeOpen();
    return 0;
}

// 0x00411f4c: M04Levelcontrol__Didhmtalktoagent (28 bytes)
unsigned char M04Levelcontrol__Didhmtalktoagent() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->DidHMTalkToAgent();
}

// 0x00411f68: M04Levelcontrol__Ishmashitman (24 bytes)
unsigned char M04Levelcontrol__Ishmashitman() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMAsHitman();
}

// 0x00411f80: M04Levelcontrol__Ishmasbodyguard (28 bytes)
unsigned char M04Levelcontrol__Ishmasbodyguard() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMasBodyguard();
}

// 0x00411f9c: M04Levelcontrol__Ishmaspatient (28 bytes)
unsigned char M04Levelcontrol__Ishmaspatient() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMasPatient();
}

// 0x00411fb8: M04Levelcontrol__Ishmasguard (28 bytes)
unsigned char M04Levelcontrol__Ishmasguard() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMasGuard();
}

// 0x00411fd4: M04Levelcontrol__Ishmaswarden (28 bytes)
unsigned char M04Levelcontrol__Ishmaswarden() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMasWarden();
}

// 0x00411ff0: M04Levelcontrol__Ishmastherapist (28 bytes)
unsigned char M04Levelcontrol__Ishmastherapist() {
    ZHM3LevelControlM04 *pLevelControl = static_cast<ZHM3LevelControlM04 *>(
        GetHM3GameData()->GetLevelControl());
    return pLevelControl->IsHMasTherapist();
}


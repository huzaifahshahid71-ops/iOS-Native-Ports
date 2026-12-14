#include "hitman3/interfaces/m12levelcontrol.si.h"
#include "hitman3/characters/zhitman3.h"

// 0x004124cc: M12Levelcontrol__Sionhighnoon (52 bytes)
void M12Levelcontrol__Sionhighnoon() {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        pLevelControl->OnHighNoon();
}

// 0x00412500: M12Levelcontrol__Siafterhighnoon (52 bytes)
void M12Levelcontrol__Siafterhighnoon() {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        pLevelControl->AfterHighNoon();
}

// 0x00412534: M12Levelcontrol__Sihighnoonactive (52 bytes)
unsigned char M12Levelcontrol__Sihighnoonactive() {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        return pLevelControl->HighNoonActive();
    return false;
}

// 0x00412568: M12Levelcontrol__Sihighnoonsilenced (52 bytes)
unsigned char M12Levelcontrol__Sihighnoonsilenced() {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        return pLevelControl->HighNoonSilenced();
    return false;
}

// 0x0041259c: M12Levelcontrol__Isweaponremotebomb (56 bytes)
unsigned char M12Levelcontrol__Isweaponremotebomb(REF rWeapon) {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        return pLevelControl->IsWeaponRemoteBomb(rWeapon);
    return false;
}

// 0x004125d4: M12Levelcontrol__Displaybombhint (52 bytes)
void M12Levelcontrol__Displaybombhint() {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        pLevelControl->DisplayBombHint();
}

// 0x00412608: M12Levelcontrol__Moveobject (68 bytes)
void M12Levelcontrol__Moveobject(REF rItem, REF rFrom, REF rTo, float fLength, float fPause) {
    ZHM3LevelControlM12 *pLevelControl = static_cast<ZHM3LevelControlM12 *>(GetHM3GameData()->GetLevelControl());
    if (pLevelControl)
        pLevelControl->MoveObject(rItem, rFrom, rTo, fLength, fPause);
}

// 0x0041264c: M12Levelcontrol__Disablehitmancontrols (84 bytes)
void M12Levelcontrol__Disablehitmancontrols(unsigned char bDisable) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman) {
        if (bDisable)
            pHitman->DisableControls(0);
        else
            pHitman->EnableControls();
    }
}

// 0x004126a0: M12Levelcontrol__Hitmanfallforward (92 bytes)
void M12Levelcontrol__Hitmanfallforward() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman) {
        Animation::Header *pAnim = pHitman->GetAnimHeaderFromHandleName("/_Special/Pushed_By_Bomb");
        if (pAnim)
            pHitman->StartActionPlayAnim(pAnim, 0);
    }
}


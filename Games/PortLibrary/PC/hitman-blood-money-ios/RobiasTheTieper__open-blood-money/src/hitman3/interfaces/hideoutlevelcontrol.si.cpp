#include "hitman3/levelcontrol/levelcontrolhideout.h"
#include "hitman3/gui/osd.h"
#include "engine/globals/globals.h"

// 0x004126fc: Holevelcontrol__Hideoutcheckitem (56 bytes)
unsigned char Holevelcontrol__Hideoutcheckitem(REF rItem) {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl)
        return static_cast<ZHM3LevelControlHideout *>(pLevelControl)->CheckItem(rItem);
    return 0;
}

// 0x00412734: Holevelcontrol__Checkcustomweaponstate (56 bytes)
unsigned char Holevelcontrol__Checkcustomweaponstate(REF rItem) {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl)
        return static_cast<ZHM3LevelControlHideout *>(pLevelControl)->CheckCustomWeaponState(rItem);
    return 0;
}

// 0x0041276c: Holevelcontrol__Showhappysubtitle (144 bytes)
void Holevelcontrol__Showhappysubtitle(const char *pText, float fTime) {
    zstring sText;
    sText.format("%s %.2f seconds", pText, fTime);
    GetHM3GameData()->GetOSD()->AddHint(sText.c_str(), false, false, OSDELEM_ALL, true, 0);
}


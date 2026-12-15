#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "engine/globals/globals.h"

// 0x0040d610: Hm3Gui__Displayinfo (60 bytes)
void Hm3Gui__Displayinfo(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddInfo(text, true);
}

// 0x0040d64c: Hm3Gui__Displaypipinfo (60 bytes)
void Hm3Gui__Displaypipinfo(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddInfo(text, false);
}

// 0x0040d688: Hm3Gui__Displaywarning (60 bytes)
void Hm3Gui__Displaywarning(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddWarning(text, true);
}

// 0x0040d6c4: Hm3Gui__Displaypipwarning (60 bytes)
void Hm3Gui__Displaypipwarning(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddWarning(text, false);
}

// 0x0040d700: Hm3Gui__Displayhint (76 bytes)
void Hm3Gui__Displayhint(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddHint(text, true, false, OSDELEM_ALL, true, 0);
}

// 0x0040d74c: Hm3Gui__Displaysubtitle (60 bytes)
void Hm3Gui__Displaysubtitle(const char *text) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->SetSubtitle(text, 0.0f);
}

// 0x0040d788: Hm3Gui__Displaysubtitletimed (56 bytes)
void Hm3Gui__Displaysubtitletimed(const char *text, float fTime) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->SetSubtitle(text, fTime);
}


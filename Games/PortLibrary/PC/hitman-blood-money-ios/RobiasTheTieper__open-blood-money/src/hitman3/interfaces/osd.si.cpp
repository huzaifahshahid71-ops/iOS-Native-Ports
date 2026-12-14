#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"

// 0x00411be8: Osd__Addinfo (108 bytes)
void Osd__Addinfo(const char *StringName, const char *Append) {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText(StringName, Append), true);
}

// 0x00411c54: Osd__Addtickoffmark (52 bytes)
void Osd__Addtickoffmark() {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddTickoffMark();
}


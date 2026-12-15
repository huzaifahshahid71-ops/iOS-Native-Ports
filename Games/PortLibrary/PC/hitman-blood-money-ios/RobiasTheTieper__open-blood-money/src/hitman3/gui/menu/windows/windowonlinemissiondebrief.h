#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_WINDOWS_WINDOWONLINEMISSIONDEBRIEF_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_WINDOWS_WINDOWONLINEMISSIONDEBRIEF_H

#include "engine/zwindows/xmlinterface/windows/standardwindow.h"

class ZWindowOnlineMissionDebrief : public ZStandardWindow {
public:
    ZWindowOnlineMissionDebrief(ZMenuElements *pMenuElements);
    void Initialize(ZMenuElements *pMenuElements);

private:
    uint64 m_i64RatingLevelRating;
    uint64 m_i64RatingFrenzyKiller;
    uint64 m_i64RatingBloodMoney;
};

typedef char check_online_debrief_size[(sizeof(void *) != 4 || (sizeof(ZWindowOnlineMissionDebrief) == 0x178)) ? 1 : -1];

#endif

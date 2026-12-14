#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LEVELLIST_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LEVELLIST_H

#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"

class ZLevelList : public ZListDataInterface {
public:
    virtual ~ZLevelList();
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText);
    virtual void Click(int32 iId);
    virtual void Setup();
    virtual int32 GetNumOfElements() { return m_iNumOfElements; }

private:
    int32 m_iNumOfElements; // 0x4
};

typedef char check_zlevellist_size[(sizeof(void *) != 4 || (sizeof(ZLevelList) == 0x8)) ? 1 : -1];

#endif

#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3MENUELEMENTS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3MENUELEMENTS_H

#include "engine/zwindows/xmlinterface/system/menuelements.h"

class ZHM3MenuFactory;
class IHM3SaveInterface;
class ZHM3Options;

struct SCurrentDetailedWeapon {
    int iCurrentDetailedWeapon;
    int iSingleUpgrade;
    bool bReset;
};

class ZHM3MenuElements : public ZMenuElements {
public:
    ZHM3MenuElements();
    virtual ~ZHM3MenuElements();
    virtual void Init();
    virtual void ReadXML();
    virtual void WindowClosed(const char *pszWindowName);
    virtual IOptionsInterface *GetOptionsInterface();
    virtual int GetActivatedBy(int iId);
    const SCurrentDetailedWeapon &GetCurrentDetailedWeapon() const { return m_CurrentDetailedWeapon; }
    SCurrentDetailedWeapon &GetCurrentDetailedWeapon() { return m_CurrentDetailedWeapon; }
    void SetCurrentDetailedWeapon(SCurrentDetailedWeapon CurrentDetailedWeapon) { m_CurrentDetailedWeapon = CurrentDetailedWeapon; }
    IHM3SaveInterface *GetSaveInterface() const { return m_pSaveInterface; }

private:
    ZHM3MenuFactory *m_pHM3MenuFactory;
    IHM3SaveInterface *m_pSaveInterface;
    SCurrentDetailedWeapon m_CurrentDetailedWeapon;
    ZHM3Options *m_pHM3Options;
};

typedef char check_zhm3menuelements_size[(sizeof(void *) != 4 || (sizeof(ZHM3MenuElements) == 0x203c)) ? 1 : -1];

#endif

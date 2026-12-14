#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LOADSAVEINTERFACES_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LOADSAVEINTERFACES_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"

class ZProfileList : public ZListDataInterface {
public:
    virtual ~ZProfileList();
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText);
    virtual void Click(int32 iId);
    virtual void Setup();
    virtual int32 GetNumOfElements();
    virtual int32 GetMaxNumOfButtons() { return 9; }
    virtual void SetWindow(zstring sWindow);
    virtual const char *GetColorSet(int32 iId);
    bool ContainsCorruptData() const;

private:
    zstring m_sWindow; // 0x4
    const ENUMERATED_PROFILES *m_pEnumeratedProfiles; // 0x10
};

typedef char check_zprofilelist_size[(sizeof(void *) != 4 || (sizeof(ZProfileList) == 0x14)) ? 1 : -1];

class ZGameList : public ZListDataInterface {
public:
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText);
    virtual int32 GetNumOfElements();
    virtual int32 GetMaxNumOfButtons() { return 9; }
    virtual void Setup();

protected:
    IHM3SaveInterface *m_pSaveInterface; // 0x4
};

typedef char check_zgamelist_size[(sizeof(void *) != 4 || (sizeof(ZGameList) == 0x8)) ? 1 : -1];

class ZLoadGameList : public ZGameList {
public:
    virtual ~ZLoadGameList();
    virtual void Click(int32 iId);
    virtual void SetWindow(zstring sText);

private:
    zstring m_sLoadWindowsWindow; // 0x8
};

class ZSaveGameList : public ZGameList {
public:
    virtual ~ZSaveGameList();
    virtual void Click(int32 iId);
    virtual void SetWindow(zstring sText);

private:
    zstring m_sOverwriteConfirmation; // 0x8
    zstring m_sSaveGameWindow; // 0x14
};

typedef char check_zloadgamelist_size[(sizeof(void *) != 4 || (sizeof(ZLoadGameList) == 0x14)) ? 1 : -1];
typedef char check_zsavegamelist_size[(sizeof(void *) != 4 || (sizeof(ZSaveGameList) == 0x20)) ? 1 : -1];

#endif

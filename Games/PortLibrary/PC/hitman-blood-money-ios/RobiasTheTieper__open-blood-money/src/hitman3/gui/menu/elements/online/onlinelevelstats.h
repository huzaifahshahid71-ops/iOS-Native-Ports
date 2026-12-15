#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_ONLINE_ONLINELEVELSTATS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_ONLINE_ONLINELEVELSTATS_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZListDataInterface {
public:
    virtual ~ZListDataInterface() {}
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText) = 0;
    virtual void Click(int32 iId);
    virtual void Click(int32 iId, eZWUserEvents eEvent);
    virtual void Enable(int32 iId);
    virtual bool GetEnabled(int32 iId);
    virtual void FocusChanged(int32 iId);
    virtual void Setup() = 0;
    virtual int32 GetNumOfElements() = 0;
    virtual void SetWindow(zstring sText);
    virtual void Close();
    virtual int32 GetMaxNumOfButtons();
    virtual int32 GetFocus();
    virtual int32 GetSelectedItem();
    virtual void Cancel();
    virtual void Update();
    virtual bool IgnoreLineInGUI(int32 iLineNumber);
    virtual const char *GetColorSet(int32 iId);
    virtual const char *GetButtonGraphic(int32 iId);
    virtual const char *GetButtonGraphicMultiple(int32 iId, int iSubId);
};

typedef char check_zlistdatainterface_size[(sizeof(void *) != 4 || (sizeof(ZListDataInterface) == 0x4)) ? 1 : -1];

class ZOnlineLevelStats : public ZListDataInterface {
public:
    virtual ~ZOnlineLevelStats();
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText);
    virtual void Click(int32 iId);
    virtual void Setup();
    virtual int32 GetNumOfElements();
};

#endif

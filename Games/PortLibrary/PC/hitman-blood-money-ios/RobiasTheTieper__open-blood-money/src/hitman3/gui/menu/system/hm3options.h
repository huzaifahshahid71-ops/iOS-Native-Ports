#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3OPTIONS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3OPTIONS_H

#include "engine/zwindows/xmlinterface/system/defaultoptions.h"

class ZHM3Options : public ZDefaultOptions {
public:
    enum EHM3_OPTIONS {
        AutoAim = 0,
        PipCam = 1,
        AutoCrouchWhenTighteningFiberWire = 2,
        NumOfHM3Options = 3
    };

    ZHM3Options();
    virtual int GetOptionValue(const char *pszOption, int iPlayerNum);
    virtual void SetOptionValue(const char *pszOption, int iValue, int iPlayerNum);
    virtual void SaveOptions(int *paiOptions, int iSize, int iPlayerNum);
    virtual void LoadOptions(const int *paiOptions, int iSize, int iPlayerNum);
    virtual int GetSize();

private:
    const char *m_apszHM3Options[NumOfHM3Options];
    EHM3_OPTIONS GetEnum(const char *pszName);
    const char *GetName(EHM3_OPTIONS eOption);
    void SetOption(EHM3_OPTIONS eOption, int iValue, int iPlayerNum);
    int GetOption(EHM3_OPTIONS eOption, int iPlayerNum);
};

typedef char check_zhm3options_size[(sizeof(void *) != 4 || (sizeof(ZHM3Options) == 0x48)) ? 1 : -1];

#endif

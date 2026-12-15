#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_DEFAULTOPTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_DEFAULTOPTIONS_H

#include "engine/zwindows/xmlinterface/elements/option.h"

class CConfiguration;
class IAudioUserOptions;

class ZDefaultOptions : public IOptionsInterface {
public:
    enum EDEFAULT_OPTIONS {
        Audio_Volume_Sfx = 0,
        Audio_Volume_Dialog = 1,
        Audio_Volume_Music = 2,
        Audio_Volume_Ambience = 3,
        Audio_Volume_Movie = 4,
        MouseSensitivity = 5,
        InvertVertical = 6,
        InvertHorizontal = 7,
        Subtitles = 8,
        ShowBlood = 9,
        Vibration = 10,
        NumOfDefaultOptions = 11
    };

    ZDefaultOptions();
    ~ZDefaultOptions();
    virtual int GetOptionValue(const char *pszOption, int iPlayerNum) = 0;
    virtual void SetOptionValue(const char *pszOption, int iValue, int iPlayerNum) = 0;
    virtual void SaveOptions(int *paiOptions, int iSize, int iPlayerNum);
    virtual void LoadOptions(const int *paiOptions, int iSize, int iPlayerNum);
    virtual int GetSize();
    virtual void SetFeedback(bool bActive);
    virtual void Init();

protected:
    CConfiguration *m_pConfiguration;

private:
    const char *m_apszDefaultOptions[NumOfDefaultOptions];
    IAudioUserOptions *m_pAudioOptions;
    bool m_bLoadingOptions;
    bool m_bFeedback;
    static const char *m_pAudioGroupNames[5];
    EDEFAULT_OPTIONS GetEnum(const char *pszName);
    void SetOption(EDEFAULT_OPTIONS eOption, int iValue, int iPlayerNum);
    int GetOption(EDEFAULT_OPTIONS eOption, int iPlayerNum);
    void FindAudioGroups();
};

typedef char check_zdefaultoptions_size[(sizeof(void *) != 4 || (sizeof(ZDefaultOptions) == 0x3c)) ? 1 : -1];

#endif

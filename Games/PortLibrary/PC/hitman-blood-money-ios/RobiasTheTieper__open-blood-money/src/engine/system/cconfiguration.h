#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_CCONFIGURATION_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_CCONFIGURATION_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// Option store with a virtual interface; slot order follows _ZTV14CConfiguration
// (tools/vtable_evidence.py --declarations CConfiguration). The class has no
// virtual destructor. The player settings are shared statics.
class CConfiguration {
public:
    CConfiguration();
    virtual bool SaveKeys();
    virtual char *ExtractKeyNameFromNode(int iNode);
    virtual const char *ExtractDeviceNameFromNode(uint32 iNode);
    virtual uint32 MakeDeviceIndex(uint32 iIndex);
    virtual int32 ExtractKeyFromName(const char *szKeyName);
    virtual void FromString(const MYSTR &settings);
    virtual void ToString(MYSTR &settings);
    virtual void ApplyKeys();
    virtual void ApplySound();
    virtual void ApplyDisplay();
    virtual void RemoveAllKeyMappings();
    virtual void ReadIniSettings();
    virtual bool WriteIniSettings();
    virtual bool WriteIniSettings(const char *szFilename);
    virtual STRREFTAB *GetGenericOptions();
    virtual const char *GetGenericOption(const char *szName);
    virtual float GetGenericFloat(const char *szName, float fDefault);
    virtual int32 GetGenericInt(const char *szName, int32 iDefault);
    virtual bool GetGenericBool(const char *szName, bool bDefault);
    virtual void SetGenericOption(const char *szName, const char *szValue);
    virtual void SetGenericOption(const char *szName, bool bVal);
    void SetGenericOption(const char *szName, int32 iVal) {
        MYSTR sValue;
        sValue = iVal;
        SetGenericOption(szName, sValue);
        g_pSysInterface->SetOption(szName, sValue);
    }
    void SetGenericOption(const char *szName, float Value) {
        MYSTR sValue;
        sValue = Value;
        SetGenericOption(szName, sValue);
        g_pSysInterface->SetOption(szName, sValue);
    }
    virtual void RemoveOption(const char *szName);
    virtual void Load();
    void Initialize();
    void Apply();
    void SetMouseSpeed(float fMouseSpeed);
    static bool IsInvertVertical(uint32 iPlayer) {
        return g_pSysInterface->GetConfiguration()->m_bInvertVertical[iPlayer];
    }
    static bool AreSubtitlesEnabled() {
        return g_pSysInterface->GetConfiguration()->m_bSubtitles;
    }
    static bool AreCheatsEnabled() {
        return m_bCheatsEnabled;
    }
    void SetInvertVertical(bool bInvertVertical, uint32 iPlayer);
    void SetInvertHorizontal(bool bInvertHorizontal, uint32 iPlayer);
    void SetControlMode(uint32 bControlMode, uint32 iPlayer);
    void SetAutoSaveEnabled(bool bAutoSaveEnabled, uint32 iPlayer);

    friend class ZDefaultOptions;
    friend class ZWINDOWS;
    friend class ZHitman3ControlMouse;
    friend class ZHitman3ControlMouseStrafe;
    friend class ZHitman3ControlConsole;
    friend class ZHitman3ControlConsoleStrafe;

protected:
    /* 0x04 */ MYSTR m_sNewLine;
    /* 0x84 */ STRREFTAB m_GenericOptions;
    /* 0xa4 */ STRREFTAB m_RemoveOptions;
    static float m_fMouseSpeed;
    static bool m_bUseMouse;
    static bool m_bInvertVertical[4];
    static bool m_bInvertHorizontal[4];
    static bool m_bCheatsEnabled;
    static bool m_bWideScreen;
    static uint32 m_iControlMode[4];
    static bool m_bAutoSaveEnabled[4];
    static bool m_bInitConfig;
    static bool m_bSubtitles;
};

typedef char check_cconfiguration_size[(sizeof(void *) != 4 || (sizeof(CConfiguration) == 0xc4)) ? 1 : -1];

#endif

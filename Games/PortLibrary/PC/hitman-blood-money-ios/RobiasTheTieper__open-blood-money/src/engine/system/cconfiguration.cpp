#include "engine/system/cconfiguration.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/actions_new.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"

bool CConfiguration::m_bUseMouse = false;
bool CConfiguration::m_bSubtitles = false;
bool CConfiguration::m_bInitConfig = true;
bool CConfiguration::m_bWideScreen = false;
float CConfiguration::m_fMouseSpeed = 0.0f;
uint32 CConfiguration::m_iControlMode[4];
bool CConfiguration::m_bCheatsEnabled = false;
bool CConfiguration::m_bInvertVertical[4];
bool CConfiguration::m_bAutoSaveEnabled[4];

bool CConfiguration::m_bInvertHorizontal[4];

static const uint32 SET_OPTION_PREFIX_LENGTH = sizeof("strCC") - 1;
static const uint32 REMOVE_OPTION_PREFIX_LENGTH = sizeof("strCr") - 1;

// The original clamp helper evaluates its argument three times, so it is a
// macro rather than an inline function.
#define ZClamp(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) \
                                                          : (v))

// 0x0012e8bc: CConfiguration::CConfiguration (88 bytes)
CConfiguration::CConfiguration()
    : m_GenericOptions(0x20, 1), m_RemoveOptions(0x20, 0) {
    Initialize();
}

// 0x0012e914: CConfiguration::Initialize (220 bytes)
void CConfiguration::Initialize() {
    char szDebugText[128];
    if (!m_bInitConfig) {
        return;
    }
    m_fMouseSpeed = 1.0f;
    int i;
    for (i = 0; i < 4; i++) {
        SetInvertVertical(false, i);
        SetInvertHorizontal(false, i);
        SetControlMode(0, i);
        SetAutoSaveEnabled(false, 0);
    }
    m_sNewLine = MYSTR("\n");
    m_bWideScreen = false;
    m_bInitConfig = false;
    m_bCheatsEnabled = false;
}

// 0x0012e9f0: CConfiguration::Load (1156 bytes)
void CConfiguration::Load() {
    if (Action::instance) {
        if (!Action::instance->LoadBindings(g_pSysInterface->ConvertFileName(g_pSysInterface->m_sConfigFile))) {
            g_pSysInterface->m_sConfigFile.Length();
        }
    }
    ReadIniSettings();

    char szDebugText[128];
    char *szVal = 0;
    if (g_pSysInterface->GetOption("MouseSpeed", &szVal)) {
        m_fMouseSpeed = ZClamp(atof(szVal), 0.1f, 2.0f);
    }

    char szInvertVertical[22] = "InvertVerticalPlayer0";
    for (int i = 0; i < 4; i++) {
        if (g_pSysInterface->GetOption(szInvertVertical, &szVal)) {
            SetInvertVertical(ZClamp(atoi(szVal), 0, 1) != 0, i);
        }
        szInvertVertical[strlen(szInvertVertical) - 1]++;
    }

    char szInvertHorizontal[24] = "InvertHorizontalPlayer0";
    for (int i = 0; i < 4; i++) {
        if (g_pSysInterface->GetOption(szInvertHorizontal, &szVal)) {
            SetInvertHorizontal(ZClamp(atoi(szVal), 0, 1) != 0, i);
        }
        szInvertHorizontal[strlen(szInvertHorizontal) - 1]++;
    }

    if (g_pSysInterface->GetOption("UseMouse", &szVal)) {
        m_bUseMouse = ZClamp(atoi(szVal), 0, 1) != 0;
    }
    if (g_pSysInterface->GetOption("EnableCheats", 0)) {
        m_bCheatsEnabled = true;
    }

    char szControlMode[19] = "ControlModePlayer0";
    for (int i = 0; i < 4; i++) {
        if (g_pSysInterface->GetOption(szControlMode, &szVal)) {
            SetControlMode(ZClamp(atoi(szVal), 0, 1), i);
        }
        szControlMode[strlen(szControlMode) - 1]++;
    }

    char szAutoSaveEnabled[23] = "AutoSaveEnabledPlayer0";
    for (int i = 0; i < 4; i++) {
        if (g_pSysInterface->GetOption(szAutoSaveEnabled, &szVal)) {
            SetAutoSaveEnabled(ZClamp(atoi(szVal), 0, 1) != 0, i);
        }
        szAutoSaveEnabled[strlen(szAutoSaveEnabled) - 1]++;
    }
}

// 0x0012ee74: CConfiguration::SaveKeys (16 bytes)
bool CConfiguration::SaveKeys() {
    char szDebugText[0x30];
    return false;
}

// 0x0012ee84: CConfiguration::ExtractKeyNameFromNode (12 bytes)
char *CConfiguration::ExtractKeyNameFromNode(int iNode) {
    return "Unknown";
}

// 0x0012ee90: CConfiguration::ExtractKeyFromName (8 bytes)
int32 CConfiguration::ExtractKeyFromName(const char *szKeyName) {
    return -1;
}

// 0x0012ee98: CConfiguration::ExtractDeviceNameFromNode (44 bytes)
const char *CConfiguration::ExtractDeviceNameFromNode(uint32 iNode) {
    MakeDeviceIndex(iNode);
    return "Unknown";
}

// 0x0012eec4: CConfiguration::Apply (92 bytes)
void CConfiguration::Apply() {
    Load();
    ApplyKeys();
    ApplySound();
    ApplyDisplay();
}

// 0x0012ef20: CConfiguration::ApplyKeys (8 bytes)
void CConfiguration::ApplyKeys() {}

// 0x0012ef28: CConfiguration::ApplySound (8 bytes)
void CConfiguration::ApplySound() {}

// 0x0012ef30: CConfiguration::ApplyDisplay (8 bytes)
void CConfiguration::ApplyDisplay() {}

// 0x0012ef38: CConfiguration::GetGenericFloat (76 bytes)
float CConfiguration::GetGenericFloat(const char *szName, float fDefault) {
    const char *szOption = GetGenericOption(szName);
    if (szOption) {
        return static_cast<float>(atof(szOption));
    }
    return fDefault;
}

// 0x0012ef84: CConfiguration::GetGenericInt (76 bytes)
int32 CConfiguration::GetGenericInt(const char *szName, int32 iDefault) {
    const char *szOption = GetGenericOption(szName);
    if (szOption) {
        return atoi(szOption);
    }
    return iDefault;
}

// 0x0012efd0: CConfiguration::GetGenericOption (80 bytes)
const char *CConfiguration::GetGenericOption(const char *szName) {
    REF *pOption = m_GenericOptions.FindStr(szName);
    if (pOption) {
        return *reinterpret_cast<MYSTR *>(pOption[1]);
    }
    char *szValue;
    g_pSysInterface->GetOption(szName, &szValue);
    return szValue;
}

// 0x0012f020: CConfiguration::SetGenericOption (208 bytes)
void CConfiguration::SetGenericOption(const char *szName, const char *szValue) {
    char szDebugText[128];
    if (m_RemoveOptions.Exists(szName)) {
        m_RemoveOptions.RemoveStr(szName);
    }
    MYSTR **psVal = reinterpret_cast<MYSTR **>(m_GenericOptions.FindStr(szName));
    if (!psVal) {
        psVal = reinterpret_cast<MYSTR **>(m_GenericOptions.AddStr(szName));
        *psVal = new MYSTR;
    } else {
        psVal++;
    }
    **psVal = MYSTR(szValue);
}

// 0x0012f0f0: CConfiguration::SetGenericOption (156 bytes)
void CConfiguration::SetGenericOption(const char *szName, bool bVal) {
    SetGenericOption(szName, bVal ? 1 : 0);
}

// 0x0012f18c: CConfiguration::GetGenericBool (72 bytes)
bool CConfiguration::GetGenericBool(const char *szName, bool bDefault) {
    const char *szOption = GetGenericOption(szName);
    if (szOption) {
        return atoi(szOption) != 0;
    }
    return bDefault;
}

// 0x0012f1d4: CConfiguration::ReadIniSettings (484 bytes)
void CConfiguration::ReadIniSettings() {
    CGlobalCom *pCom = static_cast<CGlobalCom *>(g_pGlobalCom);
    char buf[1024];
    uint32 iIndex = 0;
    for (;;) {
        if (!pCom->EnumKeys(buf, sizeof(buf), iIndex)) {
            break;
        }
        if (!memcmp(buf, "strCC", SET_OPTION_PREFIX_LENGTH)) {
            const char *val = pCom->GetVal(buf);
            float fValue = atof(val);
            if (fast_mod(fValue, 1.0f) != 0.0f) {
                SetGenericOption(buf + SET_OPTION_PREFIX_LENGTH, fValue);
            } else {
                SetGenericOption(buf + SET_OPTION_PREFIX_LENGTH, atoi(val));
            }
        }
        if (!memcmp(buf, "strCr", REMOVE_OPTION_PREFIX_LENGTH)) {
            RemoveOption(buf + REMOVE_OPTION_PREFIX_LENGTH);
        }
        iIndex++;
    }
}

// 0x0012f3b8: CConfiguration::WriteIniSettings (724 bytes)
bool CConfiguration::WriteIniSettings() {
    CGlobalCom *pCom = static_cast<CGlobalCom *>(g_pGlobalCom);
    if (&m_RemoveOptions) {
        RefRun RRun;
        static_cast<REFTAB &>(m_RemoveOptions).RunInitNxtRef(&RRun);
        for (REF *pRef = static_cast<REFTAB &>(m_RemoveOptions).RunNxtRefPtr(&RRun); pRef != 0;
            pRef = static_cast<REFTAB &>(m_RemoveOptions).RunNxtRefPtr(&RRun)) {
            MYSTR key = "strCC";
            key += reinterpret_cast<const char *>(*pRef);
            pCom->RemoveVal(key, 0);
            key = "strCr";
            key += reinterpret_cast<const char *>(*pRef);
            pCom->SetVal(key, "1");
        }
    }
    if (&m_GenericOptions) {
        RefRun RRun;
        static_cast<REFTAB &>(m_GenericOptions).RunInitNxtRef(&RRun);
        for (REF *pRef = static_cast<REFTAB &>(m_GenericOptions).RunNxtRefPtr(&RRun); pRef != 0;
            pRef = static_cast<REFTAB &>(m_GenericOptions).RunNxtRefPtr(&RRun)) {
            MYSTR key = "strCC";
            MYSTR val;
            key += reinterpret_cast<const char *>(*pRef);
            val = *reinterpret_cast<MYSTR *>(pRef[1]);
            pCom->SetVal(key, val);
        }
    }
    return WriteIniSettings(0);
}

// 0x0012f68c: CConfiguration::WriteIniSettings (8 bytes)
bool CConfiguration::WriteIniSettings(const char *szFilename) { return false; }

// 0x0012f694: CConfiguration::RemoveOption (148 bytes)
void CConfiguration::RemoveOption(const char *szName) {
    m_RemoveOptions.AddStr(szName);
    REF *pRef = m_GenericOptions.FindStr(szName);
    if (pRef) {
        MYSTR *pStr = reinterpret_cast<MYSTR *>(pRef[1]);
        if (pStr) {
            delete pStr;
        }
        m_GenericOptions.RemoveStr(szName);
    }
    g_pSysInterface->RemoveOption(szName);
}

// 0x0012f728: CConfiguration::SetMouseSpeed (224 bytes)
// The reference clamps with a single `min.s`. This compiler folds the ternary
// into `min.s` only under -funsafe-math-optimizations, so the unit needs that
// flag; with it the body below is exact.
void CConfiguration::SetMouseSpeed(float fMouseSpeed) {
    if (fMouseSpeed == m_fMouseSpeed) {
        return;
    }
    m_fMouseSpeed = fMouseSpeed >= 0.1f
        ? (fMouseSpeed < 2.0f ? fMouseSpeed : 2.0f)
        : 0.1f;
    SetGenericOption("MouseSpeed", m_fMouseSpeed);
}

// 0x0012f808: CConfiguration::SetInvertVertical (24 bytes)
void CConfiguration::SetInvertVertical(bool bInvertVertical, uint32 iPlayer) {
    m_bInvertVertical[iPlayer] = bInvertVertical;
}

// 0x0012f820: CConfiguration::SetInvertHorizontal (24 bytes)
void CConfiguration::SetInvertHorizontal(bool bInvertHorizontal, uint32 iPlayer) {
    m_bInvertHorizontal[iPlayer] = bInvertHorizontal;
}

// 0x0012f838: CConfiguration::SetControlMode (24 bytes)
void CConfiguration::SetControlMode(uint32 bControlMode, uint32 iPlayer) {
    m_iControlMode[iPlayer] = bControlMode;
}

// 0x0012f850: CConfiguration::SetAutoSaveEnabled (24 bytes)
void CConfiguration::SetAutoSaveEnabled(bool bAutoSaveEnabled, uint32 iPlayer) {
    m_bAutoSaveEnabled[iPlayer] = bAutoSaveEnabled;
}

// 0x0012f868: CConfiguration::FromString (392 bytes)
void CConfiguration::FromString(const MYSTR &settings) {
    MYSTR copy(settings);
    char *p = copy;
    while (*p) {
        char *key = p;
        char *end = p;
        char *val = 0;
        while (*end != ';') {
            if (!*end) {
                break;
            }
            if (*end == '=') {
                *end = 0;
                val = end + 1;
            }
            end++;
        }
        *end = 0;
        p = end + 1;
        if (!memcmp(key, "strCC", SET_OPTION_PREFIX_LENGTH) && val) {
            int Value = atoi(val);
            key += SET_OPTION_PREFIX_LENGTH;
            SetGenericOption(key, Value);
        } else if (!memcmp(key, "strCr", REMOVE_OPTION_PREFIX_LENGTH)) {
            RemoveOption(key + REMOVE_OPTION_PREFIX_LENGTH);
        }
    }
}

// 0x0012f9f0: CConfiguration::ToString (600 bytes)
void CConfiguration::ToString(MYSTR &settings) {
    if (&m_RemoveOptions) {
        RefRun RRun;
        static_cast<REFTAB &>(m_RemoveOptions).RunInitNxtRef(&RRun);
        for (REF *pRef = static_cast<REFTAB &>(m_RemoveOptions).RunNxtRefPtr(&RRun); pRef != 0;
            pRef = static_cast<REFTAB &>(m_RemoveOptions).RunNxtRefPtr(&RRun)) {
            settings += "strCr";
            settings += reinterpret_cast<const char *>(*pRef);
            settings += ";";
        }
    }
    if (&m_GenericOptions) {
        RefRun RRun;
        static_cast<REFTAB &>(m_GenericOptions).RunInitNxtRef(&RRun);
        for (REF *pRef = static_cast<REFTAB &>(m_GenericOptions).RunNxtRefPtr(&RRun); pRef != 0;
            pRef = static_cast<REFTAB &>(m_GenericOptions).RunNxtRefPtr(&RRun)) {
            settings += "strCC";
            settings += reinterpret_cast<const char *>(*pRef);
            settings += "=";
            MYSTR val(*reinterpret_cast<MYSTR *>(pRef[1]));
            settings += val;
            settings += ";";
        }
    }
}

// 0x0012fc48: CConfiguration::MakeDeviceIndex (8 bytes)
uint32 CConfiguration::MakeDeviceIndex(uint32 iIndex) {
    return iIndex;
}

// 0x0043b14c: CConfiguration::RemoveAllKeyMappings (8 bytes)
void CConfiguration::RemoveAllKeyMappings() {}

// 0x0043b154: CConfiguration::GetGenericOptions (12 bytes)
STRREFTAB *CConfiguration::GetGenericOptions() {
    return &m_GenericOptions;
}


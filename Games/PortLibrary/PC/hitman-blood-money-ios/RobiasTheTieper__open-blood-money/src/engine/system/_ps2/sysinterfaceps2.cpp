#include "engine/system/_ps2/sysinterfaceps2.h"
#include "engine/system/sysfile.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinput.h"
#include "engine/system/_ps2/cconfigurationps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/gui/gui.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/drawing/old/_ps2/renderdll.h"
#include "engine/audio/soundengine/_ps2/soundps2.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"

ZEngineDataBase *g_pEngineData = 0;
extern volatile bool g_bRemSoftConversionsStatus;

int g_lDemoTimeOutMS = 0;
int g_lDemoGameplayTimeOutMS = 0;
int g_lDemoFinalTimeOutMS = 0;
extern short g_dVideoMode;
extern bool DisableSoftConversions(bool bStatus);
void DemoGameplayCallback();

// 0x002bcfd8: CalcCycSecSD (16 bytes)
float CalcCycSecSD() {
    return 294912000.0f;
}

// 0x002bcfe8: ZSysInterfacePS2::ZSysInterfacePS2 (332 bytes)
ZSysInterfacePS2::ZSysInterfacePS2(int32 hInstance)
    : ZSysInterface(hInstance) {
    m_bAfterNuke = false;
    m_bFormatLock = false;
    m_lStartUpperLeftPos[0] = -1;
    m_lStartUpperLeftPos[1] = -1;
    m_bSoftDisableStatus = g_bRemSoftConversionsStatus;
    m_hInstance = hInstance;
    m_lResolution[0] = 0;
    m_lResolution[1] = 0;
    m_refZCamera = 0;
    g_pRenderDll = 0;
    m_bStillFrame = false;
    m_pSetupWindow = 0;
    m_bViewsLocked = false;
    m_bInitialized = false;
    m_pSoundDll = 0;
    MasterHwnd = 0;
    MainhWnd = 0;
    FrameTime = 0;
    PreFrameTime = 0;
    m_pEngineData = 0;
    g_pSysInterface = this;
    WindowFirst = 0;
    m_bFullScreen = true;
    g_pEngineData = 0;
    if (MainWindowInit()) {
        TimeOffset = 0;
        m_bScriptDebug = false;
        m_bScriptDebugPrint = false;
        m_sLogoMovie = "";
        m_bUseGameController = true;
        m_iHeroControlMode = 1;
    }
}

// 0x002bd134: ZSysInterfacePS2::~ZSysInterfacePS2 (84 bytes)
ZSysInterfacePS2::~ZSysInterfacePS2() {
    g_pSysInterface = 0;
}

// 0x002bd188: ZSysInterfacePS2::~ZSysInterfacePS2 (88 bytes)

// 0x002bd1e0: ZSysInterfacePS2::Init (60 bytes)
void ZSysInterfacePS2::Init() {
    LockDoMessages = false;
    m_iVideoMode = g_dVideoMode;
    Restart();
    m_bRestartEngineFlag = true;
}

// 0x002bd21c: ZSysInterfacePS2::BeforeFormat (68 bytes)
ZSysInterface *ZSysInterfacePS2::BeforeFormat() {
    if (m_bFormatLock)
        ZDebugBreak();
    m_bFormatLock = true;
    m_bSoftDisableStatus = DisableSoftConversions(false);
    return this;
}

// 0x002bd260: ZSysInterfacePS2::SPrintF (108 bytes)
int ZSysInterfacePS2::SPrintF(char *buf, const char *Format, ...) {
    __builtin_va_list args;
    __builtin_stdarg_start(args, Format);
    if (!m_bFormatLock)
        ZDebugBreak();
    int length = vsprintf(buf, Format, args);
    DisableSoftConversions(m_bSoftDisableStatus);
    m_bFormatLock = false;
    return length;
}

// 0x002bd2cc: ZSysInterfacePS2::Vsprintf (88 bytes)
int ZSysInterfacePS2::Vsprintf(char *buffer, const char *format, __builtin_va_list argptr) {
    if (!m_bFormatLock)
        ZDebugBreak();
    int length = vsprintf(buffer, format, argptr);
    DisableSoftConversions(m_bSoftDisableStatus);
    m_bFormatLock = false;
    return length;
}

// 0x002bd324: ZSysInterfacePS2::PrintStatus (44 bytes)
void ZSysInterfacePS2::PrintStatus(bool bCloseDown) {
    g_pSysFile->PrintStatus();
}

// 0x002bd350: ZSysInterfacePS2::RestartAll (52 bytes)
void ZSysInterfacePS2::RestartAll() {
    Restart();
    g_pSysFile->Restart();
}

// 0x002bd384: ZSysInterfacePS2::Restart (52 bytes)
void ZSysInterfacePS2::Restart() {
    SetGameName(0);
    m_bRestartEngineFlag = false;
}

// 0x002bd3b8: ZSysInterfacePS2::ConvertFileName (212 bytes)
MYSTR ZSysInterfacePS2::ConvertFileName(const char *pName) {
    MYSTR sFileName;
    if (strlen(pName) >= 2) {
        if (pName[1] != ':' && memcmp(pName, "\\\\", 2) != 0) {
            if (m_sProjectPath.Length() != 0)
                sFileName += m_sProjectPath;
        }
    }
    sFileName += pName;
    return sFileName;
}

// 0x002bd48c: ZSysInterfacePS2::DumpAutoShots (8 bytes)
void ZSysInterfacePS2::DumpAutoShots() {}

// 0x002bd494: ZSysInterfacePS2::RunMainOnce (120 bytes)
bool ZSysInterfacePS2::RunMainOnce(bool UpdateViews) {
    if (!m_bInitialized) {
        if (!m_bRestartEngineFlag) {
            return false;
        }
        RestartAll();
        if (!StartUpMain()) {
            return false;
        }
        m_bInitialized = true;
    }
    NormalMainLoop(UpdateViews);
    return m_bQuit == 0;
}

// 0x002bd50c: ZSysInterfacePS2::RunMain (72 bytes)
void ZSysInterfacePS2::RunMain(char *StartCmdLine) {
    SetCmdLine(StartCmdLine);
    while (RunMainOnce(true)) {
    }
}

// 0x002bd554: ZSysInterfacePS2::StartUpMain (580 bytes)
bool ZSysInterfacePS2::StartUpMain() {
    const char *pFileName;
    char *pData;

    // The original converts through MYSTR::operator char*(), which stays out of
    // line; the inline AsChar() accessor is not what the reference calls here.
    if (!m_bAfterNuke) {
        if (!ReadCmdLine(m_sCmdLine))
            return false;
        ParseOptions();
        pFileName = GetStartSceneFileName();
    } else {
        pFileName = m_sCmdLine;
    }
    m_bDisplayStatCounter = true;
    InitConfiguration();
    ResetTime();
    CalcCycSec();
    if (!m_bAfterNuke) {
        if (g_pSysInterface->GetOption("PS2VideoConfigPAL", &pData)) {
            if (atol(pData) == 1) {
                g_dVideoMode = 1;
                m_iVideoMode = 1;
            } else {
                g_dVideoMode = 2;
                m_iVideoMode = 2;
            }
        }
    }
    ZRenderDll *pRenderDll = new ZRenderDll;
    g_pRenderDll = pRenderDll;
    pRenderDll->Init();
    if (!strcasecmp(pFileName, "bootmenu.gms") || !strcasecmp(pFileName, "attractmode.gms"))
        g_pSysInterface->WindowFirst->ProgressBar(0.1f, 0xff7f0000, 0xff7f0000);
    static_cast<ZRenderDll *>(g_pRenderDll)->ParseConfiguration();
    ZEngineDataBase *pEngineData = new ZEngineDataBase(pFileName);
    m_pEngineData = pEngineData;
    m_pSoundDll = 0;
    g_pEngineData = pEngineData;
    if (!GetOption("DisableAudio", 0))
        m_pSoundDll = new ZDllSoundPS2;
    m_pEngineData->StartUp();
    ResetTime();
    m_lIsActive = 1;
    return true;
}

// 0x002bd798: ZSysInterfacePS2::GetStartSceneFileName (64 bytes)
const char *ZSysInterfacePS2::GetStartSceneFileName() {
    const char *scene = m_sDefaultScene;
    if (*scene == 0) {
        scene = m_sProjectFile;
    }
    return scene;
}

// 0x002bd7d8: DemoCallback (288 bytes)
static void DemoCallback() {
    SysInput::instance->UnSetTimeoutCallback();
    ZXMLGUISystem *pXMLGUISystem = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    if (pXMLGUISystem->GetTopWindow() != 0) {
        if (pXMLGUISystem->GetTopWindow()->IsDialog() || pXMLGUISystem->GetTopWindow()->IsTRC() || stristr(pXMLGUISystem->GetTopWindow()->GetName(), "CreditsMenu")) {
            static_cast<ZSysInputPS2 *>(SysInput::instance)->ClearInactiveTime();
            SysInput::instance->SetTimeoutCallback(DemoCallback, g_lDemoTimeOutMS);
            return;
        }
    }
    g_pEngineData->LoadScene("attractmode.gms");
    g_pEngineData->ControlSceneChange();
}

// 0x002bd8f8: DemoGameplayCallback (324 bytes)
void DemoGameplayCallback() {
    SysInput::instance->UnSetTimeoutCallback();
    if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetNumOfWindows() > 0 || (g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow() != 0 && (g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->IsDialog() || g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->IsTRC()))) {
        static_cast<ZSysInputPS2 *>(SysInput::instance)->ClearInactiveTime();
        SysInput::instance->SetTimeoutCallback(DemoGameplayCallback, g_lDemoGameplayTimeOutMS);
        return;
    }
    if (GetHM3GameData()->GetGUI()->IsMapOpen() || g_pSysInterface->m_bMoviePlaying) {
        static_cast<ZSysInputPS2 *>(SysInput::instance)->ClearInactiveTime();
        SysInput::instance->SetTimeoutCallback(DemoGameplayCallback, g_lDemoGameplayTimeOutMS);
        return;
    }
    GetHM3GameData()->GetGUI()->MenuOpened(true, ZGui::eHM3IngameMenu);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("IngameMenu", true);
}

// 0x002bda3c: IsTimeOutAllowed (36 bytes)
// Scenes whose name contains the "hitmanbl" tag run without the usual
// inactivity timeout.
bool IsTimeOutAllowed(const char *pzScene) {
    return stristr(pzScene, "hitmanbl") != 0;
}

// 0x002bda60: IsGameplayTimeOutAllowed (120 bytes)
bool IsGameplayTimeOutAllowed(const char *pzScene) {
    if (g_pSysInterface->GetOption("DisableAutoIngamePause", 0))
        return false;
    if (stristr(pzScene, "_main"))
        return true;
    return stristr(pzScene, "hideout") != 0;
}

// 0x002bdad8: ZSysInterfacePS2::NormalMainLoop (576 bytes)
void ZSysInterfacePS2::NormalMainLoop(bool UpdateViews) {
    if (g_lDemoFinalTimeOutMS == 0) {
        char *pMiliSecs;
        if (GetOption("DemoFinalTimeOut", &pMiliSecs))
            g_lDemoFinalTimeOutMS = atol(pMiliSecs);
        else
            g_lDemoFinalTimeOutMS = -1;
    }
    if (g_lDemoGameplayTimeOutMS == 0) {
        char *pMiliSecs;
        if (GetOption("DemoGameplayTimeOut", &pMiliSecs))
            g_lDemoGameplayTimeOutMS = atol(pMiliSecs);
        else
            g_lDemoGameplayTimeOutMS = -1;
        if (g_lDemoGameplayTimeOutMS > 0) {
            if (IsGameplayTimeOutAllowed(m_sDefaultScene.AsChar()))
                SysInput::instance->SetTimeoutCallback(DemoGameplayCallback, g_lDemoGameplayTimeOutMS);
        }
    }
    if (g_lDemoFinalTimeOutMS >= 0) {
        if (g_lDemoFinalTimeOutMS < m_fRealTime.secs) {
            g_pEngineData->LoadScene("hitmanbloodmoney.gms");
            g_pEngineData->ControlSceneChange();
        }
    }
    if (g_lDemoTimeOutMS == 0) {
        char *pMiliSecs;
        if (GetOption("DemoTimeOut", &pMiliSecs))
            g_lDemoTimeOutMS = atol(pMiliSecs);
        else
            g_lDemoTimeOutMS = -1;
        if (g_lDemoTimeOutMS > 0) {
            if (IsTimeOutAllowed(m_sDefaultScene.AsChar()))
                SysInput::instance->SetTimeoutCallback(DemoCallback, g_lDemoTimeOutMS);
        }
    }
    if (m_lIsActive) {
        StepFrameTime();
        if (FrameTime.secs < 0) {
            m_pEngineData->LoadScene(m_pEngineData->GetSceneName());
            m_pEngineData->ControlSceneChange();
        } else {
            m_pEngineData->MainLoop(UpdateViews);
        }
    }
}

// 0x002bdd18: ZSysInterfacePS2::SetEngineData (88 bytes)
void ZSysInterfacePS2::SetEngineData(ZEngineDataBase *pEngineData) {
    ZEngineDataBase *pPrevious = m_pEngineData;
    m_pEngineData = 0;
    if (pPrevious)
        delete pPrevious;
    m_pEngineData = pEngineData;
    g_pEngineData = pEngineData;
}

// 0x002bdd70: ZSysInterfacePS2::StepFrameTime (20 bytes)
void ZSysInterfacePS2::StepFrameTime() {
    ZSysInterface::StepFrameTime();
}

// 0x002bdd84: ZSysInterfacePS2::ParseOptions (316 bytes)
void ZSysInterfacePS2::ParseOptions() {
    ZSysInterface::ParseOptions();
    char *pData;
    if (g_pSysInterface->GetOption("ProjectPath", &pData)) {
        m_sProjectPath = pData;
        NormalizePath(&m_sProjectPath);
        if (strcasecmp(m_sProjectPath, "host0:\\") == 0)
            m_sProjectPath = "host0:";
    }
    if (g_pSysInterface->GetOption("ScriptDebugPrint", &pData))
        m_bScriptDebugPrint = true;
    g_pSysInterface->GetOption("DisableRumble", &pData);
    if (g_pSysInterface->GetOption("LoadFilter", &pData))
        g_pSysFile->SetLoadFilter(pData);
}

// 0x002bdec0: ZSysInterfacePS2::CloseAllWindows (80 bytes)
void ZSysInterfacePS2::CloseAllWindows() {
    while (WindowFirst)
        delete WindowFirst;
}

// 0x002bdf10: ZSysInterfacePS2::MainWindowInit (8 bytes)
bool ZSysInterfacePS2::MainWindowInit() { return true; }

// 0x002bdf18: ZSysInterfacePS2::SetGameName (76 bytes)
void ZSysInterfacePS2::SetGameName(const char *NewGameName) {
    m_sGameName = NewGameName;
}

// 0x002bdf64: ZSysInterfacePS2::StillFrame (12 bytes)
void ZSysInterfacePS2::StillFrame() {
    m_bStillFrame = true;
}

// 0x002bdf70: ZSysInterfacePS2::StepTime (360 bytes)
TIMETYPE ZSysInterfacePS2::StepTime() {
    if (m_fTimeMultiplier_override != -1.0f) {
        Set_TimeMultiplier(m_fTimeMultiplier_override);
        m_fTimeMultiplier_override = -1.0f;
    }
    uint64 remtime = TimeOffset;
    TimeOffset = g_pSysInterface->TimeStampCounter(0, 0);
    int64 lTimePassed = TimeOffset - remtime;
    float fTimePassed = static_cast<float>(static_cast<uint32>(lTimePassed));
    float fMaxTimePassed = CycSec / 10.0f;
    fTimePassed = fTimePassed > fMaxTimePassed ? fMaxTimePassed : fTimePassed;
    m_fActualTimeDelta = m_fTimeMultiplier * fTimePassed / CycSec;
    m_lActualTime += lTimePassed;
    m_fRealPreTime = m_fActualTime;
    m_fRealTimeDelta = m_fActualTimeDelta;
    m_fActualTime += m_fActualTimeDelta;
    m_fRealTime = m_fActualTime;
    return m_fActualTime;
}

// 0x002be0d8: ZSysInterfacePS2::ClearTime (132 bytes)
void ZSysInterfacePS2::ClearTime() {
    m_fRealTime = 0;
    PreFrameTime = 0;
    m_fActualTime = 0;
    m_lActualTime = 0;
    FrameTime = 0;
    DeltaFrameTime = 0;
    m_fActualTimeDelta = 0;
    m_fRealTimeDelta = 0;
    ResetTime();
}

// 0x002be15c: ZSysInterfacePS2::ResetTime (80 bytes)
void ZSysInterfacePS2::ResetTime() {
    m_fFrameTimeLastKey = 0;
    TimeOffset = g_pSysInterface->TimeStampCounter(0, 0);
}

// 0x002be1ac: ZSysInterfacePS2::CalcCycSec (88 bytes)
void ZSysInterfacePS2::CalcCycSec() {
    WriteTimerMode(0x83);
    WriteTimerCount(0);
    if (CycSec == 0.0f)
        CycSec = CalcCycSecSD();
}

// 0x002be204: ZSysInterfacePS2::Sleep (8 bytes)
void ZSysInterfacePS2::Sleep(V1 fMiliSeconds) {}

// 0x002be20c: ZSysInterfacePS2::TimeStampCounter (80 bytes)
ee_long ZSysInterfacePS2::TimeStampCounter(char *pSourceFile, int32 lLineNr) {
    static uint64 t;
    uint32 uNum = ReadCycleCount();
    uint64 uCount = (uint64)uNum;
    if (uNum < static_cast<uint32>(t))
        t += 0x100000000LL;
    t = (t & 0xFFFFFFFF00000000LL) + uCount;
    return t;
}

// 0x002be25c: ZSysInterfacePS2::InitConfiguration (80 bytes)
void ZSysInterfacePS2::InitConfiguration() {
    CConfigurationPS2 *pConfiguration = new CConfigurationPS2;
    m_pConfiguration = pConfiguration;
    pConfiguration->Load();
}

// 0x002be2ac: ZSysInterfacePS2::IsControllerConnected (44 bytes)
bool ZSysInterfacePS2::IsControllerConnected(uint8 iControllerNum) {
    return SysInput::instance->IsControllerConnected(iControllerNum);
}


#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINTERFACE_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINTERFACE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"
#include "engine/globals/classinfo.h"

class ISerializerStream;

enum EKeyCode {
    ePrev = 0,
    ePrior = 0,
    eNext = 1,
    ePause = 2,
    eHome = 3,
    eEnd = 4,
    eUp = 5,
    eDown = 6,
    eLeft = 7,
    eRight = 8,
    eReturn = 9,
    eEnter = 9,
    eTilde = 10,
    eDelete = 11,
    eBack = 12,
    eEscape = 13,
    eTab = 14,
    eF1 = 15,
    eF2 = 16,
    eF3 = 17,
    eF4 = 18,
    eF5 = 19,
    eF6 = 20,
    eF7 = 21,
    eF8 = 22,
    eF9 = 23,
    eF10 = 24,
    eF11 = 25,
    eF12 = 26,
    eSysRq = 27,
    eScroll = 28,
    eDel = 29,
    eInsert = 30,
    eIns = 30,
    eLastControl = 31,
    eSpace = 32,
    eDot = 46,
    eComma = 44,
    eColon = 58,
    eSemiColon = 59,
    eMinus = 45,
    eUnderScore = 95,
    eBang = 33,
    eAt = 64,
    eAsterix = 35,
    eDollar = 36,
    ePercent = 37,
    eHat = 94,
    eAnd = 38,
    eStar = 42,
    eLeftPar = 40,
    eRightPar = 41,
    ePlus = 43,
    eEqual = 61,
    eBackSlash = 92,
    eSlash = 47,
    eDivider = 124,
    eLT = 60,
    eGT = 62,
    eQuestion = 63,
    eLBracket = 123,
    eRBracket = 125,
    eLeftHPar = 91,
    eRightHPar = 93,
    eQuote = 34,
    eApostrophe = 39,
    e0 = 48,
    e1 = 49,
    e2 = 50,
    e3 = 51,
    e4 = 52,
    e5 = 53,
    e6 = 54,
    e7 = 55,
    e8 = 56,
    e9 = 57,
    eA = 65,
    eB = 66,
    eC = 67,
    eD = 68,
    eE = 69,
    eF = 70,
    eG = 71,
    eH = 72,
    eI = 73,
    eJ = 74,
    eK = 75,
    eL = 76,
    eM = 77,
    eN = 78,
    eO = 79,
    eP = 80,
    eQ = 81,
    eR = 82,
    eS = 83,
    eT = 84,
    eU = 85,
    eV = 86,
    eW = 87,
    eX = 88,
    eY = 89,
    eZ = 90,
    ea = 97,
    eb = 98,
    ec = 99,
    ed = 100,
    ee = 101,
    ef = 102,
    eg = 103,
    eh = 104,
    ei = 105,
    ej = 106,
    ek = 107,
    el = 108,
    em = 109,
    en = 110,
    eo = 111,
    ep = 112,
    eq = 113,
    er = 114,
    es = 115,
    et = 116,
    eu = 117,
    ev = 118,
    ew = 119,
    ex = 120,
    ey = 121,
    ez = 122,
    eUserDefined = 123
};

class CConfiguration;

class ZEngineDataBase;
class ZDllBase;
class ZDllSound;
class ZRender;

// Window-creation callback the renderer installs through
// ZRenderBaseDll::SetupWindow(void *Parent), which has this shape.
typedef ZRender *(*SETUPWINDOW)(void *Parent);

// One node of the class-info hierarchy that ZSysInterface builds while it
// enumerates the registered geometry and rout classes.
struct SClassInfoHolder {
    ZGEOMCLASSINFO *m_pClassInfo;   // 0x0
    SClassInfoHolder *m_pFirstChild; // 0x4
    SClassInfoHolder *m_pNext;      // 0x8

    void Validate(TypeID id, TypeID mask, unsigned int length);
    uint32 GetMaskWidth(TypeID n);
};

typedef char check_sclassinfoholder_size[(sizeof(void *) != 4 || (sizeof(SClassInfoHolder) == 0xc)) ? 1 : -1];

class ZRenderBaseDll;

class ZSysInterface {
public:
    ZSysInterface(int32 hInstance);
    enum ERunModes {
        RUNTIME = 0,
        EDITOR = 1,
        VIEWER = 2,
        ANIMATION_VIEWER = 3
    };

    enum ESaveGameProgress {
        START = 0,
        SAVE_GAME_1_1 = 1,
        SAVE_GAME_1_2 = 2,
        SAVE_GAME_1_3 = 3,
        GEOM_BUFFER_1 = 4,
        GEOM_BUFFER_2 = 5,
        GEOM_BUFFER_3 = 6,
        GEOM_BUFFER_4 = 7,
        SAVE_GAME_2_1 = 8,
        SAVE_GAME_2_2 = 9,
        SAVE_GAME_2_3 = 10,
        SAVE_GAME_3_1 = 11,
        SAVE_GAME_3_2 = 12,
        SAVE_GAME_3_3 = 13,
        END = 14
    };

    float Get_TimeMultiplier();
    float Set_TimeMultiplier(float fTimeMultiplier);
    void Lock_TimeMultiplier();
    void Unlock_TimeMultiplier();
    void Reset_TimeMultiplier_Lock();
    void InitActionMap();
    void FreeActionMap();
    bool GetOption(const char *pszName, char **pszArgs) const;
    void SetRunMode(ERunModes mode);
    void NormalizePath(MYSTR *pPath);
    void LoadSave(ISerializerStream &stream);
    void Initialize(int32 hInstance);
    void CalcClassInfoNrs();
    void CalcDeriveIds();
    void CreateGeomClassInfoData();
    void ResetClassInstanceCount();

    virtual void SaveGameProgress(ESaveGameProgress eProgress);
    virtual void SetProgressBarRect(const float x, const float y, const float w, const float h);
    virtual void LockRefs();
    virtual void UnlockRefs();
    virtual ~ZSysInterface();
    virtual void Init() = 0;
    virtual void PrintStatus(bool bCloseDown) = 0;
    virtual void CloseDown();
    virtual void ParseOptions();
    virtual void SetOption(const char *pszName, const char *pszArgs);
    virtual void RemoveOption(const char *pszName);
    virtual bool ReadCmdLine(const char *szCmdLine);
    virtual bool FindDefaultIniFile();
    virtual void LoadConfiguration();
    virtual CConfiguration *GetConfiguration();
    virtual void InitConfiguration() = 0;
    virtual bool IsControllerConnected(uint32 iControllerNum);
    virtual void SetGameName(const char *NewGameName) = 0;
    virtual void SetEngineData(ZEngineDataBase *pEngineData) = 0;
    virtual MYSTR ProjectPath() const;
    virtual MYSTR DefaultScene() const;
    virtual MYSTR DatabasePath() const;
    virtual MYSTR ProjectName() const;
    virtual MYSTR WorldPath() const;
    virtual MYSTR DataPath() const;
    virtual MYSTR ScenesPath() const;
    virtual MYSTR MastersPath() const;
    virtual MYSTR MaterialsPath() const;
    virtual MYSTR SoundsPath() const;
    virtual MYSTR TexturePath() const;
    virtual MYSTR LocalePath() const;
    virtual MYSTR SaveGamePath() const;
    virtual MYSTR ConvertFileName(const char *pName) = 0;
    virtual MYSTR CorrectSceneFileName(const char *pName);
    virtual void SetCmdLine(const char *Str);
    virtual bool IsPacking();
    virtual void SetIsPacking(bool bValue);
    virtual void RunMain(char *StartCmdLine) = 0;
    virtual bool RunMainOnce(bool UpdateViews) = 0;
    virtual void DumpAutoShots() = 0;
    virtual void StepFrameTime();
    virtual TIMETYPE StepTime() = 0;
    virtual void StillFrame() = 0;
    virtual void ClearTime() = 0;
    virtual void ResetTime() = 0;
    virtual void CalcCycSec() = 0;
    virtual void Sleep(V1 fMiliSeconds) = 0;
    virtual bool DisplayAssert(const char *pszMessage, const char *pszFile, int iLine);
    virtual ZSysInterface *BeforeFormat();
    virtual int Vsprintf(char *buffer, const char *format, __builtin_va_list argptr);
    virtual int SPrintF(char *buf, const char *Format, ...);
    virtual MYSTR GetSuggestedUserPath() const;
    virtual void SRand(int32 lSeed, char *pSourceFile, int32 lLineNr);
    virtual int32 Rand(char *pSourceFile, int32 lLineNr);
    virtual float FRand(char *pSourceFile, int32 lLineNr);
    virtual float FRand1(char *pSourceFile, int32 lLineNr);
    virtual ee_long TimeStampCounter(char *pSourceFile, int32 lLineNr) = 0;
    virtual void FollowRealtime(bool bFollowRealTime);

    TIMETYPE RealTime() const { return m_fRealTime; }
    float GetRealTimeDelta() const { return m_fRealTimeDelta; }
    float ActualFrameTimeDelta() const { return m_fActualTimeDelta; }
    TIMETYPE ActualTime() const { return m_fActualTime; }

    bool m_bDebugActive;                         // 0x04
    unsigned char unknown_005[0x8 - 0x5];
    TIMETYPE m_fRealTime;                        // 0x08
    float m_fRealTimeDelta;                      // 0x0c
    TIMETYPE m_fRealPreTime;                     // 0x10
    float dummyu65;                              // 0x14
    TIMETYPE m_fActualTime;                      // 0x18
    float m_fActualTimeDelta;                    // 0x1c
    TIMETYPE m_fMainCurTime;                     // 0x20
    uint32 m_lFrameCount;                        // 0x24
    TIMETYPE FrameTime;                          // 0x28
    TIMETYPE PreFrameTime;                       // 0x2c
    float DeltaFrameTime;                        // 0x30
    TIMETYPE FrameTimeOffset;                    // 0x34
    TIMETYPE m_fFrameTimeLastKey;                // 0x38
    float m_fFramesPerSecond;                    // 0x3c
    float CycSec;                                // 0x40
    float CPUCycSec;                             // 0x44
    float m_fAutoExitTime;                       // 0x48
    bool m_bDebugAnimPack;                       // 0x4c
    bool m_bQuit;                                // 0x4d
    bool m_bInitStatus;                          // 0x4e
    bool m_bAlwaysPack;                          // 0x4f
    bool m_bSimpleRepack;                        // 0x50
    bool m_bAlwaysPackPathFinder;                // 0x51
    bool m_bFullScreen;                          // 0x52
    bool m_bDisplayMemory;                       // 0x53
    bool m_bDisplayTimeBar;                      // 0x54
    bool m_bDisplayStatCounter;                  // 0x55
    bool m_bStitchStrips;                        // 0x56
    bool m_bWantBlood;                           // 0x57
    bool m_bPathfinderInfo;                      // 0x58
    bool m_bRunTimeCompileEnabled;               // 0x59
    bool m_bDisableOptions;                      // 0x5a
    bool m_bUseGameController;                   // 0x5b
    bool m_bUseDirectInputMouse;                 // 0x5c
    bool m_bUseDirectInputKeyboard;              // 0x5d
    bool m_b3DStereo;                            // 0x5e
    bool m_bPostFiltersAvailable;                // 0x5f
    float m_fDirection;                          // 0x60
    int32 m_lResolution[2];                      // 0x64
    int32 m_lResolutionWanted[2];                // 0x6c
    int32 m_lBitsPerPixel;                       // 0x74
    int32 m_lBitsPerPixelWanted;                 // 0x78
    int32 m_lStartUpperLeftPos[2];               // 0x7c
    int32 m_lShadowDetail;                       // 0x84
    int32 m_lTextureResolution;                  // 0x88
    ZEngineDataBase *m_pEngineData;              // 0x8c
    MYSTR m_sSystemPath;                         // 0x90
    MYSTR m_sProjectPath;                        // 0x110
    MYSTR m_sScenesPath;                         // 0x190
    MYSTR m_sTexturePath;                        // 0x210
    MYSTR m_sDefaultScene;                       // 0x290
    MYSTR m_sProjectFile;                        // 0x310
    MYSTR m_sActiveScriptDll;                    // 0x390
    MYSTR m_sActiveScriptIfDll;                  // 0x410
    MYSTR m_sConfigFile;                         // 0x490
    MYSTR m_sRecordFile;                         // 0x510
    MYSTR m_sPlayFile;                           // 0x590
    MYSTR m_sStartRecordFile;                    // 0x610
    MYSTR m_sStartPlayFile;                      // 0x690
    MYSTR m_sLocaleFile;                         // 0x710
    MYSTR m_sStreamFile;                         // 0x790
    MYSTR m_sGameTitle;                          // 0x810
    MYSTR m_sLevelListFile;                      // 0x890
    uint32 m_iHeroControlMode;                   // 0x910
    float m_v4ProgressBarRect[4];                // 0x914
    bool m_bEthernetCableConnected;              // 0x924
    bool m_bEthernetCableMessageVisible;         // 0x925
    bool m_bMoviePlaying;                        // 0x926
    bool m_bRefsLocked;                          // 0x927, cleared by UnlockRefs
    bool m_bDisableLight;                        // 0x928
    bool _pad02[1];                              // 0x929
    unsigned char unknown_92a[0x92c - 0x92a];
    uint32 m_ulSystemMemory;                     // 0x92c
    uint32 m_ulVideoMemory;                      // 0x930
    int32 PlotInfoEnable;                        // 0x934
    int32 m_hInstance;                           // 0x938
    int32 m_hDllInstance;                        // 0x93c
    void *MasterHwnd;                            // 0x940
    void *MainhWnd;                              // 0x944
    SETUPWINDOW m_pSetupWindow;                  // 0x948
    REF m_refZCamera;                            // 0x94c
    ZRender *WindowFirst;                        // 0x950
    uint32 Alignlort;                            // 0x954
    MYSTR m_sDefaultMasterBank;                  // 0x958
    MYSTR m_sCmdLine;                            // 0x9d8
    MYSTR m_sIniFile;                            // 0xa58
    bool m_bReloadRender;                        // 0xad8
    bool m_bTextures;                            // 0xad9
    bool m_bViewsLocked;                         // 0xada
    bool m_bInitialized;                         // 0xadb
    bool m_bDisableConfig;                       // 0xadc
    bool _pad01[2];                              // 0xadd
    unsigned char unknown_adf[0xae0 - 0xadf];
    ZDllSound *m_pSoundDll;                      // 0xae0
    void *pUnused[2];                            // 0xae4
    bool m_bScriptEnableSanityCheck;             // 0xaec
    bool m_bScriptDebug;                         // 0xaed
    bool m_bScriptDebugPrint;                    // 0xaee
    bool m_bRestoreOver;                         // 0xaef
    int32 m_lIsActive;                           // 0xaf0
    bool m_bDoDeactivate;                        // 0xaf4
    unsigned char unknown_af5[0xaf8 - 0xaf5];
    float m_fTimeMultiplier_override;            // 0xaf8
    float m_fTimeMultiplier;                     // 0xafc
    unsigned char m_iTimeMultiplier_Locked;      // 0xb00, lock nesting count
    unsigned char unknown_b01[0xb04 - 0xb01];
    int32 m_lRandSeed;                           // 0xb04
    CConfiguration *m_pConfiguration;            // 0xb08
    bool m_bSRandDone;                           // 0xb0c
    bool m_bSaveRecordRuntime;                   // 0xb0d
    bool m_bUsingRawProjectPath;                 // 0xb0e
    bool m_bFollowRealTime;                      // 0xb0f
    int32 m_eGameMode;                           // 0xb10
    ERunModes m_RunMode;                         // 0xb14
    bool m_bUseAudioInViewer;                    // 0xb18
    unsigned char unknown_b19[0xb1c - 0xb19];
};

// C++98 compile-time checks against the historical compiler. The pinned
// toolchain has no <stddef.h>, so member offsets use the unevaluated
// null-object idiom instead of offsetof.
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sysinterface_wantblood_offset[((unsigned int)&((ZSysInterface *)0)->m_bWantBlood == 0x57) ? 1 : -1];
#endif
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sysinterface_size[(sizeof(ZSysInterface) == 0xb1c) ? 1 : -1];
typedef char check_sysinterface_align[(__alignof__(ZSysInterface) == 4) ? 1 : -1];
typedef char check_sysinterface_framecount_offset[((unsigned int)&((ZSysInterface *)0)->m_lFrameCount == 0x24) ? 1 : -1];
typedef char check_sysinterface_deltaframetime_offset[((unsigned int)&((ZSysInterface *)0)->DeltaFrameTime == 0x30) ? 1 : -1];
typedef char check_sysinterface_followrealtime_offset[((unsigned int)&((ZSysInterface *)0)->m_bFollowRealTime == 0xb0f) ? 1 : -1];
typedef char check_sysinterface_timemultiplier_offset[((unsigned int)&((ZSysInterface *)0)->m_fTimeMultiplier == 0xafc) ? 1 : -1];
typedef char check_sysinterface_configuration_offset[((unsigned int)&((ZSysInterface *)0)->m_pConfiguration == 0xb08) ? 1 : -1];
typedef char check_sysinterface_runmode_offset[((unsigned int)&((ZSysInterface *)0)->m_RunMode == 0xb14) ? 1 : -1];
typedef char check_sysinterface_refslocked_offset[((unsigned int)&((ZSysInterface *)0)->m_bRefsLocked == 0x927) ? 1 : -1];
typedef char check_sysinterface_timemultiplierlocked_offset[((unsigned int)&((ZSysInterface *)0)->m_iTimeMultiplier_Locked == 0xb00) ? 1 : -1];
typedef char check_sysinterface_cmdline_offset[((unsigned int)&((ZSysInterface *)0)->m_sCmdLine == 0x9d8) ? 1 : -1];
typedef char check_mystr_size[(sizeof(MYSTR) == 0x80) ? 1 : -1];
typedef char check_mystr_align[(__alignof__(MYSTR) == 4) ? 1 : -1];
typedef char check_sysinterface_projectpath_offset[((unsigned int)&((ZSysInterface *)0)->m_sProjectPath == 0x110) ? 1 : -1];
#endif

extern ZSysInterface *g_pSysInterface;
extern ZRenderBaseDll *g_pRenderDll;

#endif

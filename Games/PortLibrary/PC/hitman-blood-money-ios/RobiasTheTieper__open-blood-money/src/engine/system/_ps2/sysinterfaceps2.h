#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_SYSINTERFACEPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_SYSINTERFACEPS2_H

#include "openblood/engine_types.h"
#include "engine/system/sysinterface.h"
bool IsTimeOutAllowed(const char *pzScene);

class ZSysInterfacePS2 : public ZSysInterface {
public:
    ZSysInterfacePS2(int32 hInstance);
    virtual ~ZSysInterfacePS2();
    virtual void Init();
    virtual void PrintStatus(bool bCloseDown);
    virtual void ParseOptions();
    virtual void InitConfiguration();
    virtual void SetGameName(const char *NewGameName);
    virtual void SetEngineData(ZEngineDataBase *pEngineData);
    virtual MYSTR ConvertFileName(const char *pName);
    virtual void RunMain(char *StartCmdLine);
    virtual bool RunMainOnce(bool UpdateViews);
    virtual void DumpAutoShots();
    virtual void StepFrameTime();
    virtual TIMETYPE StepTime();
    virtual void StillFrame();
    virtual void ClearTime();
    virtual void ResetTime();
    virtual void CalcCycSec();
    virtual void Sleep(V1 fMiliSeconds);
    virtual ZSysInterface *BeforeFormat();
    virtual int Vsprintf(char *buffer, const char *format, __builtin_va_list argptr);
    virtual int SPrintF(char *buf, const char *Format, ...);
    virtual ee_long TimeStampCounter(char *pSourceFile, int32 lLineNr);
    virtual bool IsControllerConnected(uint8 iControllerNum);
    virtual void CloseAllWindows();
    bool MainWindowInit();

protected:
    void Restart();
    void RestartAll();
    bool StartUpMain();
    void NormalMainLoop(bool UpdateViews);
    const char *GetStartSceneFileName();

public:
    uint32 paddata;                              // 0xb1c
    float m_fInterpolatedTimeDiff;               // 0xb20
    int32 m_iVideoMode;                          // 0xb24
    int64 TimeOffset;                            // 0xb28
    int64 m_lActualTime;                         // 0xb30
    bool m_bAfterNuke;                           // 0xb38
    bool m_bStillFrame;                          // 0xb39
    volatile bool LockDoMessages;                // 0xb3a
    MYSTR m_sGameName;                           // 0xb3c
    MYSTR m_sAutoDumpName;                       // 0xbbc
    MYSTR m_sLogoMovie;                          // 0xc3c
    bool m_bRestartEngineFlag;                   // 0xcbc
    bool m_bSoftDisableStatus;                   // 0xcbd
    bool m_bFormatLock;                          // 0xcbe
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sysinterfaceps2_size[(sizeof(ZSysInterfacePS2) == 0xcc0) ? 1 : -1];
typedef char check_sysinterfaceps2_videomode_offset[((unsigned int)&((ZSysInterfacePS2 *)0)->m_iVideoMode == 0xb24) ? 1 : -1];
typedef char check_sysinterfaceps2_stillframe_offset[((unsigned int)&((ZSysInterfacePS2 *)0)->m_bStillFrame == 0xb39) ? 1 : -1];
typedef char check_sysinterfaceps2_formatlock_offset[((unsigned int)&((ZSysInterfacePS2 *)0)->m_bFormatLock == 0xcbe) ? 1 : -1];
#endif

#endif

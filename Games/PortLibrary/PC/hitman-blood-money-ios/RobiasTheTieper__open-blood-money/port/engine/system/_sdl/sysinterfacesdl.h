#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSINTERFACESDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSINTERFACESDL_H

#include "engine/system/sysinterface.h"

class ZSysInterfaceSDL : public ZSysInterface {
public:
    ZSysInterfaceSDL(int32 hInstance);
    virtual ~ZSysInterfaceSDL();
    virtual void Init();
    virtual void PrintStatus(bool bCloseDown);
    virtual void ParseOptions();
    virtual void InitConfiguration();
    virtual bool IsControllerConnected(uint32 iControllerNum);
    virtual void SetGameName(const char *NewGameName);
    virtual void SetEngineData(ZEngineDataBase *pEngineData);
    virtual MYSTR ConvertFileName(const char *pName);
    virtual void RunMain(char *StartCmdLine);
    virtual bool RunMainOnce(bool UpdateViews);
    virtual void DumpAutoShots();
    virtual TIMETYPE StepTime();
    virtual void StillFrame();
    virtual void ClearTime();
    virtual void ResetTime();
    virtual void CalcCycSec();
    virtual void Sleep(V1 fMiliSeconds);
    virtual ee_long TimeStampCounter(char *pSourceFile, int32 lLineNr);

    bool StartUpMain();
    void NormalMainLoop(bool UpdateViews);
    void PumpEvents();

    int64 m_lTimeOffset;
    int64 m_lActualTime;
    bool m_bAfterNuke;
    bool m_bStillFrame;
    bool m_bRestartEngineFlag;
    MYSTR m_sGameName;
};

// Game frames per second the frame limiter paces to: 30 as the PS2 runs the
// game, or up to 240 (or the display's refresh rate) when the launcher asks
// for it (docs/guide/frame-rate.md). The engine's clock is real time at every
// rate, so only the pacing changes.
uint32 FrameRateSDL();
// Takes Settings().lFrameRate again after it changed mid-game (the launcher's
// settings over the game), unless the command line set the rate.
void FrameRateApplySettings();
// OPENBLOOD_DETERMINISTIC: the game runs on a virtual clock, as fast as it can
// (no frame pacing, no vsync), and two runs with the same input trace alike.
bool DeterministicSDL();
// SDL_GetTicksNS, or the virtual clock's frame time when deterministic.
uint64 ClockTicksNS();

void SetHostOptions(int lCount, char **ppOptions);
bool IsGameplayTimeOutAllowed(const char *pzScene);
void DemoGameplayCallback();

#endif

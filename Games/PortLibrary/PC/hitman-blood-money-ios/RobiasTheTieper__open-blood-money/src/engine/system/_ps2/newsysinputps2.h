#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_NEWSYSINPUTPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_NEWSYSINPUTPS2_H

// Recovered header for Z:\code\engine\system\_ps2\newsysinputps2.cpp
// Layouts come from the HITMAN3.ELF debug type export and agree with the
// virtual slot order of the reference vtables at 0x569e88 and 0x569f10.

#include "openblood/engine_types.h"
#include "engine/system/sysinput.h"

enum PS2_SysInput_Status {
    PS2_SYSINPUT_UNINIT = 0,
    PS2_SYSINPUT_INIT = 1,
    PS2_SYSINPUT_FAILED = 2,
    PS2_SYSINPUT_READY = 3,
    PS2_SYSINPUT_PADSREADY = 4,
    PS2_SYSINPUT_DETECTING = 5
};

enum PS2_Pad_Status {
    PS2_PAD_DISCON = 0,
    PS2_PAD_FINDPAD = 1,
    PS2_PAD_FINDCTP1 = 2,
    PS2_PAD_EXECCMD = 5,
    PS2_PAD_STABLE = 6,
    PS2_PAD_ERROR = 7,
    PS2_PAD_ANALOG_OK = 100,
    PS2_PAD_ANALOG_WAIT = 101,
    PS2_PAD_PRESSURE_OK = 102,
    PS2_PAD_PRESSURE_WAIT = 103,
    PS2_PAD_HAPTICS_OK = 104,
    PS2_PAD_HAPTICS_WAIT = 105
};

class ZGameControlDevicePS2 : public ZGameControlDevice {
    // The interface reads the pad state and clears the inactivity timer of its
    // own devices.
    friend class ZSysInputPS2;

public:
    ZGameControlDevicePS2(uint8 iPortNumber, uint8 iSlotNumber);
    virtual ~ZGameControlDevicePS2();
    virtual int Initialize();
    virtual void Update();
    virtual bool Connected();
    virtual void RumbleSetPitch(int iActuator, float fValue);

protected:
    PS2_Pad_Status m_ePadState;         // 0x74
    int32 m_iInactiveTime;              // 0x78
    int32 m_iPortNumber;                // 0x7c
    int32 m_iSlotNumber;                // 0x80

private:
    void UpdateRumble();

    union {
        unsigned char m_cPadData[32];        // 0x84
        struct {
            unsigned char m_ucPadHeader[4];  // 0x84
            uint32 m_lPadAnalog;             // 0x88
            unsigned char m_ucPadPressure[24]; // 0x8c
        } m_PadPacket;
    };
    unsigned char m_iActuatorDirect[6]; // 0xa4
    unsigned char m_iActuatorAlign[6];  // 0xaa
    bool m_bRumblePending;              // 0xb0
    unsigned char unknown_b1[0x3];
    uint32 m_lFaultCount;               // 0xb4
    int32 m_iCurrentTime;               // 0xb8

public:
    void ClearInactiveTime() { m_iInactiveTime = 0; }
};

typedef char check_newsysinputps2_device_size[(sizeof(void *) != 4 || (sizeof(ZGameControlDevicePS2) == 0xbc)) ? 1 : -1];
typedef char check_newsysinputps2_device_align[(sizeof(void *) != 4 || (__alignof__(ZGameControlDevicePS2) == 4)) ? 1 : -1];

class ZSysInputPS2 : public ZSysInput {
    // The pad state machine reports its progress on the input interface state.
    friend class ZGameControlDevicePS2;

public:
    ZSysInputPS2();
    virtual ~ZSysInputPS2();
    virtual int Update();
    virtual void SetActiveController(int iActiveController);
    virtual uint8 SetTimeoutCallback(void (*pCallback)(), int TimeoutValue);
    virtual void UnSetTimeoutCallback();
    virtual bool IsControllerConnected(uint8 iControllerNum);
    virtual void IsDialogAllowed(bool AllowDialog);
    virtual bool IsDialogAllowed();
    bool IsDisconnected();
    void ClearInactiveTime();

protected:
    PS2_SysInput_Status m_eSystemState;                   // 0x98

private:
    friend struct ZSysInputPS2LayoutCheck;
    int DetectDevices();
    ZGameControlDevicePS2 *m_pConnectedControllers[1][1]; // 0x9c
    int32 m_iInactiveTimeLimit;                           // 0xa0
    void (*m_pTimeoutCallback)();                         // 0xa4, parameter list unknown
    bool m_bNoControlDialog;                              // 0xa8
    bool m_bAllowDialog;                                  // 0xa9
    unsigned char m_Pad[0xac - 0xaa];                     // 0xaa
    int32 m_iErrorLastFrame;                              // 0xac
};

typedef char check_newsysinputps2_size[(sizeof(void *) != 4 || (sizeof(ZSysInputPS2) == 0xb0)) ? 1 : -1];
typedef char check_newsysinputps2_align[(sizeof(void *) != 4 || (__alignof__(ZSysInputPS2) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZSysInputPS2LayoutCheck {
    typedef char check_newsysinputps2_systemstate_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_eSystemState) == 0x98) ? 1 : -1];
    typedef char check_newsysinputps2_connectedcontrollers_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_pConnectedControllers) == 0x9c) ? 1 : -1];
    typedef char check_newsysinputps2_inactivetimelimit_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_iInactiveTimeLimit) == 0xa0) ? 1 : -1];
    typedef char check_newsysinputps2_timeoutcallback_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_pTimeoutCallback) == 0xa4) ? 1 : -1];
    typedef char check_newsysinputps2_nocontroldialog_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_bNoControlDialog) == 0xa8) ? 1 : -1];
    typedef char check_newsysinputps2_allowdialog_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_bAllowDialog) == 0xa9) ? 1 : -1];
    typedef char check_newsysinputps2_errorlastframe_offset[((unsigned int)&(((ZSysInputPS2 *)0)->m_iErrorLastFrame) == 0xac) ? 1 : -1];
};
#endif

namespace SysInput {

int StartUp();
int Initialize();
int ShutDown();

}

#endif

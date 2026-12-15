#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINPUT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINPUT_H

#include "openblood/engine_types.h"
#include "engine/system/sysinputhaptics.h"

typedef int Handler(int, int, void *);

struct ZHM3WeaponsControl;
class ZHitman3;
class ZHM3GameData;

namespace SysInput {

enum EDeviceType {
    eMOUSE_TYPE = 0,
    eKEYBOARD_TYPE = 1,
    eGAMECONTROL_TYPE = 2
};

class ZDevice {
public:
    virtual ~ZDevice() {}
    virtual EDeviceType Type() const = 0;
    virtual int DigitalCount() const = 0;
    virtual int DigitalState(int nr) const = 0;
    virtual char *DigitalName(int nr) const = 0;
    virtual int DigitalId(char *name) const = 0;
    virtual TIMETYPE DigitalHist(int nr, int nth) const = 0;
    virtual int AnalogCount() const = 0;
    virtual float AnalogState(int nr) const = 0;
    virtual char *AnalogName(int nr) const = 0;
    virtual int AnalogId(char *name) const = 0;
    virtual float AnalogMotion(int nr) const = 0;
    virtual void ResetTables(bool bClearKeys) = 0;
    virtual void ClearKey(int nr) = 0;
    virtual void RumbleSetPitch(int axis, float p) = 0;
    virtual bool StartHaptic(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways) = 0;
    virtual void StopHaptics() = 0;
    virtual void SetRumbleBGPitch(float fLeft, float fRight) = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual char *GetName() = 0;
    virtual void PrintInfo() = 0;
    virtual char *DigitalSystemName(int id);
    virtual bool Connected() = 0;
};

class ZInterface {
    friend class ZGameData;
    friend class ZDefaultOptions;
public:
    virtual ~ZInterface() {}
    virtual int Update() = 0;
    virtual void Suspend(bool bSuspend) = 0;
    virtual void ResetTables(bool bClearKeys) = 0;
    virtual ZDevice *GetDevice(int id) = 0;
    virtual char *GetDeviceName(int id) = 0;
    virtual int GetDeviceIdByName(char *name) = 0;
    virtual int GetNthDevice(EDeviceType type, int n) = 0;
    virtual int DeviceCount(EDeviceType type) = 0;
    virtual int DeviceType(int id) = 0;
    virtual int GetPrimaryDevice(EDeviceType type) = 0;
    virtual ZDevice *GetPrimaryDevicePtr(EDeviceType type) = 0;
    virtual ZDevice *GetNthDevicePtr(EDeviceType type, int n) = 0;
    virtual int MapDigital(char *deviceName, char *controlName, int &device, int &controlid) = 0;
    virtual int MapAnalog(char *deviceName, char *controlName, int &device, int &controlid) = 0;
    virtual float Analog(int device, int controlid) = 0;
    virtual float AnalogMotion(int device, int controlid) = 0;
    virtual int Digital(int device, int controlid) = 0;
    virtual void DeactivateDevices() = 0;
    virtual void ActivateDevices() = 0;
    virtual bool InstallHandler(int device, Handler *pHandler, void *pUserData) = 0;
    virtual bool UninstallHandler(int device, Handler *pHandler) = 0;
    virtual void SetActiveController(int iController) = 0;
    virtual uint8 SetTimeoutCallback(void (*pCallback)(), int iTimeout) = 0;
    virtual void UnSetTimeoutCallback() = 0;
    virtual bool IsControllerConnected(unsigned char iController) = 0;
    virtual bool OpenControllerMissingWindow();
    virtual void IsDialogAllowed(bool AllowDialog);
    virtual bool IsDialogAllowed();
    virtual bool CheckForKeyPress(int &device, int &controlid);
    int m_iMode;                                 // 0x04
    int m_iActiveController;                     // 0x08
    bool m_bAllowRumble;                         // 0x0c
    bool m_Win32Mouse;                           // 0x0d
};

extern ZInterface *instance;

}

class ZInputDevice : public SysInput::ZDevice {
public:
    struct CtrlInfo {
        char *name;
        int nr;
    };

    ZInputDevice(SysInput::EDeviceType type, int digcount, int anacount);
    virtual ~ZInputDevice();
    SysInput::EDeviceType Type() const;
    int DigitalCount() const;
    int DigitalState(int nr) const;
    char *DigitalName(int nr) const;
    int DigitalId(char *name) const;
    TIMETYPE DigitalHist(int nr, int nth) const;
    int AnalogCount() const;
    float AnalogState(int nr) const;
    char *AnalogName(int nr) const;
    int AnalogId(char *name) const;
    float AnalogMotion(int nr) const;
    void ResetTables(bool bClearKeys);
    void ClearKey(int id);
    void RumbleSetPitch(int axis, float p);
    bool StartHaptic(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways);
    void StopHaptics();
    void SetRumbleBGPitch(float fLeft, float fRight);
    void Activate();
    void Deactivate();
    char *GetName();
    void PrintInfo();
    virtual int Initialize();
    virtual int Terminate();
    virtual void Update();
    virtual int Acquire(int retries);
    virtual int Acquire();
    virtual int Unacquire();
    bool UninstallHandler(Handler *pHandler);
    bool InstallHandler(Handler *pHandler, void *pUserData);
protected:
    void clear();
    void setControlCount(int digcount, int anacount);
    void AnalogSample(int nr, float state, TIMETYPE time);
    void buttonSample(int nr, bool state, TIMETYPE time);
    char *lookupName(CtrlInfo *list, int nr) const;
    int lookupNr(CtrlInfo *list, char *name) const;
private:
    SysInput::EDeviceType m_type;                // 0x04
protected:
    char m_name[32];                             // 0x08
    struct TIMETYPE (*m_dighist)[4];             // 0x28
    bool *m_pbDigital;                           // 0x2c
    int m_digcount;                              // 0x30
    CtrlInfo *m_diginf;                          // 0x34
    int m_diginfcount;                           // 0x38
    float *m_anamotion;                          // 0x3c
    float *m_analog;                             // 0x40
    int m_anacount;                              // 0x44
    CtrlInfo *m_anainf;                          // 0x48
    int m_anainfcount;                           // 0x4c
    TIMETYPE m_updatetime;                       // 0x50
    bool m_active;                               // 0x54
    bool m_connected;                            // 0x55
    unsigned char unknown_056[0x2];
    Handler *m_pHandler[2];                      // 0x58
    void *m_pHandlerData[2];                     // 0x60
public:
    uint8 m_iDeviceID;                           // 0x68
private:
    unsigned char unknown_069[0x3];
};

typedef char check_zinputdevice_size[(sizeof(void *) != 4 || (sizeof(ZInputDevice) == 0x6c)) ? 1 : -1];
typedef char check_zinputdevice_align[(sizeof(void *) != 4 || (__alignof__(ZInputDevice) == 4)) ? 1 : -1];

// Devices are polled through the ZInterface vtable and the registered table
// holds up to 32 of them.
class ZSysInput : public SysInput::ZInterface {
public:
    ZSysInput();
    virtual ~ZSysInput();
    int Update();
    void Suspend(bool bSuspend);
    void ResetTables(bool bClearKeys);
    SysInput::ZDevice *GetDevice(int id);
    char *GetDeviceName(int id);
    int GetDeviceIdByName(char *name);
    int GetNthDevice(SysInput::EDeviceType type, int nth);
    int DeviceCount(SysInput::EDeviceType type);
    int DeviceType(int id);
    int GetPrimaryDevice(SysInput::EDeviceType type);
    SysInput::ZDevice *GetPrimaryDevicePtr(SysInput::EDeviceType type);
    SysInput::ZDevice *GetNthDevicePtr(SysInput::EDeviceType type, int nth);
    int MapDigital(char *devname, char *ctrlname, int &devid, int &ctrlid);
    int MapAnalog(char *devname, char *ctrlname, int &devid, int &ctrlid);
    float Analog(int devid, int ctrlid);
    float AnalogMotion(int devid, int ctrlid);
    int Digital(int devid, int ctrlid);
    void DeactivateDevices();
    void ActivateDevices();
    bool InstallHandler(int device, Handler *handler, void *userdata);
    bool UninstallHandler(int device, Handler *handler);
    bool OpenControllerMissingWindow();
    bool CheckForKeyPress(int &device, int &controlid);
    int AddDevice(ZInputDevice *dev);

protected:
    ZInputDevice *m_devices[32];                 // 0x10
    int m_devicecount;                           // 0x90
    bool m_bSuspend;                             // 0x94
    unsigned char unknown_095[0x3];
};

typedef char check_zsysinput_size[(sizeof(void *) != 4 || (sizeof(ZSysInput) == 0x98)) ? 1 : -1];

class ZGameControlDevice : public ZInputDevice {
public:
    ZGameControlDevice(int digcount, int anacount);
    virtual ~ZGameControlDevice();
    bool StartHaptic(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways);
    void StopHaptics();
    void SetRumbleBGPitch(float fLeft, float fRight);
    void UpdateHaptics();
    void ApplyDeadZone(float *pfX, float *pfY);
    void SetDeadZone(float fDeadZoneValue) { m_fDeadZone = fDeadZoneValue; }

private:
    float m_fDeadZone;                           // 0x6c
    ZHapticsBase *m_pHaptics;                    // 0x70
};

typedef char check_zgamecontroldevice_size[(sizeof(void *) != 4 || (sizeof(ZGameControlDevice) == 0x74)) ? 1 : -1];
typedef char check_zgamecontroldevice_align[(sizeof(void *) != 4 || (__alignof__(ZGameControlDevice) == 4)) ? 1 : -1];

#if !defined(OPENBLOOD_TARGET_PS2)
bool IsInputDisconnected();
#endif

#endif

#include "engine/system/_ps2/newsysinputps2.h"
#include "libpad.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"

static const ZInputDevice::CtrlInfo dig_gamecontrolnames[17] = {
    { "left2", 0 },
    { "right2", 1 },
    { "left1", 2 },
    { "right1", 3 },
    { "triangle", 4 },
    { "circle", 5 },
    { "cross", 6 },
    { "square", 7 },
    { "select", 8 },
    { "leftstick", 9 },
    { "rightstick", 10 },
    { "start", 11 },
    { "up", 12 },
    { "right", 13 },
    { "down", 14 },
    { "left", 15 },
    { 0, 0 }
};
static const ZInputDevice::CtrlInfo ana_gamecontrolnames[5] = {
    { "leftx", 0 },
    { "lefty", 1 },
    { "rightx", 2 },
    { "righty", 3 },
    { 0, 0 }
};

extern "C" int scePadRead(int iPort, int iSlot, unsigned char *pData);

// One 128-bit aligned packet buffer per controller for the pad DMA transfer.
struct SPadDmaPacket {
    unsigned char m_Data[16];
};

SPadDmaPacket g_pad_dma_buf[1][16];
SPadDmaPacket *g_pad_dma_bufs[1][1] = { { 0 } };

// 0x002bc0a4: SysInput::StartUp (8 bytes)
int SysInput::StartUp() {
    return 1;
}

// 0x002bc0ac: SysInput::Initialize (60 bytes)
int SysInput::Initialize() {
    ZSysInputPS2 *pSysInput = new ZSysInputPS2;
    SysInput::instance = pSysInput;
    return pSysInput != 0;
}

// 0x002bc0e8: SysInput::ShutDown (68 bytes)
int SysInput::ShutDown() {
    delete SysInput::instance;
    SysInput::instance = 0;
    return 1;
}

// 0x002bc12c: ZSysInputPS2::ZSysInputPS2 (320 bytes)
ZSysInputPS2::ZSysInputPS2()
    : ZSysInput() {
    m_eSystemState = PS2_SYSINPUT_UNINIT;

    m_iInactiveTimeLimit = 0;
    m_pTimeoutCallback = 0;
    m_bNoControlDialog = false;
    m_bAllowDialog = true;
    m_iErrorLastFrame = 0;

    if (scePadInit(0) != 1) {
        return;
    }

    for (int p = 0; p < 1; p++) {
        for (int s = 0; s < 1; s++) {
            m_pConnectedControllers[p][s] = new ZGameControlDevicePS2(p, s);

            if (AddDevice(m_pConnectedControllers[p][s]) == 1) {
                if (g_pSysInterface->m_bUseGameController) {
                    SetActiveController(m_pConnectedControllers[p][s]->m_iDeviceID);
                }
            }

            m_pConnectedControllers[p][s]->m_ePadState = PS2_PAD_DISCON;
            g_pad_dma_bufs[p][s] = g_pad_dma_buf[p + s];
            scePadPortOpen(p, s, g_pad_dma_bufs[p][s]);
        }
    }

    DetectDevices();
    return;
}

// 0x002bc26c: ZSysInputPS2::ClearInactiveTime (20 bytes)
void ZSysInputPS2::ClearInactiveTime() {
    if (m_pConnectedControllers[0][0]) {
        m_pConnectedControllers[0][0]->ClearInactiveTime();
    }
}

// 0x002bc280: ZSysInputPS2::~ZSysInputPS2 (72 bytes)
ZSysInputPS2::~ZSysInputPS2() {
    scePadPortClose(0, 0);
    scePadEnd();
}

// 0x002bc2c8: ZSysInputPS2::~ZSysInputPS2 (76 bytes)
// Generated with the deleting destructor above.

// 0x002bc314: ZSysInputPS2::IsDialogAllowed (12 bytes)
void ZSysInputPS2::IsDialogAllowed(bool AllowDialog) {
    m_bAllowDialog = AllowDialog;
}

// 0x002bc320: ZSysInputPS2::IsDialogAllowed (8 bytes)
bool ZSysInputPS2::IsDialogAllowed() {
    return m_bAllowDialog;
}

// 0x002bc328: ZSysInputPS2::DetectDevices (116 bytes)
int ZSysInputPS2::DetectDevices() {
    m_eSystemState = PS2_SYSINPUT_DETECTING;

    for (int p = 0; p < 1; p++) {
        if (m_pConnectedControllers[p][0]->m_ePadState == PS2_PAD_DISCON
            || m_pConnectedControllers[p][0]->m_ePadState == PS2_PAD_ERROR) {
            int padGetStateRes = scePadGetState(p, 0);
            if (padGetStateRes == PS2_PAD_STABLE) {
                m_eSystemState = PS2_SYSINPUT_READY;
                m_bSuspend = false;
                m_pConnectedControllers[p][0]->m_ePadState = (PS2_Pad_Status)padGetStateRes;
            }
        }
    }
    return 1;
}

// 0x002bc39c: ZSysInputPS2::IsDisconnected (352 bytes)
bool ZSysInputPS2::IsDisconnected() {
    if (stristr(g_pEngineData->GetSceneName(), "attractm")) {
        m_iErrorLastFrame = 0;
        return false;
    }

    if (stristr(g_pEngineData->GetSceneName(), "m00_intr")) {
        m_iErrorLastFrame = 0;
        return false;
    }

    if (stristr(g_pEngineData->GetSceneName(), "m00_albi")) {
        m_iErrorLastFrame = 0;
        return false;
    }

    if (stristr(g_pEngineData->GetSceneName(), "m13_intr")) {
        m_iErrorLastFrame = 0;
        return false;
    }

    if (m_eSystemState != PS2_SYSINPUT_READY && m_eSystemState != PS2_SYSINPUT_PADSREADY) {
        return true;
    }

    if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()
        && stristr(g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "ControllerLossMenu")) {
        m_iErrorLastFrame = 1;
        return true;
    }

    if (m_iErrorLastFrame >= 1 && m_iErrorLastFrame <= 5) {
        m_iErrorLastFrame++;
        return true;
    }

    m_iErrorLastFrame = 0;
    return false;
}

// 0x002bc4fc: ZSysInputPS2::Update (320 bytes)
int ZSysInputPS2::Update() {
    if (m_pTimeoutCallback && m_iInactiveTimeLimit > 0) {
        bool bTimedOut = false;
        bool bActiveController = false;

        if (m_pConnectedControllers[0][0]) {
            if (m_iInactiveTimeLimit < m_pConnectedControllers[0][0]->m_iInactiveTime) {
                bTimedOut = true;
            } else {
                bActiveController = true;
            }
        }
        if (bTimedOut == true && bActiveController == false) {
            m_pTimeoutCallback();
        }
    }

    if (m_eSystemState == PS2_SYSINPUT_UNINIT) {
        if (scePadInit(0) != 1) {
            m_bSuspend = true;
            return 0;
        }
    }

    if (m_eSystemState != PS2_SYSINPUT_READY && m_eSystemState != PS2_SYSINPUT_PADSREADY) {
        DetectDevices();
    }

    if (m_eSystemState != PS2_SYSINPUT_READY && m_eSystemState != PS2_SYSINPUT_PADSREADY) {
        m_bSuspend = true;
        if (m_bNoControlDialog == false && m_bAllowDialog == true) {
            if (g_pEngineData->m_lDontDrawFrame <= 0) {
                OpenControllerMissingWindow();
                m_bNoControlDialog = true;
                if (m_pConnectedControllers[0][0]) {
                    m_pConnectedControllers[0][0]->ClearInactiveTime();
                }
            }
        }
        return 0;
    }

    if (m_bNoControlDialog == true) {
        m_bNoControlDialog = false;
    }
    return ZSysInput::Update();
}

// 0x002bc63c: ZSysInputPS2::SetActiveController (8 bytes)
void ZSysInputPS2::SetActiveController(int iActiveController) {}

// 0x002bc644: ZSysInputPS2::SetTimeoutCallback (40 bytes)
uint8 ZSysInputPS2::SetTimeoutCallback(void (*pCallback)(), int TimeoutValue) {
    if (pCallback && TimeoutValue > 0) {
        m_pTimeoutCallback = pCallback;
        m_iInactiveTimeLimit = TimeoutValue;
        return true;
    }
    return false;
}

// 0x002bc66c: ZSysInputPS2::UnSetTimeoutCallback (12 bytes)
void ZSysInputPS2::UnSetTimeoutCallback() {
    m_pTimeoutCallback = 0;
    m_iInactiveTimeLimit = 0;
}

// 0x002bc678: ZSysInputPS2::IsControllerConnected (68 bytes)
bool ZSysInputPS2::IsControllerConnected(uint8 iControllerNum) {
    if (m_devices[iControllerNum]) {
        return m_devices[iControllerNum]->Connected();
    }
    return false;
}

// 0x002bc6bc: ZGameControlDevicePS2::ZGameControlDevicePS2 (236 bytes)
ZGameControlDevicePS2::ZGameControlDevicePS2(uint8 iPortNumber, uint8 iSlotNumber)
    : ZGameControlDevice(16, 4) {
    m_diginf = const_cast<ZInputDevice::CtrlInfo *>(dig_gamecontrolnames);
    m_anainf = const_cast<ZInputDevice::CtrlInfo *>(ana_gamecontrolnames);

    m_iPortNumber = iPortNumber;
    m_iSlotNumber = iSlotNumber;
    m_lFaultCount = 0;
    m_ePadState = PS2_PAD_FINDPAD;
    m_iInactiveTime = 0;
    m_bRumblePending = false;
    m_iCurrentTime = static_cast<int>(g_pSysInterface->m_fRealTime);

    strcpy(m_name, "PS2GameController");
    SetDeadZone(0.3f);
    memset(m_cPadData, 0, sizeof(m_cPadData));

    m_iActuatorAlign[0] = 0;
    m_iActuatorAlign[1] = 1;
    m_iActuatorAlign[5] = 0xff;
    m_iActuatorAlign[4] = 0xff;
    m_iActuatorAlign[3] = 0xff;
    m_iActuatorAlign[2] = 0xff;
}

// 0x002bc7a8: ZGameControlDevicePS2::~ZGameControlDevicePS2 (36 bytes)
ZGameControlDevicePS2::~ZGameControlDevicePS2() {}

// 0x002bc7cc: ZGameControlDevicePS2::~ZGameControlDevicePS2 (52 bytes)

// 0x002bc800: ZGameControlDevicePS2::Initialize (324 bytes)
int ZGameControlDevicePS2::Initialize() {
    if (m_ePadState == PS2_PAD_FINDCTP1 || m_ePadState == PS2_PAD_HAPTICS_OK) {
        return 1;
    }

    if (m_ePadState == PS2_PAD_STABLE) {
        m_ePadState = PS2_PAD_ANALOG_WAIT;
        scePadSetMainMode(m_iPortNumber, m_iSlotNumber, 1, 3);
    }
    int reqState = scePadGetReqState(m_iPortNumber, m_iSlotNumber);
    if (reqState == scePadReqStateFailed) {
        m_ePadState = PS2_PAD_ERROR;
        static_cast<ZSysInputPS2 *>(SysInput::instance)->m_eSystemState = PS2_SYSINPUT_FAILED;
        return -1;
    }

    if (m_ePadState == PS2_PAD_ANALOG_WAIT) {
        if (reqState == scePadReqStateCompleted) {
            m_ePadState = PS2_PAD_PRESSURE_WAIT;
            scePadEnterPressMode(m_iPortNumber, m_iSlotNumber);
            reqState = scePadGetReqState(m_iPortNumber, m_iSlotNumber);
        }
    }

    if (m_ePadState == PS2_PAD_PRESSURE_WAIT) {
        if (reqState == scePadReqStateCompleted) {
            m_ePadState = PS2_PAD_HAPTICS_WAIT;
            scePadSetActAlign(m_iPortNumber, m_iSlotNumber, m_iActuatorAlign);
            reqState = scePadGetReqState(m_iPortNumber, m_iSlotNumber);
        }
    }

    if (m_ePadState == PS2_PAD_HAPTICS_WAIT) {
        if (reqState == scePadReqStateCompleted) {
            m_ePadState = PS2_PAD_HAPTICS_OK;
            static_cast<ZSysInputPS2 *>(SysInput::instance)->m_eSystemState = PS2_SYSINPUT_PADSREADY;
            return 1;
        }
    }
    return 0;
}

// 0x002bc944: ZGameControlDevicePS2::Connected (36 bytes)
bool ZGameControlDevicePS2::Connected() {
    if (m_ePadState == PS2_PAD_FINDCTP1 || m_ePadState == PS2_PAD_HAPTICS_OK) {
        return true;
    }
    return false;
}

// 0x002bc968: ZGameControlDevicePS2::Update (1420 bytes)
void ZGameControlDevicePS2::Update() {
    uint32 paddata;
    bool bFault = false;
    bool bGotKey = false;
    bool bGotStick = false;

    if (m_ePadState != PS2_PAD_FINDCTP1 && m_ePadState != PS2_PAD_HAPTICS_OK) {
        if (m_ePadState == PS2_PAD_ERROR || m_ePadState == PS2_PAD_DISCON) {
            return;
        }

        if (!Initialize()) {
            return;
        }
    }

    int padGetStateResult = scePadGetState(m_iPortNumber, m_iSlotNumber);

    if (padGetStateResult == PS2_PAD_EXECCMD) {
        return;
    }

    if (padGetStateResult == PS2_PAD_DISCON || padGetStateResult == PS2_PAD_ERROR) {
        m_ePadState = PS2_PAD_ERROR;
        static_cast<ZSysInputPS2 *>(SysInput::instance)->m_eSystemState = PS2_SYSINPUT_FAILED;

        AnalogSample(0, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(1, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(2, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(3, 0.0f, g_pSysInterface->m_fRealTime);

        for (uint32 a = 0; a != 16; a++) {
            buttonSample(a, false, g_pSysInterface->m_fRealTime);
        }
        return;
    }

    if (scePadRead(m_iPortNumber, m_iSlotNumber, m_cPadData) <= 0) {
        bFault = true;
    } else if (m_ePadState != PS2_PAD_FINDCTP1) {
        bFault = m_PadPacket.m_lPadAnalog == 0;
    }

    if (bFault) {
        memset(m_cPadData, 0, sizeof(m_cPadData));
        m_ePadState = PS2_PAD_ERROR;
        static_cast<ZSysInputPS2 *>(SysInput::instance)->m_eSystemState = PS2_SYSINPUT_FAILED;

        AnalogSample(0, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(1, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(2, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(3, 0.0f, g_pSysInterface->m_fRealTime);

        for (uint32 a = 0; a != 16; a++) {
            buttonSample(a, false, g_pSysInterface->m_fRealTime);
        }
        return;
    }

    UpdateHaptics();

    if (m_bRumblePending) {
        UpdateRumble();
    }

    paddata = ((m_cPadData[2] << 8) | m_cPadData[3]) ^ 0xffff;

    if (m_ePadState == PS2_PAD_FINDCTP1) {
        AnalogSample(0, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(1, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(2, 0.0f, g_pSysInterface->m_fRealTime);
        AnalogSample(3, 0.0f, g_pSysInterface->m_fRealTime);
    } else {
        float fX0 = (static_cast<float>(m_cPadData[6]) - 127.5f) / 128.0f;
        float fY0 = (static_cast<float>(m_cPadData[7]) - 127.5f) / 128.0f;
        float fX1 = (static_cast<float>(m_cPadData[4]) - 127.5f) / 128.0f;
        float fY1 = (static_cast<float>(m_cPadData[5]) - 127.5f) / 128.0f;

        ApplyDeadZone(&fX0, &fY0);
        ApplyDeadZone(&fX1, &fY1);

        AnalogSample(0, fX0, g_pSysInterface->m_fRealTime);
        AnalogSample(1, fY0, g_pSysInterface->m_fRealTime);
        AnalogSample(2, fX1, g_pSysInterface->m_fRealTime);
        AnalogSample(3, fY1, g_pSysInterface->m_fRealTime);

        if (fX0 > 0.0f) {
            bGotStick = true;
        }
        if (fX1 > 0.0f) {
            bGotStick = true;
        }
        if (fY0 > 0.0f) {
            bGotStick = true;
        }
        if (fY1 > 0.0f) {
            bGotStick = true;
        }
    }

    for (uint32 a = 0; a != 16; a++) {
        if (paddata & (1 << a)) {
            bGotKey = true;
        }
        buttonSample(a, (paddata & (1 << a)) != 0, g_pSysInterface->m_fRealTime);
    }

    if (bGotKey || bGotStick) {
        if (bGotKey) {
            g_pSysInterface->m_fFrameTimeLastKey = g_pSysInterface->m_fRealTime;
        }
        m_iInactiveTime = 0;
        m_iCurrentTime = g_pSysInterface->m_fRealTime.secs;
    } else {
        m_iInactiveTime += g_pSysInterface->m_fRealTime.secs - m_iCurrentTime;
        m_iCurrentTime = g_pSysInterface->m_fRealTime.secs;
    }
}

// 0x002bcef4: ZGameControlDevicePS2::UpdateRumble (80 bytes)
void ZGameControlDevicePS2::UpdateRumble() {
    if (m_ePadState == PS2_PAD_HAPTICS_OK) {
        if (m_bRumblePending == true) {
            scePadSetActDirect(m_iPortNumber, m_iSlotNumber, m_iActuatorDirect);
            m_bRumblePending = false;
        }
    }
}

// 0x002bcf44: ZGameControlDevicePS2::RumbleSetPitch (148 bytes)
// The reference clamps with max.s/min.s, which the pinned compiler only emits
// with -funsafe-math-optimizations.
void ZGameControlDevicePS2::RumbleSetPitch(int iActuator, float fValue) {
    switch (iActuator) {
    case 0: {
        if (fValue < 0.0f) {
            fValue = 0.0f;
        }
        if (fValue > 1.0f) {
            fValue = 1.0f;
        }
        m_iActuatorDirect[1] = static_cast<uint8>(fValue * 255.0f);
        break;
    }
    case 1:
        m_iActuatorDirect[0] = fValue > (1.0f / 8192.0f);
        break;
    default:
        return;
    }
    m_bRumblePending = true;
    UpdateRumble();
}

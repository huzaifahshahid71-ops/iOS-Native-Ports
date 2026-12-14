#include "engine/system/sysinput.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/winsys.h"
#include "engine/system/sqrt.h"
#include "openblood/crt.h"

SysInput::ZInterface *SysInput::instance = 0;

static inline float vlen2D(const float *pfX, const float *pfY) {
    float value = *pfX * *pfX + *pfY * *pfY;
    return ZSqrt(value);
}

// 0x0012fc50: ZSysInput::ZSysInput (80 bytes)
ZSysInput::ZSysInput() {
    m_devicecount = 0;
    m_iActiveController = 0;
    m_bAllowRumble = false;
    m_iMode = 0;
    m_Win32Mouse = false;
    m_bSuspend = false;
    for (int i = 0; i < 32; i++) {
        m_devices[i] = 0;
    }
}

// 0x0012fca0: ZSysInput::~ZSysInput (148 bytes)
ZSysInput::~ZSysInput() {
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            delete m_devices[i];
            m_devices[i] = 0;
        }
    }
    m_devicecount = 0;
}

// 0x0012fd34: ZSysInput::~ZSysInput (148 bytes)

// 0x0012fdc8: ZSysInput::~ZSysInput (156 bytes)

// 0x0012fe64: ZSysInput::CheckForKeyPress (232 bytes)
bool ZSysInput::CheckForKeyPress(int &device, int &controlid) {
    device = -1;
    controlid = -1;
    for (int deviceIndex = 0; deviceIndex < m_devicecount; ++deviceIndex) {
        SysInput::ZDevice *inputDevice = GetDevice(deviceIndex);
        for (int controlIndex = 0; controlIndex < inputDevice->DigitalCount(); ++controlIndex) {
            if (inputDevice->DigitalState(controlIndex)) {
                device = deviceIndex;
                controlid = controlIndex;
                return true;
            }
        }
    }
    return false;
}

// 0x0012ff4c: ZSysInput::UninstallHandler (76 bytes)
bool ZSysInput::UninstallHandler(int device, Handler *handler) {
    ZInputDevice *pDevice = static_cast<ZInputDevice *>(GetDevice(device));
    if (!pDevice) {
        return false;
    }
    return pDevice->UninstallHandler(handler);
}

// 0x0012ff98: ZSysInput::InstallHandler (92 bytes)
bool ZSysInput::InstallHandler(int device, Handler *handler, void *userdata) {
    ZInputDevice *pDevice = static_cast<ZInputDevice *>(GetDevice(device));
    if (!pDevice) {
        return false;
    }
    return pDevice->InstallHandler(handler, userdata);
}

// 0x0012fff4: ZSysInput::ResetTables (132 bytes)
void ZSysInput::ResetTables(bool bClearKeys) {
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            m_devices[i]->ResetTables(bClearKeys);
        }
    }
}

// 0x00130078: ZSysInput::Analog (68 bytes)
float ZSysInput::Analog(int devid, int ctrlid) {
    if (devid >= 0 && ctrlid >= 0 && m_devices[devid]) {
        return m_devices[devid]->AnalogState(ctrlid);
    }
    return 0.0f;
}

// 0x001300bc: ZSysInput::AnalogMotion (68 bytes)
float ZSysInput::AnalogMotion(int devid, int ctrlid) {
    if (devid >= 0 && ctrlid >= 0 && m_devices[devid]) {
        return m_devices[devid]->AnalogMotion(ctrlid);
    }
    return 0.0f;
}

// 0x00130100: ZSysInput::Digital (68 bytes)
int ZSysInput::Digital(int devid, int ctrlid) {
    if (devid >= 0 && ctrlid >= 0 && m_devices[devid]) {
        return m_devices[devid]->DigitalState(ctrlid);
    }
    return 0;
}

// 0x00130144: ZSysInput::ActivateDevices (116 bytes)
void ZSysInput::ActivateDevices() {
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            m_devices[i]->Activate();
        }
    }
}

// 0x001301b8: ZSysInput::DeactivateDevices (116 bytes)
void ZSysInput::DeactivateDevices() {
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            m_devices[i]->Deactivate();
        }
    }
}

// 0x0013022c: ZSysInput::DeviceCount (160 bytes)
int ZSysInput::DeviceCount(SysInput::EDeviceType type) {
    int count = 0;
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            if (m_devices[i]->Type() == type) {
                count++;
            }
        }
    }
    return count;
}

// 0x001302cc: ZSysInput::DeviceType (68 bytes)
int ZSysInput::DeviceType(int id) {
    SysInput::ZDevice *device = GetDevice(id);
    if (device) {
        return device->Type();
    }
    return -1;
}

// 0x00130310: ZSysInput::Update (132 bytes)
int ZSysInput::Update() {
    if (m_bSuspend) {
        return 0;
    }
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            m_devices[i]->Update();
        }
    }
    return 1;
}

// 0x00130394: ZSysInput::AddDevice (60 bytes)
int ZSysInput::AddDevice(ZInputDevice *dev) {
    if (m_devicecount >= 32) {
        return 0;
    }
    m_devices[m_devicecount] = dev;
    dev->m_iDeviceID = m_devicecount;
    m_devicecount++;
    return 1;
}

// 0x001303d0: ZSysInput::GetNthDevice (168 bytes)
int ZSysInput::GetNthDevice(SysInput::EDeviceType type, int nth) {
    for (int i = 0; i < m_devicecount; i++) {
        if (m_devices[i]) {
            if (m_devices[i]->Type() == type) {
                if (--nth < 0) {
                    return i;
                }
            }
        }
    }
    return -1;
}

// 0x00130478: ZSysInput::GetDevice (36 bytes)
SysInput::ZDevice *ZSysInput::GetDevice(int id) {
    if (id != -1) {
        return m_devices[id];
    }
    return 0;
}

// 0x0013049c: ZSysInput::GetDeviceName (364 bytes)

char *ZSysInput::GetDeviceName(int id) {
    static char szName[32];
    int count = 0;
    SysInput::ZDevice *pkDevice = GetDevice(id);
    if (!pkDevice) {
        return "Undefined";
    }
    for (int c = 0; c <= id; c++) {
        if (m_devices[c]->Type() == pkDevice->Type()) {
            count++;
        }
    }
    switch (pkDevice->Type()) {
    case SysInput::eMOUSE_TYPE:
        if (count == 1) {
            return "ms";
        }
        break;
    case SysInput::eKEYBOARD_TYPE:
        if (count == 1) {
            return "kb";
        }
        break;
    case SysInput::eGAMECONTROL_TYPE:
        if (count == 1) {
            return "gc";
        }
        sprintf(szName, "gc%i", count - 1);
        return szName;
    }
    return pkDevice->GetName();
}

// 0x00130608: ZSysInput::GetDeviceIdByName (484 bytes)
int ZSysInput::GetDeviceIdByName(char *name) {
    if (!strcmp(name, "mouse") || !strcmp(name, "ms")) {
        return GetPrimaryDevice(SysInput::eMOUSE_TYPE);
    }
    if (!strcmp(name, "keyboard") || !strcmp(name, "kb")) {
        return GetPrimaryDevice(SysInput::eKEYBOARD_TYPE);
    }
    if (!strncmp(name, "gc", 2)) {
        int p = 0;
        char nbuf[3];
        int nr;
        name += 2;
        while (p < 2 && *name && *name >= '0' && *name <= '9') {
            nbuf[p] = *name;
            p++;
            name++;
        }
        if (*name) {
            return -1;
        }
        nbuf[p] = 0;
        if (p) {
            nr = atoi(nbuf);
        } else {
            nr = 0;
        }
        return GetNthDevice(SysInput::eGAMECONTROL_TYPE, nr);
    }
    for (int c = 0; c < m_devicecount; c++) {
        char *devname = m_devices[c]->GetName();
        if (devname && !strcmp(name, devname)) {
            return c;
        }
    }
    return -1;
}

// 0x001307ec: ZSysInput::MapDigital (148 bytes)
int ZSysInput::MapDigital(char *devname, char *ctrlname, int &devid, int &ctrlid) {
    devid = GetDeviceIdByName(devname);
    if (devid != -1) {
        ctrlid = m_devices[devid]->DigitalId(ctrlname);
        return ctrlid != -1;
    }
    return 0;
}

// 0x00130880: ZSysInput::MapAnalog (148 bytes)
int ZSysInput::MapAnalog(char *devname, char *ctrlname, int &devid, int &ctrlid) {
    devid = GetDeviceIdByName(devname);
    if (devid != -1) {
        ctrlid = m_devices[devid]->AnalogId(ctrlname);
        return ctrlid != -1;
    }
    return 0;
}

// 0x00130914: ZSysInput::OpenControllerMissingWindow (332 bytes)
bool ZSysInput::OpenControllerMissingWindow() {
    if (g_pGameData && g_pGameData->GetMenuElements() && g_pGameData->GetMenuElements()->GetXMLGUISystem()) {
        IWindowInterface *window = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow();
        if (!window || strcmp(window->GetName(), "ControllerLossMenu")) {
            if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetNumOfWindows()) {
                g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow("ControllerLossMenu", true, false);
            } else {
                g_pGameData->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("ControllerLossMenu", true);
            }
            return true;
        }
    }
    REF missingController = CComRead(g_pEngineData->GetSceneCom(), "NewsPaperMissingController");
    if (!missingController) {
        return false;
    }
    REF menuWindows = CComRead(g_pEngineData->GetSceneCom(), "MenuZWindows");
    ZWINDOWS *windows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(menuWindows));
    if (windows) {
        windows->PushWindow(missingController);
        return true;
    }
    return false;
}

// 0x00130a60: ZInputDevice::ZInputDevice (144 bytes)
ZInputDevice::ZInputDevice(SysInput::EDeviceType type, int digcount, int anacount) : m_updatetime(0), m_type(type) {
    m_pbDigital = 0;
    m_dighist = 0;
    m_digcount = 0;
    m_analog = 0;
    m_anamotion = 0;
    m_anacount = 0;
    m_pHandler[0] = 0;
    m_pHandler[1] = 0;
    strcpy(m_name, "Unknown");
    m_active = false;
    m_connected = false;
    setControlCount(digcount, anacount);
}

// 0x00130af0: ZInputDevice::~ZInputDevice (60 bytes)
ZInputDevice::~ZInputDevice() {
    clear();
}

// 0x00130b2c: ZInputDevice::~ZInputDevice (60 bytes)

// 0x00130b68: ZInputDevice::~ZInputDevice (64 bytes)

// 0x00130ba8: ZInputDevice::UninstallHandler (48 bytes)
bool ZInputDevice::UninstallHandler(Handler *pHandler) {
    for (int i = 0; i < 2; i++) {
        if (m_pHandler[i] == pHandler) {
            m_pHandler[i] = 0;
            return true;
        }
    }
    return false;
}

// 0x00130bd8: ZInputDevice::InstallHandler (52 bytes)
bool ZInputDevice::InstallHandler(Handler *pHandler, void *pUserData) {
    for (int i = 0; i < 2; i++) {
        if (m_pHandler[i] == 0) {
            m_pHandler[i] = pHandler;
            m_pHandlerData[i] = pUserData;
            return true;
        }
    }
    return false;
}

// 0x00130c0c: ZInputDevice::lookupName (48 bytes)
char *ZInputDevice::lookupName(CtrlInfo *list, int nr) const {
    if (list == 0) {
        return 0;
    }
    for (; list->name != 0; list++) {
        if (list->nr == nr) {
            return list->name;
        }
    }
    return 0;
}

// 0x00130c3c: ZInputDevice::lookupNr (92 bytes)
int ZInputDevice::lookupNr(CtrlInfo *list, char *name) const {
    if (list == 0) {
        return -1;
    }
    for (; list->name != 0; list++) {
        if (strcmp(list->name, name) == 0) {
            return list->nr;
        }
    }
    return -1;
}

// 0x00130c98: ZInputDevice::clear (136 bytes)
void ZInputDevice::clear() {
    delete[] m_pbDigital;
    delete[] m_dighist;
    delete[] m_analog;
    delete[] m_anamotion;
    m_pbDigital = 0;
    m_dighist = 0;
    m_digcount = 0;
    m_analog = 0;
    m_anamotion = 0;
    m_anacount = 0;
}

// 0x00130d20: ZInputDevice::ClearKey (80 bytes)
void ZInputDevice::ClearKey(int id) {
    if (m_pbDigital) {
        m_pbDigital[id] = false;
        for (int sample = 0; sample < 4; ++sample)
            m_dighist[id][sample] = TIMETYPE(0);
    }
}

// 0x00130d70: ZInputDevice::ResetTables (160 bytes)
void ZInputDevice::ResetTables(bool bClearKeys) {
    if (bClearKeys && m_pbDigital != 0) {
        for (int i = 0; i < m_digcount; i++) {
            m_pbDigital[i] = false;
        }
    }
    memset(m_dighist, 0, m_digcount * sizeof(TIMETYPE[4]));
    memset(m_analog, 0, m_anacount * sizeof(float));
    memset(m_anamotion, 0, m_anacount * sizeof(float));
}

// 0x00130e10: ZInputDevice::setControlCount (300 bytes)
void ZInputDevice::setControlCount(int digcount, int anacount) {
    clear();
    m_digcount = digcount;
    if (digcount) {
        m_pbDigital = new bool[digcount];
    }
    if (m_digcount) {
        m_dighist = new TIMETYPE[m_digcount][4];
    }
    m_anacount = anacount;
    if (anacount) {
        m_analog = new float[anacount];
        m_anamotion = new float[m_anacount];
    }
    for (int i = 0; i < m_digcount; i++) {
        m_pbDigital[i] = false;
    }
    memset(m_dighist, 0, m_digcount * sizeof(TIMETYPE[4]));
    memset(m_analog, 0, m_anacount * sizeof(float));
    memset(m_anamotion, 0, m_anacount * sizeof(float));
}

// 0x00130f3c: ZInputDevice::buttonSample (112 bytes)
void ZInputDevice::buttonSample(int nr, bool state, TIMETYPE time) {
    if (nr == -1 || m_pbDigital[nr] == state)
        return;
    for (int sample = 3; sample != 0; --sample)
        m_dighist[nr][sample] = m_dighist[nr][sample - 1];
    m_dighist[nr][0] = time;
    m_pbDigital[nr] = state;
}

// 0x00130fac: ZInputDevice::AnalogSample (40 bytes)
void ZInputDevice::AnalogSample(int nr, float state, TIMETYPE time) {
    m_anamotion[nr] = state - m_analog[nr];
    m_analog[nr] = state;
}

// 0x00130fd4: ZGameControlDevice::ZGameControlDevice (116 bytes)
ZGameControlDevice::ZGameControlDevice(int digcount, int anacount) : ZInputDevice(SysInput::eGAMECONTROL_TYPE, digcount, anacount) {
    m_pHaptics = new ZHapticsBase(this);
    m_pHaptics->Init(0);
}

// 0x00131048: ZGameControlDevice::~ZGameControlDevice (88 bytes)
ZGameControlDevice::~ZGameControlDevice() {
    delete m_pHaptics;
}

// 0x001310a0: ZGameControlDevice::~ZGameControlDevice (88 bytes)

// 0x001310f8: ZGameControlDevice::~ZGameControlDevice (92 bytes)

// 0x00131154: ZGameControlDevice::ApplyDeadZone (160 bytes)
void ZGameControlDevice::ApplyDeadZone(float *pfX, float *pfY) {
    float fLen = vlen2D(pfX, pfY);
    if (fLen < m_fDeadZone) {
        *pfX = 0.0f;
        *pfY = 0.0f;
        return;
    }
    if (fLen < 1.0f) {
        float fac = (fLen - m_fDeadZone) / ((1.0f - m_fDeadZone) * fLen);
        *pfX = *pfX * fac;
        *pfY = *pfY * fac;
        return;
    }
    *pfX = *pfX / fLen;
    *pfY = *pfY / fLen;
}

// 0x001311f4: ZGameControlDevice::UpdateHaptics (40 bytes)
// The haptics device advances without a platform buffer argument.
void ZGameControlDevice::UpdateHaptics() {
    m_pHaptics->Update(0);
}

// 0x0013121c: ZGameControlDevice::StartHaptic (40 bytes)
bool ZGameControlDevice::StartHaptic(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways) {
    return m_pHaptics->StartEffect(iEffect, fTimeOffset, fTimeScale, bRunAlways);
}

// 0x00131244: ZGameControlDevice::StopHaptics (40 bytes)
void ZGameControlDevice::StopHaptics() {
    m_pHaptics->StopEffects();
}

// 0x0013126c: ZGameControlDevice::SetRumbleBGPitch (40 bytes)
void ZGameControlDevice::SetRumbleBGPitch(float fLeft, float fRight) {
    m_pHaptics->SetBGPitch(fLeft, fRight);
}

// 0x0043b160: SysInput::ZDevice::~ZDevice (16 bytes)

// 0x0043b170: SysInput::ZDevice::~ZDevice (32 bytes)

// 0x0043b190: SysInput::ZDevice::DigitalSystemName (36 bytes)
char *SysInput::ZDevice::DigitalSystemName(int id) {
    return DigitalName(id);
}

// 0x0043b1b4: SysInput::ZInterface::~ZInterface (16 bytes)

// 0x0043b1c4: SysInput::ZInterface::~ZInterface (32 bytes)

// 0x0043b1e4: SysInput::ZInterface::OpenControllerMissingWindow (8 bytes)
bool SysInput::ZInterface::OpenControllerMissingWindow() { return false; }

// 0x0043b1ec: SysInput::ZInterface::IsDialogAllowed (8 bytes)
void SysInput::ZInterface::IsDialogAllowed(bool AllowDialog) {}

// 0x0043b1f4: SysInput::ZInterface::IsDialogAllowed (8 bytes)
bool SysInput::ZInterface::IsDialogAllowed() { return true; }

// 0x0043b1fc: SysInput::ZInterface::CheckForKeyPress (8 bytes)
bool SysInput::ZInterface::CheckForKeyPress(int &device, int &controlid) { return false; }

// 0x0043b204: ZSysInput::Suspend (12 bytes)
void ZSysInput::Suspend(bool bSuspend) {
    m_bSuspend = bSuspend;
}

// 0x0043b210: ZSysInput::GetPrimaryDevice (36 bytes)
int ZSysInput::GetPrimaryDevice(SysInput::EDeviceType type) {
    return GetNthDevice(type, 0);
}

// 0x0043b234: ZSysInput::GetPrimaryDevicePtr (68 bytes)
SysInput::ZDevice *ZSysInput::GetPrimaryDevicePtr(SysInput::EDeviceType type) {
    return GetDevice(GetNthDevice(type, 0));
}

// 0x0043b278: ZSysInput::GetNthDevicePtr (64 bytes)
SysInput::ZDevice *ZSysInput::GetNthDevicePtr(SysInput::EDeviceType type, int nth) {
    return GetDevice(GetNthDevice(type, nth));
}

// 0x0043b2b8: ZInputDevice::Type (8 bytes)
SysInput::EDeviceType ZInputDevice::Type() const {
    return m_type;
}

// 0x0043b2c0: ZInputDevice::DigitalCount (8 bytes)
int ZInputDevice::DigitalCount() const {
    return m_digcount;
}

// 0x0043b2c8: ZInputDevice::DigitalState (32 bytes)
int ZInputDevice::DigitalState(int nr) const {
    if (nr >= 0) {
        return m_pbDigital[nr];
    }
    return 0;
}

// 0x0043b2e8: ZInputDevice::DigitalName (28 bytes)
char *ZInputDevice::DigitalName(int nr) const {
    return lookupName(m_diginf, nr);
}

// 0x0043b304: ZInputDevice::DigitalId (28 bytes)
int ZInputDevice::DigitalId(char *name) const {
    return lookupNr(m_diginf, name);
}

// 0x0043b320: ZInputDevice::DigitalHist (36 bytes)
TIMETYPE ZInputDevice::DigitalHist(int nr, int nth) const {
    return m_dighist[nr][nth];
}

// 0x0043b344: ZInputDevice::AnalogCount (8 bytes)
int ZInputDevice::AnalogCount() const {
    return m_anacount;
}

// 0x0043b34c: ZInputDevice::AnalogState (20 bytes)
float ZInputDevice::AnalogState(int nr) const {
    return m_analog[nr];
}

// 0x0043b360: ZInputDevice::AnalogMotion (20 bytes)
float ZInputDevice::AnalogMotion(int nr) const {
    return m_anamotion[nr];
}

// 0x0043b374: ZInputDevice::AnalogName (28 bytes)
char *ZInputDevice::AnalogName(int nr) const {
    return lookupName(m_anainf, nr);
}

// 0x0043b390: ZInputDevice::AnalogId (28 bytes)
int ZInputDevice::AnalogId(char *name) const {
    return lookupNr(m_anainf, name);
}

// 0x0043b3ac: ZInputDevice::RumbleSetPitch (8 bytes)
void ZInputDevice::RumbleSetPitch(int axis, float p) {}

// 0x0043b3b4: ZInputDevice::StartHaptic (8 bytes)
bool ZInputDevice::StartHaptic(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways) { return false; }

// 0x0043b3bc: ZInputDevice::StopHaptics (8 bytes)
void ZInputDevice::StopHaptics() {}

// 0x0043b3c4: ZInputDevice::SetRumbleBGPitch (8 bytes)
void ZInputDevice::SetRumbleBGPitch(float fLeft, float fRight) {}

// 0x0043b3cc: ZInputDevice::Initialize (8 bytes)
int ZInputDevice::Initialize() { return 0; }

// 0x0043b3d4: ZInputDevice::Terminate (8 bytes)
int ZInputDevice::Terminate() { return 0; }

// 0x0043b3dc: ZInputDevice::Update (8 bytes)
void ZInputDevice::Update() {}

// 0x0043b3e4: ZInputDevice::Activate (12 bytes)
void ZInputDevice::Activate() {
    m_active = true;
}

// 0x0043b3f0: ZInputDevice::Deactivate (8 bytes)
void ZInputDevice::Deactivate() {
    m_active = false;
}

// 0x0043b3f8: ZInputDevice::Acquire (8 bytes)
int ZInputDevice::Acquire(int retries) { return 0; }

// 0x0043b400: ZInputDevice::Acquire (8 bytes)
int ZInputDevice::Acquire() { return 0; }

// 0x0043b408: ZInputDevice::Unacquire (8 bytes)
int ZInputDevice::Unacquire() { return 0; }

// 0x0043b410: ZInputDevice::PrintInfo (8 bytes)
void ZInputDevice::PrintInfo() {}

// 0x0043b418: ZInputDevice::GetName (12 bytes)
char *ZInputDevice::GetName() {
    return m_name;
}


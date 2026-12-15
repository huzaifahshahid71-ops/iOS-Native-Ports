#include "engine/zwindows/wininput.h"
#include "engine/zwindows/winsys.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"

extern "C" double fabs(double x);

static const char *ZWINDOWSKEYS =
    "ZWINDOWSKEYS_1={"
    "ZW_DOWN=hold(gc,down);"
    "ZW_UP=hold(gc,up);"
    "ZW_LEFT=hold(gc,left);"
    "ZW_RIGHT=hold(gc,right);"
    "ZW_SELECT=hold(gc,cross);"
    "ZW_SELECT2=hold(gc,circle);"
    "ZW_SELECT3=hold(gc,triangle);"
    "ZW_SELECT4=hold(gc,square);"
    "ZW_START=tap(gc,start);"
    "ZW_CANCEL=hold(gc,triangle);"
    "ZW_CANCEL2=hold(gc,square);"
    "ZW_RBUTTON=tap(gc,square);"
    "ZW_L1=tap(gc,left1);"
    "ZW_R1=tap(gc,right1);"
    "Analog_Horizontal=ana(gc0,leftx);"
    "Analog_Vertical=ana(gc0,lefty);"
    "};";
static Action::ZStaticBinds ZWINDOWSKEYSBinds(ZWINDOWSKEYS);

// 0x00206c4c: ZWinInput::ZWinInput (368 bytes)
ZWinInput::ZWinInput()
    : m_pWindows(0),
      m_Down("ZW_DOWN"),
      m_Up("ZW_UP"),
      m_Left("ZW_LEFT"),
      m_Right("ZW_RIGHT"),
      m_Select("ZW_SELECT"),
      m_Select2("ZW_SELECT2"),
      m_Select3("ZW_SELECT3"),
      m_Select4("ZW_SELECT4"),
      m_Cancel("ZW_CANCEL"),
      m_Misc1("ZW_MISC1"),
      m_MButton("ZW_MBUTTON"),
      m_LButton("ZW_LBUTTON"),
      m_RButton("ZW_RBUTTON"),
      m_MWheelUp("ZW_MWHEELUP"),
      m_MWheelDown("ZW_MWHEELDOWN"),
      m_Start("ZW_START"),
      m_L1("ZW_L1"),
      m_R1("ZW_R1"),
      m_bKeyboardBinded(false),
      m_bInputHandlerInstalled(false),
      m_AnalogHorizontal("Analog_Horizontal"),
      m_AnalogVertical("Analog_Vertical") {
    Initialize();
}

// 0x00206dbc: ZWinInput::Initialize (296 bytes)
void ZWinInput::Initialize() {
    m_aKeys[eZW_DOWN - eZW_FIRST].pHandle = &m_Down;
    m_aKeys[eZW_UP - eZW_FIRST].pHandle = &m_Up;
    m_aKeys[eZW_LEFT - eZW_FIRST].pHandle = &m_Left;
    m_aKeys[eZW_RIGHT - eZW_FIRST].pHandle = &m_Right;
    m_aKeys[eZW_SELECT - eZW_FIRST].pHandle = &m_Select;
    m_aKeys[eZW_SELECT2 - eZW_FIRST].pHandle = &m_Select2;
    m_aKeys[eZW_SELECT3 - eZW_FIRST].pHandle = &m_Select3;
    m_aKeys[eZW_SELECT4 - eZW_FIRST].pHandle = &m_Select4;
    m_aKeys[eZW_CANCEL - eZW_FIRST].pHandle = &m_Cancel;
    m_aKeys[eZW_MISC1 - eZW_FIRST].pHandle = &m_Misc1;
    m_aKeys[eZW_LBUTTON - eZW_FIRST].pHandle = &m_LButton;
    m_aKeys[eZW_RBUTTON - eZW_FIRST].pHandle = &m_RButton;
    m_aKeys[eZW_MBUTTON - eZW_FIRST].pHandle = &m_MButton;
    m_aKeys[eZW_MWHEELUP - eZW_FIRST].pHandle = &m_MWheelUp;
    m_aKeys[eZW_MWHEELDOWN - eZW_FIRST].pHandle = &m_MWheelDown;
    m_aKeys[eZW_START - eZW_FIRST].pHandle = &m_Start;
    m_aKeys[eZW_L1 - eZW_FIRST].pHandle = &m_L1;
    m_aKeys[eZW_R1 - eZW_FIRST].pHandle = &m_R1;

    m_aAnalogKeys[ANALOG_HORIZONTAL].pHandle = &m_AnalogHorizontal;
    m_aAnalogKeys[ANALOG_HORIZONTAL].fActivationTime = 0;
    m_aAnalogKeys[ANALOG_HORIZONTAL].eHighEvent = eZW_RIGHT;
    m_aAnalogKeys[ANALOG_HORIZONTAL].eLowEvent = eZW_LEFT;
    m_aAnalogKeys[ANALOG_HORIZONTAL].bSentEventLastFrame = false;
    m_aAnalogKeys[ANALOG_HORIZONTAL].eLastEvent = eZW_CUSTOM_COUNT;

    m_aAnalogKeys[ANALOG_VERTICAL].pHandle = &m_AnalogVertical;
    m_aAnalogKeys[ANALOG_VERTICAL].fActivationTime = 0;
    m_aAnalogKeys[ANALOG_VERTICAL].eHighEvent = eZW_DOWN;
    m_aAnalogKeys[ANALOG_VERTICAL].eLowEvent = eZW_UP;
    m_aAnalogKeys[ANALOG_VERTICAL].bSentEventLastFrame = false;
    m_aAnalogKeys[ANALOG_VERTICAL].eLastEvent = eZW_CUSTOM_COUNT;
}

// 0x00206ee4: ZWinInput::~ZWinInput (264 bytes)
ZWinInput::~ZWinInput() {
    if (m_bInputHandlerInstalled) {
        SysInput::instance->UninstallHandler(SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE), ZWINDOWS::OnInput);
    }
}

// 0x00206fec: ZWinInput::Update (944 bytes)
void ZWinInput::Update() {
    if (!m_pWindows) {
        return;
    }
    if (!m_bKeyboardBinded) {
        m_bKeyboardBinded = true;
    }
    int i;
    for (i = 0; i < NUM_OF_KEYS; i++) {
        SWinKey &key = m_aKeys[i];
        uint32 dwState = key.pHandle->Digital();
        if (key.dwPrevState == dwState) {
            continue;
        }
        if (dwState) {
            m_pWindows->OnInput(i + eZW_FIRST, ZWINDOWS::INPUT_KEY_DOWN, m_pWindows);
        } else {
            m_pWindows->OnInput(i + eZW_FIRST, 0, m_pWindows);
        }
        key.dwPrevState = dwState;
    }

    if (m_pWindows->HasFocus()) {
        if (!m_bInputHandlerInstalled) {
            int iDevice = SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE);
            m_bInputHandlerInstalled =
                SysInput::instance->InstallHandler(iDevice, ZWINDOWS::OnInput, m_pWindows);
        }
    } else if (m_bInputHandlerInstalled) {
        m_bInputHandlerInstalled = false;
        int iDevice = SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE);
        SysInput::instance->UninstallHandler(iDevice, ZWINDOWS::OnInput);
    }

    int mouseId = SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE);
    SysInput::ZDevice *mouse = SysInput::instance->GetDevice(mouseId);
    if (mouse) {
        V2 v2MouseDelta;
        v2MouseDelta[0] = mouse->AnalogMotion(0);
        v2MouseDelta[1] = mouse->AnalogMotion(1);
        m_pWindows->SetMouseDeltaPos(v2MouseDelta);
        m_pWindows->SetLeftMouseDown(mouse->DigitalState(0) != 0);
    } else if (m_pWindows->IsMouseActive()) {
        m_pWindows->SetShowMouse(false);
    }

    // An analog direction produces a one-frame key press. Stronger deflection
    // shortens the repeat interval after the initial delay.
    const float deadZone = 0.3f;
    const float repeatDelay = 0.2f;
    const float repeatInterval = 0.15f;
    for (i = 0; i < NUM_OF_ANALOG_KEYS; i++) {
        if (m_aAnalogKeys[i].bSentEventLastFrame) {
            m_aAnalogKeys[i].bSentEventLastFrame = false;
            m_pWindows->OnInput(m_aAnalogKeys[i].eLastEvent, 0, m_pWindows);
            if (0.0f < m_aAnalogKeys[i].fActivationTime) {
                m_aAnalogKeys[i].fActivationTime += g_pSysInterface->m_fActualTimeDelta;
            }
            continue;
        }

        float fAnalog = m_aAnalogKeys[i].pHandle->Analog();
        float fAbs = fabs(fAnalog);
        eZWUserEvents eEvent =
            0.0f < fAnalog ? m_aAnalogKeys[i].eHighEvent : m_aAnalogKeys[i].eLowEvent;
        if (m_aAnalogKeys[i].eLastEvent != eEvent) {
            m_aAnalogKeys[i].fActivationTime = 0;
        }
        if (deadZone < fAbs) {
            if (m_aAnalogKeys[i].fActivationTime == 0) {
                m_pWindows->OnInput(eEvent, ZWINDOWS::INPUT_KEY_DOWN, m_pWindows);
                m_aAnalogKeys[i].eLastEvent = eEvent;
                m_aAnalogKeys[i].bSentEventLastFrame = true;
            } else {
                float fRepeatTime = repeatInterval / fAbs;
                if (fRepeatTime < m_aAnalogKeys[i].fActivationTime - repeatDelay) {
                    m_pWindows->OnInput(eEvent, ZWINDOWS::INPUT_KEY_DOWN, m_pWindows);
                    m_aAnalogKeys[i].fActivationTime -= fRepeatTime;
                    m_aAnalogKeys[i].eLastEvent = eEvent;
                    m_aAnalogKeys[i].bSentEventLastFrame = true;
                }
            }
            m_aAnalogKeys[i].fActivationTime += g_pSysInterface->m_fActualTimeDelta;
        } else {
            m_aAnalogKeys[i].fActivationTime = 0;
        }
    }
}

// 0x0020739c: ZWinInput::GetActivatedBy (32 bytes)
int ZWinInput::GetActivatedBy(int iId) {
    return m_aKeys[iId - eZW_FIRST].pHandle->ActivatedBy();
}

// 0x002073bc: __static_initialization_and_destruction_0 (64 bytes)

// 0x002073fc: global constructors keyed to ZWinInput::ZWinInput() (28 bytes)


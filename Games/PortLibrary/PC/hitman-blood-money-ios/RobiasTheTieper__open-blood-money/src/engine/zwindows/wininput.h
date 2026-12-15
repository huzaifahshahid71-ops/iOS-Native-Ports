#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WININPUT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_WININPUT_H

#include "openblood/engine_types.h"
#include "engine/system/actions_new.h"
#include "engine/zwindows/userevents.h"

class ZWINDOWS;

struct SWinKey {
    Action::ZHandle *pHandle;
    uint32 dwPrevState;
};

struct SAnalogKey {
    Action::ZHandle *pHandle;
    float fActivationTime;
    float fRepeatTime;
    eZWUserEvents eHighEvent;
    eZWUserEvents eLowEvent;
    bool bSentEventLastFrame;
    eZWUserEvents eLastEvent;
};

class ZWinInput {
public:
    enum { NUM_OF_KEYS = eZW_CUSTOM_COUNT };
    enum EAnalogAxis {
        ANALOG_HORIZONTAL,
        ANALOG_VERTICAL,
        NUM_OF_ANALOG_KEYS
    };

    ZWinInput();
    ~ZWinInput();
    void Initialize();
    void Update();
    void SetWindowsPtr(ZWINDOWS *pWindows) { m_pWindows = pWindows; }
    int GetActivatedBy(int iId);

private:
    ZWINDOWS *m_pWindows;                         // 0x000
    Action::ZHandle m_Down;                       // 0x004
    Action::ZHandle m_Up;                         // 0x010
    Action::ZHandle m_Left;                       // 0x01c
    Action::ZHandle m_Right;                      // 0x028
    Action::ZHandle m_Select;                     // 0x034
    Action::ZHandle m_Select2;                    // 0x040
    Action::ZHandle m_Select3;                    // 0x04c
    Action::ZHandle m_Select4;                    // 0x058
    Action::ZHandle m_Cancel;                     // 0x064
    Action::ZHandle m_Misc1;                      // 0x070
    Action::ZHandle m_MButton;                    // 0x07c
    Action::ZHandle m_LButton;                    // 0x088
    Action::ZHandle m_RButton;                    // 0x094
    Action::ZHandle m_MWheelUp;                   // 0x0a0
    Action::ZHandle m_MWheelDown;                 // 0x0ac
    Action::ZHandle m_Start;                      // 0x0b8
    Action::ZHandle m_L1;                         // 0x0c4
    Action::ZHandle m_R1;                         // 0x0d0
    SWinKey m_aKeys[NUM_OF_KEYS];                 // 0x0dc
    bool m_bKeyboardBinded;                       // 0x16c
    bool m_bInputHandlerInstalled;                // 0x16d
    Action::ZHandle m_AnalogHorizontal;           // 0x170
    Action::ZHandle m_AnalogVertical;             // 0x17c
    SAnalogKey m_aAnalogKeys[NUM_OF_ANALOG_KEYS]; // 0x188
};

typedef char check_zwininput_size[(sizeof(void *) != 4 || (sizeof(ZWinInput) == 0x1c0)) ? 1 : -1];

#endif

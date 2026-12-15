// The front-end menus' port behaviour: the title screen takes Enter on the keyboard, the
// boot menu's TVSettings window (PAL, NTSC or 480p) is skipped, and the keyboard
// configuration's Default forgets the profile's key bindings.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "hitman3/gui/menu/elements/hm3navigators.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinput.h"
#include "engine/system/actions_new.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osdsound.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/levelcontrol/money.h"
#include "engine/zwindows/zpanel.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/levelcontrol/rating.h"
#include "libpad.h"
#include "openblood/crt.h"
#include "hitman3/gui/menu/elements/loadsave.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/interface.h"
#include "openblood/refcast.h"
#include "hitman3/gui/menu/elements/optionsinterfaces.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/system/_sdl/portoverride.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// ZPressStart::Setup is ZPressStart's key function (portoverride.h).
struct PortPressStart : ZPressStart {
    ZGUIElementLink PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
        OBM_SYMBOL(_ZN11ZPressStart5SetupEPfP16ZResourceManagerP9ZWINGROUP);
};

// Port copy of ZPressStart::Setup (src/hitman3/gui/menu/elements/hm3navigators.cpp, 0x003c01ac).
ZGUIElementLink PortPressStart::PortSetup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
{
    // On the keyboard the title screen takes Enter: show the localized
    // "{ZW_SELECT} CONTINUE" in place of "{Start} PRESS START BUTTON".
    if (InputKeyboardPrompts())
        ForceSetText("Buttons/Continue2");
    return ZNavigator::Setup(v2Pos, pResourceManager, pParent);
}

// Port copy of ZBootCheck::Update (src/hitman3/gui/menu/elements/loadsave.cpp, 0x003d39f8).
void ZBootCheck::Update(bool bPushed)
{
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (!pSaveInterface)
        return;
    int iStatus = pSaveInterface->BootCheck();
    if (!iStatus) {
        if (SkipTVSettings(m_sNextWindow.c_str()))
            return;
        OpenWindow(m_sNextWindow.c_str(), false, false);
        return;
    }
    if (iStatus == m_iStatus)
        return;
    m_iStatus = iStatus;
    // Port: the game leaves the message unset for a status it does not name (the
    // port's BootCheck gives SUCCESS only).
    zstring *psMessage = &m_sNoMCMessage;
    switch (iStatus) {
    case IHM3SaveInterface::MEMCARD_NONE:
    case IHM3SaveInterface::MEMCARD_WRONG_TYPE:
        psMessage = &m_sNoMCMessage;
        break;
    case IHM3SaveInterface::INSUFFICIENT_SPACE:
        psMessage = &m_sInsufficientSpaceMessage;
        break;
    }
    zstring sMessage;
    sMessage.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", psMessage->c_str()), pSaveInterface->GetSaveGameSize());
    m_pWinGroupText->SetText(sMessage.c_str());
}

OBM_PRIVATE_MEMBER(BootCheck2Status, ZBootCheck2, int, m_iStatus);

// ZBootCheck2::DoStateAction is ZBootCheck2's key function (portoverride.h).
struct PortBootCheck2 : ZBootCheck2 {
    bool PortDoStateAction(EState eState, bool bInit)
        OBM_SYMBOL(_ZN11ZBootCheck213DoStateActionEN21ZLoadSaveStateMachine6EStateEb);
};

// Port copy of ZBootCheck2::DoStateAction (src/hitman3/gui/menu/elements/loadsave.cpp, 0x003d3b14).
bool PortBootCheck2::PortDoStateAction(EState eState, bool bInit)
{
    if (eState == ESTATUS_CHECK) {
        int &m_iStatus = this->*OBM_PRIVATE(BootCheck2Status);
        if (bInit) {
            m_iStatus = m_pSaveInterface->BootCheck();
        } else {
            switch (m_iStatus) {
            case IHM3SaveInterface::SUCCESS:
                if (SkipTVSettings("TVSettings"))
                    break;
                OpenWindow("TVSettings", true, false);
                break;
            case IHM3SaveInterface::MEMCARD_UNFORMATTED:
                OpenWindow("UnformattedMCMenu", true, false);
                break;
            case IHM3SaveInterface::MEMCARD_NONE:
            case IHM3SaveInterface::MEMCARD_WRONG_TYPE:
                OpenWindow("NoMemoryCardMenu", true, false);
                break;
            case IHM3SaveInterface::INSUFFICIENT_SPACE:
                OpenWindow("InsufficiantSpaceMenu", true, false);
                break;
            }
            return true;
        }
    }
    return false;
}

typedef ZListDataInterface *MenuElementsListDataFunction(const char *pszName);
OBM_PRIVATE_MEMBER(MenuElementsListData, ZMenuElements, MenuElementsListDataFunction, GetListDataInterface);

ZButtonConfigurationList *PortButtonConfigurationList()
{
    return static_cast<ZButtonConfigurationList *>(
        (g_pGameData->GetMenuElements()->*OBM_PRIVATE(MenuElementsListData))("ButtonConfigurationList"));
}

// ZDefaultButton::Click is ZDefaultButton's key function (portoverride.h).
struct PortDefaultButton : ZDefaultButton {
    void PortClick(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
        OBM_SYMBOL(_ZN14ZDefaultButton5ClickE13eZWUserEventsiP13ZXMLGUISystem);
};

// Port copy of ZDefaultButton::Click (src/hitman3/gui/menu/elements/optionsinterfaces.cpp, 0x003d5808).
void PortDefaultButton::PortClick(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
{
    if (eEvent != eZW_SELECT)
        return;

    Action::instance->RevertToDefault();
    PortResetButtons(GetHM3GameData()->GetLevelLinking());

    ZButtonConfigurationList *pList = PortButtonConfigurationList();
    pList->m_bInvalidate = true;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

// The boot menu's TVSettings window asks for PAL, NTSC or 480p, which means
// nothing to the port. Opening it does what its first choice, a ZLoadScene of
// HitmanBloodmoney, does when clicked.
bool SkipTVSettings(const char *pszWindowName)
{
    if (strcmp(pszWindowName, "TVSettings") != 0)
        return false;
    LoadNextScene("HitmanBloodmoney");
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->m_bUnpauseGame = false;
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->Pause(true, true);
    }
    return true;
}

// ZOpenWindow::Click is ZOpenWindow's key function (portoverride.h).
struct PortOpenWindow : ZOpenWindow {
    void PortClick(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
        OBM_SYMBOL(_ZN11ZOpenWindow5ClickE13eZWUserEventsiP13ZXMLGUISystem);
};

// Port copy of 0x0021871c: ZOpenWindow::Click (76 bytes) (src/engine/zwindows/xmlinterface/elements/navigators.cpp)
void PortOpenWindow::PortClick(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
{
    // Port: on the keyboard the title screen (a window opened by Start) takes Enter.
    if (eEvent == eZW_SELECT && m_iActivateButton == eZW_START && InputKeyboardPrompts())
        eEvent = eZW_START;
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        Execute();
    }
}

OBM_PRIVATE_MEMBER(LevelLinkingProfile, ZLevelLinking, sProfileHeader, m_Profile);

// The keyboard configuration's Default: the profile forgets its key bindings.
void PortResetButtons(ZLevelLinking *pLevelLinking)
{
    sProfileHeader &Profile = pLevelLinking->*OBM_PRIVATE(LevelLinkingProfile);
    for (int32 i = 0; i != 32; i++) {
        Profile.aButtonConfigInfo[i].iControlid = -1;
        Profile.aButtonConfigInfo[i].iDevice = -1;
    }
}

// A row the PC version's key rebinding (pc_mouse) took a key from keeps that key
// in the profile with its device stored as -2 - device: -1 is a row never changed.
enum { PORT_BUTTON_UNBOUND_DEVICE = -2 };

void PortMarkButtonUnbound(ZLevelLinking *pLevelLinking, int32 lRow, int32 iDevice, int32 iControl)
{
    sProfileHeader &Profile = pLevelLinking->*OBM_PRIVATE(LevelLinkingProfile);
    Profile.aButtonConfigInfo[lRow].iDevice = PORT_BUTTON_UNBOUND_DEVICE - iDevice;
    Profile.aButtonConfigInfo[lRow].iControlid = iControl;
}

// The game's is empty. The port's keyboard configuration (the PC version's
// ButtonConfiguration menu): the profile keeps each changed binding, and a loaded
// profile or a new Hitman gets them back, as on the PC.
void ZLevelLinking::ReassignButtons()
{
    for (int32 i = 0; i != 32; i++) {
        const sButtonConfigInfo &Info = m_Profile.aButtonConfigInfo[i];
        if (Info.iDevice >= 0 && Info.iControlid >= 0)
            OverrideAction(i, Info.iDevice, Info.iControlid);
        else if (Info.iDevice <= PORT_BUTTON_UNBOUND_DEVICE && Info.iControlid >= 0)
            PortUnbindButton(i, PORT_BUTTON_UNBOUND_DEVICE - Info.iDevice, Info.iControlid);
    }
}

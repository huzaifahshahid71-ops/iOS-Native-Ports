#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LOADSAVE_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LOADSAVE_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/zwindows/xmlinterface/elements/guivk.h"
#include "engine/zwindows/xmlinterface/elements/textblock.h"

class IHM3SaveInterface;

class ZLoadSaveStateMachine : public ZTextBlock {
public:
    enum EState {
        ESTATUS_CHECK = 0,
        EACTION = 1,
        ECOMPLETE = 2,
        ENUM_OF_STATES = 3
    };

    struct SStateStatus {
        zstring sMessage;
        bool bInit;
        bool bAction;
        EState eNextState;
    };

    ZLoadSaveStateMachine();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual void Invalidate();

protected:
    virtual bool DoStateAction(EState eState, bool bInit) = 0;
    virtual void Complete();
    virtual void InitCheck();
    virtual void SaveDeviceUpdate();

    SStateStatus m_aStateStatus[3]; // 0x80
    EState m_eState; // 0xbc
    float m_fStateElapsedTime; // 0xc0
    int m_iStatus; // 0xc4
    zstring m_sWindow; // 0xc8
    zstring m_sScene; // 0xd4
    zstring m_sReplayScene; // 0xe0
    int m_iFrameCount; // 0xec
    IHM3SaveInterface *m_pSaveInterface; // 0xf0
    bool m_bPushWindowOnStack; // 0xf4
    bool m_bComplete; // 0xf5
    bool m_bInitCheck; // 0xf6
};

class ZEnumerateProfiles : public ZLoadSaveStateMachine {
public:
    virtual void InitCheck();
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    bool HandleStatus(int iStatus);

    zstring m_sMCNotAvailableMenu; // 0xf8
    zstring m_sMCUnformattedMenu; // 0x104
    zstring m_sNoSaveDataMenu; // 0x110
    zstring m_sLoadErrorMenu; // 0x11c
};

class ZSaveProfile : public ZLoadSaveStateMachine {
public:
    ZSaveProfile();
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sSaveErrorMenu; // 0xf8
    bool m_bNewProfile; // 0x104
};

class ZNewProfileCheck : public ZLoadSaveStateMachine {
public:
    ZNewProfileCheck();
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void InitCheck();
    virtual void SaveDeviceUpdate();

private:
    bool HandleStatus(int iStatus);

    zstring m_sMCUnformmattedMenu; // 0xf8
    zstring m_sMCNotAvailableMenu; // 0x104
    zstring m_sInsufficientSpaceMenu; // 0x110
    zstring m_sProfileExistsMenu; // 0x11c
    zstring m_sSaveErrorMenu; // 0x128
    zstring m_sNoAvailableProfilesMenu; // 0x134
};

class ZDeleteProfile : public ZLoadSaveStateMachine {
public:
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sDeleteErrorMenu; // 0xf8
};

class ZLoadProfile : public ZLoadSaveStateMachine {
public:
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void Complete();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sLoadErrorMenu; // 0xf8
    zstring m_sCorruptDataMenu; // 0x104
};

class ZGUISaveGame : public ZLoadSaveStateMachine {
public:
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void Complete();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sSaveErrorMenu; // 0xf8
};

class ZSaveCheck : public ZLoadSaveStateMachine {
public:
    ZSaveCheck();
    virtual void InitCheck();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual bool DoStateAction(EState eState, bool bInit);

private:
    zstring m_sMCNotAvailableMenu; // 0xf8
    zstring m_sWriteSaveDataMenu; // 0x104
    zstring m_sOverwriteSaveDataMenu; // 0x110
    zstring m_sCreateNewProfileMenu; // 0x11c
    bool m_bEnumerateGames; // 0x128
};

class ZGUILoadGame : public ZLoadSaveStateMachine {
public:
    virtual bool DoStateAction(EState eState, bool bInit);
};

class ZLoadGameCheck : public ZLoadSaveStateMachine {
public:
    ZLoadGameCheck();
    virtual void InitCheck();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual bool DoStateAction(EState eState, bool bInit);

private:
    bool HandleStatus(int iStatus);

    zstring m_sMCNotAvailableMenu; // 0xf8
    zstring m_sNoProfileMenu; // 0x104
    zstring m_sMCUnformattedMenu; // 0x110
    zstring m_sDataCorruptMenu; // 0x11c
    zstring m_sNoSaveDataPresetMenu; // 0x128
};

class ZFormatMC : public ZLoadSaveStateMachine {
public:
    ZFormatMC();
    virtual bool DoStateAction(EState eState, bool bInit);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sFormatSuccessMenu; // 0xf8
    zstring m_sFormatFailureMenu; // 0x104
    bool m_bSuccess; // 0x110
};

class ZBootCheck2 : public ZLoadSaveStateMachine {
public:
    virtual bool DoStateAction(EState eState, bool bInit);

private:
    int m_iStatus; // 0xf8
};

class ZBootCheck : public ZTextBlock {
public:
    ZBootCheck();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);

private:
    int m_iStatus; // 0x80
    zstring m_sNoMCMessage; // 0x84
    zstring m_sInsufficientSpaceMessage; // 0x90
    zstring m_sNextWindow; // 0x9c
};

class ZCreateProfile : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sEmptyProfileNameMenu; // 0x94
    zstring m_sWindow; // 0xa0
};

class ZEnterProfileName : public ZGUIEdit {
public:
    ZEnterProfileName();
    virtual void Done();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);

private:
    zstring m_sCreateProfileMenu; // 0x240
    zstring m_sEmptyProfileNameMenu; // 0x24c
    bool m_bGotReturn; // 0x258
};

class ZEnterProfileNameConsole : public ZGUIVirtualKeyboard {
public:
    ZEnterProfileNameConsole();
    virtual ~ZEnterProfileNameConsole();
    virtual void Done(ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sNextMenu; // 0x4dc
    zstring m_sEmptyProfileNameMenu; // 0x4e8
    bool m_bPushOnStack; // 0x4f4
};

class ZOnMCChange : public ZOpenWindow {
public:
    ZOnMCChange();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void Update(bool bPushed);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Invalidate();

private:
    bool m_bOnRemoval; // 0xb1
    zstring m_sRecheckMenu; // 0xb4
};

class ZResetMCChange : public ZOpenWindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZForceDeviceCheck : public ZOpenWindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

void RemoveSpaceFromBack(zstring &sString);

typedef char check_sstatestatus_size[(sizeof(void *) != 4 || (sizeof(ZLoadSaveStateMachine::SStateStatus) == 0x14)) ? 1 : -1];
typedef char check_zloadsavestatemachine_size[(sizeof(void *) != 4 || (sizeof(ZLoadSaveStateMachine) == 0xf8)) ? 1 : -1];
typedef char check_zenumerateprofiles_size[(sizeof(void *) != 4 || (sizeof(ZEnumerateProfiles) == 0x128)) ? 1 : -1];
typedef char check_zsaveprofile_size[(sizeof(void *) != 4 || (sizeof(ZSaveProfile) == 0x108)) ? 1 : -1];
typedef char check_znewprofilecheck_size[(sizeof(void *) != 4 || (sizeof(ZNewProfileCheck) == 0x140)) ? 1 : -1];
typedef char check_zdeleteprofile_size[(sizeof(void *) != 4 || (sizeof(ZDeleteProfile) == 0x104)) ? 1 : -1];
typedef char check_zloadprofile_size[(sizeof(void *) != 4 || (sizeof(ZLoadProfile) == 0x110)) ? 1 : -1];
typedef char check_zguisavegame_size[(sizeof(void *) != 4 || (sizeof(ZGUISaveGame) == 0x104)) ? 1 : -1];
typedef char check_zsavecheck_size[(sizeof(void *) != 4 || (sizeof(ZSaveCheck) == 0x12c)) ? 1 : -1];
typedef char check_zguiloadgame_size[(sizeof(void *) != 4 || (sizeof(ZGUILoadGame) == 0xf8)) ? 1 : -1];
typedef char check_zloadgamecheck_size[(sizeof(void *) != 4 || (sizeof(ZLoadGameCheck) == 0x134)) ? 1 : -1];
typedef char check_zformatmc_size[(sizeof(void *) != 4 || (sizeof(ZFormatMC) == 0x114)) ? 1 : -1];
typedef char check_zbootcheck2_size[(sizeof(void *) != 4 || (sizeof(ZBootCheck2) == 0xfc)) ? 1 : -1];
typedef char check_zbootcheck_size[(sizeof(void *) != 4 || (sizeof(ZBootCheck) == 0xa8)) ? 1 : -1];
typedef char check_zcreateprofile_size[(sizeof(void *) != 4 || (sizeof(ZCreateProfile) == 0xac)) ? 1 : -1];
typedef char check_zenterprofilename_size[(sizeof(void *) != 4 || (sizeof(ZEnterProfileName) == 0x25c)) ? 1 : -1];
typedef char check_zenterprofilenameconsole_size[(sizeof(void *) != 4 || (sizeof(ZEnterProfileNameConsole) == 0x4f8)) ? 1 : -1];
typedef char check_zonmcchange_size[(sizeof(void *) != 4 || (sizeof(ZOnMCChange) == 0xc0)) ? 1 : -1];
typedef char check_zresetmcchange_size[(sizeof(void *) != 4 || (sizeof(ZResetMCChange) == 0xb4)) ? 1 : -1];
typedef char check_zforcedevicecheck_size[(sizeof(void *) != 4 || (sizeof(ZForceDeviceCheck) == 0xb4)) ? 1 : -1];

#endif

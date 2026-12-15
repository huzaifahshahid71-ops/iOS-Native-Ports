#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3NAVIGATORS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3NAVIGATORS_H

#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/zwindows/xmlinterface/elements/guitoggle.h"
#include "engine/zwindows/xmlinterface/elements/xmlframe.h"
#include "hitman3/characters/hm3itemtype.h"
#include "engine/zwindows/xmlinterface/elements/textblock.h"
#include "engine/zwindows/xmlinterface/elements/graphic.h"

void UpdateIndicator();

class ZGuiNoterietyIndicator : public ZXMLFrame {
public:
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void CalcValue();
    void CalcNoterietyIndicator(bool bBribeCivi, bool bBribePolice, bool bBribeNew);
};

typedef char check_zguinoterietyindicator_size[(sizeof(void *) != 4 || (sizeof(ZGuiNoterietyIndicator) == 0x80)) ? 1 : -1];

class ZLevelPerformanceNoise : public ZGraphic {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    int m_iPos;
};

typedef char check_zlevelperformancenoise_size[(sizeof(void *) != 4 || (sizeof(ZLevelPerformanceNoise) == 0x88)) ? 1 : -1];

class ZLevelPerformanceViolence : public ZGraphic {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    int m_iPos;
};

typedef char check_zlevelperformanceviolence_size[(sizeof(void *) != 4 || (sizeof(ZLevelPerformanceViolence) == 0x88)) ? 1 : -1];

class ZPostMissionTextBlock : public ZTextBlock {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void SetText();

private:
    zstring m_sID;
};

typedef char check_zpostmissiontextblock_size[(sizeof(void *) != 4 || (sizeof(ZPostMissionTextBlock) == 0x8c)) ? 1 : -1];

class ZNavigatorGeneric : public ZNavigator {
public:
    void readParams(const char **atts, ZMenuElements *pMenuElements);
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);

private:
    zstring m_sID;
};

class ZLoadScene : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);
    bool Use();

protected:
    zstring m_sSceneName;
};

class ZQuitLevel : public ZLoadScene {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZLoadSceneReplay : public ZLoadScene {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sReplayScene;
};

class ZLoadSceneUncomplete : public ZLoadScene {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZStartMission : public ZLoadScene {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZLaunchDemo : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZDemoStartTraining : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZSelectController : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZContinueToNextMission : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZBribesNavigator : public ZNavigator {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZCheckForNonConcealableWeapons : public ZStartMission {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sWindow;
};

class ZEnterGame : public ZOpenWindow {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sRequiresProfileMenu;
};

class ZSetDifficultyLevel : public ZOpenWindow {
public:
    ZSetDifficultyLevel();
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);
    const char *GetWindow();

private:
    int m_iDifficultyLevel;
    zstring m_sDifficultyInfoWindow;
};

class ZSignOutProfile : public ZOpenWindow {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZResetActiveController : public ZSignOutProfile {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZLevelCompletedBeforeLoadNextScene : public ZOpenWindow {
public:
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZCompleteMission : public ZNavigator {
public:
    ZCompleteMission();
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void Update(bool bPushed);
    void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    float m_fFadeUpTime;
    float m_fElapsedTime;
};

class ZOpenUpgradeScreen : public ZOpenWindow {
public:
    ZOpenUpgradeScreen() : m_eItemType(eHM3NoType) {}
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);
    void SetText();

private:
    EHM3ItemType m_eItemType;
};

class ZPressStart : public ZOpenWindow {
public:
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

class ZSaveLoadDisable : public ZOpenWindow {
public:
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

class ZLimitSaves : public ZSaveLoadDisable {
public:
    ZLimitSaves();
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    zstring m_sLimitSaveDialog;
    bool m_bLoadDisable;
};

class ZGuiVoiceIndicator : public ZXMLFrame {
public:
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void Update(bool bPushed);
    void ReleaseResources(ZResourceManager *pResourceManager);

private:
    uint16 m_uiBarWidth;
};

class ZGuiToggleBribesCivi : public ZGUIToggle {
public:
    bool IsActive() { return m_bActive; }
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void Update(bool bPushed);
    void OptionChanged();
    void FocusUpdate();
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void SetActive(bool bActive);

private:
    zstring m_sID;
    bool m_bOwnSetup;
    bool m_bFirstUpdate;
};

class ZGuiToggleBribesPolice : public ZGUIToggle {
public:
    bool IsActive() { return m_bActive; }
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void Update(bool bPushed);
    void OptionChanged();
    void FocusUpdate();
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void SetActive(bool bActive);

private:
    zstring m_sID;
    bool m_bOwnSetup;
    bool m_bFirstUpdate;
};

class ZGuiToggleBribesIdentity : public ZGUIToggle {
public:
    ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    void Update(bool bPushed);
    void FocusUpdate();
    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void SetActive(bool bActive);
    void OptionChanged();

private:
    zstring m_sID;
    bool m_bOwnSetup;
    bool m_bFirstUpdate;
};

void LoadNextScene(const char *pszSceneName);

typedef char check_znavigatorgeneric_size[(sizeof(void *) != 4 || (sizeof(ZNavigatorGeneric) == 0xa0)) ? 1 : -1];
typedef char check_zloadscene_size[(sizeof(void *) != 4 || (sizeof(ZLoadScene) == 0xa0)) ? 1 : -1];
typedef char check_zloadscenereplay_size[(sizeof(void *) != 4 || (sizeof(ZLoadSceneReplay) == 0xac)) ? 1 : -1];
typedef char check_zcheckfornonconcealableweapons_size[(sizeof(void *) != 4 || (sizeof(ZCheckForNonConcealableWeapons) == 0xac)) ? 1 : -1];
typedef char check_zentergame_size[(sizeof(void *) != 4 || (sizeof(ZEnterGame) == 0xc0)) ? 1 : -1];
typedef char check_zsetdifficultylevel_size[(sizeof(void *) != 4 || (sizeof(ZSetDifficultyLevel) == 0xc4)) ? 1 : -1];
typedef char check_zsignoutprofile_size[(sizeof(void *) != 4 || (sizeof(ZSignOutProfile) == 0xb4)) ? 1 : -1];
typedef char check_zlevelcompletedbeforeloadnextscene_size[(sizeof(void *) != 4 || (sizeof(ZLevelCompletedBeforeLoadNextScene) == 0xb4)) ? 1 : -1];
typedef char check_zopenupgradescreen_size[(sizeof(void *) != 4 || (sizeof(ZOpenUpgradeScreen) == 0xb8)) ? 1 : -1];
typedef char check_zcompletemission_size[(sizeof(void *) != 4 || (sizeof(ZCompleteMission) == 0x9c)) ? 1 : -1];
typedef char check_zlimitsaves_size[(sizeof(void *) != 4 || (sizeof(ZLimitSaves) == 0xc4)) ? 1 : -1];
typedef char check_zguivoiceindicator_size[(sizeof(void *) != 4 || (sizeof(ZGuiVoiceIndicator) == 0x84)) ? 1 : -1];
typedef char check_zguitogglebribescivi_size[(sizeof(void *) != 4 || (sizeof(ZGuiToggleBribesCivi) == 0xc8)) ? 1 : -1];
typedef char check_zguitogglebribespolice_size[(sizeof(void *) != 4 || (sizeof(ZGuiToggleBribesPolice) == 0xc8)) ? 1 : -1];
typedef char check_zguitogglebribesidentity_size[(sizeof(void *) != 4 || (sizeof(ZGuiToggleBribesIdentity) == 0xc8)) ? 1 : -1];

#endif

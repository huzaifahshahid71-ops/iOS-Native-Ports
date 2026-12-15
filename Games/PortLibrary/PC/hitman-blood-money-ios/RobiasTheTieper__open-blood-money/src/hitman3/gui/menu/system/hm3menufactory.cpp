// hm3savebase.h supplies the 12-byte std::vector layout this unit needs; skip
// the duplicate stub in standardwindow.h.
#define OPENBLOOD_STANDARDWINDOW_VECTOR
#include "hitman3/gui/menu/system/hm3menufactory.h"
#include "hitman3/gui/menu/elements/loadsaveinterfaces.h"
#include "hitman3/gui/menu/elements/loadsave.h"
#include "hitman3/gui/menu/elements/optionsinterfaces.h"
#include "hitman3/gui/menu/elements/levellist.h"
#include "hitman3/gui/menu/elements/hm3navigators.h"
#include "hitman3/gui/menu/elements/hm3textblocks.h"
#include "hitman3/gui/menu/elements/briefingmenu.h"
#include "hitman3/gui/menu/elements/cameracontrols.h"
#include "hitman3/gui/menu/elements/hm3graphic.h"
#include "hitman3/gui/menu/elements/hm3toggleoption.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/gui/menu/elements/listbox.h"
#include "hitman3/gui/menu/elements/textcredits.h"
#include "hitman3/gui/menu/elements/textslider.h"
#include "hitman3/gui/menu/elements/upgradeinfo.h"
#include "hitman3/gui/menu/elements/weapondetails.h"
#include "hitman3/gui/menu/elements/weaponselector.h"
#include "hitman3/gui/menu/elements/weaponupgradeselector.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/menu/windows/windowonlinemissiondebrief.h"
#include "hitman3/gui/menu/windows/briefingstandalone.h"
#include "openblood/crt.h"

// 0x003d6530: ZHM3MenuFactory::ZHM3MenuFactory (240 bytes)
ZHM3MenuFactory::ZHM3MenuFactory() {
    m_pProfileList = new ZProfileList();
    m_pLoadGameList = new ZLoadGameList();
    m_pSaveGameList = new ZSaveGameList();
    m_pButtonConfigurationList = new ZButtonConfigurationList();
    m_pOnlineLevelStats = new ZOnlineLevelStats();
    m_pLevelList = new ZLevelList();
}

// 0x003d6620: ZHM3MenuFactory::~ZHM3MenuFactory (180 bytes)
ZHM3MenuFactory::~ZHM3MenuFactory() {
    delete m_pProfileList;
    delete m_pLoadGameList;
    delete m_pSaveGameList;
    delete m_pButtonConfigurationList;
    delete m_pLevelList;
}

// 0x003d66d4: ZHM3MenuFactory::GetListDataInterface (212 bytes)
ZListDataInterface *ZHM3MenuFactory::GetListDataInterface(const char *pszName) {
    if (strcmp("ZOnlineLevelStats", pszName) == 0)
        return m_pOnlineLevelStats;
    if (strcmp(pszName, "ProfileList") == 0)
        return m_pProfileList;
    if (strcmp(pszName, "LoadGameList") == 0)
        return m_pLoadGameList;
    if (strcmp(pszName, "SaveGameList") == 0)
        return m_pSaveGameList;
    if (strcmp(pszName, "ButtonConfigurationList") == 0)
        return m_pButtonConfigurationList;
    if (strcmp(pszName, "LevelList") == 0)
        return m_pLevelList;
    return 0;
}

// 0x003d67a8: ZHM3MenuFactory::GetTableDataInterface (8 bytes)
ITableDataInterface *ZHM3MenuFactory::GetTableDataInterface(const char *pszName) {
    return 0;
}

// 0x003d67b0: ZHM3MenuFactory::WindowFactory (160 bytes)
IWindowInterface *ZHM3MenuFactory::WindowFactory(const char *pszType, ZMenuElements *pMenuElements) {
    if (strcmp(pszType, "WindowOnlineMissionDebrief") == 0)
        return new ZWindowOnlineMissionDebrief(pMenuElements);
    if (strcmp(pszType, "BriefingStandalone") == 0)
        return new ZBriefingStandalone(pMenuElements);
    return 0;
}

// 0x003d6850: ZHM3MenuFactory::GUIElementFactory (5612 bytes)
IGUIElement *ZHM3MenuFactory::GUIElementFactory(const char *pszType) {
    if (strcmp(pszType, "ZNavigatorGeneric") == 0)
        return new ZNavigatorGeneric();
    if (strcmp(pszType, "ZTextBlockGeneric") == 0)
        return new ZTextBlockGeneric();
    if (strcmp(pszType, "ZGuiVoiceIndicator") == 0)
        return new ZGuiVoiceIndicator();
    if (strcmp(pszType, "ZGuiNoterietyIndicator") == 0)
        return new ZGuiNoterietyIndicator();
    if (strcmp(pszType, "ZGuiToggleBribesCivi") == 0)
        return new ZGuiToggleBribesCivi();
    if (strcmp(pszType, "ZGuiToggleBribesPolice") == 0)
        return new ZGuiToggleBribesPolice();
    if (strcmp(pszType, "ZGuiToggleBribesIdentity") == 0)
        return new ZGuiToggleBribesIdentity();
    if (strcmp(pszType, "ZPostMissionTextBlock") == 0)
        return new ZPostMissionTextBlock();
    if (strcmp(pszType, "ZBribesNavigator") == 0)
        return new ZBribesNavigator();
    if (strcmp(pszType, "ZLevelPerformanceViolence") == 0)
        return new ZLevelPerformanceViolence();
    if (strcmp(pszType, "ZLevelPerformanceNoise") == 0)
        return new ZLevelPerformanceNoise();
    if (strcmp(pszType, "ZMissionBreakDown") == 0)
        return new ZMissionBreakDown();
    if (strcmp(pszType, "MissionCompleted") == 0)
        return new ZMissionCompleted();
    if (strcmp(pszType, "Header") == 0)
        return new ZHeader();
    if (strcmp(pszType, "ProfileName") == 0)
        return new ZProfileName();
    if (strcmp(pszType, "ReplayBriefing") == 0)
        return new ZReplayBriefing();
    if (strcmp(pszType, "LoadScene") == 0)
        return new ZLoadScene();
    if (strcmp(pszType, "Objectives") == 0)
        return new ZHM3Objectives();
    if (strcmp(pszType, "ObjectivesBrief") == 0)
        return new ZHM3ObjectivesBrief();
    if (strcmp(pszType, "InfoList") == 0)
        return new ZHM3InfoList();
    if (strcmp(pszType, "BriefingDetailButton") == 0)
        return new ZHM3BriefingDetailButton();
    if (strcmp(pszType, "BriefingDetail") == 0)
        return new ZHM3BriefingDetail();
    if (strcmp(pszType, "DetailDown") == 0)
        return new ZHM3DetailDown();
    if (strcmp(pszType, "DetailUp") == 0)
        return new ZHM3DetailUp();
    if (strcmp(pszType, "TrainingInfo") == 0)
        return new ZHM3TrainingInfo();
    if (strcmp(pszType, "HintButton") == 0)
        return new ZHM3HintButton();
    if (strcmp(pszType, "HintDetail") == 0)
        return new ZHM3HintDetail();
    if (strcmp(pszType, "OpenHint") == 0)
        return new ZHM3OpenHint();
    if (strcmp(pszType, "DianaSpeech") == 0)
        return new ZHM3DianaSpeech();
    if (strcmp(pszType, "Inventory") == 0)
        return new ZHM3InventoryMenu();
    if (strcmp(pszType, "TrainingNext") == 0)
        return new ZHM3TrainingNext();
    if (strcmp(pszType, "TrainingPrev") == 0)
        return new ZHM3TrainingPrev();
    if (strcmp(pszType, "NewButton") == 0)
        return new ZNewButton();
    if (strcmp(pszType, "DefaultButton") == 0)
        return new ZDefaultButton();
    if (strcmp(pszType, "ShowVar") == 0)
        return new ZShowVar();
    if (strcmp(pszType, "ListBox") == 0)
        return new ZListBox();
    if (strcmp(pszType, "SelectedWeapons") == 0)
        return new ZSelectedWeapons();
    if (strcmp(pszType, "WeaponSelector") == 0)
        return new ZWeaponSelector();
    if (strcmp(pszType, "PressStart") == 0)
        return new ZPressStart();
    if (strcmp(pszType, "GeneralTextBlock") == 0)
        return new ZGeneralTextBlock();
    if (strcmp(pszType, "Stat.ValueString") == 0)
        return new ZMenuStatValueString();
    if (strcmp(pszType, "SelectController") == 0)
        return new ZSelectController();
    if (strcmp(pszType, "SaveGameSizeTextBlock") == 0)
        return new ZSaveGameSizeTextBlock();
    if (strcmp(pszType, "BackgroundCameraClear") == 0)
        return new ZBackgroundCameraClear();
    if (strcmp(pszType, "ZContinueToNextMission") == 0)
        return new ZContinueToNextMission();
    if (strcmp(pszType, "WeaponUpgradeSelector") == 0)
        return new ZWeaponUpgradeSelector();
    if (strcmp(pszType, "ItemUpgradeSelector") == 0)
        return new ZItemUpgradeSelector();
    if (strcmp(pszType, "UpgradeInfo") == 0)
        return new ZUpgradeInfo();
    if (strcmp(pszType, "ZTextSliderGeneric") == 0)
        return new ZTextSliderGeneric();
    if (strcmp(pszType, "TextSlider") == 0)
        return new ZTextSlider();
    if (strcmp(pszType, "TextCredits") == 0)
        return new ZTextCredits();
    if (strcmp(pszType, "StartMission") == 0)
        return new ZStartMission();
    if (strcmp(pszType, "OpenUpgradeScreen") == 0)
        return new ZOpenUpgradeScreen();
    if (strcmp(pszType, "BuildID") == 0)
        return new ZBuildID();
    if (strcmp(pszType, "EnumerateProfiles") == 0)
        return new ZEnumerateProfiles();
    if (strcmp(pszType, "CreateProfile") == 0)
        return new ZCreateProfile();
    if (strcmp(pszType, "EnterProfileName") == 0)
        return new ZEnterProfileName();
    if (strcmp(pszType, "EnterProfileNameConsole") == 0)
        return new ZEnterProfileNameConsole();
    if (strcmp(pszType, "SaveProfile") == 0)
        return new ZSaveProfile();
    if (strcmp(pszType, "SetDifficultyLevel") == 0)
        return new ZSetDifficultyLevel();
    if (strcmp(pszType, "LoadProfile") == 0)
        return new ZLoadProfile();
    if (strcmp(pszType, "NewProfileCheck") == 0)
        return new ZNewProfileCheck();
    if (strcmp(pszType, "SaveGame") == 0)
        return new ZGUISaveGame();
    if (strcmp(pszType, "LoadGame") == 0)
        return new ZGUILoadGame();
    if (strcmp(pszType, "WeaponDetails") == 0)
        return new ZWeaponDetails();
    if (strcmp(pszType, "ResetWeaponDetails") == 0)
        return new ZResetWeaponDetails();
    if (strcmp(pszType, "BuyUpgrade") == 0)
        return new ZBuyUpgrade();
    if (strcmp(pszType, "BootCheck") == 0)
        return new ZBootCheck();
    if (strcmp(pszType, "OnMCChange") == 0)
        return new ZOnMCChange();
    if (strcmp(pszType, "FormatMC") == 0)
        return new ZFormatMC();
    if (strcmp(pszType, "ProfileTextBlock") == 0)
        return new ZProfileTextBlock();
    if (strcmp(pszType, "MaxProfileTextBlock") == 0)
        return new ZMaxProfileTextBlock();
    if (strcmp(pszType, "MissingSpaceGameSizeTextBlock") == 0)
        return new ZMissingSpaceGameSizeTextBlock();
    if (strcmp(pszType, "DeleteProfile") == 0)
        return new ZDeleteProfile();
    if (strcmp(pszType, "SaveGameTextBlock") == 0)
        return new ZSaveGameTextBlock();
    if (strcmp(pszType, "DemoStartTraining") == 0)
        return new ZDemoStartTraining();
    if (strcmp(pszType, "SaveLoadDisable") == 0)
        return new ZSaveLoadDisable();
    if (strcmp(pszType, "SaveCheck") == 0)
        return new ZSaveCheck();
    if (strcmp(pszType, "LoadGameCheck") == 0)
        return new ZLoadGameCheck();
    if (strcmp(pszType, "ResetMCChange") == 0)
        return new ZResetMCChange();
    if (strcmp(pszType, "EnterGame") == 0)
        return new ZEnterGame();
    if (strcmp(pszType, "LimitSaves") == 0)
        return new ZLimitSaves();
    if (strcmp(pszType, "SaveGameCountTextBlock") == 0)
        return new ZSaveGameCountTextBlock();
    if (strcmp(pszType, "LimitSaveGameTextBlock") == 0)
        return new ZLimitSaveGameTextBlock();
    if (strcmp(pszType, "QuitLevel") == 0)
        return new ZQuitLevel();
    if (strcmp(pszType, "CheckForNonConcealableWeapons") == 0)
        return new ZCheckForNonConcealableWeapons();
    if (strcmp(pszType, "SignOutProfile") == 0)
        return new ZSignOutProfile();
    if (strcmp(pszType, "GraphicTier") == 0)
        return new ZGraphicTier();
    if (strcmp(pszType, "ForceDeviceCheck") == 0)
        return new ZForceDeviceCheck();
    if (strcmp(pszType, "LevelCompletedBeforeLoadNextScene") == 0)
        return new ZLevelCompletedBeforeLoadNextScene();
    if (strcmp(pszType, "LoadSceneReplay") == 0)
        return new ZLoadSceneReplay();
    if (strcmp(pszType, "LoadSceneUncomplete") == 0)
        return new ZLoadSceneUncomplete();
    if (strcmp(pszType, "ResetActiveController") == 0)
        return new ZResetActiveController();
    if (strcmp(pszType, "FadeGraphic") == 0)
        return new ZFadeGraphic();
    if (strcmp(pszType, "CompleteMission") == 0)
        return new ZCompleteMission();
    if (strcmp(pszType, "HM3ToggleOption") == 0)
        return new ZHM3ToggleOption();
    if (strcmp(pszType, "LaunchDemo") == 0)
        return new ZLaunchDemo();
    return 0;
}

// 0x0046c024: ZMissionCompleted::Click (60 bytes)
void ZMissionCompleted::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        GetHM3GameData()->GetLevelControl()->MissionCompleted();
    }
}

// 0x0046c060: ZLoadGameCheck::ZLoadGameCheck (88 bytes)
ZLoadGameCheck::ZLoadGameCheck() {
}


// Quick save and quick load (always enabled; bind keys under Settings -> Buttons).
// A quick save bypasses the difficulty's save limit and is stored inside the
// active profile's <profilename>.obmprofile.json (under "quicksave"), so it
// never overwrites one of the three pause-menu save slots.

#include "hitman3/gui/_sdl/quicksavesdl.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/gui/_sdl/savestreamsdl.h"
#include "hitman3/gui/saveps2.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/serializerlib/streambase.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;

// Standard C++ protected-member accessor so quick load can suppress
// ZHM3GameData::PreFrameUpdate's "LoadSuccessMenu" popup without modifying src/.
struct ZGameDataQuickLoadAccess : public ZGameData {
    static void ClearJustLoaded(ZGameData *pData)
    {
        pData->*(&ZGameDataQuickLoadAccess::m_bGameJustLoaded) = false;
    }
};

static TPlacementStorage<ZLoadGameInfoPS2> s_LoadGameInfo;
static bool s_bSaveKeyDown;
static bool s_bLoadKeyDown;
static bool s_bHasQuickSave;
// Cleared on the first frame after a quick load's NukeAndRestart so the modal
// "Game Loaded" popup (LoadSuccessMenu) does not pause gameplay.
static bool s_bSuppressNextLoadPopup;
// A mod's request (QuickSaveRequest): 0 none, 1 save, 2 load.
static int32 s_lRequest;
static int32 s_lRequestSlot;
static char s_szRequestName[OBM_SAVE_SLOT_NAME_MAX];

static void ShowMessage(const char *pszText)
{
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD)
        pOSD->AddHint(pszText, false, false, OSDELEM_ALL, false, 0);
}

// Gameplay in a mission, as the pause menu's save allows it: not in the hideout
// or the final mission, with no menu, map, movie or cut sequence over it.
static bool CanQuickSave()
{
    if (!g_pEngineData || !g_pGameData || !g_pGameData->GetMenuElements())
        return false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman || pHitman->IsDead() || pHitman->IsInCutsequence() || g_pSysInterface->m_bMoviePlaying)
        return false;
    ZXMLGUISystem *pXMLGUISystem = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    if (pXMLGUISystem && pXMLGUISystem->GetNumOfWindows() > 0)
        return false;
    ZGui *pGUI = GetHM3GameData()->GetGUI();
    if (pGUI && pGUI->IsMapOpen())
        return false;
    const char *pszScene = g_pEngineData->GetSceneName();
    if (pszScene && stristr(pszScene, "HideOut"))
        return false;
    const char *pszLevel = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName();
    return !pszLevel || strcmp(pszLevel, "M13") != 0;
}

static void QuickSave()
{
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZMemOutputStream Control;
    ZMemOutputStream Data;
    g_pEngineData->SaveGame(Control, Data);
    const bool bFits = !Control.Error() && !Data.Error() && SaveStreamsFitLoadBuffers(Control.Size(), Data.Size());
    const bool bSaved = bFits &&
        SaveQuickSaveWrite(Control.Data(), Control.Size(), Data.Data(), Data.Size(), pLevelLinking->GetCurrentLevelNum(),
            pLevelLinking->GetCurrentLevelName());
    s_bHasQuickSave = s_bHasQuickSave || bSaved;
    SDL_Log("quick save: %s", bSaved ? "saved" : "failed");
    ShowMessage(bSaved ? "AllLevels/Interface/SaveLoad/ProgressSaved" : "AllLevels/Interface/SaveLoad/SaveFailed");
}

static bool QuickLoad()
{
    char szControlUri[128];
    char szDataUri[128];
    if (!SaveQuickSaveLoad(szControlUri, sizeof(szControlUri), szDataUri, sizeof(szDataUri)))
        return false;
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (pSaveInterface)
        pSaveInterface->KeepSave();
    ZLoadGameInfoPS2 *pInfo = new (s_LoadGameInfo.Address()) ZLoadGameInfoPS2;
    pInfo->SetFilenames(szControlUri, szDataUri);
    SDL_Log("quick load");
    s_bSuppressNextLoadPopup = true;
    g_pEngineData->LoadGame();
    return true;
}

static IHM3SaveInterface *SaveInterface()
{
    return static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
}

static bool SlotLoadable(int32 lSlot)
{
    SObmSaveSlotInfo aSlots[8];
    const int32 lCount = SaveSlotList(aSlots, 8);
    return lSlot >= 0 && lSlot < lCount && aSlots[lSlot].bLoadable;
}

static void SlotSave(int32 lSlot)
{
    IHM3SaveInterface *pSaveInterface = SaveInterface();
    if (!pSaveInterface)
        return;
    SaveSetNextSlotName(s_szRequestName);
    pSaveInterface->SetSaveGameSlot(lSlot);
    const bool bSaved = pSaveInterface->SaveGame(false) == IHM3SaveInterface::SUCCESS;
    if (bSaved)
        pSaveInterface->IncNumOfSaves();
    SDL_Log("save slot %d: %s", static_cast<int>(lSlot + 1), bSaved ? "saved" : "failed");
    ShowMessage(bSaved ? "AllLevels/Interface/SaveLoad/ProgressSaved" : "AllLevels/Interface/SaveLoad/SaveFailed");
}

static bool SlotLoad(int32 lSlot)
{
    IHM3SaveInterface *pSaveInterface = SaveInterface();
    if (!pSaveInterface || !SlotLoadable(lSlot))
        return false;
    pSaveInterface->SetSaveGameSlot(lSlot);
    SDL_Log("load slot %d", static_cast<int>(lSlot + 1));
    s_bSuppressNextLoadPopup = true;
    if (pSaveInterface->LoadGame(false) == IHM3SaveInterface::SUCCESS)
        return true;
    s_bSuppressNextLoadPopup = false;
    return false;
}

void QuickSaveRequestSlot(int32 lSlot, bool bLoad, const char *pszName)
{
    s_lRequest = bLoad ? 4 : 3;
    s_lRequestSlot = lSlot;
    SDL_strlcpy(s_szRequestName, pszName ? pszName : "", sizeof(s_szRequestName));
}

static bool ActionKeyPressed(int32 lAction, bool *pbWasDown)
{
    const bool bDown = InputActionHeld(lAction);
    const bool bPressed = bDown && !*pbWasDown;
    *pbWasDown = bDown;
    return bPressed;
}

void QuickSaveRequest(bool bLoad)
{
    s_lRequest = bLoad ? 2 : 1;
}

bool QuickSaveAllowed()
{
    return CanQuickSave();
}

bool QuickSaveFrame()
{
    if (s_bSuppressNextLoadPopup && g_pGameData) {
        ZGameDataQuickLoadAccess::ClearJustLoaded(g_pGameData);
        s_bSuppressNextLoadPopup = false;
    }
    const int32 lRequest = s_lRequest;
    s_lRequest = 0;
    if (lRequest == 3 && CanQuickSave())
        SlotSave(s_lRequestSlot);
    if (lRequest == 4 && CanQuickSave() && SlotLoad(s_lRequestSlot))
        return true;
    bool bSave = ActionKeyPressed(INPUT_ACTION_QUICK_SAVE, &s_bSaveKeyDown) || lRequest == 1;
    bool bLoad = ActionKeyPressed(INPUT_ACTION_QUICK_LOAD, &s_bLoadKeyDown) || lRequest == 2;
    if (!(bSave || bLoad) || !CanQuickSave())
        return false;
    if (bSave) {
        QuickSave();
        return false;
    }
    return QuickLoad();
}

// Test hooks for the PC HUD and menu layout (pc_layout; docs/guide/enhancements.md,
// docs/development/pc-differences/gui-and-input.md). OPENBLOOD_PCLAYOUT_TEST=hud
// prepares the HUD elements the layout moves, so captures (OPENBLOOD_CAPTURE_DIR)
// show them with the setting on and off; an input script then opens the briefing,
// the inventory, the map and the options. Without the variable nothing here runs.
//
//   frame  60  three entries in the info history (they fill the briefing's info
//              list), one of them long enough to wrap;
//   frame 120  47 draws the first gun he carries, after the custom Silverballer
//              when he has none (the weapon display);
//   frame 150  health 70 % and the disguise bar at 60;
//   frame 300  the container menu of the scene's first item container, or of a
//              sniper case put down next to 47, with his items to place, for 200
//              frames;
//   frame 700  OPENBLOOD_PCLAYOUT_WINDOW, when set, lists windows of the scene's
//              menus to open, one every 250 frames (BriefingStandalone,
//              TrainingBriefing, SoundMenu).
#include "engine/debug/_sdl/pclayouttestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zstdobj.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/gui/menu/elements/briefingmenu.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/briefingcontrol.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

OBM_PRIVATE_MEMBER(PcLayoutDisguiseValue, ZOSD, float, m_fCurrentDisguiseValue);
OBM_PRIVATE_MEMBER(PcLayoutDisguiseGoal, ZOSD, float, m_fDisguiseValueGoal);
typedef ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> PcLayoutInfoHistory;
OBM_PRIVATE_MEMBER(PcLayoutHistory, ZInfoDisplay, PcLayoutInfoHistory, m_InfoHistory);

static const char s_szTrainingHeader[] = "HIDING BODIES";

// The training window's previous and next buttons keep the shown hint here.
struct PortTrainingHintIndex : ZHM3NextPrev {
    static void Set(int8 iIndex) { m_iCurrentIdx = iIndex; }
};

static const char *s_pszScenario;
static uint32 s_lHitmanFrames;

// The first gun in 47's inventory.
static ZItem *FindGun(ZHitman3 *pHitman)
{
    const REFTAB *pInventory = pHitman->GetInventory();
    if (!pInventory)
        return 0;
    RefRun Run;
    pInventory->RunInitNxtRef(&Run);
    for (REF rItem = pInventory->RunNxtRef(&Run); Run._RunPtr; rItem = pInventory->RunNxtRef(&Run)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
        if (!pGeom || !IsGeomType<ZItem>(pGeom))
            continue;
        const EHM3ItemType eType = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(pGeom));
        SDL_Log("pclayout test: inventory %s type %d", pGeom->Name(), static_cast<int>(eType));
        if (ZHM3ItemTool::IsShootingWeapon(eType))
            return pHitman->GetItemInInventory(eType);
    }
    return 0;
}

// The scene's first item container (a box or basket 47 can put items in).
static ZItemContainer *FindContainer()
{
    int32 lCount = 0;
    ZItemContainer *pFirst = 0;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (pGeom && IsGeomType<ZItemContainer>(pGeom)) {
            if (!pFirst)
                pFirst = static_cast<ZItemContainer *>(pGeom);
            lCount++;
        }
    }
    SDL_Log("pclayout test: %d item containers", lCount);
    return pFirst;
}

// A sniper case (an item container) on the ground next to 47, from the scene's
// template, when the scene has no container of its own.
static ZItemContainer *CreateSniperCase(ZHM3GameData *pData, ZHitman3 *pHitman)
{
    for (int32 i = 0; i < pData->GetNumItemTemplates(); i++) {
        ZGEOM *pGeom = pData->GetItemTemplate(i);
        if (!pGeom || !pGeom->Name() || ZHM3ItemTool::GetHM3Type(pGeom->Name()) != eHM3ContainerSuitcaseSniper01)
            continue;
        ZItem *pCase = static_cast<ZItemTemplate *>(pGeom)->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, true, true);
        if (!pCase)
            return 0;
        V3 vAt;
        vreset(vAt);
        pHitman->GetRootPoint(vAt);
        vAt[0] += 100.0f;
        pCase->SetWorldPosition(vAt);
        pCase->MakeActive();
        return IsGeomType<ZItemContainer>(pCase) ? static_cast<ZItemContainer *>(pCase) : 0;
    }
    return 0;
}

static void RunHud(ZHM3GameData *pData, ZHitman3 *pHitman, uint32 lFrame)
{
    ZOSD *pOsd = pData->GetOSD();
    if (lFrame == 60) {
        ZInfoDisplay *pInfo = pOsd->GetInfoDisplay();
        pInfo->AddInfo("The guards at the gate check everyone who enters.", 3.0f, false);
        pInfo->AddHint("Hide bodies in containers so that nobody finds them. A body left in the open alarms the guards, and an alarm closes the gate.", 3.0f, false, OSDELEM_ALL, false, 0);
        pInfo->AddWarning("You are trespassing.", 3.0f, false);
        // A text for the training window (header, newline, text) long enough to
        // fill several lines. Hints go to the history only once shown, so it is an info.
        pInfo->AddInfo("HIDING BODIES\nDrag a body to a container or a dark corner before anyone sees it. A guard who finds a body raises the alarm, and the alarm closes the gates and sends the guards to look for you.", 3.0f, false);
        SDL_Log("pclayout test: three info entries");
    } else if (lFrame == 110) {
        // The custom Silverballer when 47 carries no gun (M01's loadout has none).
        if (!FindGun(pHitman)) {
            ZItem *pGun = pHitman->AddItemToInventory(eHM3CustomHardballer, true);
            SDL_Log("pclayout test: no gun; added %s", pGun ? pGun->Name() : "nothing");
        }
    } else if (lFrame == 120) {
        ZItem *pGun = FindGun(pHitman);
        SDL_Log("pclayout test: gun %s", pGun ? pGun->Name() : "missing");
        if (pGun)
            pHitman->UseItem(pGun);
    } else if (lFrame == 150) {
        pOsd->SetHitpoints(70);
        pOsd->*OBM_PRIVATE(PcLayoutDisguiseValue) = 60.0f;
        pOsd->*OBM_PRIVATE(PcLayoutDisguiseGoal) = 60.0f;
        SDL_Log("pclayout test: health 70, disguise 60");
    } else if (lFrame == 300) {
        ZItemContainer *pContainer = FindContainer();
        if (!pContainer)
            pContainer = CreateSniperCase(pData, pHitman);
        SDL_Log("pclayout test: container %s", pContainer ? pContainer->Name() : "missing");
        // The menu lists only the items of 47's inventory the container can
        // hold (ZContainerMenu::CreatePlaceEntries); a sniper case holds the
        // custom sniper rifle, which M01's loadout lacks.
        if (pContainer && ZHM3ItemTool::GetHM3Type(pContainer) == eHM3ContainerSuitcaseSniper01 &&
            !pHitman->GetItemInInventory(eHM3CustomSniper)) {
            ZItem *pRifle = pHitman->AddItemToInventory(eHM3CustomSniper, true);
            SDL_Log("pclayout test: added %s for the sniper case", pRifle ? pRifle->Name() : "nothing");
        }
        if (pContainer)
            pOsd->ShowContainerMenu(true, true, pContainer);
    } else if (lFrame == 320 || lFrame == 450) {
        ZContainerMenu *pMenu = pOsd->GetContainerMenu();
        if (pMenu)
            SDL_Log("pclayout test: container menu open %d, %d entries, at (%.0f, %.0f)", pMenu->m_bMenuOpen ? 1 : 0, static_cast<int>(pMenu->m_ContainerEntrys.Count()), pMenu->m_fXPos, pMenu->m_fYPos);
    } else if (lFrame == 500) {
        pOsd->ShowContainerMenu(false, false, 0);
        SDL_Log("pclayout test: container menu closed");
    } else if (lFrame >= 700 && (lFrame - 700) % 250 == 0) {
        // The (lFrame - 700) / 250th name of the comma-separated list.
        const char *pszList = SDL_getenv("OPENBLOOD_PCLAYOUT_WINDOW");
        uint32 lIndex = (lFrame - 700) / 250;
        for (; pszList && pszList[0] && lIndex; lIndex--) {
            pszList = SDL_strchr(pszList, ',');
            if (pszList)
                pszList++;
        }
        if (!pszList || !pszList[0] || !pData->GetMenuElements() || !pData->GetMenuElements()->GetXMLGUISystem())
            return;
        char szWindow[64];
        const char *pszEnd = SDL_strchr(pszList, ',');
        size_t lLength = pszEnd ? static_cast<size_t>(pszEnd - pszList) : SDL_strlen(pszList);
        if (lLength >= sizeof(szWindow))
            lLength = sizeof(szWindow) - 1;
        SDL_memcpy(szWindow, pszList, lLength);
        szWindow[lLength] = 0;
        if (SDL_strcmp(szWindow, "TrainingBriefing") == 0) {
            // Show the long training hint added at frame 60.
            PcLayoutInfoHistory &History = pOsd->GetInfoDisplay()->*OBM_PRIVATE(PcLayoutHistory);
            for (uint32 i = 0; i < History.Count(); i++) {
                if (SDL_strstr(History[i].pText, s_szTrainingHeader)) {
                    pData->GetBriefingControl()->SetCurrentHint(static_cast<int8>(i));
                    PortTrainingHintIndex::Set(static_cast<int8>(i));
                    SDL_Log("pclayout test: training hint %d of %d", static_cast<int>(i), static_cast<int>(History.Count()));
                }
            }
        }
        SDL_Log("pclayout test: opening %s", szWindow);
        pData->GetMenuElements()->GetXMLGUISystem()->ActivateMenu(szWindow, true);
    }
}

void PcLayoutTestFrame()
{
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_PCLAYOUT_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (!s_pszScenario[0])
        return;
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive) {
        s_lHitmanFrames = 0;
        return;
    }
    const uint32 lFrame = ++s_lHitmanFrames;
    if (SDL_strcmp(s_pszScenario, "hud") == 0)
        RunHud(pData, pHitman, lFrame);
}

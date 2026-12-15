// Touch screen controls for Android and iOS when no controller is connected
// (touchcontrolssdl.h).
//
// Bridges SDL3 multi-touch events, Hitman: Blood Money's live gameplay and GUI
// state, direct menu hit-testing (PortMouseHit), platform haptics, and a
// Reprisal-styled custom vector ImDrawList overlay rendered at native DPI.

#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/system/_sdl/touchicons.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/scene.h"
#include "engine/geomsextend/zitem.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/mods/_sdl/modluainstinct.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/userevents.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/_sdl/hudstylesdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/gui/osd.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "imgui.h"
#include "mobile/haptics.h"
#include "openblood/crt.h"

#if defined(SDL_PLATFORM_ANDROID)
#include <jni.h>
#endif

extern ZSysInterface *g_pSysInterface;
extern ZEngineDataBase *g_pEngineData;
extern ZGameData *g_pGameData;

namespace {

enum {
    TOUCH_MENU_KEY_DOWN = 0x200
};

static const float PI_F = 3.14159265f;

static bool s_bDirectLookThisFrame = false;
static bool s_bInstinctThisFrame = false;
static uint64 s_lLastStepTicks = 0;
static SDL_Window *s_pLastWindow = 0;

// Direct menu tap press released on the next game frame, matching MenuMouseFrame.
static ZWINDOWS *s_pMenuTapWindows = 0;
static bool s_bMenuTapPressed = false;

// Optional desktop mouse-as-touch test hook (OPENBLOOD_TOUCH_MOUSE_TEST=1).
static int32 s_lMouseTest = -1;
static bool s_bMouseFingerDown = false;
static float s_fMouseLastX = 0.0f;
static float s_fMouseLastY = 0.0f;

static bool MouseTestEnabled()
{
    if (s_lMouseTest < 0) {
        const char *psz = SDL_getenv("OPENBLOOD_TOUCH_MOUSE_TEST");
        s_lMouseTest = (psz && psz[0] && SDL_strcmp(psz, "0") != 0) ? 1 : 0;
    }
    return s_lMouseTest != 0;
}

static void PlatformTriggerHaptic(int32 lStrength)
{
#if defined(SDL_PLATFORM_IOS)
    MobileTriggerHaptic(lStrength);
#elif defined(SDL_PLATFORM_ANDROID)
    JNIEnv *pEnv = static_cast<JNIEnv *>(SDL_GetAndroidJNIEnv());
    jobject Activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (pEnv && Activity) {
        jclass Class = pEnv->GetObjectClass(Activity);
        jmethodID Method = Class ? pEnv->GetMethodID(Class, "performTouchHaptic", "(I)V") : 0;
        if (Method)
            pEnv->CallVoidMethod(Activity, Method, static_cast<jint>(lStrength));
        if (pEnv->ExceptionCheck())
            pEnv->ExceptionClear();
        if (Class)
            pEnv->DeleteLocalRef(Class);
        pEnv->DeleteLocalRef(Activity);
    }
#else
    (void)lStrength;
#endif
}

static void EnsureHapticsRegistered()
{
    static bool s_bRegistered = false;
    if (!s_bRegistered) {
        s_bRegistered = true;
        TouchControlsSetHapticCallback(PlatformTriggerHaptic);
    }
}

static void FormatPromptLabel(const char *pszRaw, char *pszOut, size_t lOutSize)
{
    if (!pszOut || lOutSize == 0)
        return;
    pszOut[0] = 0;
    if (!pszRaw || !pszRaw[0])
        return;
    size_t lOut = 0;
    bool bInBrace = false;
    bool bPrevSpace = true;
    for (const char *p = pszRaw; *p && lOut + 1 < lOutSize; p++) {
        const unsigned char c = static_cast<unsigned char>(*p);
        if (c == '{') {
            bInBrace = true;
            continue;
        }
        if (c == '}') {
            bInBrace = false;
            continue;
        }
        if (bInBrace)
            continue;
        if (c == '\r' || c == '\n' || c == '\t' || c == ' ') {
            if (!bPrevSpace && lOut + 1 < lOutSize) {
                pszOut[lOut++] = ' ';
                bPrevSpace = true;
            }
            continue;
        }
        if (c < 0x20)
            continue;
        pszOut[lOut++] = static_cast<char>(SDL_toupper(c));
        bPrevSpace = false;
    }
    while (lOut > 0 && pszOut[lOut - 1] == ' ')
        lOut--;
    pszOut[lOut] = 0;
}

static bool IsFirearmWeapon(ZItemWeapon *pWeapon)
{
    if (!pWeapon || !pWeapon->GetWeaponTemplate())
        return false;
    const WEAPONTYPE eType = pWeapon->GetWeaponTemplate()->GetWeaponType();
    return eType >= WT_PISTOL && eType <= WT_ROCKETLAUNCHER;
}

static bool IsInstinctModActive()
{
    const int32 lCount = SDL_min(ModManagerCount(), static_cast<int32>(MOD_MAX_COUNT));
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (pMod && pMod->bActive && SDL_strcmp(pMod->szId, "openblood.instinct") == 0)
            return true;
    }
    return false;
}

// Whether a mod's choice setting is set to pszChoice.
static void QueryViewport(SDL_Window *pWindow, STouchViewportSDL *pOut)
{
    SDL_zero(*pOut);
    if (!pWindow)
        pWindow = s_pLastWindow;
    if (!pWindow)
        return;
    int lW = 0;
    int lH = 0;
    SDL_GetWindowSize(pWindow, &lW, &lH);
    if (lW <= 0 || lH <= 0)
        return;
    pOut->fWidth = static_cast<float>(lW);
    pOut->fHeight = static_cast<float>(lH);
    int lPixelW = 0;
    int lPixelH = 0;
    SDL_GetWindowSizeInPixels(pWindow, &lPixelW, &lPixelH);
    pOut->fPixelDensity = lPixelW > 0 ? static_cast<float>(lPixelW) / static_cast<float>(lW) : 1.0f;
    const float fDisplayScale = SDL_GetWindowDisplayScale(pWindow);
    pOut->bTablet = STouchViewportSDL::IsTablet(lPixelH, fDisplayScale);
    // OPENBLOOD_TOUCH_FORM=phone or tablet picks the variant, to check a
    // phone's layout on a desktop.
    if (const char *pszForm = SDL_getenv("OPENBLOOD_TOUCH_FORM")) {
        if (SDL_strcasecmp(pszForm, "phone") == 0)
            pOut->bTablet = false;
        else if (SDL_strcasecmp(pszForm, "tablet") == 0)
            pOut->bTablet = true;
    }

    SDL_Rect Safe;
    SDL_zero(Safe);
    if (SDL_GetWindowSafeArea(pWindow, &Safe) && Safe.w > 0 && Safe.h > 0) {
        pOut->fSafeLeft = static_cast<float>(SDL_max(0, Safe.x));
        pOut->fSafeTop = static_cast<float>(SDL_max(0, Safe.y));
        pOut->fSafeRight = static_cast<float>(SDL_max(0, lW - (Safe.x + Safe.w)));
        pOut->fSafeBottom = static_cast<float>(SDL_max(0, lH - (Safe.y + Safe.h)));
    }
}

static void QueryGameContext(STouchContextSDL *pCtx)
{
    SDL_zero(*pCtx);
    pCtx->eMode = TOUCH_MODE_HIDDEN;
    if (!g_pSysInterface || !g_pEngineData || !g_pGameData)
        return;

    // 1. Video movie playback (PSS / Bink).
    if (g_pSysInterface->m_bMoviePlaying) {
        pCtx->eMode = TOUCH_MODE_MOVIE;
        return;
    }

    // 2. Scene not loaded yet (loading screen).
    if (!g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded)
        return;

    const char *pszScene = g_pEngineData->GetSceneName();
    ZHM3GameData *pGame = static_cast<ZHM3GameData *>(g_pGameData);
    ZGui *pGui = pGame->GetGUI();
    ZOSD *pOsd = pGame->GetOSD();
    ZHitman3 *pHitman = pGame->GetHitman();
    ZXMLGUISystem *pMenus = g_pGameData->GetMenuElements() ? g_pGameData->GetMenuElements()->GetXMLGUISystem() : 0;

    // 3. Newspaper / mission statistics scene.
    if (pszScene && SDL_strcasestr(pszScene, "_news") && (!pMenus || pMenus->GetNumOfWindows() == 0)) {
        pCtx->eMode = TOUCH_MODE_NEWSPAPER;
        return;
    }

    // 4. Pause Map open.
    if (pGui && pGui->IsMapOpen()) {
        pCtx->eMode = TOUCH_MODE_MAP;
        pCtx->bCompassVisible = !PortModHudElementHidden(MOD_HUD_COMPASS);
        return;
    }

    // 5. Inventory carousel open.
    const IWindowInterface *pTopWindow = (pMenus && pMenus->GetNumOfWindows() > 0) ? pMenus->GetTopWindow() : 0;
    const char *pszTopName = pTopWindow ? pTopWindow->GetName() : 0;
    const bool bInventoryWindow = (pGui && pGui->GetUIState().bInventoryOpen) ||
        (pszTopName && SDL_strcmp(pszTopName, "InventoryMenu") == 0);
    if (bInventoryWindow) {
        pCtx->eMode = TOUCH_MODE_INVENTORY;
        return;
    }

    // 6. Standard XML GUI menus (Title screen, Main menu, Pause menu, Briefing,
    // Loadout / Weapons, Save/Load, Dialogs, Mission Failed).
    if (pMenus && pMenus->GetNumOfWindows() > 0) {
        pCtx->eMode = TOUCH_MODE_MENU;
        if (pszTopName) {
            pCtx->bTitleScreen = SDL_strcasestr(pszTopName, "Title") != 0 || SDL_strcasestr(pszTopName, "PressStart") != 0 ||
                SDL_strcasestr(pszTopName, "Attract") != 0;
            pCtx->bCanTabNav = SDL_strcasestr(pszTopName, "Briefing") != 0 || SDL_strcasestr(pszTopName, "Weapon") != 0 ||
                SDL_strcasestr(pszTopName, "Upgrade") != 0 || SDL_strcasestr(pszTopName, "Custom") != 0;
        }
        return;
    }

    // 7. No Hitman in scene (e.g. front-end background without a window yet).
    if (!pHitman) {
        if (pszScene && (SDL_strcasestr(pszScene, "hitmanbloodmoney") || SDL_strcasestr(pszScene, "bootmenu"))) {
            pCtx->eMode = TOUCH_MODE_MENU;
            pCtx->bTitleScreen = true;
        }
        return;
    }

    // 8. Death / Last-Stand sequence.
    if (pHitman->IsDead() || pHitman->m_bDeathSequenceActive) {
        pCtx->eMode = TOUCH_MODE_DEATH;
        pCtx->bLastStand = pHitman->m_bDeathSequenceActive && !pHitman->IsDead();
        return;
    }

    // 9. In-engine cutsequence.
    if (pHitman->IsInCutsequence()) {
        pCtx->eMode = TOUCH_MODE_MOVIE;
        return;
    }

    // 10. Multi-action / pickup / container sub-menus open in HUD.
    if (pGui) {
        const sUIState &Ui = pGui->GetUIState();
        pCtx->bActionListOpen = Ui.bActionMenuOpen;
        pCtx->bPickupListOpen = Ui.bPickupOpen;
        pCtx->bContainerListOpen = Ui.bContainerMenuOpen;
        if (Ui.bActionMenuOpen || Ui.bPickupOpen || Ui.bContainerMenuOpen) {
            pCtx->eMode = TOUCH_MODE_ACTION_LIST;
            return;
        }
    }

    // 11. Active gameplay! Gather rich contextual state for smart buttons.
    pCtx->eMode = TOUCH_MODE_GAMEPLAY;
    pCtx->bHideout = pszScene && SDL_strcasestr(pszScene, "hideout");
    pCtx->lMovement = pHitman->GetActiveMovementType();
    pCtx->bCrouching = pHitman->IsCrouchSneakingMode(true);
    pCtx->bFirstPerson = pHitman->IsFirstPersonCamera();
    pCtx->bFirstPersonAllowed = pHitman->IsFirstPersonCameraAllowed();
    pCtx->bScoped = pHitman->IsInScopeMode();
    pCtx->bBinoculars = pHitman->IsInBinocularMode();
    pCtx->bKeyhole = pHitman->IsKeyholeCamera();
    pCtx->bInCloset = pHitman->IsInCloset();
    pCtx->bDragging = pHitman->IsDragging();
    pCtx->bHumanShield = pHitman->GetHumanShieldTarget() != 0;
    pCtx->bIsThrowing = pHitman->IsThrowingStuff();
    pCtx->bHasInstinct = IsInstinctModActive();
    pCtx->bCompassVisible = !PortModHudElementHidden(MOD_HUD_COMPASS);

    ZItem *pRHand = pHitman->GetRHandItem();
    ZItem *pLHand = pHitman->GetLHandItem();
    ZItemWeapon *pRWeapon = pHitman->GetRHandWeapon();
    pCtx->bHasWeapon = pHitman->IsWeaponInHands() || pRWeapon != 0;
    pCtx->bHasFirearm = IsFirearmWeapon(pRWeapon);
    pCtx->bRightHandOccupied = pRHand != 0;
    pCtx->bHasItem = pCtx->bRightHandOccupied || pLHand != 0;
    pCtx->bCanThrow = (pRHand && pHitman->IsDropThrowItemAllowed(pRHand)) ||
        (pLHand && pHitman->IsDropThrowItemAllowed(pLHand));
    pCtx->bHasDrop = pCtx->bHasItem || pCtx->bDragging || pCtx->bHumanShield;
    if (pRHand) {
        const auto type = ZHM3ItemTool::GetHM3Type(pRHand);
        pCtx->bHasSyringe = ZHM3ItemTool::GetItemCategory(type) == SYRINGE;
        pCtx->bHasCoin = type == eHM3ItemCoin;
        pCtx->bHasFibreWire = type == eHM3CC_FiberWire_01;
        pCtx->bHasRemote = type == eHM3RemoteControl && pHitman->IsThereAnyPlantedBomb();
    }
    // Reprisal's Fire (0x14ed568) is held to fire a ready firearm or with the
    // fibre wire (item type 38) in hand; it acts on release to throw a coin,
    // inject, detonate and punch, with bare hands or any other item.
    pCtx->bFireRelease = !pCtx->bScoped && (pCtx->bHasCoin || pCtx->bHasSyringe || !(pCtx->bHasFirearm || pCtx->bHasFibreWire));
    // Reload shows with a firearm ready, spare ammunition and room in the clip.
    pCtx->bCanReload = pCtx->bHasFirearm && pRWeapon->GetProjectilesInMagazine() < pRWeapon->GetProjectilesPerMagazine() &&
        pHitman->GetNumberOfAmmoClips(pRWeapon) > 0;
    pCtx->bLockon = ModManagerSettingChoiceIs("openblood.reprisal_aim", "controller_aim_assist", "Lock-on");

    if (pOsd) {
        if (ZActionMenu *pActionMenu = pOsd->GetActionMenu()) {
            const uint32 lCount = pActionMenu->m_ActionEntrys.Count();
            if (!pActionMenu->m_bDisabled && lCount >= 2) {
                pCtx->bHasAction = true;
                pCtx->bMultiAction = lCount > 2;
                ZStackArrayInsert<42, ZActionMenuBase::sActionEntry, float>::iterator it = pActionMenu->m_ActionEntrys.begin();
                if (it)
                    pCtx->lActionType = static_cast<int32>((*it).m_eActionType);
                if (it && (*it).m_pText && (*it).m_pText->GetText())
                    FormatPromptLabel((*it).m_pText->GetText(), pCtx->szActionLabel, sizeof(pCtx->szActionLabel));
            }
        }
        // Reprisal: place and retrieve have their button, a disguise its own
        // too; a tap on the Action Area performs any other action.
        const int32 lAction = pCtx->bHasAction ? pCtx->lActionType : eNone;
        pCtx->bCanPlace = lAction == ePlaceItem || lAction == ePlace;
        pCtx->bCanRetrieve = lAction == eRetrieveItem || lAction == eRetrieve;
        pCtx->bCanDisguise = lAction == eChangeClothes;
        pCtx->bTapAction = lAction != eNone && !pCtx->bCanPlace && !pCtx->bCanRetrieve;
        if (ZPickupMenu *pPickupMenu = pOsd->GetPickupMenu()) {
            const uint32 lCount = pPickupMenu->m_ActionEntrys.Count();
            if (!pPickupMenu->m_bDisabled && lCount >= 2) {
                pCtx->bHasPickup = true;
                pCtx->bMultiPickup = lCount > 2;
                ZStackArrayInsert<42, ZActionMenuBase::sActionEntry, float>::iterator it = pPickupMenu->m_ActionEntrys.begin();
                if (it && (*it).m_pText && (*it).m_pText->GetText())
                    FormatPromptLabel((*it).m_pText->GetText(), pCtx->szPickupLabel, sizeof(pCtx->szPickupLabel));
            }
        }
    }
}

// The touch version of osd.xml as the Reprisal HUD lays it out
// (hud_style/scripts/reprisal_rules.lua, Rules.layout), in window units: the
// minimap element, 200 dp high held to 23-33 % of the screen, 40 px in from
// the top right (top left when the port's left-handed layout mirrors it), and
// the minimap_button point of OriginalBarsGroup, 15 px right of its top
// centre and 90 px below 40 % of its height. px are UI-scale units.
static void QueryReprisalHud(SDL_Window *pWindow, const STouchViewportSDL &V, STouchContextSDL *pCtx)
{
    SHudPicture Picture;
    SDL_zero(Picture);
    if (ImGui::GetCurrentContext())
        HudGetPicture(&Picture);
    if (Picture.fWidth <= 1.0f || Picture.fHeight <= 1.0f) {
        Picture.fX = Picture.fY = 0.0f;
        Picture.fWidth = V.fWidth;
        Picture.fHeight = V.fHeight;
    }
    const float w = Picture.fWidth;
    const float h = Picture.fHeight;
    if (w <= 1.0f || h <= 1.0f)
        return;
    const float fDisplayScale = pWindow ? SDL_GetWindowDisplayScale(pWindow) : 0.0f;
    const float fDp = (fDisplayScale > 0.0f ? fDisplayScale : 1.0f) / (V.fPixelDensity > 0.0f ? V.fPixelDensity : 1.0f);
    TouchControlsCoreMapRect(pCtx, Picture.fX, Picture.fY, w, h, fDp, V.bTablet, Settings().bTouchLeftHanded);
}

static ZCONTROL *MenuControlAt(ZWINDOWS *pWindows, float fX, float fY)
{
    V2 vPos;
    vPos[0] = fX;
    vPos[1] = fY;
    ZGEOM *pGeom = ZGEOM::RefToPtr(PortMouseHit(pWindows, vPos));
    while (pGeom && !IsGeomType<ZCONTROL>(pGeom))
        pGeom = pGeom->Parent();
    return static_cast<ZCONTROL *>(pGeom);
}

static void ReleasePendingMenuTap()
{
    if (s_bMenuTapPressed && s_pMenuTapWindows) {
        ZXMLGUISystem *pMenus = (g_pGameData && g_pGameData->GetMenuElements())
            ? g_pGameData->GetMenuElements()->GetXMLGUISystem()
            : 0;
        ZWINDOWS *pLiveWindows = pMenus ? pMenus->GetSystem() : 0;
        if (s_pMenuTapWindows == pLiveWindows)
            ZWINDOWS::OnInput(eZW_SELECT, 0, s_pMenuTapWindows);
    }
    s_bMenuTapPressed = false;
    s_pMenuTapWindows = 0;
}

static void DispatchMenuTap(SDL_Window *pWindow, const STouchMenuTapSDL &Tap)
{
    if (!Tap.bPending || !pWindow || !g_pGameData || !g_pGameData->GetMenuElements())
        return;
    ZXMLGUISystem *pMenus = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    ZWINDOWS *pWindows = pMenus && pMenus->GetNumOfWindows() > 0 ? pMenus->GetSystem() : 0;
    if (!pWindows)
        return;
    float fLogicalX = 0.0f;
    float fLogicalY = 0.0f;
    if (!GpuWindowToLogical(pWindow, Tap.fWindowX, Tap.fWindowY, &fLogicalX, &fLogicalY))
        return;
    ZCONTROL *pControl = MenuControlAt(pWindows, fLogicalX, fLogicalY);
    if (!pControl)
        return;
    if (pControl != pWindows->GetFocusedControl())
        pControl->MouseEnter(false);
    if (!Tap.bFocusOnly) {
        if (ZWINDOWS::OnInput(eZW_SELECT, TOUCH_MENU_KEY_DOWN, pWindows)) {
            s_bMenuTapPressed = true;
            s_pMenuTapWindows = pWindows;
        }
    }
}

// ---------------------------------------------------------------------------
// Reprisal-styled custom vector renderer (ImDrawList)
// ---------------------------------------------------------------------------

static void DrawIconReticle(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    pList->AddCircle(C, r * 0.58f, lCol, 24, fThick);
    pList->AddCircleFilled(C, SDL_max(1.5f, r * 0.12f), lCol, 12);
    const float fIn = r * 0.34f;
    const float fOut = r * 0.92f;
    pList->AddLine(ImVec2(C.x - fOut, C.y), ImVec2(C.x - fIn, C.y), lCol, fThick);
    pList->AddLine(ImVec2(C.x + fIn, C.y), ImVec2(C.x + fOut, C.y), lCol, fThick);
    pList->AddLine(ImVec2(C.x, C.y - fOut), ImVec2(C.x, C.y - fIn), lCol, fThick);
    pList->AddLine(ImVec2(C.x, C.y + fIn), ImVec2(C.x, C.y + fOut), lCol, fThick);
}

static void DrawIconStrike(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Diagonal crossed blade / melee strike glyph.
    const float s = r * 0.65f;
    pList->AddLine(ImVec2(C.x - s, C.y + s), ImVec2(C.x + s, C.y - s), lCol, fThick * 1.2f);
    pList->AddLine(ImVec2(C.x - s * 0.65f, C.y - s * 0.65f), ImVec2(C.x + s * 0.65f, C.y + s * 0.65f), lCol, fThick);
    pList->AddCircle(C, r * 0.24f, lCol, 16, fThick * 0.9f);
}

static void DrawIconAction(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick, bool bMulti)
{
    // Tactile diamond + center node (Reprisal interact motif).
    const float s = r * 0.62f;
    ImVec2 aPts[4] = { ImVec2(C.x, C.y - s), ImVec2(C.x + s, C.y), ImVec2(C.x, C.y + s), ImVec2(C.x - s, C.y) };
    pList->AddPolyline(aPts, 4, lCol, ImDrawFlags_Closed, fThick);
    pList->AddCircleFilled(C, SDL_max(2.0f, r * 0.16f), lCol, 12);
    if (bMulti) {
        // Three subtle stacked dots below-right to indicate hold-for-list.
        const float fDotR = SDL_max(1.4f, r * 0.08f);
        const float fY = C.y + r * 0.86f;
        for (int i = -1; i <= 1; i++)
            pList->AddCircleFilled(ImVec2(C.x + i * fDotR * 3.0f, fY), fDotR, lCol, 8);
    }
}

static void DrawIconPickup(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Upward arrow rising from a tray.
    const float s = r * 0.58f;
    pList->AddLine(ImVec2(C.x, C.y + s * 0.45f), ImVec2(C.x, C.y - s * 0.72f), lCol, fThick);
    pList->AddLine(ImVec2(C.x - s * 0.52f, C.y - s * 0.18f), ImVec2(C.x, C.y - s * 0.76f), lCol, fThick);
    pList->AddLine(ImVec2(C.x + s * 0.52f, C.y - s * 0.18f), ImVec2(C.x, C.y - s * 0.76f), lCol, fThick);
    ImVec2 aTray[4] = {
        ImVec2(C.x - s * 0.78f, C.y + s * 0.28f),
        ImVec2(C.x - s * 0.78f, C.y + s * 0.78f),
        ImVec2(C.x + s * 0.78f, C.y + s * 0.78f),
        ImVec2(C.x + s * 0.78f, C.y + s * 0.28f)
    };
    pList->AddPolyline(aTray, 4, lCol, 0, fThick);
}

static void DrawIconSneak(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Double downward stealth chevrons.
    const float w = r * 0.56f;
    const float h = r * 0.30f;
    for (int i = 0; i < 2; i++) {
        const float fOff = (i == 0 ? -r * 0.24f : r * 0.20f);
        ImVec2 aPts[3] = {
            ImVec2(C.x - w, C.y + fOff - h * 0.4f),
            ImVec2(C.x, C.y + fOff + h * 0.6f),
            ImVec2(C.x + w, C.y + fOff - h * 0.4f)
        };
        pList->AddPolyline(aPts, 3, lCol, 0, fThick);
    }
}

static void DrawIconReload(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    const float fRad = r * 0.56f;
    pList->PathArcTo(C, fRad, -PI_F * 0.75f, PI_F * 0.85f, 20);
    pList->PathStroke(lCol, 0, fThick);
    // Arrowhead at the start of the arc.
    const float fAng = -PI_F * 0.75f;
    const ImVec2 Tip(C.x + SDL_cosf(fAng) * fRad, C.y + SDL_sinf(fAng) * fRad);
    const float a = r * 0.28f;
    pList->AddTriangleFilled(
        ImVec2(Tip.x - a * 0.4f, Tip.y - a * 0.9f),
        ImVec2(Tip.x + a * 0.9f, Tip.y - a * 0.1f),
        ImVec2(Tip.x - a * 0.5f, Tip.y + a * 0.6f),
        lCol);
}

static void DrawIconHolster(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick, bool bScopeExit)
{
    if (bScopeExit) {
        const float s = r * 0.48f;
        pList->AddLine(ImVec2(C.x - s, C.y - s), ImVec2(C.x + s, C.y + s), lCol, fThick * 1.15f);
        pList->AddLine(ImVec2(C.x + s, C.y - s), ImVec2(C.x - s, C.y + s), lCol, fThick * 1.15f);
        return;
    }
    // Minimal pistol silhouette + holster bar.
    const float s = r * 0.62f;
    ImVec2 aGun[5] = {
        ImVec2(C.x - s * 0.7f, C.y - s * 0.35f),
        ImVec2(C.x + s * 0.75f, C.y - s * 0.35f),
        ImVec2(C.x + s * 0.75f, C.y + s * 0.05f),
        ImVec2(C.x - s * 0.20f, C.y + s * 0.05f),
        ImVec2(C.x - s * 0.50f, C.y + s * 0.68f)
    };
    pList->AddPolyline(aGun, 5, lCol, 0, fThick);
    pList->AddLine(ImVec2(C.x - s * 0.75f, C.y - s * 0.35f), ImVec2(C.x - s * 0.50f, C.y + s * 0.68f), lCol, fThick);
}

static void DrawIconInventory(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Briefcase / equipment box icon (iconic Agent 47 motif).
    const float w = r * 0.64f;
    const float h = r * 0.44f;
    pList->AddRect(ImVec2(C.x - w, C.y - h * 0.65f), ImVec2(C.x + w, C.y + h * 1.05f), lCol, 2.0f, 0, fThick);
    pList->AddRect(ImVec2(C.x - w * 0.42f, C.y - h * 1.15f), ImVec2(C.x + w * 0.42f, C.y - h * 0.65f), lCol, 1.0f, 0, fThick);
    pList->AddLine(ImVec2(C.x - w, C.y + h * 0.12f), ImVec2(C.x + w, C.y + h * 0.12f), lCol, fThick * 0.8f);
}

static void DrawIconDrop(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    const float s = r * 0.56f;
    pList->AddLine(ImVec2(C.x, C.y - s * 0.72f), ImVec2(C.x, C.y + s * 0.48f), lCol, fThick);
    pList->AddLine(ImVec2(C.x - s * 0.48f, C.y + s * 0.02f), ImVec2(C.x, C.y + s * 0.52f), lCol, fThick);
    pList->AddLine(ImVec2(C.x + s * 0.48f, C.y + s * 0.02f), ImVec2(C.x, C.y + s * 0.52f), lCol, fThick);
    pList->AddLine(ImVec2(C.x - s * 0.72f, C.y + s * 0.80f), ImVec2(C.x + s * 0.72f, C.y + s * 0.80f), lCol, fThick);
}

static void DrawIconThrow(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Parabolic throw trajectory arc with arrowhead.
    const float s = r * 0.62f;
    ImVec2 aArc[5] = {
        ImVec2(C.x - s * 0.78f, C.y + s * 0.55f),
        ImVec2(C.x - s * 0.38f, C.y - s * 0.25f),
        ImVec2(C.x + s * 0.10f, C.y - s * 0.52f),
        ImVec2(C.x + s * 0.52f, C.y - s * 0.22f),
        ImVec2(C.x + s * 0.72f, C.y + s * 0.12f)
    };
    pList->AddPolyline(aArc, 5, lCol, 0, fThick);
    pList->AddTriangleFilled(
        ImVec2(C.x + s * 0.84f, C.y + s * 0.30f),
        ImVec2(C.x + s * 0.82f, C.y - s * 0.22f),
        ImVec2(C.x + s * 0.42f, C.y + s * 0.10f),
        lCol);
}

static void DrawIconInstinct(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick)
{
    // Stylized eye outline + diamond pupil.
    const float w = r * 0.74f;
    const float h = r * 0.44f;
    ImVec2 aTop[5] = {
        ImVec2(C.x - w, C.y),
        ImVec2(C.x - w * 0.45f, C.y - h),
        ImVec2(C.x, C.y - h * 1.15f),
        ImVec2(C.x + w * 0.45f, C.y - h),
        ImVec2(C.x + w, C.y)
    };
    ImVec2 aBot[5] = {
        ImVec2(C.x - w, C.y),
        ImVec2(C.x - w * 0.45f, C.y + h),
        ImVec2(C.x, C.y + h * 1.15f),
        ImVec2(C.x + w * 0.45f, C.y + h),
        ImVec2(C.x + w, C.y)
    };
    pList->AddPolyline(aTop, 5, lCol, 0, fThick);
    pList->AddPolyline(aBot, 5, lCol, 0, fThick);
    const float p = r * 0.25f;
    pList->AddQuadFilled(ImVec2(C.x, C.y - p), ImVec2(C.x + p, C.y), ImVec2(C.x, C.y + p), ImVec2(C.x - p, C.y), lCol);
}

static void DrawIconPlusMinus(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick, bool bPlus)
{
    const float s = r * 0.48f;
    pList->AddLine(ImVec2(C.x - s, C.y), ImVec2(C.x + s, C.y), lCol, fThick * 1.15f);
    if (bPlus)
        pList->AddLine(ImVec2(C.x, C.y - s), ImVec2(C.x, C.y + s), lCol, fThick * 1.15f);
}

static void DrawIconChevron(ImDrawList *pList, ImVec2 C, float r, ImU32 lCol, float fThick, int32 lDir)
{
    // lDir: 0 = up, 1 = right, 2 = down, 3 = left
    const float s = r * 0.45f;
    ImVec2 aPts[3];
    if (lDir == 0) {
        aPts[0] = ImVec2(C.x - s, C.y + s * 0.45f);
        aPts[1] = ImVec2(C.x, C.y - s * 0.55f);
        aPts[2] = ImVec2(C.x + s, C.y + s * 0.45f);
    } else if (lDir == 1) {
        aPts[0] = ImVec2(C.x - s * 0.45f, C.y - s);
        aPts[1] = ImVec2(C.x + s * 0.55f, C.y);
        aPts[2] = ImVec2(C.x - s * 0.45f, C.y + s);
    } else if (lDir == 2) {
        aPts[0] = ImVec2(C.x - s, C.y - s * 0.45f);
        aPts[1] = ImVec2(C.x, C.y + s * 0.55f);
        aPts[2] = ImVec2(C.x + s, C.y - s * 0.45f);
    } else {
        aPts[0] = ImVec2(C.x + s * 0.45f, C.y - s);
        aPts[1] = ImVec2(C.x - s * 0.55f, C.y);
        aPts[2] = ImVec2(C.x + s * 0.45f, C.y + s);
    }
    pList->AddPolyline(aPts, 3, lCol, 0, fThick * 1.15f);
}

static void DrawIconPause(ImDrawList *pList, ImVec2 C, float fH, ImU32 lCol)
{
    const float fBarW = SDL_max(2.2f, fH * 0.14f);
    const float fBarH = fH * 0.46f;
    const float fGap = fBarW * 1.25f;
    pList->AddRectFilled(ImVec2(C.x - fGap - fBarW * 0.5f, C.y - fBarH * 0.5f),
        ImVec2(C.x - fGap + fBarW * 0.5f, C.y + fBarH * 0.5f), lCol, 1.0f);
    pList->AddRectFilled(ImVec2(C.x + fGap - fBarW * 0.5f, C.y - fBarH * 0.5f),
        ImVec2(C.x + fGap + fBarW * 0.5f, C.y + fBarH * 0.5f), lCol, 1.0f);
}

static void DrawContextPill(ImDrawList *pList, ImVec2 Anchor, float fFontSize, const char *pszText, float fAlpha,
    uint32 lAccentRgb)
{
    if (!pszText || !pszText[0] || fAlpha <= 0.02f)
        return;
    ImFont *pFont = HudCondensed();
    const ImVec2 Size = HudTextSize(pFont, fFontSize, pszText);
    const float fPadX = fFontSize * 0.55f;
    const float fPadY = fFontSize * 0.22f;
    const float fRule = SDL_max(2.0f, fFontSize * 0.16f);
    const float fW = Size.x + fPadX * 2.0f + fRule;
    const float fH = Size.y + fPadY * 2.0f;
    const ImVec2 Min(Anchor.x - fW * 0.5f, Anchor.y - fH);
    const ImVec2 Max(Anchor.x + fW * 0.5f, Anchor.y);
    pList->AddRectFilled(Min, Max, HudColor(HUD_BLACK, 0.78f * fAlpha), 3.0f);
    pList->AddRectFilled(Min, ImVec2(Min.x + fRule, Max.y), HudColor(lAccentRgb, 0.95f * fAlpha), 2.0f);
    pList->AddRect(Min, Max, HudColor(HUD_WHITE, 0.18f * fAlpha), 3.0f, 0, 1.0f);
    HudText(pList, pFont, fFontSize, ImVec2(Min.x + fRule + fPadX, Min.y + fPadY), HudColor(HUD_WHITE, 0.96f * fAlpha),
        pszText);
}

static bool ReprisalTouchLayout()
{
    return ModManagerSettingChoiceIs("openblood.hud_style", "style", "Reprisal");
}

static void DrawCircleTouchButton(ImDrawList *pList, const STouchButtonRectSDL &B, float fPress, float fGlobalOpacity,
    const STouchRenderSnapshotSDL &Snap)
{
    const float fAlpha = SDL_clamp(B.fAlpha * fGlobalOpacity, 0.0f, 1.0f);
    if (fAlpha < 1.0f / 255.0f)
        return;

    const bool bVcp = Snap.Context.bReprisalLayout && Snap.eMode == TOUCH_MODE_GAMEPLAY;
    const float fScale = 1.0f - (bVcp ? 0.10f : 0.06f) * fPress;
    const float fR = B.fW * fScale;
    const ImVec2 C(B.fX, B.fY);
    const bool bFire = B.eId == TOUCH_BTN_FIRE || B.eId == TOUCH_BTN_FIRE_LEFT;
    const uint32 lAccentRgb = bFire ? HUD_RED : (B.bActive ? HUD_YELLOW : HUD_RED);

    if (bVcp) {
        const auto icon = TouchIcons::Button(B.eId, Snap.Context, Snap.bScopeZoomed);
        if (TouchIcons::Draw(pList, icon, C, fR, HudColor(0xffffff, fAlpha)))
            return;
        // The 140-unit disc has a five-unit rim inside the hit square.
        // Pressed art occupies the central 126 units. The hit area never shrinks.
        const float fRim = SDL_max(1.0f, fR / 14.0f);
        pList->AddCircleFilled(C, fR - fRim, HudColor(0, 87.0f / 255.0f * fAlpha), 48);
        pList->AddCircle(C, fR, HudColor(0xffffff, fAlpha), 48, fRim, ImDrawFlags_StrokeInside);
    } else if (Snap.Context.bReprisalLayout) {
        pList->AddCircleFilled(C, fR, HudColor(HUD_BLACK, (0.15f + fPress * 0.22f) * fAlpha), 48);
        pList->AddCircle(C, fR, HudColor(HUD_WHITE, (0.5f + fPress * 0.45f) * fAlpha), 48, SDL_max(1.5f, fR * .064f));
    } else {
        // Soft outer drop shadow for contrast on bright daylight levels.
        pList->AddCircleFilled(C, fR + 2.0f, HudColor(HUD_BLACK, 0.28f * fAlpha), 36);

        // Obsidian translucent body (brightens subtly with accent on press).
        pList->AddCircleFilled(C, fR, HudColor(HUD_BLACK, (0.48f + 0.24f * fPress) * fAlpha), 36);
        if (fPress > 0.01f)
            pList->AddCircleFilled(C, fR * 0.94f, HudColor(lAccentRgb, 0.26f * fPress * fAlpha), 36);
        else if (B.bActive)
            pList->AddCircleFilled(C, fR * 0.94f, HudColor(HUD_YELLOW, 0.14f * fAlpha), 36);

        // Crisp rim: crimson for Fire, gold for active toggles, ivory otherwise.
        uint32 lRimRgb = HUD_WHITE;
        float fRimAlpha = 0.42f;
        float fRimThick = SDL_max(1.4f, fR * 0.055f);
        if (fPress > 0.1f) {
            lRimRgb = lAccentRgb;
            fRimAlpha = 0.96f;
            fRimThick = SDL_max(2.0f, fR * 0.08f);
        } else if (B.bActive) {
            lRimRgb = HUD_YELLOW;
            fRimAlpha = 0.92f;
            fRimThick = SDL_max(1.8f, fR * 0.075f);
        } else if (bFire && B.bHighlighted) {
            lRimRgb = HUD_RED;
            fRimAlpha = 0.85f;
            fRimThick = SDL_max(1.8f, fR * 0.075f);
        } else if (B.bHighlighted) {
            lRimRgb = HUD_WHITE;
            fRimAlpha = 0.76f;
        }
        pList->AddCircle(C, fR, HudColor(lRimRgb, fRimAlpha * fAlpha), 36, fRimThick);
        if (B.bActive)
            pList->AddCircle(C, fR - fRimThick * 2.2f, HudColor(HUD_YELLOW, 0.42f * fAlpha), 32, 1.0f);
    }
    // Throw charging ring.
    if (!bVcp && B.eId == TOUCH_BTN_THROW && Snap.fThrowCharge > 0.01f) {
        const float fStart = -PI_F * 0.5f;
        const float fEnd = fStart + PI_F * 2.0f * Snap.fThrowCharge;
        pList->PathArcTo(C, fR + 2.5f, fStart, fEnd, 28);
        pList->PathStroke(HudColor(Snap.fThrowCharge >= 0.98f ? HUD_YELLOW : HUD_RED, 0.95f * fAlpha), 0,
            SDL_max(2.5f, fR * 0.11f));
    }

    // Vector glyph centered inside the disc.
    const ImU32 lGlyphCol = bVcp ? HudColor(0xffffff, fAlpha) : HudColor(B.bActive ? HUD_YELLOW : HUD_WHITE, (0.88f + 0.12f * fPress) * fAlpha);
    const float fIconR = fR * 0.62f;
    const float fIconThick = SDL_max(1.6f, fR * 0.072f);
    switch (B.eId) {
    case TOUCH_BTN_FIRE:
    case TOUCH_BTN_FIRE_LEFT:
        if (Snap.Context.bHasFirearm || Snap.Context.bScoped || Snap.Context.bLastStand)
            DrawIconReticle(pList, C, fIconR, lGlyphCol, fIconThick);
        else
            DrawIconStrike(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_CAMERA:
        DrawIconReticle(pList, C, fR * .91f, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_MAP:
        DrawIconInventory(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_ACTION:
        DrawIconAction(pList, C, fIconR, lGlyphCol, fIconThick, Snap.Context.bMultiAction);
        break;
    case TOUCH_BTN_PICKUP:
        DrawIconPickup(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_SNEAK:
        DrawIconSneak(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_RELOAD:
        DrawIconReload(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_HOLSTER:
        DrawIconHolster(pList, C, fIconR, lGlyphCol, fIconThick, Snap.Context.bScoped || Snap.Context.bBinoculars);
        break;
    case TOUCH_BTN_INVENTORY:
        DrawIconInventory(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_DROP:
        DrawIconDrop(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_THROW:
        DrawIconThrow(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_INSTINCT:
        DrawIconInstinct(pList, C, fIconR, lGlyphCol, fIconThick);
        break;
    case TOUCH_BTN_ZOOM_IN:
    case TOUCH_BTN_MAP_ZOOM_IN:
    case TOUCH_BTN_NEWS_ZOOM_IN:
        DrawIconPlusMinus(pList, C, fIconR, lGlyphCol, fIconThick, true);
        break;
    case TOUCH_BTN_ZOOM_OUT:
    case TOUCH_BTN_MAP_ZOOM_OUT:
    case TOUCH_BTN_NEWS_ZOOM_OUT:
        DrawIconPlusMinus(pList, C, fIconR, lGlyphCol, fIconThick, false);
        break;
    case TOUCH_BTN_LIST_UP:
        DrawIconChevron(pList, C, fIconR, lGlyphCol, fIconThick, 0);
        break;
    case TOUCH_BTN_LIST_DOWN:
        DrawIconChevron(pList, C, fIconR, lGlyphCol, fIconThick, 2);
        break;
    default:
        break;
    }

    // Live context action / pickup pill above the button when active.
    if (Snap.Context.bReprisalLayout)
        return;
    if (B.eId == TOUCH_BTN_ACTION && Snap.Context.bHasAction && Snap.Context.szActionLabel[0]) {
        DrawContextPill(pList, ImVec2(C.x, C.y - fR - 5.0f), SDL_max(10.0f, fR * 0.42f), Snap.Context.szActionLabel,
            fAlpha, HUD_RED);
    } else if (B.eId == TOUCH_BTN_PICKUP && Snap.Context.bHasPickup && Snap.Context.szPickupLabel[0]) {
        DrawContextPill(pList, ImVec2(C.x, C.y - fR - 5.0f), SDL_max(10.0f, fR * 0.42f), Snap.Context.szPickupLabel,
            fAlpha, HUD_YELLOW);
    } else if (B.pszLabel && B.pszLabel[0] &&
        (B.eId == TOUCH_BTN_DROP || B.eId == TOUCH_BTN_THROW || B.eId == TOUCH_BTN_SNEAK || B.eId == TOUCH_BTN_INSTINCT ||
            B.eId == TOUCH_BTN_HOLSTER || B.eId == TOUCH_BTN_INVENTORY || B.eId == TOUCH_BTN_RELOAD)) {
        // Subtle compact condensed micro-caption under the disc.
        ImFont *pFont = HudCondensed();
        const float fTextSize = SDL_max(9.0f, fR * 0.40f);
        const ImVec2 TSize = HudTextSize(pFont, fTextSize, B.pszLabel);
        const ImVec2 TPos(C.x - TSize.x * 0.5f, C.y + fR + 2.0f);
        HudText(pList, pFont, fTextSize, ImVec2(TPos.x + 1.0f, TPos.y + 1.0f), HudColor(HUD_BLACK, 0.72f * fAlpha),
            B.pszLabel);
        HudText(pList, pFont, fTextSize, TPos, HudColor(B.bActive ? HUD_YELLOW : HUD_WHITE, 0.78f * fAlpha), B.pszLabel);
    }
}

static void DrawPillTouchButton(ImDrawList *pList, const STouchButtonRectSDL &B, float fPress, float fGlobalOpacity, bool reprisal)
{
    const float fAlpha = SDL_clamp(B.fAlpha * fGlobalOpacity, 0.0f, 1.0f);
    if (fAlpha < 1.0f / 255.0f)
        return;

    if (reprisal && (B.eId == TOUCH_BTN_LIST_CONFIRM || B.eId == TOUCH_BTN_LIST_CANCEL)) {
        // The pickup menu uses a black panel with two inset grey rules.
        const ImVec2 min(B.fX, B.fY), max(B.fX + B.fW, B.fY + B.fH);
        const float unit = B.fH / 140.0f;
        pList->AddRectFilled(min, max, HudColor(0, fAlpha), unit * 12);
        pList->AddRect(min, max, HudColor(0x707070, fAlpha), unit * 12, unit * 5);
        pList->AddRect(ImVec2(min.x + unit * 10, min.y + unit * 10), ImVec2(max.x - unit * 10, max.y - unit * 10),
            HudColor(0x464646, fAlpha), unit * 6, unit * 5);
        ImFont *font = HudCondensed();
        const float size = B.fH * .53f;
        const ImVec2 text = HudTextSize(font, size, B.pszLabel);
        HudText(pList, font, size, ImVec2(min.x + (B.fW - text.x) * .5f, min.y + (B.fH - text.y) * .5f),
            HudColor(0xffffff, fAlpha), B.pszLabel);
        return;
    }

    const float fShrink = reprisal ? B.fH * (19.0f / 256.0f) * fPress : 1.5f * fPress;
    const ImVec2 Min(B.fX + fShrink, B.fY + fShrink);
    const ImVec2 Max(B.fX + B.fW - fShrink, B.fY + B.fH - fShrink);
    const ImVec2 C((Min.x + Max.x) * 0.5f, (Min.y + Max.y) * 0.5f);
    const float fH = Max.y - Min.y;
    const float fRound = 4.0f;
    if (reprisal && (B.eId == TOUCH_BTN_PAUSE || B.eId == TOUCH_BTN_BRIEFING || B.eId == TOUCH_BTN_MAP)) {
        const auto icon = B.eId == TOUCH_BTN_PAUSE ? TouchIcons::Pause :
            (B.eId == TOUCH_BTN_MAP ? TouchIcons::Map : TouchIcons::Journal);
        if (TouchIcons::Draw(pList, icon, C, fH * .5f, HudColor(0xffffff, fAlpha)))
            return;
    }

    pList->AddRectFilled(ImVec2(Min.x - 1.0f, Min.y - 1.0f), ImVec2(Max.x + 1.0f, Max.y + 1.0f),
        HudColor(HUD_BLACK, 0.25f * fAlpha), fRound + 1.0f);
    pList->AddRectFilled(Min, Max, HudColor(HUD_BLACK, (0.58f + 0.26f * fPress) * fAlpha), fRound);

    const uint32 lRuleRgb = B.bActive ? HUD_YELLOW : HUD_RED;
    if (fPress > 0.01f)
        pList->AddRectFilled(Min, Max, HudColor(lRuleRgb, 0.28f * fPress * fAlpha), fRound);

    // Signature Reprisal bottom crimson/gold accent rule on highlighted or pressed pills.
    if (B.bHighlighted || B.bActive || fPress > 0.05f) {
        const float fRuleH = SDL_max(2.0f, fH * 0.10f);
        pList->AddRectFilled(ImVec2(Min.x, Max.y - fRuleH), Max, HudColor(lRuleRgb, 0.92f * fAlpha), 1.0f);
    }
    pList->AddRect(Min, Max, HudColor(B.bActive ? HUD_YELLOW : HUD_WHITE, (0.34f + 0.40f * fPress) * fAlpha), fRound, 0,
        1.15f);

    const ImU32 lCol = HudColor(B.bActive ? HUD_YELLOW : HUD_WHITE, 0.94f * fAlpha);
    if (B.eId == TOUCH_BTN_PAUSE && B.pszLabel && SDL_strcmp(B.pszLabel, "PAUSE") == 0) {
        DrawIconPause(pList, C, fH, lCol);
        return;
    }
    if (B.eId == TOUCH_BTN_INV_PREV || B.eId == TOUCH_BTN_MENU_LEFT) {
        DrawIconChevron(pList, C, SDL_min(B.fW, B.fH) * 0.45f, lCol, 2.0f, 3);
        return;
    }
    if (B.eId == TOUCH_BTN_INV_NEXT || B.eId == TOUCH_BTN_MENU_RIGHT) {
        DrawIconChevron(pList, C, SDL_min(B.fW, B.fH) * 0.45f, lCol, 2.0f, 1);
        return;
    }
    if (B.eId == TOUCH_BTN_MENU_UP) {
        DrawIconChevron(pList, C, SDL_min(B.fW, B.fH) * 0.45f, lCol, 2.0f, 0);
        return;
    }
    if (B.eId == TOUCH_BTN_MENU_DOWN) {
        DrawIconChevron(pList, C, SDL_min(B.fW, B.fH) * 0.45f, lCol, 2.0f, 2);
        return;
    }

    if (B.pszLabel && B.pszLabel[0]) {
        ImFont *pFont = HudCondensed();
        const float fFontSize = SDL_clamp(fH * 0.54f, 11.0f, 22.0f);
        const ImVec2 Size = HudTextSize(pFont, fFontSize, B.pszLabel);
        HudText(pList, pFont, fFontSize, ImVec2(C.x - Size.x * 0.5f, C.y - Size.y * 0.5f), lCol, B.pszLabel);
    }
}

static void DrawThumbstick(ImDrawList *pList, const STouchStickStateSDL &St, float fGlobalOpacity, bool reprisal)
{
    if (!St.bVisible)
        return;

    const float fIdleAlpha = Settings().bTouchFloatingStick ? 0.40f : 0.72f;
    const float fAlpha = SDL_clamp((St.bActive ? 0.96f : fIdleAlpha) * fGlobalOpacity, 0.0f, 1.0f);
    const ImVec2 Origin(St.fOriginX, St.fOriginY);
    const ImVec2 Thumb(St.fThumbX, St.fThumbY);
    const float fR = St.fRadius;

    if (reprisal) {
        const float alpha = SDL_clamp(St.fAlpha * fGlobalOpacity, 0.0f, 1.0f);
        if (alpha <= 0.0f)
            return;
        const ImU32 tint = HudColor(0xffffff, alpha);
        if (TouchIcons::Draw(pList, TouchIcons::StickBase, Origin, fR, tint) &&
            TouchIcons::Draw(pList, TouchIcons::StickThumb, Thumb, fR, tint))
            return;
    }
    // Outer base disc & walk/run boundary rings.
    pList->AddCircleFilled(Origin, fR, HudColor(HUD_BLACK, (St.bActive ? 0.34f : 0.22f) * fAlpha), 48);
    pList->AddCircle(Origin, fR, HudColor(HUD_WHITE, (St.bActive ? 0.46f : 0.34f) * fAlpha), 48, 1.5f);
    // Inner stealth walk threshold ring (62% of radius matches Blood Money's 0.6 run threshold).
    pList->AddCircle(Origin, fR * 0.62f, HudColor(HUD_WHITE, (St.bActive ? 0.18f : 0.10f) * fAlpha), 36, 1.0f);

    // Four crisp cardinal ticks on the outer rim.
    const float fTick = fR * 0.10f;
    const ImU32 lTickCol = HudColor(HUD_WHITE, 0.35f * fAlpha);
    pList->AddLine(ImVec2(Origin.x, Origin.y - fR), ImVec2(Origin.x, Origin.y - fR + fTick), lTickCol, 1.4f);
    pList->AddLine(ImVec2(Origin.x, Origin.y + fR), ImVec2(Origin.x, Origin.y + fR - fTick), lTickCol, 1.4f);
    pList->AddLine(ImVec2(Origin.x - fR, Origin.y), ImVec2(Origin.x - fR + fTick, Origin.y), lTickCol, 1.4f);
    pList->AddLine(ImVec2(Origin.x + fR, Origin.y), ImVec2(Origin.x + fR - fTick, Origin.y), lTickCol, 1.4f);

    // Crimson directional glow arc along the rim when deflecting.
    if (St.bActive && St.fMagnitude > 0.05f) {
        const float fAngle = SDL_atan2f(St.fThumbY - St.fOriginY, St.fThumbX - St.fOriginX);
        const float fSpan = 0.55f;
        const bool bRunning = St.fMagnitude > 0.58f;
        pList->PathArcTo(Origin, fR, fAngle - fSpan, fAngle + fSpan, 16);
        pList->PathStroke(HudColor(bRunning ? HUD_RED : HUD_YELLOW, 0.88f * fAlpha), 0, bRunning ? 3.2f : 2.4f);
    }

    // Floating glass thumb puck.
    const float fPuckR = fR * 0.40f;
    pList->AddCircleFilled(Thumb, fPuckR + 2.0f, HudColor(HUD_BLACK, 0.32f * fAlpha), 28);
    pList->AddCircleFilled(Thumb, fPuckR, HudColor(HUD_BLACK, (St.bActive ? 0.72f : 0.48f) * fAlpha), 28);
    pList->AddCircle(Thumb, fPuckR,
        HudColor(St.bActive && St.fMagnitude > 0.58f ? HUD_RED : HUD_WHITE, (St.bActive ? 0.92f : 0.55f) * fAlpha), 28,
        St.bActive ? 2.0f : 1.4f);
    pList->AddCircleFilled(Thumb, fPuckR * 0.28f, HudColor(HUD_WHITE, (St.bActive ? 0.75f : 0.35f) * fAlpha), 16);
}

static void DrawModeBannerHint(ImDrawList *pList, const STouchViewportSDL &V, const char *pszText, float fAlpha)
{
    if (!pszText || !pszText[0] || fAlpha <= 0.02f)
        return;
    const float fFontSize = SDL_clamp(V.fHeight * 0.032f, 11.0f, 18.0f);
    ImFont *pFont = HudCondensed();
    const ImVec2 Size = HudTextSize(pFont, fFontSize, pszText);
    const float fPadX = fFontSize * 0.8f;
    const float fPadY = fFontSize * 0.28f;
    const float fY = SDL_max(V.fSafeTop + 8.0f, 10.0f);
    const ImVec2 Min((V.fWidth - Size.x) * 0.5f - fPadX, fY);
    const ImVec2 Max((V.fWidth + Size.x) * 0.5f + fPadX, fY + Size.y + fPadY * 2.0f);
    HudBand(pList, Min, Max, SDL_max(1.5f, fFontSize * 0.12f), 0.78f * fAlpha);
    HudText(pList, pFont, fFontSize, ImVec2(Min.x + fPadX, Min.y + fPadY), HudColor(HUD_WHITE, 0.92f * fAlpha), pszText);
}

} // namespace

// ---------------------------------------------------------------------------
// Public API
// ---------------------------------------------------------------------------

bool TouchControlsSupported()
{
    return TouchControlsCoreSupported();
}

bool TouchControlsActive()
{
    return TouchControlsCoreActive(DebugUiIsOpen());
}

void TouchControlsSceneUnload()
{
    s_bMenuTapPressed = false;
    s_pMenuTapWindows = 0;
}

void TouchControlsReset()
{
    ReleasePendingMenuTap();
    TouchControlsCoreReset();
    s_bDirectLookThisFrame = false;
    s_bInstinctThisFrame = false;
    s_bMouseFingerDown = false;
}

void TouchControlsNotifyGamepadConnected(bool bConnected)
{
    TouchControlsCoreSetGamepadConnected(bConnected);
}

void TouchControlsNotifyExternalInput()
{
    TouchControlsCoreSetExternalInput(true);
}

bool TouchControlsHandleEvent(const SDL_Event &Event, SDL_Window *pWindow)
{
    EnsureHapticsRegistered();
    if (!TouchControlsSupported())
        return false;
    if (pWindow)
        s_pLastWindow = pWindow;
    else
        pWindow = s_pLastWindow;

    // Android hardware Back button maps cleanly to Back/Pause when touch is active.
    if (Event.type == SDL_EVENT_KEY_DOWN && !Event.key.repeat && Event.key.scancode == SDL_SCANCODE_AC_BACK &&
        TouchControlsActive()) {
        TouchControlsCoreBackButton();
        return true;
    }

    // Wake touch controls immediately on any finger down (even if external KBM was used).
    const bool bFingerEvent = Event.type == SDL_EVENT_FINGER_DOWN || Event.type == SDL_EVENT_FINGER_MOTION ||
        Event.type == SDL_EVENT_FINGER_UP || Event.type == SDL_EVENT_FINGER_CANCELED;
    if (bFingerEvent) {
        if (DebugUiIsOpen())
            return false;
        if (Settings().lTouchControls == TOUCH_CONTROLS_OFF)
            return false;
        if (Settings().lTouchControls == TOUCH_CONTROLS_AUTO && !TouchControlsCoreActive(false)) {
            // If only paused by external input (no physical gamepad), wake on finger down.
            if (Event.type == SDL_EVENT_FINGER_DOWN)
                TouchControlsCoreSetExternalInput(false);
        }
        if (!TouchControlsActive())
            return false;
        int lW = 0;
        int lH = 0;
        if (pWindow)
            SDL_GetWindowSize(pWindow, &lW, &lH);
        if (lW <= 0 || lH <= 0)
            return false;
        const float fW = static_cast<float>(lW);
        const float fH = static_cast<float>(lH);
        const float fX = Event.tfinger.x * fW;
        const float fY = Event.tfinger.y * fH;
        const float fDx = Event.tfinger.dx * fW;
        const float fDy = Event.tfinger.dy * fH;
        // The event's own time: the trackpad's speed needs when each move
        // happened, not when the frame handled it.
        const uint64 lNowMs = Event.tfinger.timestamp ? SDL_NS_TO_MS(Event.tfinger.timestamp) : SDL_GetTicks();
        if (Event.type == SDL_EVENT_FINGER_DOWN)
            return TouchControlsCoreFingerDown(Event.tfinger.fingerID, fX, fY, lNowMs);
        if (Event.type == SDL_EVENT_FINGER_MOTION)
            return TouchControlsCoreFingerMotion(Event.tfinger.fingerID, fX, fY, fDx, fDy, lNowMs,
                Event.tfinger.timestamp ? Event.tfinger.timestamp / 1000 : 0);
        return TouchControlsCoreFingerUp(Event.tfinger.fingerID, fX, fY, Event.type == SDL_EVENT_FINGER_CANCELED, lNowMs);
    }

    // Opt-in desktop mouse-as-touch testing (OPENBLOOD_TOUCH_MOUSE_TEST=1).
    if (MouseTestEnabled() && TouchControlsActive()) {
        const SDL_FingerID kMouseFinger = 1;
        const uint64 lNowMs = SDL_GetTicks();
        if (Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && Event.button.button == SDL_BUTTON_LEFT) {
            s_bMouseFingerDown = true;
            s_fMouseLastX = Event.button.x;
            s_fMouseLastY = Event.button.y;
            return TouchControlsCoreFingerDown(kMouseFinger, Event.button.x, Event.button.y, lNowMs);
        }
        if (Event.type == SDL_EVENT_MOUSE_MOTION && s_bMouseFingerDown) {
            const float fDx = Event.motion.x - s_fMouseLastX;
            const float fDy = Event.motion.y - s_fMouseLastY;
            s_fMouseLastX = Event.motion.x;
            s_fMouseLastY = Event.motion.y;
            return TouchControlsCoreFingerMotion(kMouseFinger, Event.motion.x, Event.motion.y, fDx, fDy, lNowMs);
        }
        if (Event.type == SDL_EVENT_MOUSE_BUTTON_UP && Event.button.button == SDL_BUTTON_LEFT && s_bMouseFingerDown) {
            s_bMouseFingerDown = false;
            return TouchControlsCoreFingerUp(kMouseFinger, Event.button.x, Event.button.y, false, lNowMs);
        }
    }

    return false;
}

void TouchControlsBeginFrame(SDL_Window *pWindow)
{
    EnsureHapticsRegistered();
    ReleasePendingMenuTap();
    if (pWindow)
        s_pLastWindow = pWindow;
    else
        pWindow = s_pLastWindow;

    const uint64 lNow = SDL_GetTicksNS();
    float fDt = 1.0f / 60.0f;
    if (s_lLastStepTicks != 0 && lNow > s_lLastStepTicks)
        fDt = static_cast<float>(static_cast<double>(lNow - s_lLastStepTicks) / 1e9);
    s_lLastStepTicks = lNow;

    if (!TouchControlsActive()) {
        s_bDirectLookThisFrame = false;
        s_bInstinctThisFrame = false;
        return;
    }

    STouchViewportSDL Viewport;
    QueryViewport(pWindow, &Viewport);
    STouchContextSDL Context;
    QueryGameContext(&Context);
    Context.bReprisalLayout = ReprisalTouchLayout();
    if (Context.bReprisalLayout) {
        Context.bTapPickup = Context.bHasPickup && !Context.bCanDisguise && PortGazeAllowsTapPickup();
        QueryReprisalHud(pWindow, Viewport, &Context);
        // The Reprisal HUD hides the game's compass and draws its own, so in
        // play the map button follows its minimap option instead.
        if (Context.eMode == TOUCH_MODE_GAMEPLAY) {
            const SModSettingDef *pMinimap = ModManagerFindSetting("openblood.hud_style", "reprisal_minimap");
            Context.bCompassVisible = !(pMinimap && pMinimap->eType == MOD_SETTING_BOOL && pMinimap->bValueBool);
        }
    }

    STouchMenuTapSDL MenuTap;
    SDL_zero(MenuTap);
    TouchControlsCoreStepFrame(Viewport, Context, fDt, &MenuTap);
    if (MenuTap.bPending)
        DispatchMenuTap(pWindow, MenuTap);
}

void TouchControlsApply(bool *pbButtons, float *pfAxes)
{
    s_bDirectLookThisFrame = false;
    s_bInstinctThisFrame = false;
    if (!TouchControlsActive())
        return;
    TouchControlsCoreSample(pbButtons, pfAxes, &s_bDirectLookThisFrame, &s_bInstinctThisFrame);
}

bool TouchControlsDirectLookActive()
{
    return TouchControlsActive() && s_bDirectLookThisFrame;
}

bool TouchControlsModBindingHeld(const char *pszModId, const char *pszBindingId)
{
    if (!TouchControlsActive() || !s_bInstinctThisFrame)
        return false;
    return pszModId && pszBindingId && SDL_strcmp(pszModId, "openblood.instinct") == 0 &&
        SDL_strcmp(pszBindingId, "instinct") == 0;
}

// Layout editor names, indexed by ETouchButtonIdSDL up to TOUCH_BTN_LAYOUT_LAST.
static const char *const s_apszLayoutNames[TOUCH_BTN_LAYOUT_LAST + 1] = { "Fire", "Extra fire", "Action", "Pick up", "Holster",
    "Items", "Reload", "Drop", "Throw", "Sneak", "Instinct", "Camera", "Zoom in", "Zoom out", "Map", "Briefing", "Pause", "Disguise",
    "Place / retrieve" };

// The editor's selection beyond the buttons: the move and camera sticks.
enum {
    EDIT_SELECT_MOVE_STICK = TOUCH_BTN_COUNT,
    EDIT_SELECT_CAMERA_STICK
};

enum EEditIconSDL {
    EDIT_ICON_LEFT,
    EDIT_ICON_RIGHT,
    EDIT_ICON_UP,
    EDIT_ICON_DOWN,
    EDIT_ICON_PLUS,
    EDIT_ICON_MINUS,
    EDIT_ICON_MENU,
    EDIT_ICON_TRASH
};

static ImU32 Brighten(ImU32 lCol, float fAmount)
{
    ImVec4 V = ImGui::ColorConvertU32ToFloat4(lCol);
    V.x = SDL_min(1.0f, V.x + fAmount);
    V.y = SDL_min(1.0f, V.y + fAmount);
    V.z = SDL_min(1.0f, V.z + fAmount);
    return ImGui::ColorConvertFloat4ToU32(V);
}

// A button with a drawn icon, so the editor needs no symbol glyphs in the font.
static bool EditIconButton(const char *pszId, ImVec2 Size, int32 lIcon, ImU32 lBackground = 0)
{
    if (lBackground) {
        ImGui::PushStyleColor(ImGuiCol_Button, lBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Brighten(lBackground, 0.1f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, Brighten(lBackground, 0.2f));
    }
    const bool bPressed = ImGui::Button(pszId, Size);
    if (lBackground)
        ImGui::PopStyleColor(3);
    const ImVec2 Min = ImGui::GetItemRectMin();
    const ImVec2 Max = ImGui::GetItemRectMax();
    const ImVec2 C((Min.x + Max.x) * 0.5f, (Min.y + Max.y) * 0.5f);
    const float s = SDL_min(Max.x - Min.x, Max.y - Min.y) * 0.28f;
    const float t = SDL_max(1.5f, s * 0.32f);
    const ImU32 lCol = ImGui::GetColorU32(ImGuiCol_Text);
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    auto P = [&](float x, float y) { return ImVec2(C.x + x * s, C.y + y * s); };
    switch (lIcon) {
    case EDIT_ICON_LEFT:
        pDraw->AddTriangleFilled(P(-0.8f, 0.0f), P(0.6f, -1.0f), P(0.6f, 1.0f), lCol);
        break;
    case EDIT_ICON_RIGHT:
        pDraw->AddTriangleFilled(P(0.8f, 0.0f), P(-0.6f, 1.0f), P(-0.6f, -1.0f), lCol);
        break;
    case EDIT_ICON_UP:
        pDraw->AddTriangleFilled(P(0.0f, -0.8f), P(1.0f, 0.6f), P(-1.0f, 0.6f), lCol);
        break;
    case EDIT_ICON_DOWN:
        pDraw->AddTriangleFilled(P(0.0f, 0.8f), P(-1.0f, -0.6f), P(1.0f, -0.6f), lCol);
        break;
    case EDIT_ICON_PLUS:
        pDraw->AddRectFilled(P(-1.0f, -0.16f), P(1.0f, 0.16f), lCol);
        pDraw->AddRectFilled(P(-0.16f, -1.0f), P(0.16f, 1.0f), lCol);
        break;
    case EDIT_ICON_MINUS:
        pDraw->AddRectFilled(P(-1.0f, -0.16f), P(1.0f, 0.16f), lCol);
        break;
    case EDIT_ICON_MENU:
        for (int32 i = -1; i <= 1; i++)
            pDraw->AddRectFilled(P(-1.0f, i * 0.6f - 0.12f), P(1.0f, i * 0.6f + 0.12f), lCol, s * 0.1f);
        break;
    case EDIT_ICON_TRASH:
        pDraw->AddRectFilled(P(-0.9f, -0.78f), P(0.9f, -0.6f), lCol);
        pDraw->AddRect(P(-0.3f, -1.0f), P(0.3f, -0.74f), lCol, 0.0f, 0, t * 0.8f);
        pDraw->AddRect(P(-0.68f, -0.46f), P(0.68f, 1.0f), lCol, s * 0.12f, 0, t);
        for (int32 i = -1; i <= 1; i++)
            pDraw->AddLine(P(i * 0.3f, -0.24f), P(i * 0.3f, 0.78f), lCol, t * 0.8f);
        break;
    default:
        break;
    }
    return bPressed;
}

// Text vertically centred in a row lHeight tall.
static void EditLabel(const char *pszText, float fHeight, ImU32 lCol)
{
    const ImVec2 Size = ImGui::CalcTextSize(pszText);
    const ImVec2 Pos = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(Size.x, fHeight));
    ImGui::GetWindowDrawList()->AddText(ImVec2(Pos.x, Pos.y + (fHeight - Size.y) * 0.5f), lCol, pszText);
}

static float StepTenth(float fValue, float fStep, float fMin, float fMax)
{
    return SDL_clamp(SDL_roundf((fValue + fStep) * 10.0f) / 10.0f, fMin, fMax);
}

// Reprisal's opacity buttons snap to the next multiple of 5 % up or down,
// down to 5 %.
static float StepOpacity(float fValue, bool bUp)
{
    const float fSteps = fValue * 20.0f;
    const float fNext = bUp ? SDL_floorf(fSteps + 1e-3f) + 1.0f : SDL_ceilf(fSteps - 1e-3f) - 1.0f;
    return SDL_clamp(fNext / 20.0f, TOUCH_BUTTON_OPACITY_MIN, TOUCH_BUTTON_OPACITY_MAX);
}

// A value with its minus and plus buttons, as Reprisal's editor rows.
static bool EditStepper(const char *pszId, const char *pszLabel, const char *pszValue, float fRow, int32 *plValue, int32 lStep,
    int32 lMin, int32 lMax)
{
    const ImU32 lText = IM_COL32(255, 255, 255, 255);
    const ImU32 lValue = IM_COL32(236, 214, 40, 255);
    EditLabel(pszLabel, fRow, lText);
    ImGui::SameLine();
    EditLabel(pszValue, fRow, lValue);
    ImGui::SameLine();
    ImGui::PushID(pszId);
    const int32 lOld = *plValue;
    if (EditIconButton("##less", ImVec2(fRow, fRow), EDIT_ICON_MINUS))
        *plValue = SDL_clamp(*plValue - lStep, lMin, lMax);
    ImGui::SameLine();
    if (EditIconButton("##more", ImVec2(fRow, fRow), EDIT_ICON_PLUS))
        *plValue = SDL_clamp(*plValue + lStep, lMin, lMax);
    ImGui::PopID();
    return *plValue != lOld;
}

// The launcher owns input while this full-size preview is open. The buttons
// use the gameplay layout, safe area and renderer so the drag matches play.
// The Reprisal layout adds Reprisal's editor: a preset carousel with new and
// delete, a tray of every control (add), and the selected control's scale,
// opacity, position nudges and delete, or a stick's deadzones, sensitivity
// and inversion.
bool TouchControlsEditLayout(SDL_Window *window)
{
    STouchViewportSDL view;
    QueryViewport(window, &view);
    STouchContextSDL context = {};
    context.eMode = TOUCH_MODE_GAMEPLAY;
    context.bReprisalLayout = ReprisalTouchLayout();
    context.bRightHandOccupied = context.bHasItem = context.bHasWeapon = true;
    // Reprisal's throw button is for items other than guns.
    context.bHasFirearm = !context.bReprisalLayout;
    context.bHasAction = context.bHasPickup = context.bHasDrop = true;
    context.bFirstPerson = context.bFirstPersonAllowed = context.bCanThrow = context.bHasInstinct = true;
    context.bCanReload = context.bCanDisguise = context.bCanPlace = context.bTapAction = true;
    context.lActionType = eGrab;
    TouchControlsCoreStepFrame(view, context, 0, nullptr);
    STouchRenderSnapshotSDL snap;
    TouchControlsCoreGetSnapshot(&snap, true);
    ImDrawList *draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(ImVec2(0, 0), ImVec2(view.fWidth, view.fHeight), IM_COL32(53, 55, 57, 255));
    DrawThumbstick(draw, snap.Stick, 1, snap.Context.bReprisalLayout);
    if (snap.Context.bReprisalLayout)
        DrawThumbstick(draw, snap.LookStick, 1, true);
    static int dragging = TOUCH_BTN_NONE;
    static bool palette = true;
    static int selected = TOUCH_BTN_NONE;
    // The preset panel and the selected control's strip, as last drawn.
    static ImVec2 toolMin[2];
    static ImVec2 toolMax[2];
    const float iconSize = SDL_clamp(view.fHeight * 0.095f, 34.f, 74.f);
    const float trayHeight = iconSize + ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ScrollbarSize + 10;
    const float trayTop = view.fHeight - view.fSafeBottom - trayHeight;
    const bool reprisal = context.bReprisalLayout;
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    bool inTools = reprisal && palette && mouse.y >= trayTop;
    for (int k = 0; k < 2 && reprisal; ++k)
        inTools |= mouse.x >= toolMin[k].x && mouse.y >= toolMin[k].y && mouse.x <= toolMax[k].x && mouse.y <= toolMax[k].y;
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        dragging = TOUCH_BTN_NONE;
    const bool clicked = !inTools && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
    bool clickedButton = false;
    for (int i = 0; i <= TOUCH_BTN_LAYOUT_LAST; ++i) {
        const STouchButtonRectSDL &b = snap.aButtons[i];
        if (!b.bVisible)
            continue;
        const float dx = mouse.x - b.fX;
        const float dy = mouse.y - b.fY;
        const bool over = reprisal || !b.bCircle ? b.ContainsVcpPoint(mouse.x, mouse.y) : dx * dx + dy * dy <= b.fW * b.fW;
        if (over && clicked) {
            dragging = i;
            clickedButton = true;
            if (reprisal)
                selected = i;
        }
        if (!reprisal || !TouchIcons::DrawEditor(draw, b, context)) {
            if (b.bCircle)
                DrawCircleTouchButton(draw, b, dragging == i ? 1 : 0, 1, snap);
            else
                DrawPillTouchButton(draw, b, dragging == i ? 1 : 0, 1, reprisal);
        }
        if (reprisal && selected == i) {
            const ImU32 mark = HudColor(HUD_YELLOW, 0.95f);
            if (b.bCircle)
                draw->AddCircle(ImVec2(b.fX, b.fY), b.fW + 4, mark, 40, 2.5f);
            else
                draw->AddRect(ImVec2(b.fX - 4, b.fY - 4), ImVec2(b.fX + b.fW + 4, b.fY + b.fH + 4), mark, 3.0f, 0, 2.5f);
        }
    }
    // A stick is selected for its options; the sticks keep their places.
    const STouchStickStateSDL *sticks[2] = { &snap.Stick, &snap.LookStick };
    for (int k = 0; k < 2 && reprisal; ++k) {
        const STouchStickStateSDL &stick = *sticks[k];
        if (!stick.bVisible)
            continue;
        const float dx = mouse.x - stick.fHomeX;
        const float dy = mouse.y - stick.fHomeY;
        if (clicked && !clickedButton && dx * dx + dy * dy <= stick.fRadius * stick.fRadius)
            selected = EDIT_SELECT_MOVE_STICK + k;
        if (selected == EDIT_SELECT_MOVE_STICK + k)
            draw->AddCircle(ImVec2(stick.fHomeX, stick.fHomeY), stick.fRadius + 4, HudColor(HUD_YELLOW, 0.95f), 48, 2.5f);
    }
    // Reprisal's offsets are fractions of the window; the port's layout's of
    // its safe area.
    float canvasW = 1920.0f;
    float canvasH = 1080.0f;
    TouchControlsCoreCanvas(view, &canvasW, &canvasH);
    if (dragging != TOUCH_BTN_NONE && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0)) {
        const ImVec2 delta = ImGui::GetIO().MouseDelta;
        const float unit = SDL_clamp(view.fHeight / 400.0f, 0.72f, 1.45f);
        float w = view.fWidth - SDL_max(view.fSafeLeft + 4 * unit, 10 * unit) - SDL_max(view.fSafeRight + 4 * unit, 10 * unit);
        float h = view.fHeight - SDL_max(view.fSafeTop + 4 * unit, 8 * unit) - SDL_max(view.fSafeBottom + 4 * unit, 10 * unit);
        if (reprisal) {
            w = view.fWidth;
            h = view.fHeight;
        }
        float *offset = Settings().touchOffset[dragging];
        offset[0] = SDL_clamp(offset[0] + delta.x / SDL_max(w, 1.f), -1.f, 1.f);
        offset[1] = SDL_clamp(offset[1] + delta.y / SDL_max(h, 1.f), -1.f, 1.f);
    }
    if (!reprisal) {
        ImGui::SetCursorScreenPos(ImVec2(view.fWidth * 0.45f, view.fSafeTop + 8));
        return ImGui::Button("Done");
    }

    SSettingsSDL &S = Settings();
    const ImU32 text = IM_COL32(255, 255, 255, 255);
    const ImU32 value = IM_COL32(236, 214, 40, 255);
    const float row = SDL_clamp(view.fHeight * 0.07f, ImGui::GetFrameHeight(), ImGui::GetFrameHeight() * 2.2f);
    const float gap = SDL_max(3.f, row * 0.15f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(gap * 1.5f, gap * 1.5f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(gap, gap));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(12, 12, 13, 235));

    // Preset carousel: < name >, Done; then new, the control tray, delete.
    const float panelW = SDL_min(row * 9.5f, view.fWidth - view.fSafeLeft - view.fSafeRight - 16);
    ImGui::SetCursorScreenPos(ImVec2((view.fWidth - panelW) * 0.5f, view.fSafeTop + 6));
    ImGui::BeginChild("##touch_presets", ImVec2(panelW, 0), ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding,
        ImGuiWindowFlags_NoScrollbar);
    const float inner = ImGui::GetContentRegionAvail().x;
    const int32 count = SDL_max(S.lTouchPresetCount, 1);
    if (EditIconButton("##previous", ImVec2(row, row), EDIT_ICON_LEFT))
        SettingsSelectTouchPreset(&S, (S.lTouchPreset + count - 1) % count);
    ImGui::SameLine();
    const float doneW = ImGui::CalcTextSize("Done").x + row;
    const float nameW = SDL_max(row, inner - row * 2 - doneW - gap * 3);
    const ImVec2 namePos = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(nameW, row));
    {
        const char *name = S.lTouchPreset > 0 ? S.touchPresets[S.lTouchPreset].szName : "Default";
        const ImVec2 size = ImGui::CalcTextSize(name);
        ImDrawList *panel = ImGui::GetWindowDrawList();
        panel->AddText(ImVec2(namePos.x + (nameW - size.x) * 0.5f, namePos.y + (row * 0.9f - size.y) * 0.5f), text, name);
        // One dot per preset, filled for the active one.
        const float dot = SDL_max(2.f, row * 0.07f);
        const float x0 = namePos.x + nameW * 0.5f - (count - 1) * dot * 1.6f;
        for (int32 i = 0; i < count; ++i) {
            const ImVec2 at(x0 + i * dot * 3.2f, namePos.y + row - dot * 1.2f);
            if (i == S.lTouchPreset)
                panel->AddCircleFilled(at, dot, text, 12);
            else
                panel->AddCircle(at, dot, text, 12, 1.2f);
        }
    }
    ImGui::SameLine();
    if (EditIconButton("##next", ImVec2(row, row), EDIT_ICON_RIGHT))
        SettingsSelectTouchPreset(&S, (S.lTouchPreset + 1) % count);
    ImGui::SameLine();
    const bool done = ImGui::Button("Done", ImVec2(doneW, row));
    const ImVec2 tool((inner - gap * 2) / 3, row * 0.8f);
    ImGui::BeginDisabled(count >= TOUCH_PRESET_MAX);
    if (EditIconButton("##add", tool, EDIT_ICON_PLUS, IM_COL32(52, 146, 86, 255)))
        SettingsAddTouchPreset(&S);
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("New preset from this layout");
    ImGui::SameLine();
    if (EditIconButton("##tray", tool, EDIT_ICON_MENU, IM_COL32(118, 118, 118, 255)))
        palette = !palette;
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", palette ? "Hide the controls" : "Show all controls");
    ImGui::SameLine();
    if (EditIconButton("##delete", tool, EDIT_ICON_TRASH, IM_COL32(170, 22, 18, 255)))
        SettingsDeleteTouchPreset(&S);
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", S.lTouchPreset > 0 ? "Delete this preset" : "Reset the default layout");
    toolMin[0] = ImGui::GetWindowPos();
    toolMax[0] = ImVec2(toolMin[0].x + ImGui::GetWindowWidth(), toolMin[0].y + ImGui::GetWindowHeight());
    ImGui::EndChild();

    // The selected control's options, on the other half of the screen so the
    // strip never covers the control.
    toolMin[1] = toolMax[1] = ImVec2(0, 0);
    const bool stickSelected = selected == EDIT_SELECT_MOVE_STICK || selected == EDIT_SELECT_CAMERA_STICK;
    if (stickSelected && !sticks[selected - EDIT_SELECT_MOVE_STICK]->bVisible)
        selected = TOUCH_BTN_NONE;
    if ((selected > TOUCH_BTN_NONE && selected <= TOUCH_BTN_LAYOUT_LAST) || stickSelected) {
        static ImVec2 stripSize;
        float centreY = 0.0f;
        if (stickSelected) {
            centreY = sticks[selected - EDIT_SELECT_MOVE_STICK]->fHomeY;
        } else {
            const STouchButtonRectSDL &b = snap.aButtons[selected];
            centreY = b.bCircle ? b.fY : b.fY + b.fH * 0.5f;
        }
        const float bottom = palette ? trayTop : view.fHeight - view.fSafeBottom;
        const float y = centreY > view.fHeight * 0.5f ? toolMax[0].y + gap : bottom - stripSize.y - gap;
        ImGui::SetCursorScreenPos(ImVec2(SDL_max(view.fSafeLeft, (view.fWidth - stripSize.x) * 0.5f), y));
        ImGui::BeginChild("##touch_button", ImVec2(0, 0),
            ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding,
            ImGuiWindowFlags_NoScrollbar);
        char label[32];
        const ImVec2 square(row, row);
        if (stickSelected) {
            // Joystick Options: deadzones in 10 % steps up to 40 %,
            // sensitivity 0-10, and either axis inverted.
            STouchStickSDL &cfg = S.touchSticks[selected == EDIT_SELECT_CAMERA_STICK ? TOUCH_STICK_LOOK : TOUCH_STICK_MOVE];
            EditLabel(selected == EDIT_SELECT_CAMERA_STICK ? "Camera stick" : "Move stick", row, value);
            ImGui::SameLine(0, gap * 4);
            SDL_snprintf(label, sizeof(label), "%d%%", static_cast<int>(cfg.lInnerDeadzone));
            EditStepper("inner", "Inner deadzone:", label, row, &cfg.lInnerDeadzone, 10, 0, TOUCH_STICK_DEADZONE_MAX);
            ImGui::SameLine(0, gap * 4);
            SDL_snprintf(label, sizeof(label), "%d%%", static_cast<int>(cfg.lOuterDeadzone));
            EditStepper("outer", "Outer deadzone:", label, row, &cfg.lOuterDeadzone, 10, 0, TOUCH_STICK_DEADZONE_MAX);
            ImGui::SameLine(0, gap * 4);
            SDL_snprintf(label, sizeof(label), "%d", static_cast<int>(cfg.lSensitivity));
            EditStepper("sensitivity", "Sensitivity:", label, row, &cfg.lSensitivity, 1, 0, TOUCH_STICK_SENSITIVITY_MAX);
            ImGui::SameLine(0, gap * 4);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (row - ImGui::GetFrameHeight()) * 0.5f);
            ImGui::Checkbox("Invert X", &cfg.bInvertX);
            ImGui::SameLine();
            ImGui::Checkbox("Invert Y", &cfg.bInvertY);
        } else {
            float &scale = S.touchButtonScale[selected];
            float &opacity = S.touchButtonOpacity[selected];
            float *offset = S.touchOffset[selected];
            if (scale <= 0)
                scale = 1;
            if (opacity <= 0)
                opacity = 1;
            EditLabel(s_apszLayoutNames[selected], row, value);
            ImGui::SameLine(0, gap * 4);
            EditLabel("Scale:", row, text);
            ImGui::SameLine();
            SDL_snprintf(label, sizeof(label), "%d%%", static_cast<int>(SDL_roundf(scale * 100)));
            EditLabel(label, row, value);
            ImGui::SameLine();
            if (EditIconButton("##smaller", square, EDIT_ICON_MINUS))
                scale = StepTenth(scale, -0.1f, TOUCH_BUTTON_SCALE_MIN, TOUCH_BUTTON_SCALE_MAX);
            ImGui::SameLine();
            if (EditIconButton("##larger", square, EDIT_ICON_PLUS))
                scale = StepTenth(scale, 0.1f, TOUCH_BUTTON_SCALE_MIN, TOUCH_BUTTON_SCALE_MAX);
            ImGui::SameLine(0, gap * 4);
            EditLabel("Opacity:", row, text);
            ImGui::SameLine();
            SDL_snprintf(label, sizeof(label), "%d%%", static_cast<int>(SDL_roundf(opacity * 100)));
            EditLabel(label, row, value);
            ImGui::SameLine();
            if (EditIconButton("##fainter", square, EDIT_ICON_MINUS))
                opacity = StepOpacity(opacity, false);
            ImGui::SameLine();
            if (EditIconButton("##stronger", square, EDIT_ICON_PLUS))
                opacity = StepOpacity(opacity, true);
            ImGui::SameLine(0, gap * 4);
            EditLabel("Position:", row, text);
            // Each press moves the control 2 canvas units.
            ImGui::PushItemFlag(ImGuiItemFlags_ButtonRepeat, true);
            const struct {
                const char *id;
                int32 icon;
                int axis;
                float step;
            } nudges[] = {
                { "##left", EDIT_ICON_LEFT, 0, -2.0f / canvasW }, { "##up", EDIT_ICON_UP, 1, -2.0f / canvasH },
                { "##down", EDIT_ICON_DOWN, 1, 2.0f / canvasH }, { "##right", EDIT_ICON_RIGHT, 0, 2.0f / canvasW }
            };
            for (const auto &nudge : nudges) {
                ImGui::SameLine();
                if (EditIconButton(nudge.id, square, nudge.icon))
                    offset[nudge.axis] = SDL_clamp(offset[nudge.axis] + nudge.step, -1.f, 1.f);
            }
            ImGui::PopItemFlag();
            // Delete: the control leaves the layout; the tray adds it back.
            if (selected != TOUCH_BTN_PAUSE) {
                ImGui::SameLine(0, gap * 4);
                if (EditIconButton("##remove", square, EDIT_ICON_TRASH, IM_COL32(170, 22, 18, 255))) {
                    S.touchHidden[selected] = true;
                    selected = TOUCH_BTN_NONE;
                }
                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("Delete this control");
            }
        }
        toolMin[1] = ImGui::GetWindowPos();
        stripSize = ImGui::GetWindowSize();
        toolMax[1] = ImVec2(toolMin[1].x + stripSize.x, toolMin[1].y + stripSize.y);
        ImGui::EndChild();
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);

    // Every control (the Reprisal layout has no action or items button): tap
    // to select, double-tap to add or delete.
    if (palette) {
        ImGui::SetCursorScreenPos(ImVec2(view.fSafeLeft, trayTop));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(15, 15, 16, 240));
        ImGui::BeginChild("Layout controls", ImVec2(view.fWidth - view.fSafeLeft - view.fSafeRight, trayHeight),
            0, ImGuiWindowFlags_HorizontalScrollbar);
        ImGui::TextColored(ImVec4(1, 1, 1, 1), "Tap a control to adjust it; double-tap to add or delete it");
        bool first = true;
        for (int i = 0; i <= TOUCH_BTN_LAYOUT_LAST; ++i) {
            if (i == TOUCH_BTN_INVENTORY || i == TOUCH_BTN_ACTION || i == TOUCH_BTN_PAUSE)
                continue;
            if (!first)
                ImGui::SameLine(0, 8);
            first = false;
            bool &hidden = S.touchHidden[i];
            ImGui::InvisibleButton(s_apszLayoutNames[i], ImVec2(iconSize, iconSize));
            const ImVec2 pos = ImGui::GetItemRectMin();
            STouchButtonRectSDL item = snap.aButtons[i];
            item.eId = static_cast<ETouchButtonIdSDL>(i);
            item.fAlpha = hidden ? 0.44f : 1.f;
            const bool utility = i == TOUCH_BTN_BRIEFING || i == TOUCH_BTN_MAP;
            item.bCircle = !utility;
            item.fW = item.fH = iconSize * (utility ? .85f : .43f);
            item.fX = pos.x + iconSize * (utility ? .075f : .5f);
            item.fY = pos.y + iconSize * (utility ? .075f : .5f);
            if (utility)
                DrawPillTouchButton(ImGui::GetWindowDrawList(), item, 0, 1, true);
            else
                DrawCircleTouchButton(ImGui::GetWindowDrawList(), item, 0, 1, snap);
            if (selected == i)
                ImGui::GetWindowDrawList()->AddRect(pos, ImVec2(pos.x + iconSize, pos.y + iconSize), HudColor(HUD_YELLOW, 0.9f), 4.0f, 0, 2.0f);
            if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
                selected = i;
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("%s", s_apszLayoutNames[i]);
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    hidden = !hidden;
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();
    }
    if (done) {
        palette = true;
        selected = TOUCH_BTN_NONE;
    }
    return done;
}

void TouchControlsDraw()
{
    if (!TouchControlsActive())
        return;

    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);
    if (Snap.eMode == TOUCH_MODE_HIDDEN || Snap.Viewport.fWidth <= 1.0f || Snap.Viewport.fHeight <= 1.0f)
        return;

    ImDrawList *pList = ImGui::GetForegroundDrawList();
    if (!pList)
        return;

    // At the default slider position retain the layout's own alpha range.
    const bool bVcp = Snap.Context.bReprisalLayout &&
        (Snap.eMode == TOUCH_MODE_GAMEPLAY || (Snap.eMode == TOUCH_MODE_ACTION_LIST && Snap.Context.bPickupListOpen));
    const float fOpacity = SDL_clamp(Settings().fTouchOpacity, 0.2f, 1.0f) / (bVcp ? DEFAULT_TOUCH_OPACITY : 1.0f);

    // 1. Movement thumbstick (gameplay).
    DrawThumbstick(pList, Snap.Stick, fOpacity, Snap.Context.bReprisalLayout);
    DrawThumbstick(pList, Snap.LookStick, fOpacity, Snap.Context.bReprisalLayout);

    // 2. Context-aware buttons (circles and pills).
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        const STouchButtonRectSDL &B = Snap.aButtons[i];
        if (!B.bVisible)
            continue;
        // The live radar is the map button when it occupies its default slot.
        if (Snap.eMode == TOUCH_MODE_GAMEPLAY && Snap.Context.bReprisalLayout && B.eId == TOUCH_BTN_MAP &&
            !Snap.Context.bCompassVisible && !Settings().touchOffset[TOUCH_BTN_MAP][0] && !Settings().touchOffset[TOUCH_BTN_MAP][1])
            continue;
        if (B.bCircle)
            DrawCircleTouchButton(pList, B, Snap.afButtonPress[i], fOpacity, Snap);
        else
            DrawPillTouchButton(pList, B, Snap.afButtonPress[i], fOpacity, bVcp);
    }

    // 3. Subtle mode guidance headers for Inventory and Pause Map.
    if (Snap.eMode == TOUCH_MODE_INVENTORY)
        DrawModeBannerHint(pList, Snap.Viewport, "SWIPE TO BROWSE   |   TAP EQUIP", fOpacity);
    else if (Snap.eMode == TOUCH_MODE_MAP)
        DrawModeBannerHint(pList, Snap.Viewport, "DRAG TO PAN   |   PINCH TO ZOOM", fOpacity);

    // 4. Tactile expanding tap ripples (menus).
    for (int32 i = 0; i < static_cast<int32>(SDL_arraysize(Snap.aRipples)); i++) {
        const STouchRippleSDL &R = Snap.aRipples[i];
        if (!R.bActive)
            continue;
        const float t = SDL_clamp(R.fAge / 0.35f, 0.0f, 1.0f);
        const float fRad = 8.0f + 26.0f * t;
        const float fA = (1.0f - t) * (1.0f - t) * 0.75f * fOpacity;
        pList->AddCircle(ImVec2(R.fX, R.fY), fRad, HudColor(HUD_RED, fA), 24, 2.0f);
        pList->AddCircle(ImVec2(R.fX, R.fY), fRad * 0.65f, HudColor(HUD_WHITE, fA * 0.8f), 20, 1.2f);
    }
}

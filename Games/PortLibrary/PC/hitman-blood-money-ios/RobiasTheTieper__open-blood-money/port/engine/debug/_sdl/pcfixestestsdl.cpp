// Test hooks for the PC version's fixes and the widescreen scope
// (docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification).
// OPENBLOOD_PCFIXES_TEST names a scenario; each logs "pcfixes test:" lines that
// show the game's behaviour with pc_fixes off and on, so a scripted run documents
// the difference. Without the variable nothing here runs.
//
//   logic   InvertHorizontal through a profile's option load; the briefing
//           capitals; the VHS tape (M02) and the garage door (M05) where the
//           scene has them; the sniper case's measuring point; water patches.
//   scope   gives 47 the W2000 and opens its scope, then the binoculars, for
//           captures (OPENBLOOD_CAPTURE_DIR).
//   garage  moves 47 to M05's garage door, so a capture shows the action's text.
//   water   lists the scene's water patches, moves 47 to
//           OPENBLOOD_PCFIXES_WATER_AT and, once the game sets m_bIsInWater while
//           an input script walks him, asks whether the sniper case may be
//           unpacked there (docs/development/port/pc-data.md, "Water in play").
//   credits opens the front end's credits (CreditsMenu, ZTextCredits) on the
//           title screen, for captures of its blank lines.
//   mouse   logs the camera's heading while an input script moves the mouse
//           (mousex lines), in third person and then through the W2000's scope.
#include "engine/debug/_sdl/pcfixestestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/system/cconfiguration.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/watermanager.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/elements/option.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/levelcontrolm05.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "common/zstl/zstlstring.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

OBM_PRIVATE_MEMBER(PcFixesGarageAction, ZHM3LevelControlM05, REF, m_rGarageDoorAction);
OBM_PRIVATE_MEMBER(PcFixesGarageArea, ZHM3LevelControlM05, ZGEOM *, m_pGarageDoorActionArea);
OBM_PRIVATE_MEMBER(PcFixesWaterPatchCount, ZWaterManager, int, m_iNumPatches);
OBM_PRIVATE_MEMBER(PcFixesWaterPatches, ZWaterManager, SWaterPatchInst **, m_pPatches);
OBM_PRIVATE_MEMBER(PcFixesWaterPatchRoom, ZWaterManager, int, m_iTotalPatches);
OBM_PRIVATE_MEMBER(PcFixesWaterRipples, ZWaterManager, int, m_iNumRipples);

static int32 WaterPatchCount()
{
    return g_pWaterManager ? g_pWaterManager->*OBM_PRIVATE(PcFixesWaterPatchCount) : 0;
}

static const SWaterPatchInst *WaterPatch(int32 i)
{
    return (g_pWaterManager->*OBM_PRIVATE(PcFixesWaterPatches))[i];
}

static uint32 s_lHitmanFrames;
static const char *s_pszScenario;
static ZItem *s_pScopeWeapon;

static const char *LevelName()
{
    ZHM3GameData *pData = DebugGameData();
    return pData ? pData->GetLevelLinking()->GetCurrentLevelName() : "";
}

// The first item in the scene of the given type.
static ZItem *ItemOfType(EHM3ItemType eType)
{
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (pGeom && IsGeomType<ZItem>(pGeom) && ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(pGeom)) == eType)
            return static_cast<ZItem *>(pGeom);
    }
    return 0;
}

static void TestInvertHorizontal()
{
    IOptionsInterface *pOptions = g_pGameData->GetMenuElements()->GetOptionsInterface();
    if (!pOptions)
        return;
    const bool bSetting = Settings().bPcFixes;
    for (int32 lFix = 0; lFix != 2; lFix++) {
        Settings().bPcFixes = lFix != 0;
        // A profile saved while player 0's InvertHorizontal was on (from the
        // InvertHorizontalPlayer0 option), loaded again as the profile screen does.
        g_pSysInterface->GetConfiguration()->SetInvertHorizontal(true, 0);
        int aiOptions[32];
        SDL_zeroa(aiOptions);
        pOptions->SaveOptions(aiOptions, 32, 0);
        pOptions->LoadOptions(aiOptions, 32, 0);
        SDL_Log("pcfixes test: pc_fixes=%d InvertHorizontal on before the profile load, %d after it", lFix,
            pOptions->GetOptionValue("InvertHorizontal", 0));
    }
    g_pSysInterface->GetConfiguration()->SetInvertHorizontal(false, 0);
    Settings().bPcFixes = bSetting;
}

static void TestCapitals()
{
    const bool bSetting = Settings().bPcFixes;
    // German, French and Danish details as the briefings show them.
    static const char *const s_apszText[] = { "Gr\xC3\xB6\xC3\x9F"
                                              "e: 1,85 m",
        "\xC3\x82ge: 45 ans", "H\xC3\xA5r: gr\xC3\xA5t", "\xC3\xA9l\xC3\xA8ve \xC3\xB7 \xC3\xBF" };
    for (int32 i = 0; i != SDL_arraysize(s_apszText); i++) {
        for (int32 lFix = 0; lFix != 2; lFix++) {
            Settings().bPcFixes = lFix != 0;
            zstring sText(s_apszText[i]);
            sText.to_upper();
            SDL_Log("pcfixes test: pc_fixes=%d to_upper(\"%s\") = \"%s\"", lFix, s_apszText[i], sText.c_str());
            zstring sUpper;
            g_pGameData->ZStringToUpper(sUpper, s_apszText[i]);
            SDL_Log("pcfixes test: pc_fixes=%d ZStringToUpper(\"%s\") = \"%s\"", lFix, s_apszText[i], sUpper.c_str());
        }
    }
    Settings().bPcFixes = bSetting;
}

static void TestVhsTape(ZHitman3 *pHitman)
{
    ZItem *pTape = ItemOfType(eHM3ItemVHSCassette);
    if (!pTape)
        return;
    const bool bSetting = Settings().bPcFixes;
    for (int32 lFix = 0; lFix != 2; lFix++) {
        Settings().bPcFixes = lFix != 0;
        SDL_Log("pcfixes test: pc_fixes=%d CanPullOutFromInventory(%s) = %d", lFix, pTape->Name(), pHitman->CanPullOutFromInventory(pTape) ? 1 : 0);
    }
    Settings().bPcFixes = bSetting;
}

static void TestGarageNames()
{
    if (SDL_strcmp(LevelName(), "M05") != 0)
        return;
    ZHM3LevelControlM05 *pLevel = static_cast<ZHM3LevelControlM05 *>(DebugGameData()->GetLevelControl());
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(pLevel->*OBM_PRIVATE(PcFixesGarageAction)));
    if (pAction)
        SDL_Log("pcfixes test: pc_fixes=%d M05 garage door action \"%s\"", Settings().bPcFixes ? 1 : 0, pAction->GetActionName());
}

static void TestSniperCase()
{
    ZItem *pCase = ItemOfType(eHM3ContainerSuitcaseSniper01);
    if (!pCase) {
        ZItemTemplate *pTemplate = 0;
        ZHM3GameData *pLevel = DebugGameData();
        for (int32 i = 0; pLevel && i < pLevel->GetNumItemTemplates() && !pTemplate; i++) {
            ZGEOM *pGeom = pLevel->GetItemTemplate(i);
            if (pGeom && pGeom->Name() && ZHM3ItemTool::GetHM3Type(pGeom->Name()) == eHM3ContainerSuitcaseSniper01)
                pTemplate = static_cast<ZItemTemplate *>(pGeom);
        }
        SDL_Log("pcfixes test: no sniper case in the scene; template %s", pTemplate ? pTemplate->Name() : "none");
        if (!pTemplate)
            return;
        // A new case on the ground in front of 47, as one he put down.
        pCase = pTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, true, true);
        if (!pCase)
            return;
        V3 vAt;
        vreset(vAt);
        DebugGameData()->GetHitman()->GetRootPoint(vAt);
        vAt[0] += 100.0f;
        pCase->SetWorldPosition(vAt);
        pCase->MakeActive();
    }
    V3 vCen;
    V3 vCenSize;
    V3 vSize;
    pCase->GetCen(vCen);
    pCase->GetRootPoint(vCen);
    ZHM3ItemTool::GetCenSize(pCase, vCenSize, vSize);
    pCase->GetRootPoint(vCenSize);
    V3 vDiff;
    vsub(vDiff, vCenSize, vCen);
    SDL_Log("pcfixes test: sniper case %s GetCen (%.1f %.1f %.1f), mesh centre (%.1f %.1f %.1f), %.1f apart, %.1f horizontally", pCase->Name(), vCen[0], vCen[1],
        vCen[2], vCenSize[0], vCenSize[1], vCenSize[2], vlen(vDiff), SDL_sqrtf(vDiff[0] * vDiff[0] + vDiff[2] * vDiff[2]));
}

// The room every sound object in the scene finds itself in, with the PS2's
// rotation (nine floats from m_vOrientation) and the PC version's (createmat).
static void TestSoundRooms()
{
    const bool bSetting = Settings().bPcFixes;
    int32 lObjects = 0;
    int32 lSame = 0;
    int32 lDiffer = 0;
    int32 alNone[2] = { 0, 0 };
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZSNDOBJ>(pGeom))
            continue;
        ZSoundObject *pSound = static_cast<ZSNDOBJ *>(pGeom)->GetSoundObject();
        if (!pSound)
            continue;
        ZROOM *apRoom[2];
        for (int32 lFix = 0; lFix != 2; lFix++) {
            Settings().bPcFixes = lFix != 0;
            apRoom[lFix] = pSound->GetCurrentRoom();
            alNone[lFix] += apRoom[lFix] ? 0 : 1;
        }
        lObjects++;
        if (apRoom[0] == apRoom[1]) {
            lSame++;
        } else {
            lDiffer++;
            if (lDiffer <= 10)
                SDL_Log("pcfixes test: sound %s: room %s with the PS2 rotation, %s with createmat", BaseGeomName(pBase),
                    apRoom[0] ? BaseGeomName(apRoom[0]->m_pBaseGeom) : "none", apRoom[1] ? BaseGeomName(apRoom[1]->m_pBaseGeom) : "none");
        }
    }
    Settings().bPcFixes = bSetting;
    SDL_Log("pcfixes test: %d sound objects: %d find the same room, %d another; no room: %d with the PS2 rotation, %d with createmat", lObjects,
        lSame, lDiffer, alNone[0], alNone[1]);
}

static void LogWaterPatches()
{
    SDL_Log("pcfixes test: water manager %s, %d of %d patches allocated", g_pWaterManager ? "present" : "missing", WaterPatchCount(),
        g_pWaterManager ? g_pWaterManager->*OBM_PRIVATE(PcFixesWaterPatchRoom) : 0);
    if (!g_pWaterManager)
        return;
    for (int32 i = 0; i < WaterPatchCount(); i++) {
        const SWaterPatchInst *p = WaterPatch(i);
        SDL_Log("pcfixes test: water patch %d at (%.0f %.0f %.0f), %d x %d segments of %.0f x %.0f", i, p->fXPos, p->fYPos, p->fZPos, p->iXsegs, p->iZsegs,
            p->fSegSizeX, p->fSegSizeZ);
    }
}

static void RunLogic(ZHitman3 *pHitman)
{
    SDL_Log("pcfixes test: level %s, pc_fixes=%d", LevelName(), Settings().bPcFixes ? 1 : 0);
    TestInvertHorizontal();
    TestCapitals();
    TestVhsTape(pHitman);
    TestGarageNames();
    TestSniperCase();
    TestSoundRooms();
    LogWaterPatches();
}

static void RunScope(ZHitman3 *pHitman, uint32 lFrame)
{
    ZHM3Camera *pCamera = pHitman->CameraControl();
    if (lFrame == 100) {
        // The first weapon lying in the scene whose template has a scope.
        ZItem *pSniper = 0;
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && !pSniper; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pGeom = pBase->m_pExtraGeom;
            if (!pGeom || !IsGeomType<ZItem>(pGeom))
                continue;
            ZItem *pItem = static_cast<ZItem *>(pGeom);
            if (!pItem->GetItemOwner() && pItem->GetItemTemplate() && pItem->GetItemTemplate()->FindEvent("ZHM3WeaponScope"))
                pSniper = pItem;
        }
        SDL_Log("pcfixes test: scoped weapon %s", pSniper ? pSniper->Name() : "missing");
        // OPENBLOOD_PCFIXES_SNIPER names a template of the scene's weapon groups
        // to create instead (Custom_SniperRifle, the W2000).
        const char *pszSniper = SDL_getenv("OPENBLOOD_PCFIXES_SNIPER");
        if (pszSniper && pszSniper[0]) {
            s_pScopeWeapon = pHitman->AddItemToInventory(pszSniper, true);
            SDL_Log("pcfixes test: created %s: %s", pszSniper, s_pScopeWeapon ? "yes" : "no");
        } else {
            s_pScopeWeapon = pSniper ? pHitman->AddItemToInventory(pSniper->GetRef()) : 0;
        }
    } else if (lFrame == 175 && s_pScopeWeapon && pHitman->GetRHandItem() != s_pScopeWeapon) {
        pHitman->UseItem(s_pScopeWeapon);
    } else if (lFrame > 100 && lFrame < 300 && lFrame % 25 == 0) {
        ZItem *pHand = pHitman->GetRHandItem();
        SDL_Log("pcfixes test: right hand %s", pHand ? pHand->Name() : "empty");
    } else if (lFrame == 300 && pHitman->GetRHandItem() && pHitman->GetRHandItem()->GetItemTemplate() &&
        pHitman->GetRHandItem()->GetItemTemplate()->FindEvent("ZHM3WeaponScope")) {
        SDL_Log("pcfixes test: scope on");
        pCamera->PushCameraMode(ZHM3Camera::eSniperScopeCamera);
    } else if (lFrame == 450) {
        SDL_Log("pcfixes test: scope off");
        pCamera->PopCameraMode(ZHM3Camera::eNoCamera);
    } else if (lFrame == 550) {
        ZItem *pBinoculars = pHitman->GetItemInInventory(eHM3Binoculars);
        SDL_Log("pcfixes test: binoculars %s", pBinoculars ? pBinoculars->Name() : "missing");
        if (pBinoculars)
            pHitman->UseItem(pBinoculars);
    } else if (lFrame == 800) {
        SDL_Log("pcfixes test: binoculars off");
        pCamera->PopCameraMode(ZHM3Camera::eNoCamera);
    }
}

static void RunGarage(uint32 lFrame)
{
    if (SDL_strcmp(LevelName(), "M05") != 0)
        return;
    if (lFrame == 260 || lFrame == 400) {
        V3 vAt;
        vreset(vAt);
        DebugGameData()->GetHitman()->GetRootPoint(vAt);
        SDL_Log("pcfixes test: 47 at (%.0f %.0f %.0f)", vAt[0], vAt[1], vAt[2]);
        TestGarageNames();
    }
    if (lFrame != 200)
        return;
    ZHM3LevelControlM05 *pLevel = static_cast<ZHM3LevelControlM05 *>(DebugGameData()->GetLevelControl());
    ZGEOM *pArea = pLevel->*OBM_PRIVATE(PcFixesGarageArea);
    if (!pArea)
        return;
    V3 vPos;
    vreset(vPos);
    pArea->GetRootPoint(vPos);
    SDL_Log("pcfixes test: moving 47 to the garage door action area at (%.0f %.0f %.0f)", vPos[0], vPos[1], vPos[2]);
    DebugPlaceHitman(DebugGameData()->GetHitman(), vPos);
    TestGarageNames();
}

static void RunWater(ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame == 300) {
        // The patches are registered when their geom enters a view
        // (ZWaterManager::AllocWaterPatch from PrimInstanceCreate), so the geoms
        // whose prim chain holds a water patch (type 11) are listed too, with the
        // rectangle CheckInside tests and their control bits (0x200 keeps a geom
        // out of the draw lists). Geoms named *WaterPatch* are listed for
        // comparison: M09's So09P_WaterPatch_* are plain strips.
        LogWaterPatches();
        int32 lLogged = 0;
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && lLogged < 80; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            const char *pszName = BaseGeomName(pBase);
            char szChain[160] = "";
            uint32 lHandle = pBase->GetPrimHandle();
            for (uint32 lGuard = 0; lHandle && lGuard != 12; lGuard++) {
                const SPrims *pChain = ResolvePrim(lHandle);
                if (!pChain)
                    break;
                SDL_snprintf(szChain + SDL_strlen(szChain), sizeof(szChain) - SDL_strlen(szChain), " %u", static_cast<uint32>(pChain->lType));
                lHandle = pChain->lNextPrim;
            }
            const bool bWaterPrim = SDL_strstr(szChain, " 11") != 0;
            if (!bWaterPrim && (!pszName || !SDL_strcasestr(pszName, "waterpatch")))
                continue;
            ZGEOM *pGeom = pBase->m_pExtraGeom;
            V3 vAt;
            vreset(vAt);
            if (pGeom)
                pGeom->GetRootPoint(vAt);
            SDL_Log("pcfixes test: geom %s at (%.0f %.0f %.0f), stdobj %d, prims%s", pszName, vAt[0], vAt[1], vAt[2], IsGeomType<ZSTDOBJ>(pBase) ? 1 : 0,
                szChain);
            const SPrims *pRoot = ResolvePrim(pBase->GetPrimHandle());
            if (bWaterPrim && pRoot && pRoot->lType == PRIMTYPE_WATER_PATCH) {
                const SPrimWaterPatch *pPatch =
                    reinterpret_cast<const SPrimWaterPatch *>(ResolvePrim(static_cast<const SPrimDrawSetup *>(pRoot)->lTempHeader));
                if (pPatch)
                    SDL_Log("pcfixes test:   patch from (%.0f %.0f), %.0f x %.0f in %d x %d segments, flags %x, control %x", vAt[0] + pPatch->m_vPos[0],
                        vAt[2] + pPatch->m_vPos[2], pPatch->m_fXSize, pPatch->m_fZSize, pPatch->m_iXSegs, pPatch->m_iZSegs, pPatch->m_lFlags,
                        pBase->m_lControl);
            }
            lLogged++;
        }
        // OPENBLOOD_PCFIXES_WATER_AT="x,y,z" is where 47 is put.
        const char *pszAt = SDL_getenv("OPENBLOOD_PCFIXES_WATER_AT");
        float vPos[3];
        if (!pszAt || SDL_sscanf(pszAt, "%f,%f,%f", &vPos[0], &vPos[1], &vPos[2]) != 3)
            return;
        SDL_Log("pcfixes test: moving 47 to (%.0f %.0f %.0f)", vPos[0], vPos[1], vPos[2]);
        DebugPlaceHitman(pHitman, vPos);
    } else if (lFrame >= 350 && lFrame <= 1800) {
        // The input script walks 47 about, so UpdateObjectVisibleFlags tests his
        // left toe against the patches the water manager holds (the drawn ones)
        // and adds his ripples; the PC fix only reads the flag. 150 frames after
        // the flag is first set (for captures of the ripples), both answers of
        // CanUnpackSniper are logged and the run ends.
        // Cleared at frame 350 of each run, so a restart measures afresh.
        static uint32 s_lInWaterFrame;
        if (lFrame == 350)
            s_lInWaterFrame = 0;
        if (pHitman->m_bIsInWater && !s_lInWaterFrame) {
            s_lInWaterFrame = lFrame;
            SDL_Log("pcfixes test: m_bIsInWater set by the game at frame %u", lFrame);
        }
        if (lFrame % 50 == 0) {
            V3 vPos;
            vreset(vPos);
            pHitman->GetRootPoint(vPos);
            const SWaterPatchInst *pUnder = g_pWaterManager ? g_pWaterManager->CheckInside(vPos[0], vPos[2]) : 0;
            SDL_Log("pcfixes test: 47 at (%.0f %.0f %.0f), m_bIsInWater %d, %d water patches, %d ripples, patch below at height %.0f with %d ripples", vPos[0],
                vPos[1], vPos[2], pHitman->m_bIsInWater ? 1 : 0, WaterPatchCount(), g_pWaterManager ? g_pWaterManager->*OBM_PRIVATE(PcFixesWaterRipples) : 0,
                pUnder ? pUnder->fYPos : 0.0f, pUnder ? pUnder->iRipples : 0);
        }
        if (s_lInWaterFrame && lFrame == s_lInWaterFrame + 150) {
            // With pc_fixes the test returns before any side effect; without it a
            // true result starts the unpacking, as the case's action would.
            const bool bSetting = Settings().bPcFixes;
            Settings().bPcFixes = true;
            const bool bFixed = pHitman->CanUnpackSniper(false, false);
            Settings().bPcFixes = false;
            const bool bOriginal = pHitman->CanUnpackSniper(false, false);
            SDL_Log("pcfixes test: CanUnpackSniper with m_bIsInWater %d: pc_fixes=1 %d, pc_fixes=0 %d", pHitman->m_bIsInWater ? 1 : 0, bFixed ? 1 : 0,
                bOriginal ? 1 : 0);
            Settings().bPcFixes = bSetting;
            // The test has no case in 47's hand for the unpacking it started; end
            // the run here.
            g_pSysInterface->m_bQuit = true;
        }
    }
}

// The heading of the current camera's view, in degrees.
static float CameraHeading(ZHitman3 *pHitman)
{
    ZHM3CameraBase *pCamera = pHitman->CameraControl() ? pHitman->CameraControl()->GetCurrentCamera() : 0;
    if (!pCamera)
        return 0.0f;
    V3 v0;
    vreset(v0);
    pCamera->GetCameraRotVector(v0);
    return SDL_atan2f(v0[0], v0[2]) * 57.29578f;
}

static void RunMouse(ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame <= 300) {
        RunScope(pHitman, lFrame < 300 ? lFrame : 0);
        return;
    }
    if (lFrame == 600) {
        SDL_Log("pcfixes test: scope on");
        pHitman->CameraControl()->PushCameraMode(ZHM3Camera::eSniperScopeCamera);
    }
    static float s_fLast;
    const float fHeading = CameraHeading(pHitman);
    if (lFrame % 10 == 0 && lFrame <= 900) {
        float fStep = fHeading - s_fLast;
        if (fStep > 180.0f)
            fStep -= 360.0f;
        if (fStep < -180.0f)
            fStep += 360.0f;
        SDL_Log("pcfixes test: frame %u heading %.2f, %.2f degrees in 10 frames", lFrame, fHeading, fStep);
        s_fLast = fHeading;
    }
}

void PcFixesTestFrame()
{
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_PCFIXES_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (!s_pszScenario[0])
        return;
    ZHM3GameData *pData = DebugGameData();
    if (SDL_strcmp(s_pszScenario, "credits") == 0) {
        static uint32 s_lMenuFrames;
        ZMenuElements *pMenu = pData ? pData->GetMenuElements() : 0;
        if (pMenu && pMenu->GetXMLGUISystem() && ++s_lMenuFrames == 300) {
            SDL_Log("pcfixes test: opening CreditsMenu");
            pMenu->GetXMLGUISystem()->OpenWindow("CreditsMenu", true, false);
        }
        return;
    }
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive) {
        s_lHitmanFrames = 0;
        return;
    }
    const uint32 lFrame = ++s_lHitmanFrames;
    if (SDL_strcmp(s_pszScenario, "logic") == 0) {
        if (lFrame == 300)
            RunLogic(pHitman);
    } else if (SDL_strcmp(s_pszScenario, "scope") == 0) {
        RunScope(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "garage") == 0) {
        RunGarage(lFrame);
    } else if (SDL_strcmp(s_pszScenario, "mouse") == 0) {
        RunMouse(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "water") == 0) {
        RunWater(pHitman, lFrame);
    }
}

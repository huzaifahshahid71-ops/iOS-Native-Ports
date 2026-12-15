// Test hooks for the PC version's tuning (pc_tuning; docs/guide/enhancements.md#pc-version-tuning).
// OPENBLOOD_PCTUNING_TEST names a scenario; each logs "pctuning test:" lines that show
// the game's behaviour with the setting as the run has it, so two runs (pc_tuning=0
// and 1) document the difference, and captures (OPENBLOOD_CAPTURE_DIR) show it.
// Without the variable nothing here runs.
//
//   firstperson  switches to the first-person camera at frame 200 and logs the
//                camera's height above 47 and the hip floats LocalStateIK lowers.
//   binoculars   uses the binoculars at frame 200, logs whether the GUI is disabled,
//                and leaves the view at frame 500.
//   laser        aims a laser dot along the camera from frame 200 to 600
//                (ZLaserAim::AddAim) and logs the dot's camera-space size.
//   window       logs the start points of every climb-through-window guide in the
//                scene with the setting off and on (InitializeClimbWindowGuide).
//   climb        puts 47 in front of the scene's first window guide; an input
//                script pushing the stick forward makes him climb through. Logs
//                the movement type and m_DontAnimateAttachers, and captures.
//   map          opens the pause map at frame 200 and logs its pan and zoom
//                state and the looped moving sound while an input script moves it.
//   pip          calls ZOSD::PIPTriedToStartUp at frame 200 and logs whether the
//                exclamation mark came up.
#include "engine/debug/_sdl/pctuningtestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/animation/animation.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/background/hitmanguide.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/ingamemap.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

OBM_PRIVATE_MEMBER(PcTuningLaserSprites, ZLaserAim, SSpriteArrayElementRaw *, m_pSprites);
OBM_PRIVATE_MEMBER(PcTuningOsdInfo, ZOSD, ZInfoDisplay *, m_pInfoDisplay);
OBM_PRIVATE_MEMBER(PcTuningMapMoving, CIngameMap, SREF, m_sound_Moving);
OBM_PRIVATE_MEMBER(PcTuningMapPan, CIngameMap, bool, m_bPan_Pressed);
OBM_PRIVATE_MEMBER(PcTuningMapZoom, CIngameMap, bool, m_bZoom_Pressed);
OBM_PRIVATE_MEMBER(PcTuningMapPosition, CIngameMap, V2, m_v2MapPosition);
OBM_PRIVATE_MEMBER(PcTuningMapScale, CIngameMap, float, m_fCurrentScale);
typedef void MapUpdateFunction(float, float, float, bool);
OBM_PRIVATE_MEMBER(PcTuningMapUpdate, CIngameMap, MapUpdateFunction, UpdateMapPosition);
OBM_PRIVATE_MEMBER(PcTuningExclamation, ZInfoDisplay, float, m_fExclamationTargetVisibility);

static const char *s_pszScenario = 0;
static uint32 s_lHitmanFrames = 0;

static void CaptureNow(uint32 lFrame)
{
    SDL_Log("pctuning test: capture at frame %u", lFrame);
    g_lCaptureBurst = 1;
}

static void CameraPoint(ZHitman3 *pHitman, float fZ, float *pOut)
{
    zmath::vset(pOut, 0.0f, 0.0f, fZ);
    pHitman->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(pOut);
}

static void RunFirstPerson(ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame == 100) {
        // The pistols in hand, so the first-person view shows 47's arms.
        ZItem *pPistol = pHitman->GetItemInInventory(eHM3CustomHardballer);
        if (!pPistol)
            pPistol = pHitman->AddItemToInventory("Custom_Pistol", true);
        SDL_Log("pctuning test: pistol %s", pPistol ? pPistol->Name() : "missing");
        if (pPistol)
            pHitman->UseItem(pPistol);
    } else if (lFrame == 200) {
        // OPENBLOOD_PCTUNING_PELVIS sets the PS2's g_1PPelvis, to see what the
        // value moves.
        const char *pszPelvis = SDL_getenv("OPENBLOOD_PCTUNING_PELVIS");
        if (pszPelvis && pszPelvis[0])
            g_1PPelvis = static_cast<float>(SDL_atof(pszPelvis));
        SDL_Log("pctuning test: first person on, pc_tuning=%d, g_1PPelvis %.1f", Settings().bPcTuning ? 1 : 0, g_1PPelvis);
        pHitman->CameraControl()->PushCameraMode(ZHM3Camera::e1stPersonCamera);
    } else if (lFrame >= 300 && lFrame <= 400 && lFrame % 50 == 0) {
        V3 vCamera;
        V3 vHitman;
        CameraPoint(pHitman, 0.0f, vCamera);
        vsetzero(vHitman);
        pHitman->GetRootPoint(vHitman);
        Animation::Model *pModel = pHitman->GetAnimationModel();
        SDL_Log("pctuning test: frame %u first person %d camera %.2f above 47, pelvis placement y %.2f weight %.2f", lFrame,
            pHitman->IsFirstPersonCamera() ? 1 : 0, vCamera[1] - vHitman[1], pModel ? static_cast<float>(pModel->m_PelvisPlacement.m_Pos[1]) : 0.0f,
            pModel ? static_cast<float>(pModel->m_PelvisPlacementWeight) : 0.0f);
        if (lFrame == 400)
            CaptureNow(lFrame);
    }
}

static void RunBinoculars(ZHitman3 *pHitman, uint32 lFrame)
{
    ZGui *pGui = DebugGameData()->GetGUI();
    if (lFrame == 200) {
        ZItem *pBinoculars = pHitman->GetItemInInventory(eHM3Binoculars);
        SDL_Log("pctuning test: binoculars %s, pc_tuning=%d, GUI disabled %d", pBinoculars ? pBinoculars->Name() : "missing",
            Settings().bPcTuning ? 1 : 0, pGui->IsDisabled() ? 1 : 0);
        if (pBinoculars)
            pHitman->UseItem(pBinoculars);
    } else if (lFrame == 350) {
        // An input script may press Start meanwhile: the in-game menu opens only
        // while the GUI is enabled.
        SDL_Log("pctuning test: in binocular mode %d, GUI disabled %d, menus closed %d", pHitman->IsInBinocularMode() ? 1 : 0,
            pGui->IsDisabled() ? 1 : 0, pGui->MenusClosed() ? 1 : 0);
        CaptureNow(lFrame);
    } else if (lFrame == 500) {
        SDL_Log("pctuning test: binoculars off");
        pHitman->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    } else if (lFrame == 600) {
        SDL_Log("pctuning test: in binocular mode %d, GUI disabled %d", pHitman->IsInBinocularMode() ? 1 : 0, pGui->IsDisabled() ? 1 : 0);
    }
}

// Two dots: one on the ground near 47, one further away, aimed from the camera off
// the screen's centre (camera-space directions), so 47 does not hide them.
static const float s_afLaserAims[2][3] = { { -900.0f, -700.0f, 4000.0f }, { 700.0f, 100.0f, 4000.0f } };

static void RunLaser(ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame < 200 || lFrame > 600)
        return;
    REF rLaserAim = CComRead(g_pEngineData->GetSceneCom(), "rLaserAim");
    ZLaserAim *pLaserAim = rLaserAim ? static_cast<ZLaserAim *>(ZGEOM::RefToPtr(rLaserAim)) : 0;
    if (!pLaserAim) {
        if (lFrame == 200)
            SDL_Log("pctuning test: the scene has no laser aim");
        return;
    }
    if (lFrame % 100 == 0) {
        // The dots drawn last frame; the sprites hold only the dots that hit.
        V3 vCamera;
        CameraPoint(pHitman, 0.0f, vCamera);
        const SSpriteArrayElementRaw *pSprite = pLaserAim->*OBM_PRIVATE(PcTuningLaserSprites);
        for (int i = 0; i < 2; i++) {
            V3 vHit;
            if (!pLaserAim->GetAimPos(vHit, i)) {
                SDL_Log("pctuning test: frame %u aim %d hit nothing", lFrame, i);
                continue;
            }
            SDL_Log("pctuning test: frame %u pc_tuning=%d aim %d hit %.1f from the camera, depth %.1f, dot half size %.3f x %.3f camera units",
                lFrame, Settings().bPcTuning ? 1 : 0, i, vdist(vHit, vCamera), static_cast<float>(pSprite->p[2]), SDL_fabsf(pSprite->vertex[0][0]),
                SDL_fabsf(pSprite->vertex[0][1]));
            pSprite++;
        }
        if (lFrame == 300 || lFrame == 500)
            CaptureNow(lFrame);
    }
    V3 vFrom;
    CameraPoint(pHitman, 0.0f, vFrom);
    for (int i = 0; i < 2; i++) {
        V3 vTo;
        v3copy(vTo, s_afLaserAims[i]);
        pHitman->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootPoint(vTo);
        pLaserAim->AddAim(vFrom, vTo);
    }
}

static void LogWindowGuide(ZHM3HitmanMovementGuide *pGuide, const char *pszWhen)
{
    const float *a = pGuide->GetStartPosA();
    const float *b = pGuide->GetStartPosB();
    SDL_Log("pctuning test: window %s %s: A (%.1f %.1f %.1f) B (%.1f %.1f %.1f)", pGuide->Name(), pszWhen, a[0], a[1], a[2], b[0], b[1], b[2]);
}

static void RunWindow()
{
    const bool bSetting = Settings().bPcTuning;
    uint32 lWindows = 0;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZHM3HitmanMovementGuide>(pGeom))
            continue;
        ZHM3HitmanMovementGuide *pGuide = static_cast<ZHM3HitmanMovementGuide *>(pGeom);
        if (pGuide->m_eGuideType != ZHM3HitmanMovementGuide::eWindow)
            continue;
        if (++lWindows > 4)
            continue;
        V3 vCen;
        vsetzero(vCen);
        pGuide->GetRootPoint(vCen);
        const float *pSize = pGuide->m_pBaseGeom->m_vSize;
        SDL_Log("pctuning test: window %s at (%.1f %.1f %.1f), size (%.1f %.1f %.1f)", pGuide->Name(), vCen[0], vCen[1], vCen[2], pSize[0], pSize[1], pSize[2]);
        for (int i = 0; i < 2; i++) {
            Settings().bPcTuning = i != 0;
            pGuide->InitializeClimbWindowGuide();
            LogWindowGuide(pGuide, i ? "pc_tuning=1" : "pc_tuning=0");
        }
        Settings().bPcTuning = bSetting;
        pGuide->InitializeClimbWindowGuide();
    }
    SDL_Log("pctuning test: %u climb-through-window guides", lWindows);
}

// Puts 47 in front of the first climb-through-window guide, facing it, so an input
// script that pushes the stick forward makes him climb through
// (ZHM3MovementClimbThroughWindow::WantControl). The floor is taken to be the
// height the guide's name gives (ObstacleGuide_Window_100cm) below the window.
static ZHM3HitmanMovementGuide *s_pClimbGuide = 0;

static void RunClimb(ZHitman3 *pHitman, uint32 lFrame)
{
    if (lFrame == 100) {
        // OPENBLOOD_PCTUNING_CLIMB_GUIDE picks the scene's Nth window guide
        // (0 by default), in the order the window scenario lists them.
        const char *pszGuide = SDL_getenv("OPENBLOOD_PCTUNING_CLIMB_GUIDE");
        int32 lSkip = pszGuide ? SDL_atoi(pszGuide) : 0;
        // Searched afresh each time the count reaches 100: after a restart or
        // a scene change the last guide belongs to a scene that is gone.
        s_pClimbGuide = 0;
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && !s_pClimbGuide; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pGeom = pBase->m_pExtraGeom;
            if (pGeom && IsGeomType<ZHM3HitmanMovementGuide>(pGeom) &&
                static_cast<ZHM3HitmanMovementGuide *>(pGeom)->m_eGuideType == ZHM3HitmanMovementGuide::eWindow && lSkip-- == 0)
                s_pClimbGuide = static_cast<ZHM3HitmanMovementGuide *>(pGeom);
        }
        if (!s_pClimbGuide) {
            SDL_Log("pctuning test: no climb-through-window guide");
            return;
        }
        const char *pszCm = SDL_strstr(s_pClimbGuide->Name(), "Window_");
        const float fSill = pszCm ? static_cast<float>(SDL_atoi(pszCm + 7)) : 100.0f;
        const float *pOrigo = s_pClimbGuide->GetOrigo();
        const float *pNormal = s_pClimbGuide->GetXAxis();
        const float fDistance = SDL_getenv("OPENBLOOD_PCTUNING_CLIMB_DISTANCE") ? static_cast<float>(SDL_atof(SDL_getenv("OPENBLOOD_PCTUNING_CLIMB_DISTANCE"))) : 90.0f;
        V3 vAt;
        vaddscalar(vAt, pOrigo, pNormal, -fDistance);
        vAt[1] = pOrigo[1] - 2.0f * s_pClimbGuide->m_pBaseGeom->m_vSize[1] - fSill;
        // OPENBLOOD_PCTUNING_CLIMB_Y puts 47 at that height instead (he falls to the floor).
        if (SDL_getenv("OPENBLOOD_PCTUNING_CLIMB_Y"))
            vAt[1] = static_cast<float>(SDL_atof(SDL_getenv("OPENBLOOD_PCTUNING_CLIMB_Y")));
        M33 m0;
        V3 vUp = { 0.0f, 1.0f, 0.0f };
        createmat(m0, pNormal, vUp);
        DebugMoveHitman(pHitman, m0, vAt);
        SDL_Log("pctuning test: 47 at (%.1f %.1f %.1f) before %s, pc_tuning=%d", vAt[0], vAt[1], vAt[2], s_pClimbGuide->Name(), Settings().bPcTuning ? 1 : 0);
        return;
    }
    if (!s_pClimbGuide || lFrame < 100 || lFrame > 400)
        return;
    static int32 s_lLastMovement = -1;
    static int32 s_lLastMask = -1;
    const int32 lMovement = pHitman->GetActiveMovementType();
    const int32 lMask = pHitman->DontAnimateAttachers();
    if (lMovement != s_lLastMovement || lMask != s_lLastMask || lFrame % 50 == 0) {
        V3 vHitman;
        vsetzero(vHitman);
        pHitman->GetRootPoint(vHitman);
        SDL_Log("pctuning test: frame %u movement %d, m_DontAnimateAttachers %d, 47 at (%.1f %.1f %.1f)", lFrame, lMovement, lMask, vHitman[0], vHitman[1],
            vHitman[2]);
        s_lLastMovement = lMovement;
        s_lLastMask = lMask;
    }
    if (lFrame % 20 == 0 && lFrame >= 140 && lFrame <= 260)
        CaptureNow(lFrame);
}

static void RunPip(uint32 lFrame)
{
    if (lFrame == 230)
        CaptureNow(lFrame);
    if (lFrame != 200)
        return;
    ZOSD *pOSD = DebugGameData()->GetOSD();
    ZInfoDisplay *pInfo = pOSD->*OBM_PRIVATE(PcTuningOsdInfo);
    pInfo->ShowExclamationMark(false, 0.0f, false);
    pOSD->PIPTriedToStartUp(eEventCameraType_BombTrigger);
    SDL_Log("pctuning test: level %d pc_tuning=%d exclamation mark after PIPTriedToStartUp: %.1f",
        DebugGameData()->GetLevelLinking()->GetCurrentLevelNum(), Settings().bPcTuning ? 1 : 0, pInfo->*OBM_PRIVATE(PcTuningExclamation));
    // Every remote bomb of the scene: whether it lies in the root room, and
    // whether the event camera opens for its trigger (PushEvent returns 0
    // when it does not).
    uint32 lBombs = 0;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && lBombs < 8; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZHM3ItemBomb>(pGeom))
            continue;
        lBombs++;
        ZHM3CameraEventCameraClass *pEventCamera = DebugGameData()->GetEventCamera();
        const bool bRoot = pGeom->GetOwnerRoom() == g_pEngineData->m_pRoot;
        int32 lId = pEventCamera->PushEvent(pGeom, eEventCameraType_BombTrigger, 0, 0, 0, EventCamera::eDefault);
        SDL_Log("pctuning test: bomb %s in the root room %d: PushEvent %d", pGeom->Name(), bRoot ? 1 : 0, lId);
        if (lId)
            pEventCamera->PopEvent(lId);
    }
}

// Opens the pause map; an input script pans and zooms it. The PS2's pan and zoom
// flags and its looped moving sound (m_sound_Moving) stay clear with the setting on.
static void RunMap(uint32 lFrame)
{
    CIngameMap *pMap = DebugGameData()->GetIngameMap();
    if (lFrame == 200) {
        SDL_Log("pctuning test: map %s, pc_tuning=%d", pMap ? "open" : "missing", Settings().bPcTuning ? 1 : 0);
        DebugGameData()->GetOSD()->ShowMap(true);
    } else if (pMap && (lFrame == 300 || lFrame == 330)) {
        // A zoom step and a pan step as the pad makes them, then none: the PS2
        // plays OSDSND_Map_Zoom and OSDSND_Inventory_Scroll and starts its moving
        // sound, then OSDSND_Scroll; the PC only OSDSND_Map_Zoom.
        const float fScale = pMap->*OBM_PRIVATE(PcTuningMapScale);
        float fX = (pMap->*OBM_PRIVATE(PcTuningMapPosition))[0];
        float fY = (pMap->*OBM_PRIVATE(PcTuningMapPosition))[1];
        (pMap->*OBM_PRIVATE(PcTuningMapUpdate))(fX + 10.0f, fY, fScale * (lFrame == 300 ? 0.5f : 2.0f), false);
        SDL_Log("pctuning test: frame %u map moved: pan pressed %d, zoom pressed %d, moving sound %u", lFrame, pMap->*OBM_PRIVATE(PcTuningMapPan) ? 1 : 0,
            pMap->*OBM_PRIVATE(PcTuningMapZoom) ? 1 : 0, static_cast<uint32>(pMap->*OBM_PRIVATE(PcTuningMapMoving)));
        fX = (pMap->*OBM_PRIVATE(PcTuningMapPosition))[0];
        fY = (pMap->*OBM_PRIVATE(PcTuningMapPosition))[1];
        (pMap->*OBM_PRIVATE(PcTuningMapUpdate))(fX, fY, pMap->*OBM_PRIVATE(PcTuningMapScale), false);
        SDL_Log("pctuning test: frame %u map still: pan pressed %d, zoom pressed %d, moving sound %u", lFrame, pMap->*OBM_PRIVATE(PcTuningMapPan) ? 1 : 0,
            pMap->*OBM_PRIVATE(PcTuningMapZoom) ? 1 : 0, static_cast<uint32>(pMap->*OBM_PRIVATE(PcTuningMapMoving)));
    } else if (pMap && lFrame > 200 && lFrame <= 500 && lFrame % 50 == 0) {
        SDL_Log("pctuning test: frame %u map pan pressed %d, zoom pressed %d, moving sound %u, position (%.1f %.1f) scale %.3f", lFrame,
            pMap->*OBM_PRIVATE(PcTuningMapPan) ? 1 : 0, pMap->*OBM_PRIVATE(PcTuningMapZoom) ? 1 : 0, static_cast<uint32>(pMap->*OBM_PRIVATE(PcTuningMapMoving)),
            (pMap->*OBM_PRIVATE(PcTuningMapPosition))[0], (pMap->*OBM_PRIVATE(PcTuningMapPosition))[1], pMap->*OBM_PRIVATE(PcTuningMapScale));
    }
}

void PcTuningTestFrame()
{
    if (!s_pszScenario) {
        s_pszScenario = SDL_getenv("OPENBLOOD_PCTUNING_TEST");
        if (!s_pszScenario)
            s_pszScenario = "";
    }
    if (!s_pszScenario[0])
        return;
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    // The open map pauses 47 (m_bActive), so the map scenario keeps counting.
    const bool bMapOpen = SDL_strcmp(s_pszScenario, "map") == 0 && s_lHitmanFrames >= 200 && pHitman && pData->GetLevelControl();
    if (!bMapOpen && (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive)) {
        s_lHitmanFrames = 0;
        return;
    }
    const uint32 lFrame = ++s_lHitmanFrames;
    if (SDL_strcmp(s_pszScenario, "firstperson") == 0) {
        RunFirstPerson(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "binoculars") == 0) {
        RunBinoculars(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "laser") == 0) {
        RunLaser(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "window") == 0) {
        if (lFrame == 100)
            RunWindow();
    } else if (SDL_strcmp(s_pszScenario, "climb") == 0) {
        RunClimb(pHitman, lFrame);
    } else if (SDL_strcmp(s_pszScenario, "map") == 0) {
        RunMap(lFrame);
    } else if (SDL_strcmp(s_pszScenario, "pip") == 0) {
        RunPip(lFrame);
    } else if (SDL_strcmp(s_pszScenario, "seccam") == 0) {
        // A security camera's inset on 47, as ZSecurityCamera::SetupPictureInPicture
        // opens it (the tint and the border), captured while it shows.
        if (lFrame == 100) {
            int32 lId = pData->GetEventCamera()->PushEvent(pHitman, eEventCameraType_SecurityCamera, 0, 0, 0, EventCamera::eDefault);
            SDL_Log("pctuning test: security camera inset PushEvent %d", lId);
        }
        if (lFrame == 160 || lFrame == 220)
            CaptureNow(lFrame);
    }
}

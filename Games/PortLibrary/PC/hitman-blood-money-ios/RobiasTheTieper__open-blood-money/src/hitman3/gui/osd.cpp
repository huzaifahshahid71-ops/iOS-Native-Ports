#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zwindows/winsys.h"
#include "engine/system/abs.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/globals/globals.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/system/sysinput.h"
#include "engine/system/cconfiguration.h"
#include "engine/enginedata/locale.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/gui/spritecreator.h"
#include "hitman3/hitman3/spriteidname.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/replaceable.h"

TypeID ZOSD::m_Id = 0;
int g_lShowOsd = 1;
int g_lCrossHairs = 1;

TypeID ZOSD::m_Mask = 0;
ZFactoryProducer<ZOSD> ZOSD_Producer(0x200427,
    ZGEOMCLASSINFO("ZOSD", sizeof(ZOSD), 0, 0x200427, 0, "ZSTDOBJ",
        ZGeomValidator<ZOSD>::SetTypeIDAndMask, &ZOSD::m_Id, &ZOSD::m_Mask));
ZGEOMCLASSINFO &ZOSD::m_OldClassInfo = ZOSD_Producer.m_Data;

// 0x003a2ae0: ZOSD::ZOSD (320 bytes)
ZOSD::ZOSD(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_OSDViewData.Init();
    m_fConsoleBorderSafe = 15.0f;
    vreset(m_pSubtitlesPos);
    m_bFirstDraw = true;
    m_bDrawOSD = true;
    m_bItemPickedUp = false;
    m_bInitsDone = false;
    m_bIsM00AndConsole = false;
    m_bDrawWeaponDisplay = true;
    m_bM13OnlyHealth = false;
    m_currentWeaponSID = SI_NOSPRITE;
    m_fSubtitlesVisibility = 0.0f;
    m_fSubtitlesShowtime = 0.0f;
    m_fSubtitlesTimed = 0.0f;
    m_bDrawSubtitles = false;
    m_bSubtitlesFadingIn = true;
    m_bDrawCrosshairs = false;
    m_bDrawInventoryMenu = false;
    m_bDrawPickupMenu = false;
    m_bDrawCheatsMenu = false;
    m_bDrawBottomOSD = true;
    m_bDrawActionMenu = false;
    m_bDrawContainerMenu = false;
    m_bForceHideCrosshair = false;
    m_fCurrentHitpointsFactor = 1.0f;
    m_fCurrentTense = 0.0f;
    m_fTenseGoal = 0.0f;
    m_fLastTenseDecreaseTime = 0.0f;
    m_fUCompassScale = 0.0f;
    m_fDisguiseValueGoal = 0.0f;
    m_fCurrentDisguiseValue = 0.0f;
    m_fVisibilityValueGoal = 0.0f;
    m_fCurrentVisibilityValue = 0.0f;
    m_bUseTiming = true;
    m_bForcedBriefingIsOver = false;
    GetHM3GameData()->SetOSD(this);
    GetHM3GameData()->SetAudioOSDInterface(&m_SoundDef);
    m_paSpriteInfo = 0;
}

// 0x003a2c20: ZOSD::~ZOSD (60 bytes)
ZOSD::~ZOSD() {}

// 0x003a2c5c: ZOSD::~ZOSD (64 bytes)

// 0x003a2c9c: ZOSD::ClassInit (64 bytes)
void ZOSD::ClassInit() {
    ZSTDOBJ::ClassInit();
    m_SecOverlayPos[0] = -1.0f;
    m_SecOverlayPos[1] = 0.0f;
    m_SecOverlayPos[2] = 0.0f;
    m_SecOverlayPos[3] = 0.0f;
}

// 0x003a2cdc: ZOSD::ClassInit2 (148 bytes)
void ZOSD::ClassInit2() {
    ZGEOM::ClassInit2();
    g_pSysInterface->WindowFirst->SetEditCursor(0);
    m_eActiveOSDElement = OSDELEM_ALL;
    m_fLastOSDElemShow = 0.0f;
    m_bShowOSDElement = true;
    m_bDummyHintAdded = false;
    LoadInit();
    LoadInit2();
    LoadInit3();
    CreateSprites();
    if (m_pCamera) {
        m_pCamera->AddAlwaysDrawGeom(m_pBaseGeom);
    }
}

// 0x003a2d70: ZOSD::PostClassInit (20 bytes)
void ZOSD::PostClassInit() {
    ZGEOM::PostClassInit();
}

// 0x003a2d84: ZOSD::LoadInit (264 bytes)
void ZOSD::LoadInit() {
    V2 v2Scale;
    m_pSubtitles = static_cast<ZLINEOBJ *>(ZGEOM::RefToPtr(m_rSubtitles));
    m_pSubtitlesOutline = static_cast<ZLINEOBJ *>(ZGEOM::RefToPtr(m_rSubtitlesOutline));
    m_pHealthFrame = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rHealthFrame));
    m_pHealthFrame->ClearScalePS2_512_448();
    m_pHealthFrame->SetAlpha(0xfe);
    v2Scale[0] = 2.0f;
    v2Scale[1] = 0.86f;
    m_pCompassMarker = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rCompassMarker));
    m_aCorners[0] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rNorth));
    m_aCorners[1] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rEast));
    m_aCorners[2] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rSouth));
    m_aCorners[3] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rWest));
    m_aCornersOutline[0] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rNorthOutline));
    m_aCornersOutline[1] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rEastOutline));
    m_aCornersOutline[2] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rSouthOutline));
    m_aCornersOutline[3] = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rWestOutline));
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x003a2e8c: ZOSD::LoadInit2 (584 bytes)
void ZOSD::LoadInit2() {
    m_fResX = static_cast<float>(g_pSysInterface->WindowFirst->GetSizeX());
    m_fResY = static_cast<float>(g_pSysInterface->WindowFirst->GetSizeY());
    M33 mMat;
    mreset(mMat);
    V3 vPos;
    vreset(vPos);
    SetRootTM(mMat, vPos);
    InitElementPositions();
    int32 lNum = g_pSysInterface->WindowFirst->GetCameraList()->Count();
    for (int32 i = 0; i < lNum; i++) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(i));
        if (IsGeomType<ZHM3CameraClass>(pGeom)) {
            m_pMainCamera = static_cast<ZCAMERA *>(pGeom);
        }
    }
    IView *pView = g_pSysInterface->WindowFirst->FindView(0x29a);
    m_pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "OsdCamera")));
    if (m_pCamera) {
        ZGROUP *pGroup = m_pCamera->Parent();
        m_pCamera->Parent()->Parent()->Hide(true);
        pGroup->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        m_pCamera->SetCameraRoot(pGroup->GetRef());
        m_pCamera->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES | CAMERA_NO_CLEAR;
        m_pCamera->CameraType = 0;
        pView->AddCamera(m_pCamera);
    }
}

// 0x003a30d4: ZOSD::LoadInit3 (180 bytes)
void ZOSD::LoadInit3() {
    m_pInfoDisplay = static_cast<ZInfoDisplay *>(FindAndCheckEvent(m_rInfoDisplay, "InfoDisplay"));
    m_pWeaponDisplay = static_cast<ZWeaponDisplay *>(FindAndCheckEvent(m_rWeaponDisplay, "WeaponDisplay"));
    m_pPickupMenu = static_cast<ZPickupMenu *>(FindAndCheckEvent(m_rPickupMenu, "PickupMenu"));
    m_pActionMenu = static_cast<ZActionMenu *>(FindAndCheckEvent(m_rActionMenu, "ActionMenu"));
    m_pContainerMenu = static_cast<ZContainerMenu *>(FindAndCheckEvent(m_rContainerMenu, "ContainerMenu"));
    m_pDropDisplay = static_cast<ZDropDisplay *>(FindAndCheckEvent(m_rDropDisplay, "DropDisplay"));
    m_bInitsDone = true;
}

// 0x003a3188: ZOSD::InitElementPositions (1160 bytes)
OBM_FN void ZOSD::InitElementPositions() {
    float fYWideScreenExtra = 0.0f;
    int32 fLineSpace = -5;
    m_bIsM00AndConsole = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M00;
    m_pSubtitles->SetAlignment(ALIGNFLAG_TOP | ALIGNFLAG_LEFT);
    m_pSubtitlesOutline->SetAlignment(ALIGNFLAG_TOP | ALIGNFLAG_LEFT);
    float fWidth = static_cast<float>(g_pSysInterface->m_lResolution[0]) - 48.0f;
    zmath::vset(m_pSubtitlesPos, 48.0f,
        static_cast<float>(g_pSysInterface->m_lResolution[1]) - m_fConsoleBorderSafe - 76.0f, fYWideScreenExtra);
    m_pSubtitles->SetWidth(static_cast<int32>(fWidth));
    m_pSubtitlesOutline->SetWidth(static_cast<int32>(fWidth));
    m_pSubtitles->SetLineSpacing(fLineSpace);
    m_pSubtitlesOutline->SetLineSpacing(fLineSpace);
    zmath::vset(m_pCrosshairPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) * 0.5f - 16.0f,
        static_cast<float>(g_pSysInterface->m_lResolution[1]) * 0.5f - 16.0f, fYWideScreenExtra);
    zmath::vset(m_pHealthTenseBGPos, 48.0f, static_cast<float>(g_pSysInterface->m_lResolution[1]) - 101.0f,
        fYWideScreenExtra);
    zmath::vset(m_pHealthBarPos, 51.0f, static_cast<float>(g_pSysInterface->m_lResolution[1]) - 101.0f + 42.0f,
        fYWideScreenExtra);
    zmath::vset(m_pTenseBarPos, 75.0f, static_cast<float>(g_pSysInterface->m_lResolution[1]) - 101.0f + 42.0f,
        fYWideScreenExtra);
    m_SpriteElementHealth.fScale[0] = m_OSDViewData.m_fPixelSizeX * 6.0f;
    m_SpriteElementHealth.fScale[1] = m_OSDViewData.m_fPixelSizeY * 38.0f;
    m_SpriteElementDisguise.fScale[0] = m_OSDViewData.m_fPixelSizeX * 6.0f;
    m_SpriteElementDisguise.fScale[1] = m_OSDViewData.m_fPixelSizeY * 38.0f;
    if (m_bIsM00AndConsole) {
        zmath::vset(m_pInfoPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) * 0.5f - 17.0f + 38.0f,
            m_fConsoleBorderSafe + 9.0f, fYWideScreenExtra);
    } else {
        zmath::vset(m_pInfoPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) * 0.5f - 17.0f,
            m_fConsoleBorderSafe + 25.0f, fYWideScreenExtra);
    }
    zmath::vset(m_pWeaponPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) - 48.0f - 124.0f,
        static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f, 0.0f);
    zmath::vset(m_pWeaponSymbolPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) - 48.0f - 124.0f + 64.0f,
        static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f, 0.0f);
    zmath::vset(m_pCompassPos1, static_cast<float>(g_pSysInterface->m_lResolution[0]) - 128.0f - 2.0f + 0.5f,
        m_fConsoleBorderSafe + 35.5f, 0.0f);
    zmath::vset(m_pCompassMarkerPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) - 96.0f - 4.0f,
        m_fConsoleBorderSafe + 35.0f, 0.0f);
    m_fInitialCornerPosX = m_pCompassPos1[0] + 32.0f + 2.0f - 0.5f;
    int32 i = 0;
    for (; i < 4; i++) {
        zmath::vset(m_aCornerPos[i], m_fInitialCornerPosX + static_cast<float>(i) * 32.0f,
            m_pCompassPos1[1] - 0.5f - 18.0f, m_pCompassPos1[2]);
    }
    zmath::vset(m_pPickupMenuPos, -200.0f, -100.0f, 0.0f);
    zmath::vset(m_pActionMenuPos, -200.0f, -100.0f, 0.0f);
    zmath::vset(m_pContainerMenuPos, -200.0f, -100.0f, 0.0f);
    zmath::vset(m_pDropDisplayPos, -200.0f, -100.0f, 0.0f);
    CompassInvertHack();
}

// 0x003a3610: ZOSD::FindAndCheckEvent (60 bytes)
ZEventBase *ZOSD::FindAndCheckEvent(REF rRef, const char *pName) {
    return ZGEOM::RefToPtr(rRef)->FindEvent(pName);
}

// 0x003a364c: ZOSD::UpdateDisguiseBar (316 bytes)
OBM_FN void ZOSD::UpdateDisguiseBar() {
    float tension = m_fCurrentTense;
    if (m_bClampTension) {
        tension = ZMIN(tension, 60.0f);
    }
    m_fCurrentDisguiseValue = ZMAX(m_fCurrentDisguiseValue, tension);
    if (m_fDisguiseValueGoal > 1.0f) {
        m_fDisguiseValueGoal *= 0.998f;
    } else {
        m_fDisguiseValueGoal = 0.0f;
    }
    float fCurrent = m_fCurrentDisguiseValue;
    float fGoal = m_fDisguiseValueGoal;
    if (ZAbs(fCurrent - fGoal) < 0.5f) {
        return;
    }
    if (fCurrent <= fGoal) {
        float fValue = ZMIN(fCurrent + 0.5f, 100.0f);
        m_fCurrentDisguiseValue = fValue;
        if (fGoal < fValue) {
            m_fCurrentDisguiseValue = fGoal;
        }
    } else if (fGoal < fCurrent) {
        m_fCurrentDisguiseValue = ZMAX(fGoal, ZMAX(fCurrent - 0.5f, 0.0f));
    }
    uint32 lColor;
    if (m_fCurrentDisguiseValue > 75.0f) {
        lColor = 0xffda0000;
    } else if (m_fCurrentDisguiseValue > 50.0f) {
        lColor = 0xffe9c616;
    } else {
        lColor = 0xff00ae09;
    }
    m_SpriteArrayDisguise.pSpritesRaw->lColor[0] = lColor;
    m_SpriteArrayDisguise.pSpritesRaw->lColor[1] = lColor;
    m_SpriteArrayDisguise.pSpritesRaw->lColor[2] = lColor;
    m_SpriteArrayDisguise.pSpritesRaw->lColor[3] = lColor;
}

// 0x003a3788: ZOSD::UpdateVisibilityBar (164 bytes)
OBM_FN void ZOSD::UpdateVisibilityBar() {
    if (m_fVisibilityValueGoal > 1.0f) {
        m_fVisibilityValueGoal *= 0.99f;
    } else {
        m_fVisibilityValueGoal = 0.0f;
    }
    float fCurrent = m_fCurrentVisibilityValue;
    float fGoal = m_fVisibilityValueGoal;
    if (ZAbs(fCurrent - fGoal) < 2.0f) {
        return;
    }
    if (fCurrent < fGoal) {
        m_fCurrentVisibilityValue = ZMIN(fCurrent + 2.0f, 100.0f);
    } else if (fGoal < fCurrent) {
        m_fCurrentVisibilityValue = ZMAX(fCurrent - 2.0f, 0.0f);
    }
}

// 0x003a382c: ZOSD::UpdateTension (216 bytes)
OBM_FN void ZOSD::UpdateTension() {
    if (m_fTenseGoal > 1.0f) {
        if (m_bDecayTension) {
            m_fTenseGoal *= 0.998f;
        }
    } else {
        m_fTenseGoal = 0.0f;
    }
    float fGoal = m_fTenseGoal;
    float fCurrent = m_fCurrentTense;
    if (fCurrent < fGoal) {
        m_fCurrentTense = ZMIN(fCurrent + 2.0f, 100.0f);
    } else if (fGoal < fCurrent) {
        m_fCurrentTense = ZMAX(fCurrent - 2.0f, 0.0f);
        m_fLastTenseDecreaseTime = g_pSysInterface->m_fActualTime;
    }
    GetHM3GameData()->SetTension(fGoal, m_fCurrentTense);
}

// 0x003a3904: ZOSD::DrawDisguiseBar (244 bytes)
OBM_FN void ZOSD::DrawDisguiseBar(ZDrawBuffer *pDrawBuffer) {
    RecalcSprite(m_SpriteElementDisguise, 6.0f, m_fCurrentDisguiseValue * 0.01f, 38.0f);
    M33 mReset;
    mreset(mReset);
    V3 v3SpritePos;
    V3 v3ScreenPos;
    zmath::vset(v3ScreenPos, m_pTenseBarPos[0] + 0.5f, m_pTenseBarPos[1] + 0.5f);
    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[6].lObj, &m_SpriteArrayDisguise, mReset, v3SpritePos, 14, true, 0);
}

// 0x003a39f8: ZOSD::CompassInvertHack (68 bytes)
void ZOSD::CompassInvertHack() {
    ZCHAROBJ *pTmp = m_aCorners[0];
    m_aCorners[0] = m_aCorners[2];
    m_aCorners[2] = pTmp;
    pTmp = m_aCorners[1];
    m_aCorners[1] = m_aCorners[3];
    m_aCorners[3] = pTmp;
    pTmp = m_aCornersOutline[0];
    m_aCornersOutline[0] = m_aCornersOutline[2];
    m_aCornersOutline[2] = pTmp;
    pTmp = m_aCornersOutline[1];
    m_aCornersOutline[1] = m_aCornersOutline[3];
    m_aCornersOutline[3] = pTmp;
}

// 0x003a3a3c: ZOSD::UpdateCompass (688 bytes)
void ZOSD::UpdateCompass() {
    M33 m0;
    V3 p0;
    m_pMainCamera->GetRootTM(m0, p0);
    V3 v3Dir;
    v3copy(v3Dir, &m0[6]);
    vneg(v3Dir);
    v3Dir[1] = 0.0f;
    vnorm(v3Dir);
    float fFullCircle = 0.0f;
    if (v3Dir[2] > 0.0f) {
        fFullCircle = 64.0f;
        m_fUCompassScale = 1.0f - fast_acos(v3Dir[0]) / 3.14159265f;
    } else {
        m_fUCompassScale = fast_acos(v3Dir[0]) / 3.14159265f;
    }
    int32 iTmp = static_cast<int32>(m_fUCompassScale * 64.0f);
    int32 iCornersTmp = static_cast<int32>(m_fUCompassScale * 64.0f + fFullCircle);
    m_fUCompassScale = static_cast<float>(iTmp) / 64.0f;
    float u1 = m_fUCompassScale + 1.0f;
    u1 += 1.0f / 64.0f;
    m_SpriteElementCompass.uv[0] = m_fUCompassScale;
    m_SpriteElementCompass.uv[2] = u1;
    m_SpriteElementCompass.uv[4] = u1;
    m_SpriteElementCompass.uv[6] = m_fUCompassScale;
    int32 i;
    uint8 iAlpha;
    for (i = 0; i < 4; i++) {
        if (!m_aCorners[i]) {
            continue;
        }
        zmath::vset(m_aCornerPos[i], m_fInitialCornerPosX + (static_cast<float>(i) * 32.0f - static_cast<float>(iCornersTmp)),
            m_aCornerPos[i][1], m_aCornerPos[i][2]);
        if (m_aCornerPos[i][0] < m_fInitialCornerPosX - 64.0f) {
            m_aCornerPos[i][0] += 128.0f;
        } else if (m_fInitialCornerPosX + 64.0f < m_aCornerPos[i][0]) {
            m_aCornerPos[i][0] -= 128.0f;
        }
#if defined(OPENBLOOD_TARGET_PS2)
        if (m_aCornerPos[i][0] < m_fInitialCornerPosX - 32.0f) {
            iAlpha = static_cast<uint8>((m_aCornerPos[i][0] - (m_fInitialCornerPosX - 32.0f)) / 32.0f * 254.0f);
        } else if (m_fInitialCornerPosX + 32.0f < m_aCornerPos[i][0]) {
            iAlpha = static_cast<uint8>(((m_fInitialCornerPosX - 32.0f) - m_aCornerPos[i][0]) / 32.0f * 254.0f);
        } else {
#else
        // The ramp is negative outside the band and the EE truncates it to the
        // low byte. Convert through int so the host does not see an
        // out-of-range float-to-unsigned conversion.
        if (m_aCornerPos[i][0] < m_fInitialCornerPosX - 32.0f) {
            iAlpha = static_cast<uint8>(static_cast<int32>((m_aCornerPos[i][0] - (m_fInitialCornerPosX - 32.0f)) / 32.0f * 254.0f));
        } else if (m_fInitialCornerPosX + 32.0f < m_aCornerPos[i][0]) {
            iAlpha = static_cast<uint8>(static_cast<int32>(((m_fInitialCornerPosX - 32.0f) - m_aCornerPos[i][0]) / 32.0f * 254.0f));
        } else {
#endif
            iAlpha = 0xfe;
        }
        m_aCorners[i]->SetAlpha(iAlpha);
        m_aCornersOutline[i]->SetAlpha(iAlpha);
    }
}

// 0x003a3cec: ZOSD::UpdateCrosshair (292 bytes)
void ZOSD::UpdateCrosshair() {
    const uint32 *pViewPort = GetHM3GameData()->GetMainCamera()->GetViewPort();
    m_pCrosshairPos[0] = static_cast<float>(pViewPort[0]) + static_cast<float>(pViewPort[2] - pViewPort[0]) * 0.5f - 16.0f;
    m_pCrosshairPos[1] = static_cast<float>(pViewPort[1]) + static_cast<float>(pViewPort[3] - pViewPort[1]) * 0.5f + 16.0f;
    m_pCrosshairPos[2] = 0.0f;
}

// 0x003a3e10: ZOSD::ClassFrameUpdate (476 bytes)
void ZOSD::ClassFrameUpdate() {
    if (m_bDrawSubtitles) {
        int32 lTimedOut = 0;
        if (m_fSubtitlesTimed > 0.0f && g_pSysInterface->m_fActualTime - m_fSubtitlesShowtime > m_fSubtitlesTimed && m_bUseTiming) {
            lTimedOut = 1;
        }
        if (static_cast<uint8>(lTimedOut)) {
            ClearSubtitle();
        }
        if (m_fSubtitlesVisibility != 1.0f) {
            float fTime = g_pSysInterface->m_fActualTimeDelta;
            if (m_bSubtitlesFadingIn) {
                m_fSubtitlesVisibility += fTime * 15.0f;
                if (m_fSubtitlesVisibility >= 1.0f) {
                    m_bSubtitlesFadingIn = false;
                    m_fSubtitlesVisibility = 1.0f;
                }
            } else {
                m_fSubtitlesVisibility -= fTime * 15.0f;
                if (m_fSubtitlesVisibility <= 0.0f) {
                    m_fSubtitlesVisibility = 0.0f;
                    m_pSubtitles->Clear();
                    m_pSubtitlesOutline->Clear();
                    m_bDrawSubtitles = false;
                }
            }
            m_pSubtitles->SetAlpha(static_cast<uint8>(m_fSubtitlesVisibility * 254.0f));
            m_pSubtitlesOutline->SetAlpha(static_cast<uint8>(m_fSubtitlesVisibility * 254.0f));
        }
    }
    UpdateTension();
    UpdateCompass();
    UpdateCrosshair();
    UpdateDisguiseBar();
    UpdateVisibilityBar();
}

// 0x003a3fec: ZOSD::CreateSprites (716 bytes)
void ZOSD::CreateSprites() {
    ZGEOM *pGeom = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rSpriteCreator"));
    if (pGeom && IsGeomType<ZSpriteCreator>(pGeom)) {
        m_paSpriteInfo = static_cast<ZSpriteCreator *>(pGeom)->GetSpriteInfoPtr();
    } else {
        for (int32 i = 0; i < SI_NUM_OF_SPRITES; i++) {
            if (!m_aiTextureIds[i]) {
                continue;
            }
            uint32 iDrawMode = 0;
            SPRITETYPE eSpriteType = SPRITETYPE_ARRAY_UV;
            for (int32 j = 0; j < SI_NUM_OF_SPRITES; j++) {
                if (i == g_asSpriteIdName[j].eSpriteId) {
                    iDrawMode = g_asSpriteIdName[j].iDrawMode;
                    eSpriteType = g_asSpriteIdName[j].eSpriteType;
                    break;
                }
            }
            m_aSpriteInfo[i].lObj = g_pRenderDll->m_pPrimControl->CreateSpriteArray(m_aiTextureIds[i], iDrawMode | 0x10,
                eSpriteType, false);
            ZTextureBase *pTexture = g_pRenderDll->GetTexture(m_aiTextureIds[i]);
            m_aSpriteInfo[i].lWidth = pTexture->GetSizeX();
            m_aSpriteInfo[i].lHeight = pTexture->GetSizeY();
        }
        m_paSpriteInfo = m_aSpriteInfo;
    }
    m_SpriteArrayWeapons.pSpritesUV = &m_SpriteElementUVWeapons;
    m_SpriteArrayWeapons.lNumSprites = 1;
    vsetzero(m_SpriteElementUVWeapons.p);
    m_SpriteElementUVWeapons.ResetTextureCoordinates();
    m_SpriteElementUVWeapons.lColor = 0xffffffff;
    CreateSprite(SI_HEALTH_BAR, m_SpriteArrayHealth, m_SpriteElementHealth, 8.0f, 38.0f, 1);
    CreateSprite(SI_TENSE_BAR, m_SpriteArrayDisguise, m_SpriteElementDisguise, 8.0f, 38.0f, 1);
    CreateSprite(SI_COMPASS, m_SpriteArrayCompass, m_SpriteElementCompass, 64.0f, 64.0f, 1);
    CreateSprite(SI_SECOVERLAY1, m_SpriteArraySecOverlay1, m_SpriteElementSecOverlay1, 64.0f, 64.0f, 1);
    CreateSprite(SI_SECOVERLAY2, m_SpriteArraySecOverlay2, m_SpriteElementSecOverlay2, 64.0f, 64.0f, 1);
    CreateSprite(SI_SECOVERLAY3, m_SpriteArraySecOverlay3, m_SpriteElementSecOverlay3, 64.0f, 64.0f, 1);
    CreateSprite(SI_CROSSHAIRS, m_SpriteArrayCrosshairs, m_SpriteElementCrosshairs, 64.0f, 64.0f, 1);
}

// 0x003a42b8: ZOSD::CreateSprite (268 bytes)
void ZOSD::CreateSprite(int32 iSpriteIndex, SSpriteArray &spriteArray, SSpriteArrayElementRaw &spriteElement,
    float fWidth, float fHeight, char iNumSprites) {
    spriteArray.pSpritesRaw = &spriteElement;
    spriteArray.lNumSprites = iNumSprites;
    vsetzero(spriteElement.p);
    spriteElement.VerticesAlignLeftBottom();
    float w = static_cast<float>(m_paSpriteInfo[iSpriteIndex].lWidth);
    float h = static_cast<float>(m_paSpriteInfo[iSpriteIndex].lHeight);
    float u0 = 0.0f;
    float u1 = fWidth;
    if (w != 0.0f) {
        u1 = fWidth / w;
    }
    float v1 = fHeight;
    if (h != 0.0f) {
        v1 = fHeight / h;
    }
    spriteElement.uv[0] = u0;
    spriteElement.uv[1] = v1;
    spriteElement.uv[2] = u1;
    spriteElement.uv[3] = v1;
    spriteElement.uv[4] = u1;
    spriteElement.uv[5] = u0;
    spriteElement.uv[6] = u0;
    spriteElement.uv[7] = u0;
    for (int32 i = 0; i < 4; i++) {
        spriteElement.lColor[i] = 0xffffffff;
    }
}

// 0x003a43c4: ZOSD::DrawBufferViewUpdate (2536 bytes)
OBM_FN bool ZOSD::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    M33 mReset;
    mreset(mReset);
    if (m_bFirstDraw) {
        V2 v2;
        m_OSDViewData.m_fViewPortSizeX = static_cast<float>(pDrawBuffer->GetSizeX());
        m_OSDViewData.m_fViewPortSizeY = static_cast<float>(pDrawBuffer->GetSizeY());
        v2[0] = -0.5f;
        v2[1] = -0.5f;
        zmath::vset(m_OSDViewData.m_v3Offset, 0.0f, 0.0f, 10.0f);
        pCameraSpace->Proj3D(m_OSDViewData.m_v3Offset, v2);
        m_OSDViewData.m_fPixelSizeX = 10.0f / (m_OSDViewData.m_fViewPortSizeX * pCameraSpace->GetPers());
        m_OSDViewData.m_fPixelSizeY = ZAbs(m_OSDViewData.m_v3Offset[1]) * 2.0f / m_OSDViewData.m_fViewPortSizeY;
        m_OSDViewData.m_fPixelIncrementX = m_OSDViewData.m_fPixelSizeX;
        m_OSDViewData.m_fPixelIncrementY = -m_OSDViewData.m_fPixelSizeY;
        m_SpriteElementHealth.fScale[0] = m_OSDViewData.m_fPixelSizeX * 6.0f;
        m_SpriteElementHealth.fScale[1] = m_fCurrentHitpointsFactor * m_OSDViewData.m_fPixelSizeY * 38.0f;
        float fFactor;
        if (m_fCurrentDisguiseValue <= 100.0f) {
            fFactor = m_fCurrentDisguiseValue / 100.0f * 0.9f;
        } else {
            fFactor = 0.9f;
        }
        m_SpriteElementDisguise.fScale[0] = m_OSDViewData.m_fPixelSizeX * 6.0f;
        m_SpriteElementDisguise.fScale[1] = fFactor * m_OSDViewData.m_fPixelSizeY * 38.0f;
        m_SpriteElementCompass.fScale[0] = m_OSDViewData.m_fPixelSizeX * 65.0f;
        m_SpriteElementCompass.fScale[1] = m_OSDViewData.m_fPixelSizeY * 64.0f;
        m_SpriteElementCrosshairs.fScale[0] = m_OSDViewData.m_fPixelSizeX * 32.0f;
        m_SpriteElementCrosshairs.fScale[1] = m_OSDViewData.m_fPixelSizeY * 32.0f;
        SetHitpoints(-1);
        m_bFirstDraw = false;
    }
    V3 v3SpritePos;
    V3 v3ScreenPos;
    if (!g_lShowOsd) {
        return true;
    }
    if (m_bDrawOSD) {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman->IsDead()) {
            m_bDrawOSD = false;
            return false;
        }
        bool bIsInCutsequence = pHitman->IsInCutsequence();
        if (m_bDrawSubtitles && m_pSubtitles->GetText() && m_pSubtitles->GetText()[0]) {
            m_bDrawBottomOSD = false;
            m_pSubtitles->Draw(pDrawBuffer, pCameraSpace, mReset, m_pSubtitlesPos);
            V3 vOutlinePos;
            zmath::vset(vOutlinePos, m_pSubtitlesPos[0] + 1.0f, m_pSubtitlesPos[1] + 1.0f, m_pSubtitlesPos[2]);
            m_pSubtitlesOutline->Draw(pDrawBuffer, pCameraSpace, mReset, vOutlinePos);
        } else {
            m_bDrawBottomOSD = !bIsInCutsequence;
        }
        if (m_bDrawBottomOSD) {
            m_pHealthFrame->Draw(pDrawBuffer, pCameraSpace, mReset, m_pHealthTenseBGPos);
            if (m_bDrawWeaponDisplay) {
                m_pWeaponDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pWeaponPos);
            }
        }
        if (!bIsInCutsequence) {
            m_pPickupMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pPickupMenuPos);
            m_pActionMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pActionMenuPos);
            m_pDropDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pDropDisplayPos);
            m_pInfoDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pInfoPos, 0);
            if (m_bDrawBottomOSD) {
                zmath::vset(v3ScreenPos, m_pHealthBarPos[0] + 0.5f, m_pHealthBarPos[1] + 0.5f);
                m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_HEALTH_BAR].lObj, &m_SpriteArrayHealth, mReset,
                    v3SpritePos, 11, true, 0);
                if (m_fCurrentDisguiseValue > 0.0f) {
                    DrawDisguiseBar(pDrawBuffer);
                }
                if (m_bDrawWeaponDisplay && m_currentWeaponSID != SI_NOSPRITE) {
                    zmath::vset(v3ScreenPos, m_pWeaponSymbolPos[0], m_pWeaponSymbolPos[1]);
                    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                    m_SpriteElementUVWeapons.fScale[0] =
                        static_cast<float>(m_paSpriteInfo[m_currentWeaponSID].lWidth) * m_OSDViewData.m_fPixelSizeX;
                    m_SpriteElementUVWeapons.fScale[1] =
                        static_cast<float>(m_paSpriteInfo[m_currentWeaponSID].lHeight) * m_OSDViewData.m_fPixelSizeY;
                    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[m_currentWeaponSID].lObj, &m_SpriteArrayWeapons, mReset,
                        v3SpritePos, 13, true, 0);
                }
            }
            if (!m_bIsM00AndConsole) {
                DrawCompass(pDrawBuffer, pCameraSpace);
            }
            if (m_bDrawContainerMenu) {
                m_pContainerMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pContainerMenuPos);
            }
            UpdateSecOverlay(pDrawBuffer);
            if (m_bDrawCrosshairs && g_lCrossHairs && !m_bForceHideCrosshair) {
                zmath::vset(v3ScreenPos, m_pCrosshairPos[0] + 0.5f, m_pCrosshairPos[1] + 0.5f);
                m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_CROSSHAIRS].lObj, &m_SpriteArrayCrosshairs, mReset,
                    v3SpritePos, 11, true, 0);
            }
        }
    }
    if (m_eActiveOSDElement != OSDELEM_ALL) {
        if (g_pSysInterface->m_fActualTime > m_fLastOSDElemShow + 0.2f) {
            m_bShowOSDElement = !m_bShowOSDElement;
            m_fLastOSDElemShow = g_pSysInterface->m_fActualTime;
        }
        if (m_bShowOSDElement) {
            switch (m_eActiveOSDElement) {
            case OSDELEM_ACTIONDISPLAY:
                m_pPickupMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pPickupMenuPos);
                m_pActionMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pActionMenuPos);
                m_pDropDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pDropDisplayPos);
                break;
            case OSDELEM_COMPASS:
                DrawCompass(pDrawBuffer, pCameraSpace);
                break;
            case OSDELEM_WEAPONDISPLAY: {
                m_pWeaponDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pWeaponPos);
                EOSD_SPRITE_ID eId = m_currentWeaponSID;
                if (eId == SI_NOSPRITE) {
                    eId = SI_W_PISTOL_COSTUM;
                }
                zmath::vset(v3ScreenPos, m_pWeaponSymbolPos[0], m_pWeaponSymbolPos[1]);
                m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                m_SpriteElementUVWeapons.fScale[0] =
                    static_cast<float>(m_paSpriteInfo[eId].lWidth) * m_OSDViewData.m_fPixelSizeX;
                m_SpriteElementUVWeapons.fScale[1] =
                    static_cast<float>(m_paSpriteInfo[eId].lHeight) * m_OSDViewData.m_fPixelSizeY;
                pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[eId].lObj, &m_SpriteArrayWeapons, mReset, v3SpritePos, 13,
                    true, 0);
                break;
            }
            case OSDELEM_HEALTH:
                m_pHealthFrame->Draw(pDrawBuffer, pCameraSpace, mReset, m_pHealthTenseBGPos);
                zmath::vset(v3ScreenPos, m_pHealthBarPos[0] + 0.5f, m_pHealthBarPos[1] + 0.5f);
                m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_HEALTH_BAR].lObj, &m_SpriteArrayHealth, mReset,
                    v3SpritePos, 11, true, 0);
                DrawDisguiseBar(pDrawBuffer);
                break;
            case OSDELEM_HINT:
                m_pInfoDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pInfoPos, 1);
            case OSDELEM_EXCLAMATIONMARK:
                m_pInfoDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pInfoPos, 2);
                break;
            }
        }
    } else if (m_bDummyHintAdded) {
        m_pInfoDisplay->AddHint("", 0.0f, false, OSDELEM_ALL, true, 0);
        m_bDummyHintAdded = false;
    }
    if (!m_bDrawOSD) {
        if (m_bM13OnlyHealth) {
            zmath::vset(v3ScreenPos, m_pHealthBarPos[0] + 0.5f, m_pHealthBarPos[1] + 0.5f);
            m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
            pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_HEALTH_BAR].lObj, &m_SpriteArrayHealth, mReset,
                v3SpritePos, 11, true, 0);
        }
    }
    return true;
}

// 0x003a4dac: ZOSD::DrawCompass (388 bytes)
void ZOSD::DrawCompass(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    M33 mReset;
    mreset(mReset);
    V3 v3ScreenPos;
    V3 v3SpritePos;
    zmath::vset(v3ScreenPos, m_pCompassPos1[0], m_pCompassPos1[1]);
    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_COMPASS].lObj, &m_SpriteArrayCompass, mReset, v3SpritePos, 11, true, 0);
    m_pCompassMarker->Draw(pDrawBuffer, pCameraSpace, mReset, m_pCompassMarkerPos);
    V3 pOutlinePos;
    int32 i;
    for (i = 0; i < 4; i++) {
        m_aCorners[i]->Draw(pDrawBuffer, pCameraSpace, mReset, m_aCornerPos[i]);
        zmath::vset(pOutlinePos, m_aCornerPos[i][0] + 1.0f, m_aCornerPos[i][1] + 1.0f, 0.0f);
        m_aCornersOutline[i]->Draw(pDrawBuffer, pCameraSpace, mReset, pOutlinePos);
    }
}

// 0x003a4f30: ZOSD::UpdateSecOverlay (452 bytes)
void ZOSD::UpdateSecOverlay(ZDrawBuffer *pDrawBuffer) {
    if (m_SecOverlayPos[0] == -1.0f) {
        return;
    }
    float Width = m_SecOverlayPos[2] - m_SecOverlayPos[0];
    float Height = m_SecOverlayPos[3] - m_SecOverlayPos[1];
    m_SpriteElementSecOverlay1.fScale[0] = Width * m_OSDViewData.m_fPixelSizeX;
    m_SpriteElementSecOverlay1.fScale[1] = Height * m_OSDViewData.m_fPixelSizeY;
    m_SpriteElementSecOverlay1.lColor[0] = 0xff808080;
    m_SpriteElementSecOverlay1.lColor[1] = 0xff808080;
    m_SpriteElementSecOverlay1.lColor[2] = 0xff808080;
    m_SpriteElementSecOverlay1.lColor[3] = 0xff808080;
    float u = g_pSysInterface->FRand(0, 0);
    float v = g_pSysInterface->FRand(0, 0);
    float u1 = u + Width / static_cast<float>(m_paSpriteInfo[SI_SECOVERLAY1].lWidth);
    float v1 = v + Height / static_cast<float>(m_paSpriteInfo[SI_SECOVERLAY1].lHeight);
    m_SpriteElementSecOverlay1.uv[0] = u;
    m_SpriteElementSecOverlay1.uv[1] = v1;
    m_SpriteElementSecOverlay1.uv[2] = u1;
    m_SpriteElementSecOverlay1.uv[3] = v1;
    m_SpriteElementSecOverlay1.uv[4] = u1;
    m_SpriteElementSecOverlay1.uv[5] = v;
    m_SpriteElementSecOverlay1.uv[6] = u;
    m_SpriteElementSecOverlay1.uv[7] = v;
    V3 v3SpritePos;
    V3 v3ScreenPos;
    M33 mReset;
    mreset(mReset);
    zmath::vset(v3ScreenPos, m_SecOverlayPos[0], Height);
    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_SECOVERLAY1].lObj, &m_SpriteArraySecOverlay1, mReset, v3SpritePos, 7, true, 0xff00ff00);
}

// 0x003a50f4: ZOSD::SetSecOverlay (20 bytes)
void ZOSD::SetSecOverlay(float XMin, float YMin, float XMax, float YMax) {
    m_SecOverlayPos[0] = XMin;
    m_SecOverlayPos[1] = YMin;
    m_SecOverlayPos[2] = XMax;
    m_SecOverlayPos[3] = YMax;
}

// 0x003a5108: ZOSD::DrawOSD (52 bytes)
void ZOSD::DrawOSD(bool bDraw, bool bM13OnlyHealth, bool bClearM13OnlyHealth) {
    if (bDraw && m_bM13OnlyHealth && !bClearM13OnlyHealth) {
        return;
    }
    m_bDrawOSD = bDraw;
    m_bM13OnlyHealth = bM13OnlyHealth;
}

void ZOSD::Disable(char iExcept) {
    m_pPickupMenu->Disable();
    if (iExcept == 0) {
        m_pActionMenu->Disable();
    }
    m_pDropDisplay->Disable();
}

void ZOSD::Enable() {
    m_pPickupMenu->Enable();
    m_pActionMenu->Enable();
    m_pDropDisplay->Enable();
}

// 0x003a51bc: ZOSD::ShowCrosshair (12 bytes)
void ZOSD::ShowCrosshair(bool bShow) {
    m_bDrawCrosshairs = bShow;
}

// 0x003a51c8: ZOSD::SetCrosshair (184 bytes)
void ZOSD::SetCrosshair(CHTYPE eType, uint32 lColor) {
    if (eType == CHTYPE_NONE || eType > CHTYPE_LESSACCURATE_RED) {
        m_bDrawCrosshairs = false;
        return;
    }
    float fUMin;
    float fUMax;
    float fVMin;
    float fVMax;
    if (eType >= CHTYPE_ACCURATE_RED) {
        fUMin = (eType - 2 - 1.0f) * 0.5f;
        fUMax = fUMin + 0.5f;
        fVMin = 0.5f;
        fVMax = 1.0f;
    } else {
        fUMin = (eType - 1.0f) * 0.5f;
        fUMax = fUMin + 0.5f;
        fVMin = 0.0f;
        fVMax = 0.5f;
    }
    m_SpriteElementCrosshairs.uv[0] = fUMin;
    m_SpriteElementCrosshairs.uv[1] = fVMax;
    m_SpriteElementCrosshairs.uv[2] = fUMax;
    m_SpriteElementCrosshairs.uv[3] = fVMax;
    m_SpriteElementCrosshairs.uv[4] = fUMax;
    m_SpriteElementCrosshairs.uv[5] = fVMin;
    m_SpriteElementCrosshairs.uv[6] = fUMin;
    m_SpriteElementCrosshairs.uv[7] = fVMin;
    m_bDrawCrosshairs = true;
}

// 0x003a5280: ZOSD::SetSubtitle (508 bytes)
void ZOSD::SetSubtitle(const char *szText, float fTime) {
    m_bDrawSubtitles = CConfiguration::AreSubtitlesEnabled();
    if (!m_bDrawSubtitles) {
        ClearSubtitle();
        return;
    }
    if (!m_pSubtitles) {
        return;
    }
    if (szText && szText[0]) {
        if (g_pEngineData->m_pLocaleResources->HasResource(szText)) {
            szText = g_pEngineData->m_pLocaleResources->GetResourceText(szText, "");
        }
        m_fSubtitlesShowtime = g_pSysInterface->m_fActualTime;
        if (fTime > 0.0f) {
            m_fSubtitlesTimed = fTime;
        } else {
            m_fSubtitlesTimed = static_cast<float>(strlen(szText)) * 0.05f + 2.0f;
        }
        m_pSubtitles->SetText(szText);
        m_pSubtitlesOutline->SetText(m_pSubtitles->GetText());
        m_fSubtitlesVisibility = 0.0f;
        m_pSubtitles->SetAlpha(static_cast<uint8>(m_fSubtitlesVisibility * 254.0f));
        m_pSubtitlesOutline->SetAlpha(static_cast<uint8>(m_fSubtitlesVisibility * 254.0f));
        m_bSubtitlesFadingIn = true;
        m_bDrawSubtitles = true;
    } else {
        ClearSubtitle();
    }
}

// 0x003a547c: ZOSD::ClearSubtitle (32 bytes)
void ZOSD::ClearSubtitle() {
    m_fSubtitlesVisibility = 0.99f;
    m_bSubtitlesFadingIn = false;
    m_fSubtitlesTimed = 0.0f;
    m_fSubtitlesShowtime = 0.0f;
}

// 0x003a549c: ZOSD::SetHitpoints (124 bytes)
OBM_FN void ZOSD::SetHitpoints(int32 lPercent) {
    if (lPercent >= 0) {
        float fPercent = 1.0f;
        if (lPercent < 101) {
            if (lPercent >= 0) {
                fPercent = lPercent * 0.01f;
            } else {
                fPercent = 0.0f;
            }
        }
        m_fCurrentHitpointsFactor = fPercent;
    }
    RecalcSprite(m_SpriteElementHealth, 6.0f, m_fCurrentHitpointsFactor, 38.0f);
}

// 0x003a5518: ZOSD::RecalcSprite (56 bytes)
void ZOSD::RecalcSprite(SSpriteArrayElementRaw &spriteElement, float fWidth, float fYFactor, float fOriginalHeight) {
    float fHeight = fYFactor * fOriginalHeight;
    spriteElement.uv[7] = spriteElement.uv[5] = spriteElement.uv[1] - fHeight * m_OSDViewData.m_fPixelSizeY;
    spriteElement.fScale[0] = fWidth * m_OSDViewData.m_fPixelSizeX;
    spriteElement.fScale[1] = fHeight * m_OSDViewData.m_fPixelSizeY;
}

void ZOSD::SetTension(eInterestlevel l) {
    if (l >= eInterestlevel_Strange) {
        m_aActorTensionLevels[l]++;
    }
    int highestLevel = 0;
    for (int level = eInterestlevel_Dangerous; level > eInterestlevel_Interesting; level--) {
        if (m_aActorTensionLevels[level] > 0) {
            highestLevel = level;
            level = 0;
        }
    }
    if (l >= highestLevel) {
        float goal;
        switch (l) {
        case eInterestlevel_Neutral:
        case eInterestlevel_Interesting:
            goal = 0.0f;
            break;
        case eInterestlevel_Strange:
            goal = 30.0f;
            break;
        case eInterestlevel_Suspicious:
            goal = 60.0f;
            break;
        case eInterestlevel_Threatening:
        case eInterestlevel_Dangerous:
            goal = 100.0f;
            break;
        }
        if (goal > 29.0f) {
            m_fTenseGoal = goal;
            m_bDecayTension = false;
        } else {
            m_bDecayTension = true;
        }
    }
}

// 0x003a5630: ZOSD::SetTensionf (40 bytes)
void ZOSD::SetTensionf(float t) {
    if (t > 100.0f) {
        t = 100.0f;
    }
    if (m_fTenseGoal < t) {
        m_fTenseGoal = t;
    }
}

// 0x003a5658: ZOSD::IncreaseTension (108 bytes)
void ZOSD::IncreaseTension(eInterestlevel l, float t) {
    int highestLevel = 0;
    for (int level = eInterestlevel_Dangerous; level > eInterestlevel_Interesting; level--) {
        if (m_aActorTensionLevels[level] > 0) {
            highestLevel = level;
            level = 0;
        }
    }
    if (l == highestLevel) {
        m_fTenseGoal += t;
    }
    if (m_fTenseGoal > 100.0f) {
        m_fTenseGoal = 100.0f;
    }
}

// 0x003a56c4: ZOSD::ReleaseTension (36 bytes)
void ZOSD::ReleaseTension(eInterestlevel l) {
    if (l >= eInterestlevel_Strange) {
        m_aActorTensionLevels[l]--;
    }
}

// 0x003a56e8: ZOSD::ShowPickupMenu (100 bytes)
bool ZOSD::ShowPickupMenu(bool bShow) {
    bool bSuccess;
    if (bShow) {
        if (m_pPickupMenu->Open()) {
            m_bDrawPickupMenu = bShow;
            bSuccess = true;
        } else {
            bSuccess = false;
        }
    } else {
        m_pPickupMenu->Close();
        m_bDrawPickupMenu = false;
        bSuccess = true;
    }
    return bSuccess;
}

// 0x003a574c: ZOSD::ShowActionMenu (100 bytes)
bool ZOSD::ShowActionMenu(bool bShow) {
    bool bSuccess;
    if (bShow) {
        if (m_pActionMenu->Open()) {
            m_bDrawActionMenu = bShow;
            bSuccess = true;
        } else {
            bSuccess = false;
        }
    } else {
        m_pActionMenu->Close();
        m_bDrawActionMenu = false;
        bSuccess = true;
    }
    return bSuccess;
}

// 0x003a57b0: ZOSD::ShowMap (108 bytes)
void ZOSD::ShowMap(bool bShow) {
    if (bShow) {
        GetHM3GameData()->GetZWindows()->PushWindow(m_rMap);
    } else {
        GetHM3GameData()->GetZWindows()->PopWindow();
    }
}

// 0x003a581c: ZOSD::ActionDropItem (200 bytes)
void ZOSD::ActionDropItem(ZItem *pItem) {
    ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
    if (pItemTemplate) {
        if (IsGeomType<ZHM3ItemTemplateContainer>(pItemTemplate)) {
            return;
        }
    }
    m_pWeaponDisplay->ClearWeapon();
    m_currentWeaponSID = SI_NOSPRITE;
    ShowCrosshair(false);
    if (ZHM3ItemTool::GetHM3Type(pItem) != eHM3ItemCoin) {
        GetHM3GameData()->GetGUI()->GetInventoryMenu()->SetLastItemType(eHM3CC_FiberWire_01);
    }
    m_pPickupMenu->ClearLastRetrieved();
}

// 0x003a58e4: ZOSD::ActionPickupItem (244 bytes)
void ZOSD::ActionPickupItem(ZItem *pItem) {
    ZHM3ItemTemplateWeapon *pItemTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pItem->GetItemTemplate());
    if (pItemTemplate) {
        if (IsGeomType<ZHM3ItemTemplateWeapon>(pItemTemplate)) {
            ActionGetItem(pItemTemplate->GetHM3ItemType());
            m_bItemPickedUp = false;
        } else if (!IsGeomType<ZHM3ItemTemplateContainer>(pItemTemplate) && !IsGeomType<ZHM3ItemTemplateAmmo>(pItemTemplate)) {
            m_bItemPickedUp = true;
        }
    }
    m_pPickupMenu->ClearLastRetrieved();
}

// 0x003a59d8: ZOSD::ActionGetItem (212 bytes)
OBM_FN void ZOSD::ActionGetItem(EHM3ItemType itemType) {
    m_currentWeaponSID = ZHM3ItemTool::GetHM3OSDSpriteID(itemType);
    bool bLarge = ZHM3ItemTool::SpriteSizeLarge(itemType);
    if (bLarge) {
        m_pWeaponSymbolPos[1] = static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f + 30.0f;
    } else {
        m_pWeaponSymbolPos[1] = static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f + 32.0f;
    }
    m_pWeaponDisplay->SetCurrentItem(itemType, bLarge);
    m_pPickupMenu->ClearLastRetrieved();
}

void ZOSD::ActionPutItem(ZItem *) {
    if (m_bItemPickedUp) {
        m_bItemPickedUp = false;
    } else {
        m_pWeaponDisplay->ClearWeapon();
        m_currentWeaponSID = SI_NOSPRITE;
        ShowCrosshair(false);
    }
    m_pPickupMenu->ClearLastRetrieved();
}

bool ZOSD::ShowContainerMenu(bool bShow, bool bPlaceActions, ZItemContainer *pContainer) {
    if (bShow) {
        m_pContainerMenu->Open(bPlaceActions, pContainer);
        m_bDrawContainerMenu = bShow;
    } else {
        m_pContainerMenu->Close();
        m_bDrawContainerMenu = false;
    }
    return true;
}

void ZOSD::UpdateWeaponBullets(int32 lNumBullets, int32 lNumSpareBullets) {
    m_pWeaponDisplay->UpdateWeaponBullets(lNumBullets, lNumSpareBullets);
}

void ZOSD::ClearWeapon() {
    m_pWeaponDisplay->ClearWeapon();
}

// 0x003a5b90: ZOSD::ShowWeaponDisplay (12 bytes)
void ZOSD::ShowWeaponDisplay(bool bShow) {
    m_bDrawWeaponDisplay = bShow;
}

void ZOSD::AddInfo(const char *szText, bool bShowExclamationMark) {
    m_pInfoDisplay->AddInfo(szText, 10.0f, bShowExclamationMark);
}

void ZOSD::AddWarning(const char *szText, bool bShowExclamationMark) {
    m_pInfoDisplay->AddWarning(szText, 10.0f, bShowExclamationMark);
}

void ZOSD::AddHint(const char *szText, bool bAddToQueue, bool, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey) {
    if (bAddToQueue) {
        m_pInfoDisplay->AddHint(szText, 10.0f, bAddToQueue, eOsdElement, bShowExclamationMark, pLocaleKey);
    } else {
        m_pInfoDisplay->AddHint(szText, 0.0f, false, OSDELEM_ALL, true, 0);
    }
}

// 0x003a5c50: ZOSD::ForceBriefing (228 bytes)
void ZOSD::ForceBriefing() {
    if (m_bForcedBriefingIsOver) {
        return;
    }
    SysInput::instance->ResetTables(true);
    if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() && strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00") == 0) {
        GetHM3GameData()->GetBriefingControl()->SetCurrentHint(6);
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("TrainingBriefing", true);
    } else {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("MissionBriefing", true);
    }
    GetHM3GameData()->GetGUI()->MenuOpened(true, ZGui::eHM3BriefingMenu);
    m_bForcedBriefingIsOver = true;
}

// 0x003a5d34: ZOSD::PIPTriedToStartUp (44 bytes)
OBM_FN void ZOSD::PIPTriedToStartUp(eEventCameraType eType) {
    m_pInfoDisplay->ShowExclamationMark(true, 10.0f, true);
}

// 0x003a5d60: ZOSD::EnableOSDElement (412 bytes)
OBM_FN void ZOSD::EnableOSDElement(OSD_ELEMENT eOsdElement) {
    m_eActiveOSDElement = eOsdElement;
    if (eOsdElement == OSDELEM_EXCLAMATIONMARK) {
        m_pInfoDisplay->ShowExclamationMark(true, 0.0f, false);
    } else {
        m_pInfoDisplay->ShowExclamationMark(false, 0.0f, false);
    }
    if (m_eActiveOSDElement == OSDELEM_WEAPONDISPLAY) {
        if (m_currentWeaponSID == SI_NOSPRITE) {
            EHM3ItemType itemType = eHM3CustomHardballer;
            bool bLarge = ZHM3ItemTool::SpriteSizeLarge(itemType);
            if (bLarge) {
                m_pWeaponSymbolPos[1] = static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f + 30.0f;
            } else {
                m_pWeaponSymbolPos[1] = static_cast<float>(g_pSysInterface->m_lResolution[1]) - 38.0f - 61.0f + 32.0f;
            }
            m_pWeaponDisplay->SetCurrentItem(itemType, bLarge);
            m_pWeaponDisplay->UpdateWeaponBullets(6, 0x15);
        }
    } else if (m_currentWeaponSID == SI_NOSPRITE) {
        m_pWeaponDisplay->ClearWeapon();
    }
    if (m_eActiveOSDElement == OSDELEM_HINT) {
        if (!m_pInfoDisplay->IsShowingText()) {
            m_bDummyHintAdded = true;
            m_pInfoDisplay->AddHint("m00/Tutorials/H01_GetToPier", 0.0f, false, OSDELEM_ALL, false, 0);
        }
    }
    m_bShowOSDElement = true;
    m_fLastOSDElemShow = g_pSysInterface->m_fActualTime;
}

void ZOSD::AddTickoffMark() {
    m_pInfoDisplay->ShowTickoffMark(true, 10.0f);
}

// 0x003a5f24: ZOSD::GetInfoDisplay (8 bytes)
ZInfoDisplay *ZOSD::GetInfoDisplay() { return m_pInfoDisplay; }

// 0x003a5f2c: ZOSD::GetWeaponDisplay (8 bytes)
ZWeaponDisplay *ZOSD::GetWeaponDisplay() { return m_pWeaponDisplay; }

// 0x003a5f34: ZOSD::LoadSave (524 bytes)
void ZOSD::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGEOM::LoadSave(stream, isSaving);
    stream.Exchange("pGeom", *ZGEOM::RefToPtr(m_rWeaponDisplay));
    stream.Exchange("pGeom", *ZGEOM::RefToPtr(m_rInfoDisplay));
    GetHM3GameData()->GetBriefingControl()->LoadSave(stream, isSaving);
    stream.Exchange("m_aActorTensionLevels0", m_aActorTensionLevels[0]);
    stream.Exchange("m_aActorTensionLevels1", m_aActorTensionLevels[1]);
    stream.Exchange("m_aActorTensionLevels2", m_aActorTensionLevels[2]);
    stream.Exchange("m_aActorTensionLevels3", m_aActorTensionLevels[3]);
    stream.Exchange("m_aActorTensionLevels4", m_aActorTensionLevels[4]);
    stream.Exchange("m_aActorTensionLevels5", m_aActorTensionLevels[5]);
    bool bPickupMenuDisabled = m_pPickupMenu->m_bDisabled;
    stream.Exchange("pickupMenuDisabled", bPickupMenuDisabled);
    if (bPickupMenuDisabled) {
        m_pPickupMenu->Disable();
    } else {
        m_pPickupMenu->Enable();
    }
    bool bActionMenuDisabled = m_pActionMenu->m_bDisabled;
    stream.Exchange("actionMenuDisabled", bActionMenuDisabled);
    if (bActionMenuDisabled) {
        m_pActionMenu->Disable();
    } else {
        m_pActionMenu->Enable();
    }
    bool bDropDisplayDisabled = m_pDropDisplay->m_bDisabled;
    stream.Exchange("dropDisplayDisabled", bDropDisplayDisabled);
    if (bDropDisplayDisabled) {
        m_pDropDisplay->Disable();
    } else {
        m_pDropDisplay->Enable();
    }
    stream.Exchange("m_bDrawActionMenu", m_bDrawActionMenu);
    stream.Exchange("m_bForcedBriefingIsOver", m_bForcedBriefingIsOver);
}

// 0x003a6140: __static_initialization_and_destruction_0 (340 bytes)

// 0x003a6294: global constructors keyed to ZOSD::m_Id (28 bytes)

// 0x003a62b0: global destructors keyed to ZOSD::m_Id (28 bytes)

// 0x00468bcc: ZOSD::GetProperties (12 bytes)
const ZPropertyInfo &ZOSD::GetProperties() const {
    return Info;
}

// 0x00468bd8: ZOSD::GetObjectId (12 bytes)
TypeID ZOSD::GetObjectId() const {
    return m_Id;
}

// 0x00468be4: ZOSD::GetObjectIdAndMask (28 bytes)
void ZOSD::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00468c00: ZOSD::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZOSD::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00468c0c: ZOSD::WantDrawBufferControl (8 bytes)
bool ZOSD::WantDrawBufferControl() { return true; }

// 0x00468c14: ZGeomValidator<ZOSD>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZOSD>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00468c28: ZFactoryProducer<ZOSD>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZOSD>::Create(ZGEOMCLASSINFO &);

// 0x00468c70: znew_placement<ZOSD, char const*, ZBaseGeom*> (48 bytes)
template ZOSD *znew_placement<ZOSD, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

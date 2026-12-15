// The in-game map's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): the pad pans and zooms the map as fast per
// second as the PS2 does, at any frame rate (docs/guide/frame-rate.md), and with
// pc_mouse the mouse drags and clicks it as on the PC (docs/guide/enhancements.md).
// With pc_tuning, the PC version's half-speed pad pan and its map sounds
// (docs/guide/enhancements.md#pc-version-tuning).
#include "engine/zstdlib/zhash.h"
#include "openblood/replaceable.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zwindow.h"
#include "engine/zwindows/zbutton.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zstring.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/abs.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/serializerlib/serializerstream.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "hitman3/gui/_sdl/menumousesdl.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

// The PC version's mouse in the map (pc_mouse): the window system and the
// frame (MenuMouseFrameCount) of the map's last FrameUpdate, and whether the
// cursor was over the map itself then (m_bMouseInside).
static ZWINDOWS *s_pMapWindows;
static uint32 s_lMapFrame;
static bool s_bMapMouseInside;

// Frames of the menu mouse the map may miss before it counts as closed.
enum { MAP_MOUSE_FRAMES = 2 };

static bool MapMouseWanted()
{
    const SSettingsSDL &S = Settings();
    return S.bPcMouse && S.bMenuMouse;
}

// The map takes the mouse as the PC's does: in keyboard and mouse play with
// pc_mouse on (the PC tests !m_bUseGameController).
static bool MapMouseActive()
{
    return MapMouseWanted() && !g_pSysInterface->m_bUseGameController;
}

ZWINDOWS *PortMapMouseWindows()
{
    if (!s_pMapWindows || !MapMouseWanted() || MenuMouseFrameCount() - s_lMapFrame > MAP_MOUSE_FRAMES) {
        s_pMapWindows = 0;
        return 0;
    }
    return s_pMapWindows;
}

bool PortMapMouseInside()
{
    return PortMapMouseWindows() && s_bMapMouseInside;
}

void PortMapMouseReset()
{
    s_pMapWindows = 0;
    s_lMapFrame = 0;
    s_bMapMouseInside = false;
}

// PC 0x662e00: whether the cursor is over the frame around the map, where the
// buttons are and the PC shows its pointer. The PC tests four strips of an
// 800 by 600 screen from a table at 0x79f5f4: x from 730, x to 70, y from 508
// and y to 88. The open map list counts as frame everywhere.
static bool OverMapFrame(float fX, float fY, bool bListOpen)
{
    if (bListOpen)
        return true;
    const float fScreenX = fX / static_cast<float>(g_pSysInterface->m_lResolution[0]) * 800.0f;
    const float fScreenY = fY / static_cast<float>(g_pSysInterface->m_lResolution[1]) * 600.0f;
    return fScreenX >= 730.0f || fScreenX <= 70.0f || fScreenY >= 508.0f || fScreenY <= 88.0f;
}

// The cursor in the map's mouse space: 640 by 480 around the centre, y up (PC
// 0x6677a0: (x / resX - 0.5) * 640 and (y / resY - 0.5) * -480).
static void MapMouseSpace(const float *v2Screen, float *v2Map)
{
    v2Map[0] = (v2Screen[0] / static_cast<float>(g_pSysInterface->m_lResolution[0]) - 0.5f) * 640.0f;
    v2Map[1] = (v2Screen[1] / static_cast<float>(g_pSysInterface->m_lResolution[1]) - 0.5f) * -480.0f;
}

// PC CIngameMap::OnWindowOpen (0x667c60) and UpdateMapPosition (0x664c40)
// centre the pointer: SetMousePos(resX / 2, resY / 2).
static void CentreMapMouse()
{
    MenuMouseWarp(static_cast<float>(g_pSysInterface->m_lResolution[0] / 2),
        static_cast<float>(g_pSysInterface->m_lResolution[1] / 2));
}

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"
// Port copy of CIngameMap::FrameUpdate (src/hitman3/gui/ingamemap.cpp, 0x003a8d18).
void CIngameMap::FrameUpdate()
{
    if (m_ahMenu.Digital()) {
        CloseMapList();
        GetSystem()->PopWindow();
        return;
    }
    if (m_ahMap.Digital()) {
        GetSystem()->PopWindow();
        return;
    }
    // Port: the map registers itself for the menu mouse, which then leaves the
    // cursor free and sends it the mouse buttons (menumousesdl.cpp).
    const bool bMapOpened = !PortMapMouseWindows();
    if (MapMouseWanted()) {
        s_pMapWindows = GetSystem();
        s_lMapFrame = MenuMouseFrameCount();
    }
    const bool bMouse = MapMouseActive();
    if (g_pSysInterface->m_bUseGameController) {
        s_bMapMouseInside = false;
        ShowMouse(false);
        ZGEOM *pCursor1 = ZGEOM::RefToPtr(m_rPanCursor);
        ZGEOM *pCursor2 = ZGEOM::RefToPtr(m_rZoomCursor);
        pCursor1->Hide(true);
        pCursor2->Hide(true);
        if (!m_bShowingLegend) {
            // Port: the stick pans and zooms by this much each frame. The PS2 runs
            // the map at 60 frames a second (SetMaxFrameInterval(1) in
            // OnWindowOpen), so the step is per 1/60 s here: as fast per second as
            // on the PS2 at any frame rate. The PC version made it half as fast
            // (m_fCurrentScale * (1 / 60), PC 0x6677a0).
            // Port (pc_tuning): the PC version's half speed.
            const float fMul = m_fCurrentScale / (Settings().bPcTuning ? 60.0f : 30.0f) * PS2FieldFraction();
            float fYDelta = (m_ahCamUp.Analog() - m_ahCamDown.Analog()) * fMul;
            float fXDelta = (m_ahCamRight.Analog() - m_ahCamLeft.Analog()) * fMul;
            FrameRateTraceMapPan(fXDelta / m_fCurrentScale);
            float fZDelta = (m_ahMoveUp.Analog() - m_ahMoveDown.Analog()) * fMul;
            UpdateMapPosition(m_v2MapPosition[0] + fXDelta, m_v2MapPosition[1] + fYDelta,
                m_fCurrentScale - fZDelta, true);
            m_fScalePul = 0.99999f;
        }
        if (m_ahLegend.Digital()) {
            OnCommand(2);
        } else if (m_ahSelect.Digital() && !m_bCrossHack) {
            if (!m_bMapListOpen) {
                OpenMapList();
                m_bCrossHack = true;
            }
        } else {
            m_bCrossHack = false;
        }
    } else if (bMouse) {
        // Port: the PC version's keyboard and mouse path (PC 0x6677a0), which the
        // PS2 lacks; its click zoom (OnKeyDown, OnKeyUp) is the PS2's own.
        if (bMapOpened)
            CentreMapMouse();
        m_bCrossHack = false;
        V2 v2Screen;
        if (!MenuMousePosition(&v2Screen[0], &v2Screen[1])) {
            v2Screen[0] = static_cast<float>(g_pSysInterface->m_lResolution[0] / 2);
            v2Screen[1] = static_cast<float>(g_pSysInterface->m_lResolution[1] / 2);
        }
        ZGEOM *pPanCursor = ZGEOM::RefToPtr(m_rPanCursor);
        ZGEOM *pZoomCursor = ZGEOM::RefToPtr(m_rZoomCursor);
        // The PC hides the zoom cursor in every frame of this path.
        pZoomCursor->Hide(true);
        // The PC shows its own pointer geom (ZWINDOWS::GetMouseGeom, "Mouse" in
        // the PC scenes, none in the PS2's) over the frame and hides it over the
        // map. The port shows the system cursor instead (menumousesdl.cpp) and
        // leaves the geom hidden, as ZWINDOWS::SetShowMouse keeps it: shown, it
        // would stay where the PS2 code never moves it, in a corner.
        if (m_bLMouseDown) {
            V2 v2Old;
            v2copy(v2Old, m_v2MousePosition);
            // A drag starts once the cursor is a unit away from where the
            // button went down; until it is let go the press is no click.
            if (v2dist(m_v2MouseStartPosition, m_v2MousePosition) > 1.0f) {
                if (!m_bMouseMoving) {
                    ZGEOM::RefToPtr(m_rZoomBox)->Hide(true);
                }
                m_bMouseMoving = true;
                MapMouseSpace(v2Screen, m_v2MousePosition);
                if (PcMouseTrace()) {
                    SDL_Log("pc mouse: map drag %.1f %.1f from %.1f %.1f", m_v2MousePosition[0] - v2Old[0],
                        m_v2MousePosition[1] - v2Old[1], m_v2MapPosition[0], m_v2MapPosition[1]);
                }
                UpdateMapPosition((m_v2MousePosition[0] - v2Old[0]) * m_fCurrentScale * (-1.0f / 420.0f) + m_v2MapPosition[0],
                    (m_v2MousePosition[1] - v2Old[1]) * m_fCurrentScale * (-1.0f / 420.0f) + m_v2MapPosition[1],
                    m_fCurrentScale, true);
            }
        }
        ShowMouse(true);
        if (!m_bShowingLegend && (m_bMouseMoving || !OverMapFrame(v2Screen[0], v2Screen[1], m_bMapListOpen))) {
            // Over the map: the pan cursor follows the mouse in place of the pointer.
            ShowMouse(false);
            pPanCursor->Hide(false);
            MapMouseSpace(v2Screen, m_v2MousePosition);
            V3 vCursor;
            vCursor[0] = m_v2MousePosition[0];
            vCursor[1] = m_v2MousePosition[1];
            vCursor[2] = 0.0f;
            pPanCursor->SetPos(vCursor);
            m_bMouseInside = true;
        } else {
            ShowMouse(true);
            pPanCursor->Hide(true);
            m_bMouseInside = false;
        }
        s_bMapMouseInside = m_bMouseInside;
    } else {
        s_bMapMouseInside = false;
    }
    if (!m_bShowingLegend && !m_bMouseMoving && !m_bMapListOpen && m_iCurrentMapIndexOffset != 0) {
        int32 iCurrentIndex = m_pCurrentMap->iIndex;
        bool bChange = false;
        // Port: the PC binds MapPrev and MapNext to the mouse wheel. A notch
        // counts once even when the map updates twice in a frame of the menu mouse.
        static uint32 s_lWheelFrame;
        int32 lWheel = 0;
        if (bMouse && s_lWheelFrame != MenuMouseFrameCount()) {
            lWheel = MenuMouseWheel();
            if (lWheel)
                s_lWheelFrame = MenuMouseFrameCount();
        }
        if (m_ahPrev.Digital() || lWheel > 0) {
            --iCurrentIndex;
            bChange = true;
        } else if (m_ahNext.Digital() || lWheel < 0) {
            ++iCurrentIndex;
            bChange = true;
        }
        if (bChange) {
            int32 iCommand = (iCurrentIndex + m_iCurrentMapIndexOffset) % m_iCurrentMapIndexOffset;
            m_bCrossHack = false;
            OnCommand(iCommand + 101);
        }
    }
    PositionUpdate();
}

// Port copy of CIngameMap::UpdateMapPosition (src/hitman3/gui/ingamemap.cpp, 0x003aac40).
// Only the map's sounds differ with pc_tuning (docs/guide/enhancements.md#pc-version-tuning).
void CIngameMap::UpdateMapPosition(float fx, float fy, float fScale, bool bResetMouse)
{
    ZCAMERA *pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
    ZCAMERA *pIconCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera));
    ZCAMERA *pRefCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera));
    if (!m_bShowingLegend) {
        if (fx < m_vZoomPanMin[0])
            fx = m_vZoomPanMin[0];
        if (fy < m_vZoomPanMin[2])
            fy = m_vZoomPanMin[2];
        if (fx > m_vZoomPanMax[0])
            fx = m_vZoomPanMax[0];
        if (fy > m_vZoomPanMax[2])
            fy = m_vZoomPanMax[2];
        if (fScale < m_vZoomPanMin[1])
            fScale = m_vZoomPanMin[1];
        if (fScale > m_vZoomPanMax[1])
            fScale = m_vZoomPanMax[1];
    }
    M33 m0 = { 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f };
    V3 p0 = { fx, fScale * 8.0f, fy };
    pCam->SetMat(m0);
    pIconCam->SetMat(m0);
    if (m_rReferenceMap) {
        pRefCam->SetMat(m0);
    }
    g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(false);
    // Port (pc_tuning): the PC version (0x664c40) plays only OSDSND_Map_Zoom, on
    // every call that changes the scale: no pan sound (OSDSND_Inventory_Scroll),
    // no OSDSND_Scroll when panning or zooming stops, and no looped
    // OSDSND_Binocular_ZoomIn/ZoomOut moving sound.
    const bool bPcMapSounds = Settings().bPcTuning;
    if (bPcMapSounds) {
    } else if (m_v2MapPosition[0] != fx || m_v2MapPosition[1] != fy) {
        if (!m_bPan_Pressed) {
            m_bPan_Pressed = true;
            if (!m_bShowingLegend) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Scroll);
                if (!m_sound_Moving && GetHM3GameData()->GetGUI()->IsMapOpen()) {
                    m_sound_Moving = g_pEngineData->SPtrToRef(
                        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Binocular_ZoomIn));
                }
            }
        }
    } else if (m_bPan_Pressed) {
        m_bPan_Pressed = false;
        if (!m_bZoom_Pressed) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        }
    }
    m_v2MapPosition[0] = fx;
    m_v2MapPosition[1] = fy;
    if (fScale != m_fCurrentScale) {
        pCam->GetLocalPoint(p0);
        vsetzero(m_vOldCamPos);
        pCam->GetRootPoint(m_vOldCamPos);
        // Port: with the PC version's mouse (PC 0x664c40) a zoom puts the pointer
        // back in the centre, where the clicked point now is, and the zoom box
        // starts from the pointer instead of the centre and is shown.
        if (MapMouseActive()) {
            if (PcMouseTrace()) {
                SDL_Log("pc mouse: map zoom %.1f to %.1f at %.1f %.1f, cursor %.1f %.1f", m_fCurrentScale, fScale, fx, fy,
                    m_v2MousePosition[0], m_v2MousePosition[1]);
            }
            if (bResetMouse) {
                CentreMapMouse();
            }
            ZGEOM *pZoomBox = ZGEOM::RefToPtr(m_rZoomBox);
            V3 vBox;
            pZoomBox->GetPos(vBox);
            m_vOldZoomBoxPos[0] = m_v2MousePosition[0] + vBox[0];
            m_vOldZoomBoxPos[1] = m_v2MousePosition[1] + vBox[1];
            m_vOldZoomBoxPos[2] = vBox[2];
            pZoomBox->Hide(false);
            pZoomBox->SetPos(m_vOldZoomBoxPos);
        }
        m_fScalePul = 0.0f;
        m_fZoomBoxStartScale = 0.0f;
        m_fZoomBoxEndScale = 5.7599993f;
        if (m_fCurrentScale < fScale) {
            float fPrevStartScale = m_fZoomBoxStartScale;
            m_fZoomBoxStartScale = m_fZoomBoxEndScale;
            m_fZoomBoxEndScale = fPrevStartScale;
        }
        m_fCurrentScale = fScale;
        if (bPcMapSounds) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Map_Zoom);
        } else if (!m_bZoom_Pressed) {
            m_bZoom_Pressed = true;
            if (!m_bShowingLegend) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Map_Zoom);
                if (!m_sound_Moving && GetHM3GameData()->GetGUI()->IsMapOpen()) {
                    m_sound_Moving = g_pEngineData->SPtrToRef(
                        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Binocular_ZoomOut));
                }
            }
        }
    } else {
        pCam->SetPos(p0);
        pIconCam->SetPos(p0);
        if (m_rReferenceMap) {
            pRefCam->SetPos(p0);
        }
        m_fScalePul = 1.0f;
        if (!bPcMapSounds && m_bZoom_Pressed) {
            m_bZoom_Pressed = false;
            if (!m_bPan_Pressed) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
            }
        }
    }
    if (m_sound_Moving && !m_bPan_Pressed && !m_bZoom_Pressed) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_sound_Moving);
        m_sound_Moving = 0;
        if (pSound) {
            pSound->SetFadeOut(0.4f, 0.0f, 0.0f);
        }
    }
    if (g_pGameData->GetSoundDefOSD()) {
        g_pGameData->GetSoundDefOSD()->SetEnsureOneChannel(true);
    }
}

// Mods' icons and labels (obm.map, modluamap.cpp) go after the level's. A label
// at a point rather than an object is drawn there; s_abModTextAtPoint marks
// those draw slots for DrawText.
// As src/hitman3/gui/ingamemap.cpp defines it for UpdateIconPositions.
template <class Value>
inline ZIntHash<Value>::ZIntHash(uint32 lMinSize) : ZHash<int32, Value>(lMinSize)
{
}

typedef ZStackArray<32, SMapText> MapDrawTexts;
typedef ZStackArray<32, ZCHAROBJ *> MapDrawTextObjects;
OBM_PRIVATE_MEMBER(MapDrawTextsTag, CMapIconDraw, MapDrawTexts, m_Texts);
OBM_PRIVATE_MEMBER(MapDrawTextObjectsTag, CMapIconDraw, MapDrawTextObjects, m_TextObjects);
typedef bool MapIsIconVisibleFn(const SIconBase *, SMapGroup *);
OBM_PRIVATE_MEMBER(MapIsIconVisibleTag, CIngameMap, MapIsIconVisibleFn, IsIconVisible);

static bool s_abModTextAtPoint[32];
static REF s_arModTextGeom[32];
static float s_avModTextPoint[32][3];

static void AddModMapEntries(CIngameMap *pMap, CMapIconDraw *pDraw, SMapGroup *pCurrentMap, const SMapText *pStyle,
    ZIntHash<CMapIconDraw::SMatPos> &CachedPositions)
{
    SDL_zeroa(s_abModTextAtPoint);
    const SModMapEntry *pEntries = 0;
    const int32 lCount = PortModMapEntries(&pEntries);
    MapDrawTexts &Texts = pDraw->*OBM_PRIVATE(MapDrawTextsTag);
    const MapDrawTextObjects &TextObjects = pDraw->*OBM_PRIVATE(MapDrawTextObjectsTag);
    for (int32 i = 0; i < lCount && pCurrentMap; i++) {
        const SModMapEntry &Entry = pEntries[i];
        if (Entry.bOverride)
            continue;
        SIconBase Base;
        Base.rGeomObj = Entry.rGeom;
        Base.bVisible = true;
        if (!(pMap->*OBM_PRIVATE(MapIsIconVisibleTag))(&Base, pCurrentMap))
            continue;
        if (!Entry.bLabel) {
            if (pDraw->m_Icons.Count() >= 256)
                continue;
            REF rGeom = Entry.rGeom;
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (IsGeomType<ZItem>(pGeom)) {
                ZGEOM *pOwner = static_cast<ZItem *>(pGeom)->GetItemOwner();
                rGeom = pOwner ? pOwner->GetRef() : rGeom;
            }
            CMapIconDraw::SIconInfo *pInfo = pDraw->AddIcon(Entry.lIcon, rGeom);
            CMapIconDraw::SMatPos *pCached = CachedPositions.Get(rGeom);
            if (pCached) {
                memcpy(&pInfo->m_sLastPos, pCached, sizeof(CMapIconDraw::SMatPos));
            } else {
                ZGEOM::RefToPtr(rGeom)->GetRootTM(pInfo->m_sLastPos.mPos, pInfo->m_sLastPos.vPos);
            }
            continue;
        }
        // The level gives the map a fixed set of text objects; its own texts
        // come first.
        const uint32 lSlot = Texts.Count();
        if (lSlot >= TextObjects.Count() || lSlot >= 32)
            continue;
        SMapText Text;
        Text.rGeomObj = Entry.rGeom;
        Text.bVisible = true;
        SDL_strlcpy(Text.szText, Entry.szText, sizeof(Text.szText));
        Text.iColor = Entry.lColor;
        // The level's text size, without its animation.
        Text.eAnimMode = pStyle ? static_cast<EAnimMode>(pStyle->eAnimMode & (big | small)) : none;
        Text.fSize = pStyle ? pStyle->fSize : 1.0f;
        Text.iAlignment = center;
        Text.bRotate = false;
        pDraw->AddText(&Text);
        s_abModTextAtPoint[lSlot] = Entry.bHasPos;
        s_arModTextGeom[lSlot] = Entry.rGeom;
        SDL_memcpy(s_avModTextPoint[lSlot], Entry.vPos, sizeof(s_avModTextPoint[lSlot]));
    }
}

// Port copy of 0x003ab768: CIngameMap::UpdateIconPositions (736 bytes) (src/hitman3/gui/ingamemap.cpp)
void CIngameMap::UpdateIconPositions(float fScale)
{
    m_pDraw->m_fScale = fScale;
    ZIntHash<CMapIconDraw::SMatPos> CachedPositions(0x100);
    for (uint32 i = 0; i < m_pDraw->m_Icons.Count(); i++) {
        CMapIconDraw::SIconInfo *pInfo = &m_pDraw->m_Icons[i];
        CachedPositions.Put(pInfo->m_rBaseGeom, pInfo->m_sLastPos, true);
    }
    m_pDraw->Clear();
    SMapGroup *pCurrentMap = m_pCurrentMap;
    if (&m_rtIcons) {
        RefRun RRun;
        (&m_rtIcons)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_rtIcons)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtIcons)->RunNxtRefPtr(&RRun)) {
            SIconInstance *pIcon = reinterpret_cast<SIconInstance *>(pRef);
            if (IsIconVisible(pIcon, pCurrentMap)) {
                REF rGeom = pIcon->rGeomObj;
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom && IsGeomType<ZItem>(pGeom)) {
                    REF rOwner = static_cast<ZItem *>(pGeom)->GetItemOwner()->GetRef();
                    rGeom = rOwner ? rOwner : rGeom;
                }
                CMapIconDraw::SIconInfo *pInfo = m_pDraw->AddIcon(PortModMapIcon(pIcon->rGeomObj, pIcon->iIconIndex), rGeom);
                CMapIconDraw::SMatPos *pCached = CachedPositions.Get(rGeom);
                if (pCached) {
                    memcpy(&pInfo->m_sLastPos, pCached, sizeof(CMapIconDraw::SMatPos));
                } else {
                    ZGEOM::RefToPtr(rGeom)->GetRootTM(pInfo->m_sLastPos.mPos, pInfo->m_sLastPos.vPos);
                }
            }
        }
    }
    const SMapText *pStyle = 0;
    if (&m_rtTexts) {
        RefRun RRun;
        (&m_rtTexts)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_rtTexts)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtTexts)->RunNxtRefPtr(&RRun)) {
            if (!pStyle) {
                pStyle = reinterpret_cast<SMapText *>(pRef);
            }
            if (IsIconVisible(reinterpret_cast<SIconBase *>(pRef), pCurrentMap)) {
                m_pDraw->AddText(reinterpret_cast<SMapText *>(pRef));
            }
        }
    }
    AddModMapEntries(this, m_pDraw, pCurrentMap, pStyle, CachedPositions);
}

// Port copy of 0x003a76b8: CMapIconDraw::DrawText (624 bytes) (src/hitman3/gui/ingamemap.cpp)
void CMapIconDraw::DrawText(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace)
{
    V3 c0;
    M33 m1;
    V3 p1;
    vreset(c0);
    for (uint32 i = 0; i < m_Texts.Count(); i++) {
        ZCHAROBJ *pCharObj = m_TextObjects[i];
        SMapText *pText = &m_Texts[i];
        ZGEOM *pGeom = ZGEOM::RefToPtr(pText->rGeomObj);
        const float *vTextSize = pCharObj->m_pBaseGeom->m_vSize;
        if (i < 32 && s_abModTextAtPoint[i] && s_arModTextGeom[i] == pText->rGeomObj) {
            v3copy(p1, s_avModTextPoint[i]);
            mreset(m1);
        } else if (pText->bRotate) {
            pGeom->GetRootTM(m1, p1);
        } else {
            vreset(p1);
            pGeom->GetRootPoint(p1);
            mreset(m1);
        }
        float fScale = m_fScale * pText->fSize;
        float fOffset = 0.0f;
        uint32 iColor = pText->iColor | 0xff000000;
        switch (pText->iAlignment) {
        case center:
            p1[0] -= vTextSize[0] * fScale;
            break;
        case left:
            break;
        case right:
            p1[0] -= 2.0f * vTextSize[0] * fScale;
            break;
        case top:
            p1[1] += vTextSize[1] * fScale;
            break;
        case bottom:
            p1[1] -= vTextSize[1] * fScale;
            break;
        case left_legend:
            p1[0] += 32.0f;
            break;
        }
        CalcAnimValues(pText->eAnimMode, &fScale, &fOffset, &iColor);
        p1[2] += fOffset;
        pCameraSpace->TransformInversMatPos(m1, p1);
        mreset(m1);
        static_cast<ZWINOBJ *>(pCharObj)->SetColor(iColor, true);
        vscalar(m1 + 6, fScale);
        vscalar(m1 + 3, fScale);
        vscalar(m1, fScale);
        pCharObj->DrawRaw(pDrawBuffer, m1, p1, c0, 10000.0f);
    }
}

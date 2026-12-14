// The HUD overlay's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the launcher's widescreen HUD
// anchoring moves the corner elements out to the wider picture's edges, the Lua
// mods may hide vanilla elements (obm.hud.set_vanilla_visible), and the port's
// and the mods' HUD additions learn that the game drew its HUD.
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
#include "engine/mods/_sdl/modhooks.h"
#include "hitman3/gui/_sdl/hudanchorsdl.h"
#include "hitman3/gui/_sdl/osdportsdl.h"
#include "hitman3/gui/_sdl/pclayoutsdl.h"
#include "hitman3/gui/_sdl/pchudsdl.h"
#include "engine/system/_sdl/portoverride.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// Port: with the launcher's widescreen HUD anchoring, the elements in the
// left and right corners of the 4:3 picture move out to the wider picture's
// edges; subtitles, the crosshair and the security overlay stay centred.
// ZDrawBuffer::DrawSpriteArray applies the shift; this sets which way. With the
// PC's HUD size the HUD area already reaches the edges (pchudsdl.h), so nothing
// shifts.
class ZPortHudSide {
public:
    explicit ZPortHudSide(float fPixelSizeAtTen) : m_fShift(PortPcHudSize() ? 0.0f : PortHudEdgeShift() * fPixelSizeAtTen / 10.0f) { g_fPortSpriteShiftX = 0.0f; }
    ~ZPortHudSide() { g_fPortSpriteShiftX = 0.0f; }
    void Left() const { g_fPortSpriteShiftX = -m_fShift; }
    void Right() const { g_fPortSpriteShiftX = m_fShift; }
    void Centre() const { g_fPortSpriteShiftX = 0.0f; }

private:
    float m_fShift;
};

// The PC's HUD size (pchudsdl.h): the elements are placed again when the HUD
// area's size in window pixels changes (a resized window, the setting changed),
// as the PC places them for its screen size. The weapon symbol keeps its offset
// from the display (ActionGetItem), and the compass letters, which
// InitElementPositions swaps, are swapped back.
static void PortOsdPlaceAgain(float *pfWeaponSymbolY, float fOldResY, float fNewResY)
{
    *pfWeaponSymbolY += fNewResY - fOldResY;
}

// The crosshair's place (ZOSD::UpdateCrosshair, 0x003a3cec, from the main camera's
// viewport in the game's 512 x 448), in the HUD's units with the PC's HUD size.
static void PortCrosshairPos(const float *pPos, float *pOut)
{
    zmath::vset(pOut, pPos[0], pPos[1], pPos[2]);
    if (!PortPcHudSize())
        return;
    ZHM3CameraClass *pCamera = GetHM3GameData()->GetMainCamera();
    if (!pCamera)
        return;
    const uint32 *pViewPort = pCamera->GetViewPort();
    float fX0 = static_cast<float>(pViewPort[0]);
    float fY0 = static_cast<float>(pViewPort[1]);
    float fX1 = static_cast<float>(pViewPort[2]);
    float fY1 = static_cast<float>(pViewPort[3]);
    PortPcHudFromLogical(&fX0, &fY0);
    PortPcHudFromLogical(&fX1, &fY1);
    pOut[0] = fX0 + (fX1 - fX0) * 0.5f - 16.0f;
    pOut[1] = fY0 + (fY1 - fY0) * 0.5f + 16.0f;
}

// Port copy of ZOSD::DrawBufferViewUpdate (src/hitman3/gui/osd.cpp, 0x003a43c4).
bool ZOSD::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace)
{
    M33 mReset;
    mreset(mReset);
    // Port: the PC's HUD size.
    PortPcHudSetCamera(m_pCamera);
    {
        float fResX, fResY, fOldResX, fOldResY;
        PortPcHudResolution(&fResX, &fResY);
        if (PortPcHudPlacedFor(fResX, fResY, &fOldResX, &fOldResY)) {
            const float fWeaponSymbolY = m_pWeaponSymbolPos[1];
            InitElementPositions();
            CompassInvertHack();
            m_pWeaponSymbolPos[1] = fWeaponSymbolY;
            PortOsdPlaceAgain(&m_pWeaponSymbolPos[1], fOldResY, fResY);
        }
    }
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
        m_SpriteElementHealth.fScale[0] = m_OSDViewData.m_fPixelSizeX * PortOsdBarWidth(); // Port: 8 with the PC layout (PC 0x661c88)
        m_SpriteElementHealth.fScale[1] = m_fCurrentHitpointsFactor * m_OSDViewData.m_fPixelSizeY * 38.0f;
        float fFactor;
        if (m_fCurrentDisguiseValue <= 100.0f) {
            fFactor = m_fCurrentDisguiseValue / 100.0f * 0.9f;
        } else {
            fFactor = 0.9f;
        }
        m_SpriteElementDisguise.fScale[0] = m_OSDViewData.m_fPixelSizeX * PortOsdBarWidth(); // Port: 8 with the PC layout (PC 0x661d5b)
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
    ZPortHudSide HudSide(m_OSDViewData.m_fPixelSizeX);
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
        HudSide.Left();
        if (m_bDrawBottomOSD) {
            if (!PortModHudElementHidden(MOD_HUD_HEALTH))
                m_pHealthFrame->Draw(pDrawBuffer, pCameraSpace, mReset, m_pHealthTenseBGPos);
            if (m_bDrawWeaponDisplay && !PortModHudElementHidden(MOD_HUD_WEAPON)) {
                // The weapon display sits in the right corner.
                HudSide.Right();
                m_pWeaponDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pWeaponPos);
                HudSide.Left();
            }
        }
        if (!bIsInCutsequence) {
            PortGameHudDrawn();
            if (!PortModHudElementHidden(MOD_HUD_ACTIONS)) {
                m_pPickupMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pPickupMenuPos);
                m_pActionMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pActionMenuPos);
                m_pDropDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pDropDisplayPos);
            }
            if (!PortModHudElementHidden(MOD_HUD_INFO)) {
                m_pInfoDisplay->Draw(pDrawBuffer, pCameraSpace, mReset, m_pInfoPos, 0);
            }
            if (m_bDrawBottomOSD && !PortModHudElementHidden(MOD_HUD_HEALTH)) {
                zmath::vset(v3ScreenPos, m_pHealthBarPos[0] + 0.5f, m_pHealthBarPos[1] + 0.5f);
                m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_HEALTH_BAR].lObj, &m_SpriteArrayHealth, mReset,
                    v3SpritePos, 11, true, 0);
                if (m_fCurrentDisguiseValue > 0.0f) {
                    DrawDisguiseBar(pDrawBuffer);
                }
            }
            if (m_bDrawBottomOSD && !PortModHudElementHidden(MOD_HUD_WEAPON)) {
                if (m_bDrawWeaponDisplay && m_currentWeaponSID != SI_NOSPRITE) {
                    zmath::vset(v3ScreenPos, m_pWeaponSymbolPos[0], m_pWeaponSymbolPos[1]);
                    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                    m_SpriteElementUVWeapons.fScale[0] =
                        static_cast<float>(m_paSpriteInfo[m_currentWeaponSID].lWidth) * m_OSDViewData.m_fPixelSizeX;
                    m_SpriteElementUVWeapons.fScale[1] =
                        static_cast<float>(m_paSpriteInfo[m_currentWeaponSID].lHeight) * m_OSDViewData.m_fPixelSizeY;
                    HudSide.Right();
                    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[m_currentWeaponSID].lObj, &m_SpriteArrayWeapons, mReset,
                        v3SpritePos, 13, true, 0);
                    HudSide.Left();
                }
            }
            if (!m_bIsM00AndConsole && !PortModHudElementHidden(MOD_HUD_COMPASS)) {
                HudSide.Right();
                DrawCompass(pDrawBuffer, pCameraSpace);
                HudSide.Left();
            }
            // Port: a HUD mod that hides the action prompts draws this list too.
            if (m_bDrawContainerMenu && !PortModHudElementHidden(MOD_HUD_ACTIONS)) {
                m_pContainerMenu->Draw(pDrawBuffer, pCameraSpace, mReset, m_pContainerMenuPos);
            }
            HudSide.Centre();
            {
                // Port: with the PC's HUD size, the security camera's picture
                // (SetSecOverlay, in the game's 512 x 448) in the HUD's units.
                // The HUD camera adds half a HUD unit (zoldviewsdl.cpp's
                // PortPcHudCameraScale path) to undo the half unit the game
                // takes off its own HUD sprites; this picture comes from the
                // inset's place without that offset, so it moved down and
                // right by half a unit: a whole window pixel where the display
                // scale makes a unit two (the Retroid Pocket), which left the
                // inset's top row and left column unshaded. It is placed half
                // a unit up and left here, as UpdateSecOverlay (0x003a4f30)
                // places it otherwise.
                if (m_SecOverlayPos[0] != -1.0f && PortPcHudSize()) {
                    float fX0 = m_SecOverlayPos[0], fY0 = m_SecOverlayPos[1];
                    float fX1 = m_SecOverlayPos[2], fY1 = m_SecOverlayPos[3];
                    PortPcHudFromLogical(&fX0, &fY0);
                    PortPcHudFromLogical(&fX1, &fY1);
                    const float fWidth = fX1 - fX0;
                    const float fHeight = fY1 - fY0;
                    m_SpriteElementSecOverlay1.fScale[0] = fWidth * m_OSDViewData.m_fPixelSizeX;
                    m_SpriteElementSecOverlay1.fScale[1] = fHeight * m_OSDViewData.m_fPixelSizeY;
                    for (uint32 i = 0; i != 4; i++)
                        m_SpriteElementSecOverlay1.lColor[i] = 0xff808080;
                    const float u = g_pSysInterface->FRand(0, 0);
                    const float v = g_pSysInterface->FRand(0, 0);
                    const float u1 = u + fWidth / static_cast<float>(m_paSpriteInfo[SI_SECOVERLAY1].lWidth);
                    const float v1 = v + fHeight / static_cast<float>(m_paSpriteInfo[SI_SECOVERLAY1].lHeight);
                    const float aUV[8] = { u, v1, u1, v1, u1, v, u, v };
                    memcpy(m_SpriteElementSecOverlay1.uv, aUV, sizeof(aUV));
                    zmath::vset(v3ScreenPos, fX0 - 0.5f, fHeight - 0.5f);
                    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
                    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_SECOVERLAY1].lObj, &m_SpriteArraySecOverlay1, mReset, v3SpritePos, 7,
                        true, 0xff00ff00);
                } else {
                    UpdateSecOverlay(pDrawBuffer);
                }
            }
            if (m_bDrawCrosshairs && g_lCrossHairs && !m_bForceHideCrosshair && !PortModHudElementHidden(MOD_HUD_CROSSHAIR)) {
                // Port: with the PC's HUD size, the main camera's viewport
                // (UpdateCrosshair) in the HUD's units.
                V3 v3CrosshairPos;
                PortCrosshairPos(m_pCrosshairPos, v3CrosshairPos);
                zmath::vset(v3ScreenPos, v3CrosshairPos[0] + 0.5f, v3CrosshairPos[1] + 0.5f);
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
            if (m_eActiveOSDElement == OSDELEM_COMPASS || m_eActiveOSDElement == OSDELEM_WEAPONDISPLAY)
                HudSide.Right();
            else
                HudSide.Left();
            switch (m_eActiveOSDElement) {
            case OSDELEM_ACTIONDISPLAY:
                // Port: not when a HUD mod draws the prompts itself.
                if (PortModHudElementHidden(MOD_HUD_ACTIONS))
                    break;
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
        HudSide.Left();
        if (m_bM13OnlyHealth) {
            zmath::vset(v3ScreenPos, m_pHealthBarPos[0] + 0.5f, m_pHealthBarPos[1] + 0.5f);
            m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
            pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[SI_HEALTH_BAR].lObj, &m_SpriteArrayHealth, mReset,
                v3SpritePos, 11, true, 0);
        }
    }
    return true;
}

// --- The overlay's state, for the port's HUD features and Lua (osdportsdl.h) ---

OBM_PRIVATE_MEMBER(OsdDrawCrosshairs, ZOSD, bool, m_bDrawCrosshairs);
OBM_PRIVATE_MEMBER(OsdForceHideCrosshair, ZOSD, bool, m_bForceHideCrosshair);
OBM_PRIVATE_MEMBER(OsdHitpointsFactor, ZOSD, float, m_fCurrentHitpointsFactor);
OBM_PRIVATE_MEMBER(OsdTense, ZOSD, float, m_fCurrentTense);
typedef int OsdTensionLevels[6];
OBM_PRIVATE_MEMBER(OsdActorTensionLevels, ZOSD, OsdTensionLevels, m_aActorTensionLevels);

bool PortOsdCrosshairShown(ZOSD *pOsd)
{
    return pOsd->*OBM_PRIVATE(OsdDrawCrosshairs) && !(pOsd->*OBM_PRIVATE(OsdForceHideCrosshair));
}

float PortOsdHealth(ZOSD *pOsd)
{
    return pOsd->*OBM_PRIVATE(OsdHitpointsFactor);
}

float PortOsdTension(ZOSD *pOsd)
{
    return pOsd->*OBM_PRIVATE(OsdTense);
}

int PortOsdTensionLevel(ZOSD *pOsd)
{
    const int *pLevels = pOsd->*OBM_PRIVATE(OsdActorTensionLevels);
    for (int level = eInterestlevel_Dangerous; level >= eInterestlevel_Strange; level--) {
        if (pLevels[level] > 0)
            return level;
    }
    return eInterestlevel_Neutral;
}

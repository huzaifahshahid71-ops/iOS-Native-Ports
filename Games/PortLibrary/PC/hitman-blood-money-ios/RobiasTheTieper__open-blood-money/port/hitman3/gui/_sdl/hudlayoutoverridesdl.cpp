// The HUD's PC layout (pc_layout; pclayoutsdl.h), kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md). Each function is a copy
// of the game's text; the PC version's numbers (PC addresses in the comments) apply
// only while PortPcLayout() is true, so with the setting off it is the PS2 code.
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/characters/hm3items.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"
#include "hitman3/gui/_sdl/pclayoutsdl.h"
#include "hitman3/gui/_sdl/pchudsdl.h"

// The disguise and health bars are 8 pixels wide on the PC (PC 0x766208, read by
// ZOSD::DrawDisguiseBar 0x661070, SetHitpoints 0x661860, InitElementPositions
// 0x660c00 and the first DrawBufferViewUpdate 0x661bb0), 6 on the PS2.
float PortOsdBarWidth()
{
    return PortPcLayout() ? 8.0f : 6.0f;
}

// Port copy of 0x003a3188: ZOSD::InitElementPositions (1160 bytes) (src/hitman3/gui/osd.cpp)
//
// PC 0x00660c00 (inlined into ZOSD::LoadInit2, 0x661a00). The PC moves the health
// bar to x 61 and the disguise bar to x 86 (PS2 51 and 75), makes both 8 wide,
// and moves the weapon display 40 to the left (W - 48 - 164, PS2 W - 48 - 124);
// the weapon symbol keeps its place (W - 48 - 164 + 104). It never sets
// m_bIsM00AndConsole (PC +0x35, cleared by the constructor 0x65f6c0 and set by
// nothing), so the compass shows in M00 and the objective text has its usual
// place there, and its console border (m_fConsoleBorderSafe, PC +0x24) is 0, so
// the objective and the compass are 15 higher. Its subtitles sit at H - 100 and
// are W - 144 wide (PS2 H - 15 - 76 and W - 48); the port takes them only with
// the PC's HUD size, as the PC chose that width for screens 800 pixels and wider
// (docs/development/pc-differences/gui-and-input.md).
//
// With the PC's HUD size W and H are the HUD area in window pixels, as on the PC
// (DAT_0081f820 +0x84 and +0x88 there), instead of the game's 512 x 448
// (pchudsdl.h).
void ZOSD::InitElementPositions()
{
    const bool bPcLayout = PortPcLayout();
    float fResX, fResY;
    PortPcHudResolution(&fResX, &fResY);
    const float fBorder = bPcLayout ? 0.0f : m_fConsoleBorderSafe;
    float fYWideScreenExtra = 0.0f;
    int32 fLineSpace = -5;
    m_bIsM00AndConsole = !bPcLayout && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M00;
    m_pSubtitles->SetAlignment(ALIGNFLAG_TOP | ALIGNFLAG_LEFT);
    m_pSubtitlesOutline->SetAlignment(ALIGNFLAG_TOP | ALIGNFLAG_LEFT);
    // Port: the PC's subtitles with its HUD size.
    const bool bPcSubtitles = bPcLayout && PortPcHudSize();
    float fWidth = fResX - (bPcSubtitles ? 144.0f : 48.0f);
    zmath::vset(m_pSubtitlesPos, 48.0f, bPcSubtitles ? fResY - 100.0f : fResY - m_fConsoleBorderSafe - 76.0f, fYWideScreenExtra);
    m_pSubtitles->SetWidth(static_cast<int32>(fWidth));
    m_pSubtitlesOutline->SetWidth(static_cast<int32>(fWidth));
    m_pSubtitles->SetLineSpacing(fLineSpace);
    m_pSubtitlesOutline->SetLineSpacing(fLineSpace);
    zmath::vset(m_pCrosshairPos, fResX * 0.5f - 16.0f, fResY * 0.5f - 16.0f, fYWideScreenExtra);
    zmath::vset(m_pHealthTenseBGPos, 48.0f, fResY - 101.0f, fYWideScreenExtra);
    // Port: the PC's bar positions (61 and 86).
    zmath::vset(m_pHealthBarPos, bPcLayout ? 61.0f : 51.0f, fResY - 101.0f + 42.0f, fYWideScreenExtra);
    zmath::vset(m_pTenseBarPos, bPcLayout ? 86.0f : 75.0f, fResY - 101.0f + 42.0f, fYWideScreenExtra);
    m_SpriteElementHealth.fScale[0] = m_OSDViewData.m_fPixelSizeX * PortOsdBarWidth();
    m_SpriteElementHealth.fScale[1] = m_OSDViewData.m_fPixelSizeY * 38.0f;
    m_SpriteElementDisguise.fScale[0] = m_OSDViewData.m_fPixelSizeX * PortOsdBarWidth();
    m_SpriteElementDisguise.fScale[1] = m_OSDViewData.m_fPixelSizeY * 38.0f;
    if (m_bIsM00AndConsole) {
        zmath::vset(m_pInfoPos, fResX * 0.5f - 17.0f + 38.0f, fBorder + 9.0f, fYWideScreenExtra);
    } else {
        zmath::vset(m_pInfoPos, fResX * 0.5f - 17.0f, fBorder + 25.0f, fYWideScreenExtra);
    }
    // Port: the PC's weapon display is 164 from the right margin instead of 124,
    // and its symbol 104 into it instead of 64.
    const float fWeaponX = bPcLayout ? 164.0f : 124.0f;
    const float fWeaponSymbolX = bPcLayout ? 104.0f : 64.0f;
    zmath::vset(m_pWeaponPos, fResX - 48.0f - fWeaponX, fResY - 38.0f - 61.0f, 0.0f);
    zmath::vset(m_pWeaponSymbolPos, fResX - 48.0f - fWeaponX + fWeaponSymbolX, fResY - 38.0f - 61.0f, 0.0f);
    zmath::vset(m_pCompassPos1, fResX - 128.0f - 2.0f + 0.5f, fBorder + 35.5f, 0.0f);
    zmath::vset(m_pCompassMarkerPos, fResX - 96.0f - 4.0f, fBorder + 35.0f, 0.0f);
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
    PortPcHudPlaced(fResX, fResY);
}

// The weapon symbol's height under the display (ZOSD::ActionGetItem and
// EnableOSDElement): 30 below its top for a large symbol, 32 for a small one.
static float WeaponSymbolY(bool bLarge)
{
    float fResX, fResY;
    PortPcHudResolution(&fResX, &fResY);
    return fResY - 38.0f - 61.0f + (bLarge ? 30.0f : 32.0f);
}

// Port copy of 0x003a59d8: ZOSD::ActionGetItem (212 bytes) (src/hitman3/gui/osd.cpp)
//
// PC 0x00660470: the same, from the PC's screen height; the port takes the HUD's
// (pchudsdl.h).
void ZOSD::ActionGetItem(EHM3ItemType itemType)
{
    m_currentWeaponSID = ZHM3ItemTool::GetHM3OSDSpriteID(itemType);
    bool bLarge = ZHM3ItemTool::SpriteSizeLarge(itemType);
    m_pWeaponSymbolPos[1] = WeaponSymbolY(bLarge);
    m_pWeaponDisplay->SetCurrentItem(itemType, bLarge);
    m_pPickupMenu->ClearLastRetrieved();
}

// Port copy of 0x003a5d60: ZOSD::EnableOSDElement (412 bytes) (src/hitman3/gui/osd.cpp)
//
// The weapon symbol's height from the HUD's height (pchudsdl.h).
void ZOSD::EnableOSDElement(OSD_ELEMENT eOsdElement)
{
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
            m_pWeaponSymbolPos[1] = WeaponSymbolY(bLarge);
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

// Port copy of 0x003a3904: ZOSD::DrawDisguiseBar (244 bytes) (src/hitman3/gui/osd.cpp)
//
// PC 0x00661070: the bar is 8 wide.
void ZOSD::DrawDisguiseBar(ZDrawBuffer *pDrawBuffer)
{
    // Port: 8 wide with the PC layout.
    RecalcSprite(m_SpriteElementDisguise, PortOsdBarWidth(), m_fCurrentDisguiseValue * 0.01f, 38.0f);
    M33 mReset;
    mreset(mReset);
    V3 v3SpritePos;
    V3 v3ScreenPos;
    zmath::vset(v3ScreenPos, m_pTenseBarPos[0] + 0.5f, m_pTenseBarPos[1] + 0.5f);
    m_OSDViewData.CalcPos(v3SpritePos, v3ScreenPos);
    pDrawBuffer->DrawSpriteArray(m_paSpriteInfo[6].lObj, &m_SpriteArrayDisguise, mReset, v3SpritePos, 14, true, 0);
}

// Port copy of 0x003a549c: ZOSD::SetHitpoints (124 bytes) (src/hitman3/gui/osd.cpp)
//
// PC 0x00661860: the bar is 8 wide.
void ZOSD::SetHitpoints(int32 lPercent)
{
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
    // Port: 8 wide with the PC layout.
    RecalcSprite(m_SpriteElementHealth, PortOsdBarWidth(), m_fCurrentHitpointsFactor, 38.0f);
}

// Port copy of 0x003b325c: ZWeaponDisplay::Draw (676 bytes) (src/hitman3/gui/infodisplay.cpp)
//
// PC 0x0066deb0: the item frame is at x - 26 + 10 (PS2 x - 26 - 10), the ammo
// count at x + 98 + 10 less the belt feed (PS2 x + 85 - 10), and the bullet
// text, or the single text, at x + 162 (PS2 x + 122). With the display 40 further
// left (InitElementPositions), the frame moves 20 left on the screen, the count
// 7 left, and the bullet text stays where it was.
void ZWeaponDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0)
{
    if (!m_bShowWeapon) {
        return;
    }
    // Port: the PC's offsets.
    const bool bPcLayout = PortPcLayout();
    const float fFrameX = bPcLayout ? -26.0f + 10.0f : -26.0f - 10.0f;
    const float fCountX = bPcLayout ? 98.0f + 10.0f : 85.0f - 10.0f;
    const float fBulletX = bPcLayout ? 162.0f : 122.0f;
    float m[12];
    mreset(m);
    V3 p1;
    p1[0] = p0[0] + fFrameX;
    p1[1] = p0[1] - 2.0f;
    p1[2] = p0[2];
    m_pItemFrameLarge->Draw(pDrawBuffer, pCameraSpace, m, p1);
    if (m_bShowBulletInfo) {
        V3 p2;
        p1[0] = p0[0] + fCountX - m_fBeltFeedAdd;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pCurrentTextFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pCurrentTextOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
        p1[0] = p0[0] + fBulletX;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pBulletInfoFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pBulletInfoOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
    } else {
        V3 p2;
        p1[0] = p0[0] + fBulletX;
        p1[1] = p0[1] + 57.0f;
        p1[2] = p0[2];
        p2[0] = p1[0] + 1.0f;
        p2[1] = p1[1] + 1.0f;
        p2[2] = p1[2];
        m_pCurrentTextFront->Draw(pDrawBuffer, pCameraSpace, m, p1);
        m_pCurrentTextOutline->Draw(pDrawBuffer, pCameraSpace, m, p2);
    }
}

// The container menu's entries and focus bar are 20 to the right on the PC
// (PC 0x66af60, 0x66b0a0: `fadd [0x755704]`, 20.0), and the focus bar sits at
// y - 1 instead of y - 2.
static float PortContainerMenuIndent()
{
    return PortPcLayout() ? 20.0f : 0.0f;
}

// Port copy of 0x003b1404: ZContainerMenu::Draw (540 bytes) (src/hitman3/gui/ingamemenus.cpp)
void ZContainerMenu::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0)
{
    if (!m_bMenuOpen)
        return;
    M33 m1;
    V3 p1;
    mreset(m1);
    ZStackArrayInsert<42, sContainerEntry, float>::iterator it = m_ContainerEntrys.begin();
    if (it) {
        sContainerEntry Entry = *it;
        for (; it != m_ContainerEntrys.end(); it++) {
            Entry = *it;
            Entry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, Entry.m_v3Position);
            zmath::vset(p1, Entry.m_v3Position[0] + 1.0f, Entry.m_v3Position[1] + 1.0f, 0.0f);
            Entry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    if (m_ContainerEntrys.Count()) {
        // Port: the PC's focus bar is at (x + 20, y - 1 + 16 * i).
        const float fBarY = PortPcLayout() ? -1.0f : -2.0f;
        zmath::vset(p1, m_fXPos + PortContainerMenuIndent(), m_fYPos + fBarY + m_lCurrentFocused * 16.0f, 0.0f);
        m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    }
}

// Port copy of 0x003b1f28: ZContainerMenu::UpdateAllEntryPos (156 bytes) (src/hitman3/gui/ingamemenus.cpp)
void ZContainerMenu::UpdateAllEntryPos()
{
    int32 i = 0;
    for (ZStackArrayInsert<42, sContainerEntry, float>::iterator it = m_ContainerEntrys.begin(); it != m_ContainerEntrys.end(); it++, i++) {
        // Port: the PC's entries are at x + 20.
        zmath::vset((*it).m_v3Position, m_fXPos + PortContainerMenuIndent(), m_fYPos + 12.0f + i * 16.0f, 0.0f);
    }
}

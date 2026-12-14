// The HUD meters' port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): the suspicion, disguise and visibility
// meters rise and fall as fast per second at any frame rate (docs/guide/frame-rate.md).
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
#include "engine/system/_sdl/frameratesdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"
// Port copy of ZOSD::UpdateDisguiseBar (src/hitman3/gui/osd.cpp, 0x003a364c).
void ZOSD::UpdateDisguiseBar()
{
    float tension = m_fCurrentTense;
    if (m_bClampTension) {
        tension = ZMIN(tension, 60.0f);
    }
    m_fCurrentDisguiseValue = ZMAX(m_fCurrentDisguiseValue, tension);
    if (m_fDisguiseValueGoal > 1.0f) {
        // Port: the goal decays by 0.998 and the bar moves 0.5 towards it every
        // 1/30 s; the PS2 does both once a frame.
        m_fDisguiseValueGoal *= PS2FrameDecay(0.998f);
    } else {
        m_fDisguiseValueGoal = 0.0f;
    }
    float fCurrent = m_fCurrentDisguiseValue;
    float fGoal = m_fDisguiseValueGoal;
    if (ZAbs(fCurrent - fGoal) < 0.5f) {
        return;
    }
    const float fStep = 0.5f * PS2FrameFraction();
    if (fCurrent <= fGoal) {
        float fValue = ZMIN(fCurrent + fStep, 100.0f);
        m_fCurrentDisguiseValue = fValue;
        if (fGoal < fValue) {
            m_fCurrentDisguiseValue = fGoal;
        }
    } else if (fGoal < fCurrent) {
        m_fCurrentDisguiseValue = ZMAX(fGoal, ZMAX(fCurrent - fStep, 0.0f));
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

// Port copy of ZOSD::UpdateVisibilityBar (src/hitman3/gui/osd.cpp, 0x003a3788).
void ZOSD::UpdateVisibilityBar()
{
    if (m_fVisibilityValueGoal > 1.0f) {
        // Port: the goal decays by 0.99 and the bar moves 2 towards it every
        // 1/30 s; the PS2 does both once a frame.
        m_fVisibilityValueGoal *= PS2FrameDecay(0.99f);
    } else {
        m_fVisibilityValueGoal = 0.0f;
    }
    float fCurrent = m_fCurrentVisibilityValue;
    float fGoal = m_fVisibilityValueGoal;
    if (ZAbs(fCurrent - fGoal) < 2.0f) {
        return;
    }
    const float fStep = 2.0f * PS2FrameFraction();
    if (fCurrent < fGoal) {
        m_fCurrentVisibilityValue = ZMIN(fCurrent + fStep, 100.0f);
    } else if (fGoal < fCurrent) {
        m_fCurrentVisibilityValue = ZMAX(fCurrent - fStep, 0.0f);
    }
}

// Port copy of ZOSD::UpdateTension (src/hitman3/gui/osd.cpp, 0x003a382c).
void ZOSD::UpdateTension()
{
    if (m_fTenseGoal > 1.0f) {
        if (m_bDecayTension) {
            // Port: the suspicion goal decays by 0.998 and the meter moves 2
            // towards it every 1/30 s; the PS2 does both once a frame.
            m_fTenseGoal *= PS2FrameDecay(0.998f);
        }
    } else {
        m_fTenseGoal = 0.0f;
    }
    float fGoal = m_fTenseGoal;
    float fCurrent = m_fCurrentTense;
    const float fStep = 2.0f * PS2FrameFraction();
    if (fCurrent < fGoal) {
        m_fCurrentTense = ZMIN(fCurrent + fStep, 100.0f);
    } else if (fGoal < fCurrent) {
        m_fCurrentTense = ZMAX(fCurrent - fStep, 0.0f);
        m_fLastTenseDecreaseTime = g_pSysInterface->m_fActualTime;
    }
    GetHM3GameData()->SetTension(fGoal, m_fCurrentTense);
}

// The action, pickup and drop menus' port behaviour: the key of the menu's action shows
// in place of the PS2 button picture while the keyboard and mouse are in use, as the PC
// version's ButtonSymbolChar did, and the button of a non-PlayStation pad. On PC data,
// whose button picture is a blank key cap, a PlayStation pad's button glyph replaces it.
// With the PC layout and the keyboard, the key's name goes on that cap (or the scene's
// wide cap) as on the PC (PortDrawPcKeyCap).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/ingamemenus.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zactor.h"
#include "openblood/crt.h"
#include "engine/system/sysinput.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "hitman3/gui/_sdl/pclayoutsdl.h"

#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The key label of an action menu: two line objects (text and its shadow, as the
// menu entries draw them) taken from the GUI's pool and kept in the group that holds
// the button picture. ActiveLineObjectsGroup would not do: PostInit hands that
// group's objects back to the pool.
struct SPortKeyLabel {
    const ZActionMenuFade *pMenu;
    const char *pszKeyAction;
    ZLINEOBJ *pKeyText;
    ZLINEOBJ *pKeyTextOutline;
    char szKeyText[32];
    // The PC version's key cap (pc_layout): the wide cap for a key name of two
    // or more letters, and the key's name and its shadow written on the cap
    // (BigButtonSymbol, ButtonSymbolChar and its outline; null where the
    // scene has none).
    ZWINPIC *pBigCap;
    ZCHAROBJ *pCapText;
    ZCHAROBJ *pCapTextOutline;
    char szCapText[8];
    bool bWideCap;
    uint32 lLastUse;
};

static SPortKeyLabel s_aKeyLabels[8];
static uint32 s_lKeyLabelUses;

typedef const char *PortGetIconFn(const char *pszIcon, bool bUpperCase);
OBM_PRIVATE_MEMBER(GameDataGetIcon, ZGameData, PortGetIconFn, GetIcon);

// Each scene has its own three menus (action, pickup, drop) and nothing tells the
// table when a scene's menus go, so a new menu takes the entry used longest ago:
// the menus on screen look theirs up every frame and keep them. (The table used to
// hand out free entries only, and the menus of a fourth scene at new addresses got
// no key labels.)
static SPortKeyLabel *KeyLabel(const ZActionMenuFade *pMenu)
{
    SPortKeyLabel *pOldest = &s_aKeyLabels[0];
    s_lKeyLabelUses++;
    for (int32 i = 0; i != 8; i++) {
        if (s_aKeyLabels[i].pMenu == pMenu) {
            s_aKeyLabels[i].lLastUse = s_lKeyLabelUses;
            return &s_aKeyLabels[i];
        }
        if (s_aKeyLabels[i].lLastUse < pOldest->lLastUse)
            pOldest = &s_aKeyLabels[i];
    }
    SDL_zero(*pOldest);
    pOldest->pMenu = pMenu;
    pOldest->lLastUse = s_lKeyLabelUses;
    return pOldest;
}

static void PortSetKeyAction(ZActionMenuFade *pMenu, const char *pszAction)
{
    KeyLabel(pMenu)->pszKeyAction = pszAction;
}

static void PortResetKeyLabel(ZActionMenuFade *pMenu)
{
    SPortKeyLabel *pLabel = KeyLabel(pMenu);
    pLabel->pKeyText = 0;
    pLabel->pKeyTextOutline = 0;
    pLabel->szKeyText[0] = 0;
    pLabel->pBigCap = 0;
    pLabel->pCapText = 0;
    pLabel->pCapTextOutline = 0;
    pLabel->szCapText[0] = 0;
    pLabel->bWideCap = false;
}

static ZCHAROBJ *PortCapText(REF rText, uint8 lPriority)
{
    ZGEOM *pGeom = ZGEOM::RefToPtr(rText);
    if (!pGeom)
        return 0;
    ZCHAROBJ *pText = static_cast<ZCHAROBJ *>(pGeom);
    pText->SetPriority(lPriority);
    pText->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
    return pText;
}

// The PC version's key caps (ZActionMenuBase::ConvertInputRefs PC 0x668ad0,
// ZDropDisplay::ConvertInputRefs 0x668e80): the scenes' BigButtonSymbol,
// ButtonSymbolChar and ButtonSymbolCharOutline, which the PS2 code never reads.
// The PC gives the text priority 13 and its shadow 12, and the drop display's
// text the colour 0xffececec and its shadow black.
static void PortSetPcCaps(ZActionMenuFade *pMenu, REF rBigCap, REF rText, REF rTextOutline, bool bColor)
{
    SPortKeyLabel *pLabel = KeyLabel(pMenu);
    pLabel->pBigCap = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(rBigCap));
    pLabel->pCapText = PortCapText(rText, 13);
    pLabel->pCapTextOutline = PortCapText(rTextOutline, 12);
    if (bColor && pLabel->pCapText && pLabel->pCapTextOutline) {
        pLabel->pCapText->SetColor(0xffececec);
        pLabel->pCapTextOutline->SetColor(0);
    }
}

// The name the PC writes on a key cap (PC 0x66d9e0): the key's name in capitals,
// cut to its first three letters, except that the pick-up key, Space by
// default, reads AllLevels/Interface/KeyConfiguration/PickupSPC ("SPC").
static void PortCapName(const char *pszKey, bool bPickup, char *pszOut, size_t lSize)
{
    char szName[32];
    size_t lLength = 0;
    for (const char *p = pszKey; *p && lLength + 1 < sizeof(szName); p++) {
        if (*p == '[' || *p == ']')
            continue;
        szName[lLength++] = static_cast<char>(SDL_toupper(static_cast<unsigned char>(*p)));
    }
    szName[lLength] = 0;
    if (lLength >= 2 && bPickup && strcmp(szName, "SPACE") == 0) {
        const char *pszSpc = 0;
        ResourceCollection *pLocale = g_pEngineData ? g_pEngineData->m_pLocaleResources : 0;
        if (pLocale && pLocale->HasResource("AllLevels/Interface/KeyConfiguration/PickupSPC"))
            pszSpc = pLocale->GetResourceText("AllLevels/Interface/KeyConfiguration/PickupSPC", "");
        SDL_strlcpy(pszOut, pszSpc && *pszSpc ? pszSpc : "SPC", lSize);
        return;
    }
    if (lLength > 3)
        szName[3] = 0;
    SDL_strlcpy(pszOut, szName, lSize);
}

// The PC version's key cap shows for this menu (PortDrawPcKeyCap).
static bool PortPcCapShown(ZActionMenuFade *pMenu)
{
    SPortKeyLabel *pLabel = KeyLabel(pMenu);
    if (!pLabel->pszKeyAction || !pMenu->m_pButtonSymbol || !pLabel->pCapText || !pLabel->pCapTextOutline)
        return false;
    if (!PortPcLayout() || !InputKeyboardPrompts())
        return false;
    const char *pszKey = InputPromptLabel(pLabel->pszKeyAction);
    return pszKey && *pszKey;
}

// Draws the PC version's key cap with the key's name on it, the cap's top left
// at p0; false when the scene has no cap text or the pad is in use, so the port's
// own label or the picture shows instead. ZActionMenuBase::Draw (PC 0x66a850)
// draws the cap at (x, y - 1), the name at (x + 4, y + 13) and its shadow at
// (x + 5, y + 14); ZDropDisplay::Draw (0x668d30, positions from Init2 0x66a3e0)
// one lower.
static bool PortDrawPcKeyCap(ZActionMenuFade *pMenu, SPortKeyLabel *pLabel, const char *pszKey, ZDrawBuffer *pDrawBuffer,
    ZCameraSpace *pCameraSpace, const float *m0, const float *p0)
{
    if (!PortPcLayout() || !InputKeyboardPrompts() || !pLabel->pCapText || !pLabel->pCapTextOutline)
        return false;
    char szCap[8];
    PortCapName(pszKey, strcmp(pLabel->pszKeyAction, "PickupMenuOpen") == 0, szCap, sizeof(szCap));
    if (strcmp(pLabel->szCapText, szCap) != 0) {
        SDL_strlcpy(pLabel->szCapText, szCap, sizeof(pLabel->szCapText));
        pLabel->pCapText->SetText(pLabel->szCapText);
        pLabel->pCapTextOutline->SetText(pLabel->szCapText);
        pLabel->bWideCap = strlen(szCap) >= 2;
    }
    uint8 lAlpha = pMenu->m_pButtonSymbol->GetAlpha();
    ZWINPIC *pCap = pLabel->bWideCap && pLabel->pBigCap ? pLabel->pBigCap : pMenu->m_pButtonSymbol;
    if (pCap != pMenu->m_pButtonSymbol)
        pCap->SetAlpha(lAlpha);
    pLabel->pCapText->SetAlpha(lAlpha);
    pLabel->pCapTextOutline->SetAlpha(lAlpha);
    const float fY = strcmp(pLabel->pszKeyAction, "DropItem") == 0 ? p0[1] : p0[1] - 1.0f;
    V3 p1;
    zmath::vset(p1, p0[0], fY, 0.0f);
    pCap->Draw(pDrawBuffer, pCameraSpace, m0, p1);
    zmath::vset(p1, p0[0] + 4.0f, fY + 14.0f, 0.0f);
    pLabel->pCapText->Draw(pDrawBuffer, pCameraSpace, m0, p1);
    zmath::vset(p1, p0[0] + 5.0f, fY + 15.0f, 0.0f);
    pLabel->pCapTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
    return true;
}

// Draws the key of the menu's action beside the button picture; false when the
// picture shows instead.
static bool PortDrawKeyLabel(ZActionMenuFade *pMenu, ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0,
    const float *p0, float *pfWidth)
{
    SPortKeyLabel *pLabel = KeyLabel(pMenu);
    if (!pLabel->pszKeyAction || !pMenu->m_pButtonSymbol)
        return false;
    const char *pszKey = InputPromptLabel(pLabel->pszKeyAction);
    // The PC version's key cap.
    if (pszKey && *pszKey && PortDrawPcKeyCap(pMenu, pLabel, pszKey, pDrawBuffer, pCameraSpace, m0, p0)) {
        if (pfWidth)
            *pfWidth = -1.0f;
        return true;
    }
    // PC data: the PS2 button picture is the PC's blank key cap, so the pad
    // button's glyph from the font (pcpadglyphs.h) is drawn in its place.
    const bool bGlyph = !pszKey && PcDataActive() && g_pGameData;
    if (bGlyph)
        pszKey = (g_pGameData->*OBM_PRIVATE(GameDataGetIcon))(pLabel->pszKeyAction, false);
    if (!pszKey || !*pszKey)
        return false;
    if (!pLabel->pKeyText) {
        ZGROUP *pGroup = pMenu->m_pButtonSymbol->BaseGeom()->ParentGroup();
        if (!pGroup)
            return false;
        ZResourceManager *pResources = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager();
        V2 pos = { 5.0f, 5.0f };
        ZLINEOBJ *apObjects[2];
        for (int32 i = 0; i != 2; i++) {
            apObjects[i] = pResources->GetLineObj(pos, 0, 1, ZResourceManager::FT_MENU, ZResourceManager::ELEFT, false);
            if (!apObjects[i])
                return false;
            pGroup->AttachGeom(apObjects[i], true);
            apObjects[i]->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Left);
        }
        pLabel->pKeyText = apObjects[0];
        pLabel->pKeyText->SetColor(0xffececec);
        pLabel->pKeyText->SetPriority(13);
        pLabel->pKeyTextOutline = apObjects[1];
        pLabel->pKeyTextOutline->SetColor(0);
        pLabel->pKeyTextOutline->SetPriority(12);
        pLabel->szKeyText[0] = 0;
    }
    if (strcmp(pLabel->szKeyText, pszKey) != 0) {
        strncpy(pLabel->szKeyText, pszKey, sizeof(pLabel->szKeyText) - 1);
        pLabel->szKeyText[sizeof(pLabel->szKeyText) - 1] = 0;
        pLabel->pKeyText->SetText(pLabel->szKeyText);
        pLabel->pKeyTextOutline->SetText(pLabel->szKeyText);
    }
    uint8 lAlpha = pMenu->m_pButtonSymbol->GetAlpha();
    pLabel->pKeyText->SetAlpha(lAlpha);
    pLabel->pKeyTextOutline->SetAlpha(lAlpha);
    if (bGlyph) {
        // The glyph (16 by 16, 13 above its baseline) instead of the cap, at the
        // cap's centre: the picture is 160 by 23 units, and the cap the 18 by 15 at
        // its top left.
        V3 p1;
        zmath::vset(p1, p0[0] + 9.0f - 8.0f, p0[1] + 7.5f - 8.0f + 13.0f, 0.0f);
        pLabel->pKeyText->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        if (pfWidth)
            *pfWidth = 0.0f;
        return true;
    }
    // The button picture's top is p0; the text beside it (the menu entries,
    // UpdateAllEntryPos, and the drop display's name) starts 12 lower, so the key
    // name goes on that line.
    V3 p1;
    zmath::vset(p1, p0[0], p0[1] + 12.0f, 0.0f);
    pLabel->pKeyText->Draw(pDrawBuffer, pCameraSpace, m0, p1);
    zmath::vset(p1, p0[0] + 1.0f, p0[1] + 13.0f, 0.0f);
    pLabel->pKeyTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
    if (pfWidth) {
        // GetWidth is the wrap width; measure the text as FormatText does, in font
        // units scaled by the window system's background scale.
        ZWINDOWS *pSystem = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rWindows")));
        float fScale = pSystem && pSystem->GetBgScale() > 0.0f ? pSystem->GetBgScale() : 1.0f;
        *pfWidth = pLabel->pKeyText->GetStringWidth(pLabel->szKeyText, -1) / fScale;
    }
    return true;
}

// Port copy of ZActionMenuBase::Draw (src/hitman3/gui/ingamemenus.cpp, 0x003ad09c).
void ZActionMenuBase::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0)
{
    if (m_bDisabled)
        return;
    M33 m1;
    V3 p1;
    mreset(m1);
    ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin();
    if (it) {
        sActionEntry ActionEntry = *it;
        if (m_bMenuOpen && m_ActionEntrys.Count() >= 2) {
            for (; it != m_ActionEntrys.end(); it++) {
                ActionEntry = *it;
                ActionEntry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, ActionEntry.m_v3Position);
                zmath::vset(p1, ActionEntry.m_v3Position[0] + 1.0f, ActionEntry.m_v3Position[1] + 1.0f, 0.0f);
                ActionEntry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
            }
        } else if (m_ActionEntrys.Count() >= 2) {
            ActionEntry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, ActionEntry.m_v3Position);
            zmath::vset(p1, ActionEntry.m_v3Position[0] + 1.0f, ActionEntry.m_v3Position[1] + 1.0f, 0.0f);
            ActionEntry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    zmath::vset(p1, m_fXPos, m_fYPos, 0.0f);
    float fKeyWidth = 0.0f;
    if (m_pButtonSymbol && !PortDrawKeyLabel(this, pDrawBuffer, pCameraSpace, m1, p1, &fKeyWidth))
        m_pButtonSymbol->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    // A key name wider than the picture ("[SPACE]") moves the entries right;
    // with the PC's key caps (width -1) they are 20 to the right, as the PC's
    // ConvertInputRefs sets (PC 0x668ad0).
    float fOffset = fKeyWidth < 0.0f ? 20.0f : (fKeyWidth > 26.0f ? fKeyWidth - 26.0f : 0.0f);
    if (fOffset != m_fAddActionMenuOffsetFromSymbol) {
        m_fAddActionMenuOffsetFromSymbol = fOffset;
        UpdateAllEntryPos();
    }
    if (m_ActionEntrys.Count() >= 2) {
        zmath::vset(p1, m_fXPos + 32.0f + m_fAddActionMenuOffsetFromSymbol, m_fYPos + -2.0f + m_lCurrentFocused * 16.0f, 0.0f);
        if (m_bMenuOpen)
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        else if (m_ActionEntrys.Count() > 2)
            m_pMoreSymbol->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        else
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    }
    m_bInitDraw = false;
}

// Port copy of ZActionMenuBase::ConvertInputRefs (src/hitman3/gui/ingamemenus.cpp, 0x003ad3ec).
void ZActionMenuBase::ConvertInputRefs()
{
    m_pMoreSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rMoreSymbol));
    m_pFocusBar = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rFocusBar));
    m_pActiveLineObjectsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rActiveLineObjectsGroup));
    m_pButtonSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rButtonSymbol));
    if (!m_pMoreSymbol || !m_pFocusBar || !m_pButtonSymbol)
        m_bDisabled = true;
    PortResetKeyLabel(this);
    PortSetPcCaps(this, m_rBigButtonSymbol_PcOnly, m_rButtonSymbolChar_PcOnly, m_rButtonSymbolChar_PcOnlyOutline, false);
}

// Port copy of ZActionMenu::Init (src/hitman3/gui/ingamemenus.cpp, 0x003adc34).
void ZActionMenu::Init()
{
    ZActionMenuBase::Init();
    m_bForceCloseContainerMenu = false;
    m_bActionMenuThis = true;
    m_pDisplayedContainerAction = 0;
    PortSetKeyAction(this, "ActionMenuOpen");
}

// Port copy of ZPickupMenu::Init (src/hitman3/gui/ingamemenus.cpp, 0x003afc98).
void ZPickupMenu::Init()
{
    ZActionMenuBase::Init();
    m_bActionMenuThis = false;
    PortSetKeyAction(this, "PickupMenuOpen");
}

// Port copy of ZDropDisplay::Init (src/hitman3/gui/ingamemenus.cpp, 0x003b0790).
void ZDropDisplay::Init()
{
    ZActionMenuFade::Init();
    m_pBaseGeom->Hide(true);
    m_bDragging = false;
    m_bMenuOpen = false;
    m_fVisibility = 1.0f;
    m_pOldRHandItem = 0;
    m_pOldLHandItem = 0;
    m_fAddActionMenuOffsetFromSymbol = 0.0f;
    m_bInitsDone = false;
    m_bDisplayingDrop = false;
    PortSetKeyAction(this, "DropItem");
}

// Port copy of ZDropDisplay::Draw (src/hitman3/gui/ingamemenus.cpp, 0x003b0cdc).
void ZDropDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0)
{
    if (!m_bDisabled) {
        M33 m1;
        mreset(m1);
        if (m_bDisplayingDrop) {
            // Port: with the PC's key cap the bar and the name are 20 to the
            // right (ZDropDisplay::Init2 PC 0x66a3e0, m_fAddActionMenuOffsetFromSymbol 20).
            const float fCapOffset = PortPcCapShown(this) ? 20.0f : 0.0f;
            V3 pBar;
            V3 pText;
            zmath::vset(pBar, m_pFocusBarPos[0] + fCapOffset, m_pFocusBarPos[1], m_pFocusBarPos[2]);
            zmath::vset(pText, m_pTextPos[0] + fCapOffset, m_pTextPos[1], m_pTextPos[2]);
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, pBar);
            m_pText->Draw(pDrawBuffer, pCameraSpace, m1, pText);
            V3 p1;
            zmath::vset(p1, pText[0] + 1.0f, pText[1] + 1.0f);
            m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        }
        if (m_pButtonSymbol && !PortDrawKeyLabel(this, pDrawBuffer, pCameraSpace, m1, m_pButtonPos, 0))
            m_pButtonSymbol->Draw(pDrawBuffer, pCameraSpace, m1, m_pButtonPos);
    }
}

// Port copy of ZDropDisplay::ConvertInputRefs (src/hitman3/gui/ingamemenus.cpp, 0x003b0de8).
void ZDropDisplay::ConvertInputRefs()
{
    m_pFocusBar = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rFocusBar));
    m_pButtonSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rButtonSymbol));
    m_pText = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rText));
    m_pText->SetPriority(13);
    m_pText->SetColor(0xffececec);
    m_pTextOutline = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rTextOutline));
    m_pTextOutline->SetPriority(12);
    m_pTextOutline->SetColor(0);
    m_pText->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
    m_pTextOutline->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
    PortResetKeyLabel(this);
    PortSetPcCaps(this, m_rBigButtonSymbol_PcOnly, m_rButtonSymbolChar_PcOnly, m_rButtonSymbolChar_PcOnlyOutline, true);
}

#include "engine/zwindows/wingfx.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zbutton.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

TypeID ZWinGfxHandler::m_Id = 0;
TypeID ZWinGfxHandler::m_Mask = 0;
ZFactoryProducer<ZWinGfxHandler> ZWinGfxHandler_Producer(0x100047,
    ZGEOMCLASSINFO("ZWinGfxHandler", sizeof(ZWinGfxHandler), 0, 0x100047, 0, "ZWINGROUP",
        ZGeomValidator<ZWinGfxHandler>::SetTypeIDAndMask, &ZWinGfxHandler::m_Id, &ZWinGfxHandler::m_Mask));
ZGEOMCLASSINFO &ZWinGfxHandler::m_OldClassInfo = ZWinGfxHandler_Producer.m_Data;

static const uint32 GEOMCLASS_LINEOBJ = 0x200038;
static const uint32 GEOMCLASS_BUTTON = 0x100033;
static const uint32 GEOMCLASS_PANEL = 0x100037;
static const uint32 GEOMRESOURCE_CHAROBJ = 'CHOB';

// 0x002060b8: ZWinGfxHandler::ZWinGfxHandler (48 bytes)
ZWinGfxHandler::ZWinGfxHandler(const char *Name, ZBaseGeom *pBaseGeom) : ZWINGROUP(Name, pBaseGeom) {}

// 0x002060e8: ZWinGfxHandler::ZWinGfxHandler (48 bytes)

// 0x00206118: ZWinGfxHandler::~ZWinGfxHandler (36 bytes)
ZWinGfxHandler::~ZWinGfxHandler() {}

// 0x0020613c: ZWinGfxHandler::~ZWinGfxHandler (36 bytes)

// 0x00206160: ZWinGfxHandler::~ZWinGfxHandler (52 bytes)

// 0x00206194: ZWinGfxHandler::ClassInit (56 bytes)
void ZWinGfxHandler::ClassInit() {
    ZWINGROUP::ClassInit();
    Hide(true);
}

// 0x002061cc: ZWinGfxHandler::CopyData (184 bytes)
void ZWinGfxHandler::CopyData(const ZGEOM *pSource) {
    ZWINGROUP::CopyData(pSource);
    const ZWinGfxHandler *source = static_cast<const ZWinGfxHandler *>(pSource);
    m_rHoriScrollBar = source->m_rHoriScrollBar;
    m_rVertScrollBar = source->m_rVertScrollBar;
    m_rCheckButton = source->m_rCheckButton;
    m_rFrame0 = source->m_rFrame0;
    m_rFrame1 = source->m_rFrame1;
    m_rClickSound = source->m_rClickSound;
    m_rHoverSound = source->m_rHoverSound;
    m_rDefaultFont = source->m_rDefaultFont;
    m_dwNormalColor = source->m_dwNormalColor;
    m_dwHoverColor = source->m_dwHoverColor;
    m_dwFocusColor = source->m_dwFocusColor;
    m_dwPushColor = source->m_dwPushColor;
    m_dwDisabledColor = source->m_dwDisabledColor;
    m_dwCheckColor = source->m_dwCheckColor;
    m_szYes = source->m_szYes;
    m_szNo = source->m_szNo;
}

// 0x00206284: ZWinGfxHandler::CreateText (264 bytes)
ZCHAROBJ *ZWinGfxHandler::CreateText(ZWINGROUP *pParent, const char *szTextId, uint32 uClassType) {
    ZFONT *pFont = static_cast<ZFONT *>(RefToPtr(m_rDefaultFont));
    if (!pFont) {
        return 0;
    }
    ZCHAROBJ *pText = static_cast<ZCHAROBJ *>(pParent->CreateResourceGeom("Text", GEOMRESOURCE_CHAROBJ, uClassType, true));
    if (pText) {
        pText->SetFont(pFont);
        pText->SetColor(m_dwNormalColor);
        if (szTextId[0] == '%') {
            pText->SetText(szTextId + 1);
        } else {
            pText->SetText(szTextId);
        }
        if (!pText->DoInit()) {
            return 0;
        }
    }
    return pText;
}

// 0x0020638c: ZWinGfxHandler::CreateMultiLineText (280 bytes)
ZLINEOBJ *ZWinGfxHandler::CreateMultiLineText(ZWINGROUP *pParent, const char *szTextId, uint32 lWidth) {
    ZFONT *pFont = static_cast<ZFONT *>(RefToPtr(m_rDefaultFont));
    if (!pFont) {
        return 0;
    }
    ZLINEOBJ *pLine = static_cast<ZLINEOBJ *>(pParent->CreateGeom("MultiLineText", GEOMCLASS_LINEOBJ, true));
    if (pLine) {
        pLine->SetFont(pFont);
        pLine->SetColor(m_dwNormalColor);
        pLine->SetWidth(lWidth);
        if (szTextId[0] == '%') {
            pLine->SetText(szTextId + 1);
        } else {
            pLine->SetText(szTextId);
        }
        if (!pLine->DoInit()) {
            return 0;
        }
    }
    return pLine;
}

// 0x002064a4: ZWinGfxHandler::CreateTextButton (352 bytes)
ZBUTTON *ZWinGfxHandler::CreateTextButton(ZWINGROUP *pParent, const char *szTextId, uint32 lId, uint32 dwAlignment) {
    ZBUTTON *pButton = static_cast<ZBUTTON *>(pParent->CreateGeom("TextButton", GEOMCLASS_BUTTON, true));
    if (pButton) {
        pButton->m_bTextControl = true;
        pButton->m_dwNormalColor = m_dwNormalColor;
        pButton->m_dwNormalColor = m_dwNormalColor;
        pButton->m_dwHoverColor = m_dwHoverColor;
        pButton->m_dwFocusColor = m_dwFocusColor;
        pButton->m_dwPushColor = m_dwPushColor;
        pButton->m_dwDisabledColor = m_dwDisabledColor;
        pButton->m_dwCheckColor = m_dwCheckColor;
        ZCHAROBJ *pText = CreateText(pButton, szTextId, GEOMCLASS_CHAROBJ);
        if (!pText) {
            pButton->Delete();
            return 0;
        }
        pText->SetType(TEXTTYPE_BUTTON_LABEL);
        pButton->SetControlId(lId);
        if (!pButton->DoInit()) {
            return 0;
        }
        pButton->SetState(CONTROLSTATE_NORMAL);
        pText->SetAlignment(dwAlignment);
    }
    return pButton;
}

// 0x00206604: ZWinGfxHandler::CreateFrame (200 bytes)
ZFRAME *ZWinGfxHandler::CreateFrame(ZWINGROUP *pParent, uint32 lWidth, uint32 lHeight, uint32 iTemplate) {
    ZFRAME *pFrame = static_cast<ZFRAME *>(RefToPtr(!iTemplate ? m_rFrame0 : m_rFrame1));
    if (pFrame) {
        float fZero = 0.0f;
        float vPos[3];
        vPos[2] = fZero;
        vPos[1] = fZero;
        vPos[0] = fZero;
        float mIdentity[9];
        mreset(mIdentity);
        pFrame = static_cast<ZFRAME *>(pFrame->DuplicateInit(pParent, mIdentity, vPos, 0, false));
        pFrame->SetSize(lWidth, lHeight);
    }
    return pFrame;
}

// 0x002066cc: ZWinGfxHandler::CreateSimpleDialog (1012 bytes)
ZPANEL *ZWinGfxHandler::CreateSimpleDialog(ZWINGROUP *pParent, ZCONTROL *pSubscriber, const char *szTextId, uint32 lIdYes, uint32 lIdNo, uint32 lWidth) {
    ZPANEL *pPanel = static_cast<ZPANEL *>(pParent->CreateGeom("Dialog", GEOMCLASS_PANEL, true));
    if (!pPanel) {
        return 0;
    }
    ZLINEOBJ *pText = CreateMultiLineText(pPanel, szTextId, lWidth);
    if (!pText) {
        pPanel->Delete();
        return 0;
    }
    uint32 lHeight = static_cast<uint32>(static_cast<int32>(pText->BaseGeom()->Size()[1] * 2.0f));
    ZFRAME *pFrame = CreateFrame(pPanel, lWidth + 20, lHeight + 40, 0);
    if (!pFrame) {
        pPanel->Delete();
        return 0;
    }
    pFrame->SetPos(0.0f, 0.0f, 100.0f);
    lWidth = static_cast<uint32>(static_cast<int32>(pFrame->BaseGeom()->Size()[0] * 2.0f));
    lHeight = static_cast<uint32>(static_cast<int32>(pFrame->BaseGeom()->Size()[1] * 2.0f));
    pText->SetPos(static_cast<float>(lWidth / 2), static_cast<float>(lHeight / 2 - 8), 80.0f);
    pText->SetAlignment(ALIGNFLAG_MIDDLE | ALIGNFLAG_CENTER);
    ZBUTTON *pYes = CreateTextButton(pPanel, m_szYes, lIdYes, ALIGNFLAG_BOTTOM | ALIGNFLAG_LEFT);
    ZBUTTON *pNo = CreateTextButton(pPanel, m_szYes, lIdYes, ALIGNFLAG_BOTTOM | ALIGNFLAG_RIGHT);
    if (!pYes && pNo) {
        pPanel->Delete();
        return 0;
    }
    pYes->SetPos(static_cast<float>(lWidth / 2 - 8), static_cast<float>(lHeight - 12), 80.0f);
    pNo->SetPos(static_cast<float>(lWidth / 2 + 8), static_cast<float>(lHeight - 12), 80.0f);
    uint32 CenterX = static_cast<uint32>(static_cast<int32>(static_cast<float>(g_pSysInterface->m_lResolution[0]) - pParent->BaseGeom()->Pos()[0]));
    uint32 CenterY = static_cast<uint32>(static_cast<int32>(static_cast<float>(g_pSysInterface->m_lResolution[1]) - pParent->BaseGeom()->Pos()[1]));
    pPanel->SetPos(static_cast<float>((CenterX - lWidth) / 2), static_cast<float>((CenterY - lHeight) / 2), 0.0f);
    return pPanel;
}

// 0x00206ac0: __static_initialization_and_destruction_0 (340 bytes)

// 0x00206c14: global constructors keyed to ZWinGfxHandler::m_Id (28 bytes)

// 0x00206c30: global destructors keyed to ZWinGfxHandler::m_Id (28 bytes)

// 0x0044c4f8: ZWinGfxHandler::GetProperties (12 bytes)
const ZPropertyInfo &ZWinGfxHandler::GetProperties() const {
    return Info;
}

// 0x0044c504: ZWinGfxHandler::GetObjectId (12 bytes)
TypeID ZWinGfxHandler::GetObjectId() const {
    return m_Id;
}

// 0x0044c510: ZWinGfxHandler::GetObjectIdAndMask (28 bytes)
void ZWinGfxHandler::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c52c: ZWinGfxHandler::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWinGfxHandler::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c538: ZGeomValidator<ZWinGfxHandler>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWinGfxHandler>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c54c: ZFactoryProducer<ZWinGfxHandler>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWinGfxHandler>::Create(ZGEOMCLASSINFO &);

// 0x0044c594: znew_placement<ZWinGfxHandler, char const*, ZBaseGeom*> (48 bytes)
template ZWinGfxHandler *znew_placement<ZWinGfxHandler, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


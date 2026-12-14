#include "engine/zwindows/editcontrol.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/zttfont.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/wingfx.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"

TypeID ZEditControl::m_Id = 0;
TypeID ZEditControl::m_Mask = 0;
ZFactoryProducer<ZEditControl> ZEditControl_Producer(0x100042,
    ZGEOMCLASSINFO("ZEditControl", sizeof(ZEditControl), 0, 0x100042, 0, "ZCONTROL",
        ZGeomValidator<ZEditControl>::SetTypeIDAndMask, &ZEditControl::m_Id, &ZEditControl::m_Mask));
ZGEOMCLASSINFO &ZEditControl::m_OldClassInfo = ZEditControl_Producer.m_Data;

// 0x00201448: ZEditControl::ZEditControl (68 bytes)
ZEditControl::ZEditControl(const char *Name, ZBaseGeom *pBaseGeom) : ZCONTROL(Name, pBaseGeom) {
    m_pScreenText = 0;
    m_pCaret = 0;
    m_lCaretPos = 0;
}

// 0x0020148c: ZEditControl::ClassInit (60 bytes)
void ZEditControl::ClassInit() {
    ZCONTROL::ClassInit();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_pScreenText = 0;
}

// 0x002014c8: ZEditControl::ClassInit2 (400 bytes)
void ZEditControl::ClassInit2() {
    ZCONTROL::ClassInit2();
    if (m_pFont) {
        m_pScreenText = static_cast<ZCHAROBJ *>(CreateAndInitGeom("EditText", GEOMCLASS_CHAROBJ, true));
        m_pScreenText->SetFont(m_pFont);
        m_pScreenText->Hide(false);
        m_pScreenText->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
        m_pScreenText->SetColor(m_lTextColor);
        m_pScreenText->SetPos(4.0f, -4.0f, 0.0f);
        m_pTextCaret = static_cast<ZCHAROBJ *>(CreateAndInitGeom("Carret", GEOMCLASS_CHAROBJ, true));
        m_pTextCaret->SetFont(m_pFont);
        m_pTextCaret->Hide(true);
        m_pTextCaret->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
        m_pTextCaret->SetColor(m_lCaretColor);
        m_pTextCaret->SetText("I");
        m_pTextCaret->SetPos(4.0f, -4.0f, 0.0f);
    }
}

// 0x00201658: ZEditControl::SetText (172 bytes)
void ZEditControl::SetText(char *pacText) {
    int32 lLength = strlen(pacText);
    m_sContents = pacText;
    m_pScreenText->SetText(m_sContents);
    SetCaretPos(lLength);
}

// 0x00201704: ZEditControl::CopyData (64 bytes)
void ZEditControl::CopyData(const ZGEOM *pSrc) {
    ZCONTROL::CopyData(pSrc);
    const ZEditControl *source = static_cast<const ZEditControl *>(pSrc);
    m_pFont = source->m_pFont;
    m_lTextColor = source->m_lTextColor;
}

// 0x00201744: ZEditControl::OnKeyDown (36 bytes)
bool ZEditControl::OnKeyDown(uint32 lKey) {
    return KeyPress(lKey);
}

// 0x00201768: ZEditControl::OnKeyRepeat (36 bytes)
bool ZEditControl::OnKeyRepeat(uint32 lKey) {
    return KeyPress(lKey);
}

// 0x0020178c: ZEditControl::KeyPress (392 bytes)
bool ZEditControl::KeyPress(uint32 lKey) {
    if (!m_pScreenText) {
        return false;
    }
    switch (lKey) {
    case eEscape:
        GetSystem()->ReleaseFocusedControl(this, true);
        break;
    case eUp: {
        ZCONTROL *pNext = GetNextFocus(Up);
        if (pNext) {
            pNext->GrabFocus();
        }
        break;
    }
    case eDown: {
        ZCONTROL *pNext = GetNextFocus(Down);
        if (pNext) {
            pNext->GrabFocus();
        }
        break;
    }
    case eLeft: {
        ZCONTROL *pNext = GetNextFocus(Left);
        if (pNext) {
            pNext->GrabFocus();
        }
        break;
    }
    case eRight: {
        ZCONTROL *pNext = GetNextFocus(Right);
        if (pNext) {
            pNext->GrabFocus();
        }
        break;
    }
    case eReturn:
    case eTab:
        break;
    case eBack:
        if (m_sContents.Length()) {
            unsigned char *pChar = reinterpret_cast<unsigned char *>(static_cast<char *>(m_sContents)) + m_sContents.Length() - 1;
            unsigned char *pBeginning = reinterpret_cast<unsigned char *>(static_cast<char *>(m_sContents));
            *const_cast<unsigned char *>(FindPrevUTF8Char(pChar, pChar - pBeginning)) = 0;
            m_pScreenText->SetText(m_sContents);
            if (m_lCaretPos > 0) {
                SetCaretPos(m_lCaretPos - 1);
            }
        }
        break;
    default:
        AddChar(lKey);
        break;
    }
    return true;
}

// 0x00201914: ZEditControl::AddChar (352 bytes)
void ZEditControl::AddChar(uint32 lKey) {
    unsigned short cKey = lKey;
    if (cKey < 32 || !m_pFont->ContainsChar(cKey)) {
        return;
    }
    int32 iTemp = m_pFont->GetCharInfo(cKey)->vSize[0] + m_pScreenText->m_pBaseGeom->m_vSize[0] * 2 + 4.0f;
    if (iTemp < m_lWidth) {
        char bfr[5];
        UTC4ToUTF8(reinterpret_cast<unsigned char *>(bfr), cKey);
        m_sContents = m_sContents + bfr;
        m_pScreenText->SetText(m_sContents);
        m_pScreenText->Hide(false);
        SetCaretPos(m_lCaretPos + 1);
    }
}

// 0x00201a74: ZEditControl::ClassFrameUpdate (188 bytes)
void ZEditControl::ClassFrameUpdate() {
    if (g_pSysInterface->FrameTime > m_dNextCaretFlip && m_pCaret) {
        m_dNextCaretFlip = g_pSysInterface->FrameTime + 0.3f;
        if (m_pCaret->m_pBaseGeom->m_lControl & BASEGEOM_Hidden) {
            m_pCaret->m_pBaseGeom->SetControl(0, BASEGEOM_Hidden);
        } else {
            m_pCaret->m_pBaseGeom->SetControl(BASEGEOM_Hidden, 0);
        }
    }
}

// 0x00201b30: ZEditControl::SetCaretPos (252 bytes)
void ZEditControl::SetCaretPos(int32 lCaretPos) {
    if (m_pCaret && m_pScreenText) {
        V3 vPos = { 0.0f, 1.0f, 0.0f };
        int32 lTextPos = m_pScreenText->GetCharPosition(lCaretPos);
        lTextPos -= m_pScreenText->m_pBaseGeom->m_vCen[0] - m_pScreenText->m_pBaseGeom->m_vSize[0];
        vPos[0] = lTextPos + 3;
        if (vPos[0] != m_pCaret->m_pBaseGeom->m_vPos[0]) {
            m_pCaret->SetPos(vPos);
            vPos[1] = -4.0f;
            m_pTextCaret->SetPos(vPos);
        }
        m_lCaretPos = lCaretPos;
    }
}

// 0x00201c2c: ZEditControl::CreateCaret (120 bytes)
ZWINOBJ *ZEditControl::CreateCaret(int32 lHeight) {
    ZWINOBJ *pCaret = static_cast<ZWINOBJ *>(CreateAndInitGeom("Caret", GEOMCLASS_WINOBJ, true));
    m_dNextCaretFlip = 0;
    pCaret->Hide(false);
    pCaret->SetDrawMode(ZWINOBJ::DRAWMODE_SUB, 255);
    return pCaret;
}

// 0x00201ca4: ZEditControl::OnFocusReceived (132 bytes)
bool ZEditControl::OnFocusReceived(REF rPrevFocus) {
    ZCONTROL::OnFocusReceived(rPrevFocus);
    m_pTextCaret->Hide(false);
    if (!m_pScreenText) {
        return false;
    }
    if (!m_pCaret) {
        m_pCaret = CreateCaret(m_pFont->GetMaxHeight());
    }
    return true;
}

// 0x00201d28: ZEditControl::OnFocusLost (124 bytes)
bool ZEditControl::OnFocusLost(REF rNextFocus) {
    ZCONTROL::OnFocusLost(rNextFocus);
    m_pTextCaret->Hide(true);
    m_pCaret->Delete();
    m_pCaret = 0;
    GetSystem()->RemoveSubscriber(ZWM_KEYDOWN | ZWM_KEYREPEAT | ZWM_KEYUP, _evdata(0), this);
    return true;
}

// 0x00201da4: ZEditControl::Clear (164 bytes)
void ZEditControl::Clear() {
    m_sContents = "";
    if (m_pScreenText) {
        m_pScreenText->SetText(m_sContents);
    }
    if (m_pCaret) {
        SetCaretPos(0);
    }
}

// 0x00201e48: __static_initialization_and_destruction_0 (340 bytes)

// 0x00201f9c: global constructors keyed to ZEditControl::m_Id (28 bytes)

// 0x00201fb8: global destructors keyed to ZEditControl::m_Id (28 bytes)

// 0x0044bdc8: ZEditControl::~ZEditControl (72 bytes)
ZEditControl::~ZEditControl() {}

// 0x0044be10: ZEditControl::~ZEditControl (76 bytes)

// 0x0044be5c: ZCONTROL::NotifyControl (8 bytes)
bool ZCONTROL::NotifyControl() {
    return m_bNotifyControl;
}

// 0x0044be64: ZCONTROL::SetNotifyControl (12 bytes)
void ZCONTROL::SetNotifyControl(bool bNotify) {
    m_bNotifyControl = bNotify;
}

// 0x0044be70: ZCONTROL::SetOwner (8 bytes)
void ZCONTROL::SetOwner(REF rOwner) {
    m_rOwner = rOwner;
}

// 0x0044be78: ZCONTROL::GetState (8 bytes)
uint32 ZCONTROL::GetState() {
    return m_dwControlState;
}

// 0x0044be80: ZCONTROL::SetAvailibleStates (8 bytes)
void ZCONTROL::SetAvailibleStates(uint32 dwAvailibleStates) {
    m_dwStates = dwAvailibleStates;
}

// 0x0044be88: ZEditControl::GetProperties (12 bytes)
const ZPropertyInfo &ZEditControl::GetProperties() const {
    return Info;
}

// 0x0044be94: ZEditControl::GetObjectId (12 bytes)
TypeID ZEditControl::GetObjectId() const {
    return m_Id;
}

// 0x0044bea0: ZEditControl::GetObjectIdAndMask (28 bytes)
void ZEditControl::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044bebc: ZEditControl::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZEditControl::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044bec8: ZEditControl::GetText (24 bytes)
const char *ZEditControl::GetText() const {
    return m_sContents;
}

template void ZGeomValidator<ZEditControl>::SetTypeIDAndMask(TypeID Id, TypeID Mask);

// 0x0044bef4: ZFactoryProducer<ZEditControl>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZEditControl>::Create(ZGEOMCLASSINFO &);

// 0x0044bf3c: znew_placement<ZEditControl, char const*, ZBaseGeom*> (48 bytes)
template ZEditControl *znew_placement<ZEditControl, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


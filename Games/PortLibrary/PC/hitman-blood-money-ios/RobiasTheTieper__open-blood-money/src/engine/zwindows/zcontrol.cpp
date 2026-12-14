#include "engine/zwindows/zcontrol.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zwindows/winsys.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/userevents.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/system/minmaxoperator.h"

TypeID ZCONTROL::m_Id = 0;
TypeID ZCONTROL::m_Mask = 0;
ZFactoryProducer<ZCONTROL> ZCONTROL_Producer(0x80100032,
    ZGEOMCLASSINFO("ZCONTROL", sizeof(ZCONTROL), 0, 0x80100032, 0, "ZWINGROUP",
        ZGeomValidator<ZCONTROL>::SetTypeIDAndMask, &ZCONTROL::m_Id, &ZCONTROL::m_Mask));
ZGEOMCLASSINFO &ZCONTROL::m_OldClassInfo = ZCONTROL_Producer.m_Data;
TypeID ZScrollbar::m_Id = 0;
TypeID ZScrollbar::m_Mask = 0;
ZFactoryProducer<ZScrollbar> ZScrollbar_Producer(0x100040,
    ZGEOMCLASSINFO("ZScrollbar", sizeof(ZScrollbar), 0, 0x100040, 0, "ZCONTROL",
        ZGeomValidator<ZScrollbar>::SetTypeIDAndMask, &ZScrollbar::m_Id, &ZScrollbar::m_Mask));
ZGEOMCLASSINFO &ZScrollbar::m_OldClassInfo = ZScrollbar_Producer.m_Data;

static inline float ZMinValue(float fA, float fB) { return fA < fB ? fA : fB; }

static inline float ZMaxValue(float fA, float fB) { return fA > fB ? fA : fB; }

// 0x0020973c: ZCONTROL::GetVisible (16 bytes)
void ZCONTROL::GetVisible(bool &visible) {
    visible = (m_dwControlStyle & CONTROLSTYLE_VISIBLE) != 0;
}

// 0x0020974c: ZCONTROL::SetVisible (36 bytes)
void ZCONTROL::SetVisible(const bool &visible) {
    if (visible) {
        m_dwControlStyle |= CONTROLSTYLE_VISIBLE;
    } else {
        m_dwControlStyle &= ~CONTROLSTYLE_VISIBLE;
    }
}

// 0x00209770: ZCONTROL::GetDisabled (20 bytes)
void ZCONTROL::GetDisabled(bool &disabled) {
    disabled = (m_dwControlStyle & CONTROLSTYLE_DISABLED) != 0;
}

// 0x00209784: ZCONTROL::SetDisabled (36 bytes)
void ZCONTROL::SetDisabled(const bool &disabled) {
    if (disabled) {
        m_dwControlStyle |= CONTROLSTYLE_DISABLED;
    } else {
        m_dwControlStyle &= ~CONTROLSTYLE_DISABLED;
    }
}

// 0x002097a8: ZCONTROL::ZCONTROL (148 bytes)
ZCONTROL::ZCONTROL(const char *Name, ZBaseGeom *pBaseGeom) : ZWINGROUP(Name, pBaseGeom) {
    m_dwId = 0;
    m_bTextControl = false;
    m_dwControlState = 0;
    m_dwFocusColor = 0xff009900;
    m_bNotifyControl = true;
    m_dwStates = 0;
    m_dwControlStyle = 0;
    m_dwPushColor = 0xff00ff00;
    m_dwDisabledColor = 0xff666666;
    m_dwNormalColor = 0xff990000;
    m_dwHoverColor = 0xffff0000;
    m_rOwner = 0;
    m_dwShortcut = 0;
    m_dwCheckColor = 0xff66ff66;
}

// 0x0020983c: ZCONTROL::ZCONTROL (148 bytes)

// 0x002098d0: ZCONTROL::CopyData (64 bytes)
void ZCONTROL::CopyData(const ZGEOM *Source) {
    ZWINGROUP::CopyData(Source);
    const ZCONTROL *source = static_cast<const ZCONTROL *>(Source);
    m_dwControlStyle = source->m_dwControlStyle;
    m_dwControlState = source->m_dwControlState;
}

// 0x00209910: ZCONTROL::ClassInit (56 bytes)
void ZCONTROL::ClassInit() {
    ZWINGROUP::ClassInit();
    m_rOwner = m_pBaseGeom->ParentGroup()->GetRef();
}

// 0x00209948: ZCONTROL::ClassInit2 (328 bytes)
void ZCONTROL::ClassInit2() {
    ZGEOM::ClassInit2();
    for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
        if (IsWinObj(pChild)) {
            m_dwStates |= static_cast<ZWINOBJ *>(pChild->m_pExtraGeom)->m_dwType;
        }
    }
    if (m_bTextControl) {
        m_dwStates = CONTROLSTATE_NORMAL | CONTROLSTATE_PUSHED | CONTROLSTATE_HOVER | CONTROLSTATE_FOCUS | CONTROLSTATE_CHECKED | CONTROLSTATE_DISABLED;
    }
    if (!(m_dwControlStyle & CONTROLSTYLE_VISIBLE)) {
        Hide(true);
    } else {
        Hide(false);
    }
    if (m_dwControlStyle & CONTROLSTYLE_DISABLED) {
        Disable();
    } else {
        Enable();
    }
    uint32 dwState = m_dwControlState;
    m_dwControlState = 0;
    SetState(dwState);
}

// 0x00209a90: ZCONTROL::WndMessage (540 bytes)
bool ZCONTROL::WndMessage(ZWMEVENT *pMsg) {
    V2 vMPos;
    switch (pMsg->Message) {
    case ZWM_COMMAND:
        return OnCommand(pMsg->Param1);
    case ZWM_MOUSEMOVE:
        vMPos[0] = pMsg->Param1;
        vMPos[1] = pMsg->Param2;
        return OnMouseMove(vMPos);
    case ZWM_KEYDOWN: {
        bool bHandled = OnKeyDown(pMsg->Param1) || OnKeyPress(pMsg->Param1);
        return bHandled;
    }
    case ZWM_KEYREPEAT: {
        bool bHandled = OnKeyRepeat(pMsg->Param1) || OnKeyPress(pMsg->Param1);
        return bHandled;
    }
    case ZWM_KEYUP:
        return OnKeyUp(pMsg->Param1);
    case ZWM_FOCUSRECEIVED:
        return OnFocusReceived(pMsg->Param1);
    case ZWM_FOCUSLOST:
        return OnFocusLost(pMsg->Param1);
    case ZWM_CLICK:
        vMPos[0] = pMsg->Param1;
        vMPos[1] = pMsg->Param2;
        return OnClick(vMPos, pMsg->Target);
    case ZWN_SLIDERCHANGE:
        return OnSliderChange(pMsg->Param1, pMsg->Param2);
    case ZWN_SCROLLBARCHANGE:
        return OnScrollbarChange(pMsg->Param1, pMsg->Param2);
    case ZWN_FOCUSCHANGED:
        return OnFocusChanged(pMsg->Param1, pMsg->Param2);
    case ZWN_STATECHANGED:
        return OnStateChanged(pMsg->Param1, pMsg->Param2);
    }
    return ZWINGROUP::WndMessage(pMsg);
}

// 0x00209cac: ZCONTROL::Hide (160 bytes)
void ZCONTROL::Hide(bool bHide) {
    if (bHide) {
        if (GetSystem()) {
            GetSystem()->ReleaseFocusedControl(this, true);
        }
        ZGEOM::Hide(true);
        m_dwControlStyle &= ~CONTROLSTYLE_VISIBLE;
    } else {
        ZGEOM::Hide(false);
        m_dwControlStyle |= CONTROLSTYLE_VISIBLE;
    }
}

// 0x00209d4c: ZCONTROL::HideRecursive (160 bytes)
void ZCONTROL::HideRecursive(bool bHide) {
    if (bHide) {
        if (GetSystem()) {
            GetSystem()->ReleaseFocusedControl(this, true);
        }
        ZGEOM::HideRecursive(true);
        m_dwControlStyle &= ~CONTROLSTYLE_VISIBLE;
    } else {
        ZGEOM::HideRecursive(false);
        m_dwControlStyle |= CONTROLSTYLE_VISIBLE;
    }
}

// 0x00209dec: ZCONTROL::GrabFocus (64 bytes)
void ZCONTROL::GrabFocus() {
    GetSystem()->SetFocusedControl(this);
}

inline ZCONTROL *ZCONTROL::ResolveFocus(REF rControl, EFocusMove direction) {
    ZCONTROL *pNext = static_cast<ZCONTROL *>(RefToPtr(rControl));
    if (pNext && pNext != this && (pNext->m_dwControlStyle & CONTROLSTYLE_DISABLED)) {
        pNext = pNext->GetNextFocus(direction);
    }
    return pNext;
}

// 0x00209e2c: ZCONTROL::GetNextFocus (380 bytes)
ZCONTROL *ZCONTROL::GetNextFocus(EFocusMove eFocusMove) {
    ZCONTROL *pNext = 0;
    switch (eFocusMove) {
    case Whatever:
        pNext = GetNextFocus(Down);
        if (!pNext)
            pNext = GetNextFocus(Right);
        if (!pNext)
            pNext = GetNextFocus(Up);
        if (!pNext)
            pNext = GetNextFocus(Left);
        break;
    case Left:
        pNext = ResolveFocus(m_rLeftControl, Left);
        break;
    case Right:
        pNext = ResolveFocus(m_rRightControl, Right);
        break;
    case Up:
        pNext = ResolveFocus(m_rUpControl, Up);
        break;
    case Down:
        pNext = ResolveFocus(m_rDownControl, Down);
        break;
    }
    return pNext;
}

// 0x00209fa8: ZCONTROL::SetNextFocus (132 bytes)
void ZCONTROL::SetNextFocus(ZCONTROL *pNext, EFocusMove eFocusMove) {
#if !defined(OPENBLOOD_TARGET_PS2)
    // Laying out a menu can leave a focus direction unset; the original assumes
    // every direction points at a control.
    if (!pNext) {
        return;
    }
#endif
    switch (eFocusMove) {
    case Whatever:
        break;
    case Left:
        m_rLeftControl = pNext->GetRef();
        break;
    case Right:
        m_rRightControl = pNext->GetRef();
        break;
    case Up:
        m_rUpControl = pNext->GetRef();
        break;
    case Down:
        m_rDownControl = pNext->GetRef();
        break;
    }
}

// 0x0020a02c: ZCONTROL::HideNonStateObject (212 bytes)
void ZCONTROL::HideNonStateObject(uint32 dwState, ZBaseGeom *pBase) {
    if (IsWinObj(pBase)) {
        ZWINOBJ *pObj = static_cast<ZWINOBJ *>(pBase->m_pExtraGeom);
        if (pObj->m_dwType & dwState) {
            pObj->Hide(false);
        } else {
            pObj->Hide(true);
        }
        if (pObj->m_dwType & (1 << ZWINOBJ::TYPE_Background)) {
            pObj->Hide(false);
        }
    }
}

// 0x0020a100: ZCONTROL::SetState (200 bytes)
void ZCONTROL::SetState(uint32 dwState) {
    if (m_dwControlState == dwState) {
        return;
    }
    if (GetSystem()) {
        GetSystem()->Notify(ZWN_STATECHANGED, GetRef(), dwState, 0);
    }
    m_dwControlState = dwState;
    if (!(dwState & m_dwStates)) {
        dwState = CONTROLSTATE_NORMAL;
    }
    UpdateStateGraphics(dwState);
}

// 0x0020a1c8: ZCONTROL::UpdateStateGraphics (384 bytes)
void ZCONTROL::UpdateStateGraphics(uint32 dwState) {
    if (!m_dwControlStyle) {
        return;
    }
    if (m_bTextControl) {
        uint32 dwColor = 0xffff9988;
        switch (dwState) {
        case CONTROLSTATE_NORMAL:
            dwColor = m_dwNormalColor;
            break;
        case CONTROLSTATE_PUSHED:
            dwColor = m_dwPushColor;
            break;
        case CONTROLSTATE_HOVER:
            dwColor = m_dwHoverColor;
            break;
        case CONTROLSTATE_FOCUS:
            dwColor = m_dwFocusColor;
            break;
        case CONTROLSTATE_CHECKED:
            dwColor = m_dwCheckColor;
            break;
        case CONTROLSTATE_DISABLED:
            dwColor = m_dwDisabledColor;
            break;
        }
        for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
            if (IsGeomType<ZCHAROBJ>(pChild)) {
                ZWINOBJ *pObj = static_cast<ZWINOBJ *>(pChild->m_pExtraGeom);
                if (pObj->m_dwType != (1 << ZWINOBJ::TYPE_Background)) {
                    pObj->SetColor(dwColor);
                }
            } else {
                HideNonStateObject(dwState, pChild);
            }
        }
    } else {
        for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
            HideNonStateObject(dwState, pChild);
        }
    }
}

// 0x0020a348: ZCONTROL::MouseLeave (8 bytes)
void ZCONTROL::MouseLeave() {}

// 0x0020a350: ZCONTROL::MouseEnter (80 bytes)
void ZCONTROL::MouseEnter(bool bJustPushed) {
    if (m_dwControlState != CONTROLSTATE_DISABLED) {
        GrabFocus();
        SetState(CONTROLSTATE_FOCUS);
    }
}

// 0x0020a3a0: ZCONTROL::Push (96 bytes)
void ZCONTROL::Push(bool bFirst) {
    if (m_dwControlState != CONTROLSTATE_DISABLED) {
        SetState(CONTROLSTATE_PUSHED);
        GrabFocus();
        SetState(CONTROLSTATE_FOCUS);
    }
}

// 0x0020a400: ZCONTROL::Release (52 bytes)
void ZCONTROL::Release() {
    if (m_dwControlState != CONTROLSTATE_DISABLED) {
        SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x0020a434: ZCONTROL::Click (144 bytes)
void ZCONTROL::Click() {
    if (m_dwControlState != CONTROLSTATE_DISABLED) {
        GetSystem()->Notify(ZWM_COMMAND, GetControlId(), 0,
            static_cast<ZWINGROUP *>(RefToPtr(m_rOwner)));
    }
}

// 0x0020a4c4: ZCONTROL::OnSliderChange (8 bytes)
bool ZCONTROL::OnSliderChange(REF rSlider, uint32 iValue) { return false; }

// 0x0020a4cc: ZCONTROL::OnMouseMove (8 bytes)
bool ZCONTROL::OnMouseMove(float *vPosition) { return false; }

// 0x0020a4d4: ZCONTROL::OnCommand (8 bytes)
bool ZCONTROL::OnCommand(uint32 iCommand) { return false; }

// 0x0020a4dc: ZCONTROL::OnKeyPress (224 bytes)
bool ZCONTROL::OnKeyPress(uint32 lKey) {
    ZCONTROL *pNext = 0;
    switch (lKey) {
    case eZW_LEFT:
        pNext = GetNextFocus(Left);
        break;
    case eZW_DOWN:
        pNext = GetNextFocus(Down);
        break;
    case eZW_UP:
        pNext = GetNextFocus(Up);
        break;
    case eZW_RIGHT:
        pNext = GetNextFocus(Right);
        break;
    case eZW_SELECT:
    case eZW_SELECT2:
    case eZW_SELECT3:
    case eZW_SELECT4:
    case eZW_START:
    case eZW_L1:
    case eZW_R1:
    case eZW_CANCEL:
        break;
    }
    if (pNext) {
        GetSystem()->SetFocusedControl(pNext);
        g_pGameData->GetOSDSoundDef()->PlaySound(OSDSND_Scroll);
        g_pGameData->GetOSDSoundDef()->AllowSounds();
    }
    return false;
}

// 0x0020a5bc: ZCONTROL::OnKeyDown (52 bytes)
bool ZCONTROL::OnKeyDown(uint32 lKey) {
    if (lKey == eZW_SELECT) {
        Click();
        return true;
    }
    return false;
}

// 0x0020a5f0: ZCONTROL::OnKeyUp (8 bytes)
bool ZCONTROL::OnKeyUp(uint32 lKey) { return false; }

// 0x0020a5f8: ZCONTROL::OnKeyRepeat (8 bytes)
bool ZCONTROL::OnKeyRepeat(uint32 lKey) { return false; }

// 0x0020a600: ZCONTROL::OnFocusReceived (56 bytes)
bool ZCONTROL::OnFocusReceived(REF rPrevFocus) {
    if (!(m_dwControlStyle & CONTROLSTYLE_DISABLED)) {
        SetState(CONTROLSTATE_FOCUS);
    }
    return false;
}

// 0x0020a638: ZCONTROL::OnFocusLost (56 bytes)
bool ZCONTROL::OnFocusLost(REF rNextFocus) {
    if (!(m_dwControlStyle & CONTROLSTYLE_DISABLED)) {
        SetState(CONTROLSTATE_NORMAL);
    }
    return false;
}

// 0x0020a670: ZCONTROL::OnClick (40 bytes)
bool ZCONTROL::OnClick(float *vMousePos, REF rTarget) {
    Click();
    return true;
}

// 0x0020a698: ZCONTROL::OnFocusChanged (8 bytes)
bool ZCONTROL::OnFocusChanged(REF rNextFocus, REF rPrevFocus) { return false; }

// 0x0020a6a0: ZCONTROL::OnStateChanged (8 bytes)
bool ZCONTROL::OnStateChanged(REF rControl, uint32 dwNewState) { return false; }

// 0x0020a6a8: ZCONTROL::OnScrollbarChange (8 bytes)
bool ZCONTROL::OnScrollbarChange(REF rScrollbar, float fValue) { return false; }

// 0x0020a6b0: ZScrollbar::ZScrollbar (92 bytes)
ZScrollbar::ZScrollbar(const char *Name, ZBaseGeom *pBaseGeom) : ZCONTROL(Name, pBaseGeom) {
    m_dwMoveAxis = 1;
    m_fBarPos = 0;
    m_dwOffset = 0;
    m_v2MousePos[0] = 0;
    m_v2MousePos[1] = 0;
    m_rTop = 0;
    m_rBottom = 0;
    m_rSlider = 0;
    m_dwSize = 0;
    m_bTracking = false;
}

// 0x0020a70c: ZScrollbar::ClassInit2 (72 bytes)
void ZScrollbar::ClassInit2() {
    ZCONTROL::ClassInit2();
    SetSliderButton(m_rSlider);
    Update();
}

inline void ZScrollbar::CopyScrollbarSettings(ZScrollbar *copy) const {
    copy->m_dwMoveAxis = m_dwMoveAxis;
    copy->m_rTop = m_rTop;
    copy->m_rBottom = m_rBottom;
    copy->m_rSlider = m_rSlider;
    copy->m_fBarPos = m_fBarPos;
    copy->m_dwSize = m_dwSize;
    copy->m_dwOffset = m_dwOffset;
}

// 0x0020a754: ZScrollbar::Duplicate (96 bytes)
ZGEOM *ZScrollbar::Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive) {
    ZScrollbar *copy = static_cast<ZScrollbar *>(ZGROUP::Duplicate(DestGroup, DupName, Recursive));
    CopyScrollbarSettings(copy);
    return copy;
}

// 0x0020a7b4: ZScrollbar::DuplicateToResource (96 bytes)
ZGEOM *ZScrollbar::DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName, bool Recursive) {
    ZScrollbar *copy = static_cast<ZScrollbar *>(ZGROUP::DuplicateToResource(DestGroup, lGeomResourceId, DupName, Recursive));
    CopyScrollbarSettings(copy);
    return copy;
}

// 0x0020a814: ZScrollbar::OnMouseMove (296 bytes)
bool ZScrollbar::OnMouseMove(float *vPos) {
    if (!m_bTracking) {
        return false;
    }
    vPos[m_dwMoveAxis] = ZMinValue(vPos[m_dwMoveAxis],
        m_pBaseGeom->Pos()[m_dwMoveAxis] + static_cast<float>(m_dwSize));
    vPos[m_dwMoveAxis] = ZMaxValue(vPos[m_dwMoveAxis], m_pBaseGeom->Pos()[m_dwMoveAxis]);
    V2 vMouseDelta;
    v2sub(vMouseDelta, vPos, m_v2MousePos);
    m_v2MousePos[0] = vPos[0];
    m_v2MousePos[1] = vPos[1];
    UpdateBarPos(vMouseDelta[m_dwMoveAxis]);
    float fSize = static_cast<float>(m_dwSize);
    float fPos = m_fBarPos;
    float fVal = fPos / fSize;
    ZWINDOWS *pWindows = GetSystem();
    pWindows->Notify(ZWN_SCROLLBARCHANGE, GetRef(), fVal, 0);
    return true;
}

// 0x0020a93c: ZScrollbar::OnStateChanged (240 bytes)
bool ZScrollbar::OnStateChanged(REF rControl, uint32 dwNewState) {
    if (rControl == m_rSlider) {
        GetSystem()->GetMousePos(m_v2MousePos);
        GetSystem()->RemoveSubscriber(ZWM_MOUSEMOVE, 0, this);
        if (dwNewState == CONTROLSTATE_PUSHED) {
            m_bTracking = true;
            GetSystem()->AddSubscriber(ZWM_MOUSEMOVE, 0, this, 0.0f, true);
        } else {
            m_bTracking = false;
        }
        return true;
    }
    return false;
}

// 0x0020aa2c: ZScrollbar::SetPosition (92 bytes)
void ZScrollbar::SetPosition(float fPosition) {
    if (fPosition < 0.0f) {
        fPosition = 0.0f;
    } else {
        fPosition = ZMIN(fPosition, 1.0f);
    }
    m_fBarPos = m_dwSize * fPosition;
    Update();
}

// 0x0020aa88: ZScrollbar::GetPosition (32 bytes)
float ZScrollbar::GetPosition() {
    return m_fBarPos / m_dwSize;
}

// 0x0020aaa8: ZScrollbar::UpdateBarPos (88 bytes)
void ZScrollbar::UpdateBarPos(float fPos) {
    float fZero = 0.0f;
    if (fPos != fZero) {
        m_fBarPos = ZMAX(fZero, m_fBarPos + fPos);
        float fMax = static_cast<float>(m_dwSize);
        if (fMax < m_fBarPos) {
            m_fBarPos = fMax;
        }
        Update();
    }
}

// 0x0020ab00: ZScrollbar::Update (132 bytes)
void ZScrollbar::Update() {
    REF rSlider = m_rSlider;
    ZGEOM *pSlider = reinterpret_cast<ZGEOM *>(ZEventBuffer::Instance().ConvEventRefToPtr(rSlider));
    if (pSlider) {
        float vPos[2];
        pSlider->GetPos(vPos);
        vPos[m_dwMoveAxis] = m_fBarPos - m_dwOffset;
        pSlider->SetPos(vPos);
    }
}

// 0x0020ab84: ZScrollbar::SetBarSize (40 bytes)
void ZScrollbar::SetBarSize(int32 dwSize) {
    m_dwSize = dwSize;
    Update();
}

// 0x0020abac: ZScrollbar::SetMoveAxis (8 bytes)
void ZScrollbar::SetMoveAxis(int32 dwMoveAxis) {
    m_dwMoveAxis = dwMoveAxis;
}

// 0x0020abb4: ZScrollbar::SetSliderButton (224 bytes)
void ZScrollbar::SetSliderButton(REF rButton) {
    ZGEOM *pSlider = ZGEOM::RefToPtr(rButton);
    if (pSlider) {
        m_dwOffset = static_cast<int32>(pSlider->m_pBaseGeom->Size()[m_dwMoveAxis]);
    }
    GetSystem()->RemoveSubscriber(ZWN_STATECHANGED, m_rSlider, this);
    m_rSlider = rButton;
    GetSystem()->AddSubscriber(ZWN_STATECHANGED, m_rSlider, this, 10.0f, true);
}

// 0x0020ac94: __static_initialization_and_destruction_0 (608 bytes)

// 0x0020aef4: global constructors keyed to ZCONTROL::m_Id (28 bytes)

// 0x0020af10: global destructors keyed to ZCONTROL::m_Id (28 bytes)

// 0x0044c834: ZScrollbar::~ZScrollbar (36 bytes)
ZScrollbar::~ZScrollbar() {}

// 0x0044c858: ZScrollbar::~ZScrollbar (52 bytes)

// 0x0044c8e4: ZCONTROL::GetProperties (12 bytes)
const ZPropertyInfo &ZCONTROL::GetProperties() const {
    return Info;
}

// 0x0044c8f0: ZCONTROL::GetObjectId (12 bytes)
TypeID ZCONTROL::GetObjectId() const {
    return m_Id;
}

// 0x0044c8fc: ZCONTROL::GetObjectIdAndMask (28 bytes)
void ZCONTROL::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c918: ZCONTROL::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCONTROL::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c924: ZScrollbar::GetProperties (12 bytes)
const ZPropertyInfo &ZScrollbar::GetProperties() const {
    return Info;
}

// 0x0044c930: ZScrollbar::GetObjectId (12 bytes)
TypeID ZScrollbar::GetObjectId() const {
    return m_Id;
}

// 0x0044c93c: ZScrollbar::GetObjectIdAndMask (28 bytes)
void ZScrollbar::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c958: ZScrollbar::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZScrollbar::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c964: ZScrollbar::GetMoveAxis (8 bytes)
int32 ZScrollbar::GetMoveAxis() {
    return m_dwMoveAxis;
}

// 0x0044c96c: ZCONTROL::Enable (68 bytes)
void ZCONTROL::Enable() {
    if (m_dwControlState == CONTROLSTATE_DISABLED) {
        m_dwControlStyle &= ~CONTROLSTYLE_DISABLED;
        SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x0044c9b0: ZCONTROL::Disable (120 bytes)
void ZCONTROL::Disable() {
    if (m_dwControlState != CONTROLSTATE_DISABLED) {
        m_dwControlStyle |= CONTROLSTYLE_DISABLED;
        SetState(CONTROLSTATE_DISABLED);
        ZWINDOWS *system = GetSystem();
        if (system) {
            system->ReleaseFocusedControl(this, true);
        }
    }
}

// 0x0044ca28: ZCONTROL::SetControlId (8 bytes)
void ZCONTROL::SetControlId(int32 dwId) { m_dwId = dwId; }

// 0x0044ca30: ZCONTROL::GetControlId (8 bytes)
int32 ZCONTROL::GetControlId() { return m_dwId; }

// 0x0044ca38: ZGeomValidator<ZCONTROL>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCONTROL>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044ca4c: ZGeomValidator<ZScrollbar>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZScrollbar>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044ca60: ZFactoryProducer<ZCONTROL>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCONTROL>::Create(ZGEOMCLASSINFO &);

// 0x0044caa8: ZFactoryProducer<ZScrollbar>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZScrollbar>::Create(ZGEOMCLASSINFO &);

// 0x0044caf0: znew_placement<ZCONTROL, char const*, ZBaseGeom*> (48 bytes)
template ZCONTROL *znew_placement<ZCONTROL, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044cb20: znew_placement<ZScrollbar, char const*, ZBaseGeom*> (48 bytes)
template ZScrollbar *znew_placement<ZScrollbar, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


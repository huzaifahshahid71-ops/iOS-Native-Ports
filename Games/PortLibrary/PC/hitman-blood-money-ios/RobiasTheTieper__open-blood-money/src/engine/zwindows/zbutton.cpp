#include "engine/zwindows/zbutton.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/winsys.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/gui/osdsound.h"

TypeID ZBUTTON::m_Id = 0;
TypeID ZBUTTON::m_Mask = 0;
ZFactoryProducer<ZBUTTON> ZBUTTON_Producer(0x100033,
    ZGEOMCLASSINFO("ZBUTTON", sizeof(ZBUTTON), 0, 0x100033, 0, "ZCONTROL",
        ZGeomValidator<ZBUTTON>::SetTypeIDAndMask, &ZBUTTON::m_Id, &ZBUTTON::m_Mask));
ZGEOMCLASSINFO &ZBUTTON::m_OldClassInfo = ZBUTTON_Producer.m_Data;

// 0x0020916c: ZBUTTON::ZBUTTON (60 bytes)
ZBUTTON::ZBUTTON(const char *Name, ZBaseGeom *pBaseGeom) : ZCONTROL(Name, pBaseGeom) {
    m_dwButtonType = ZBT_NORMAL;
    m_dwButtonState = 1;
}

// 0x002091e4: ZBUTTON::GetInitialState (12 bytes)
void ZBUTTON::GetInitialState(EInitialState &initial_state) {
    ZDebugBreak();
}

// 0x002091f0: ZBUTTON::SetInitialState (32 bytes)
void ZBUTTON::SetInitialState(const EInitialState &initial_state) {
    switch (initial_state) {
    default:
    case INST_NORMAL:
        m_dwControlState = CONTROLSTATE_NORMAL;
        break;
    case INST_PUSHED:
        m_dwControlState = CONTROLSTATE_CHECKED;
        break;
    }
}

// 0x00209210: ZBUTTON::CopyData (64 bytes)
void ZBUTTON::CopyData(const ZGEOM *Source) {
    ZCONTROL::CopyData(Source);
    const ZBUTTON *source = static_cast<const ZBUTTON *>(Source);
    m_dwButtonType = source->m_dwButtonType;
    m_dwButtonState = source->m_dwButtonState;
}

// 0x00209250: ZBUTTON::ClassInit (20 bytes)
void ZBUTTON::ClassInit() {
    ZCONTROL::ClassInit();
}

// 0x00209264: ZBUTTON::Push (184 bytes)
void ZBUTTON::Push(bool bFirst) {
    if (m_dwControlState == CONTROLSTATE_DISABLED) {
        return;
    }
    if (m_dwButtonType != ZBT_CHECKBUTTON) {
        SetState(CONTROLSTATE_PUSHED);
    }
    GetSystem()->SetFocusedControl(this);
    GetSystem()->AddSubscriber(ZWM_KEYUP, _evdata(eZW_LBUTTON), this, 10.0f, true);
}

// 0x0020931c: ZBUTTON::OnKeyUp (84 bytes)
bool ZBUTTON::OnKeyUp(uint32 lKey) {
    if (lKey == eZW_LBUTTON && m_dwControlState == CONTROLSTATE_PUSHED) {
        SetState(CONTROLSTATE_NORMAL);
        return true;
    }
    return ZCONTROL::OnKeyUp(lKey);
}

// 0x00209370: ZBUTTON::Release (64 bytes)
void ZBUTTON::Release() {
    if (m_dwControlState != CONTROLSTATE_DISABLED && m_dwButtonType != ZBT_CHECKBUTTON) {
        SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x002093b0: ZBUTTON::OnMouseMove (44 bytes)
bool ZBUTTON::OnMouseMove(float *vPos) {
    if (m_dwControlState == CONTROLSTATE_DISABLED)
        return true;
    return ZCONTROL::OnMouseMove(vPos);
}

// 0x002093dc: ZBUTTON::MouseLeave (64 bytes)
void ZBUTTON::MouseLeave() {
    if (m_dwButtonType != ZBT_CHECKBUTTON && m_dwControlState != CONTROLSTATE_DISABLED && m_dwControlState != CONTROLSTATE_PUSHED) {
        ZCONTROL::MouseLeave();
    }
}

// 0x0020941c: ZBUTTON::MouseEnter (68 bytes)
void ZBUTTON::MouseEnter(bool bJustPushed) {
    if (m_dwButtonType != ZBT_CHECKBUTTON && m_dwControlState != CONTROLSTATE_DISABLED && m_dwControlState != CONTROLSTATE_PUSHED) {
        ZCONTROL::MouseEnter(bJustPushed);
    }
}

// 0x00209460: ZBUTTON::Click (328 bytes)
void ZBUTTON::Click() {
    if (m_dwControlState == CONTROLSTATE_DISABLED) {
        return;
    }
    M33 mMat = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    V3 vPos;
    vreset(vPos);
    if (m_dwButtonType == ZBT_CHECKBUTTON) {
        if (IsChecked()) {
            CheckButton(false);
        } else {
            CheckButton(true);
        }
    }
    ZCONTROL::Click();
    bool bNoButtonSound = CComRead(g_pEngineData->GetGlobalCom(), "bNoButtonSound");
    if (!bNoButtonSound) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Select);
    }
    g_pEngineData->GetGlobalCom()->RemoveVal("bNoButtonSound", 0);
}

// 0x002095a8: ZBUTTON::SetButtonType (8 bytes)
void ZBUTTON::SetButtonType(_ButtonTypes dwButtonType) {
    m_dwButtonType = dwButtonType;
}

// 0x002095b0: __static_initialization_and_destruction_0 (340 bytes)

// 0x00209704: global constructors keyed to ZBUTTON::m_Id (28 bytes)

// 0x00209720: global destructors keyed to ZBUTTON::m_Id (28 bytes)

// 0x0044c718: ZBUTTON::GetProperties (12 bytes)
const ZPropertyInfo &ZBUTTON::GetProperties() const {
    return Info;
}

// 0x0044c724: ZBUTTON::GetObjectId (12 bytes)
TypeID ZBUTTON::GetObjectId() const {
    return m_Id;
}

// 0x0044c730: ZBUTTON::GetObjectIdAndMask (28 bytes)
void ZBUTTON::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c74c: ZBUTTON::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBUTTON::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c758: ZBUTTON::CheckButton (64 bytes)
void ZBUTTON::CheckButton(bool bCheckClear) {
    if (bCheckClear) {
        SetState(CONTROLSTATE_CHECKED);
    } else {
        SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x0044c798: ZBUTTON::IsChecked (16 bytes)
bool ZBUTTON::IsChecked() {
    return (m_dwControlState & CONTROLSTATE_CHECKED) != 0;
}

// 0x0044c7a8: ZGeomValidator<ZBUTTON>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBUTTON>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c7bc: ZFactoryProducer<ZBUTTON>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBUTTON>::Create(ZGEOMCLASSINFO &);

// 0x0044c804: znew_placement<ZBUTTON, char const*, ZBaseGeom*> (48 bytes)
template ZBUTTON *znew_placement<ZBUTTON, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


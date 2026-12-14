#include "engine/zwindows/zslider.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/minmaxoperator.h"

TypeID ZSlider::m_Id = 0;
TypeID ZSlider::m_Mask = 0;
ZFactoryProducer<ZSlider> ZSlider_Producer(0x100034,
    ZGEOMCLASSINFO("ZSlider", sizeof(ZSlider), 0, 0x100034, 0, "ZCONTROL",
        ZGeomValidator<ZSlider>::SetTypeIDAndMask, &ZSlider::m_Id, &ZSlider::m_Mask));
ZGEOMCLASSINFO &ZSlider::m_OldClassInfo = ZSlider_Producer.m_Data;

// 0x00210f08: ZSlider::ZSlider (92 bytes)
ZSlider::ZSlider(const char *Name, ZBaseGeom *pBaseGeom)
    : ZCONTROL(Name, pBaseGeom),
      m_dwMin(0),
      m_dwMax(1),
      m_fSlidePos(0),
      m_rButton(0),
      m_rBackGround(0),
      m_rtExtraText(4, 0) {
    m_bTracking = false;
}

// 0x00210f64: ZSlider::~ZSlider (72 bytes)
ZSlider::~ZSlider() {}

// 0x00210fac: ZSlider::~ZSlider (76 bytes)

// 0x00210ff8: ZSlider::GetWidth (20 bytes)
void ZSlider::GetWidth(int32 &width) {
    width = static_cast<int32>(m_fSlideSize);
}

// 0x0021100c: ZSlider::SetWidth (16 bytes)
void ZSlider::SetWidth(const int32 &width) {
    m_fSlideSize = static_cast<float>(width);
}

// 0x0021101c: ZSlider::CopyData (56 bytes)
void ZSlider::CopyData(const ZGEOM *Source) {
    ZCONTROL::CopyData(Source);
    m_dwSteps = static_cast<const ZSlider *>(Source)->m_dwSteps;
}

// 0x00211054: ZSlider::ClassInit (372 bytes)
void ZSlider::ClassInit() {
    ZCONTROL::ClassInit();
    ZBaseGeom *pBase;
    if (!m_rButton) {
        for (pBase = m_pGroupFirst; ForGroupsCheck(pBase); pBase = pBase->Next()) {
            ZGEOM *pButton = pBase->m_pExtraGeom;
            if (IsGeomType<ZBUTTON>(pButton)) {
                m_rButton = pButton->GetRef();
                break;
            }
        }
    }
    for (pBase = m_pGroupLast; ForNotGroupsCheck(pBase); pBase = pBase->GetPrev()) {
        ZWINOBJ *pExtra = static_cast<ZWINOBJ *>(pBase->m_pExtraGeom);
        if (pExtra && IsGeomType<ZCUSTOMFRAME>(pExtra) && pExtra->GetType() == ZWINOBJ::TYPEMASK_Background) {
            m_rBackGround = pExtra->GetRef();
        }
    }
    if (m_rButton) {
        GetSystem()->AddSubscriber(ZWN_STATECHANGED, m_rButton, this, 10.0f, true);
    }
    SetSliderSize(m_fSlideSize);
}

// 0x002111c8: ZSlider::SetSliderSize (160 bytes)
void ZSlider::SetSliderSize(float fSliderSize) {
    m_fSlideSize = fSliderSize;
    if (m_rBackGround) {
        ZCUSTOMFRAME *pBackGround = static_cast<ZCUSTOMFRAME *>(ZGEOM::RefToPtr(m_rBackGround));
        int32 lWidth;
        int32 lHeight;
        pBackGround->GetOuterSize(lWidth, lHeight);
        pBackGround->SetOuterSize(static_cast<int32>(m_fSlideSize), lHeight);
    }
    SetSteps(m_dwSteps);
    SetValue(0, false);
}

// 0x00211268: ZSlider::OnStateChanged (444 bytes)
bool ZSlider::OnStateChanged(REF rControl, uint32 dwNewState) {
    if (rControl != m_rButton) {
        return false;
    }
    switch (dwNewState) {
    case CONTROLSTATE_PUSHED: {
        V2 vMousePos;
        GetSystem()->GetMousePos(vMousePos);
        m_bTracking = true;
        m_fMousePos = vMousePos[0];
    }
        // Starting a drag also subscribes the key handlers.
    case CONTROLSTATE_FOCUS:
        GetSystem()->AddSubscriber(ZWM_KEYDOWN | ZWM_KEYREPEAT, _evdata(eZW_LEFT), this, 10.0f, true);
        GetSystem()->AddSubscriber(ZWM_KEYDOWN | ZWM_KEYREPEAT, _evdata(eZW_RIGHT), this, 10.0f, true);
        break;
    case CONTROLSTATE_NORMAL:
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN | ZWM_KEYREPEAT, _evdata(eZW_LEFT), this);
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN | ZWM_KEYREPEAT, _evdata(eZW_RIGHT), this);
        if (m_bTracking) {
            m_bTracking = false;
            NotifyChange();
        }
        break;
    }
    return false;
}

// 0x00211424: ZSlider::OnMouseMove (200 bytes)
bool ZSlider::OnMouseMove(float *vPos) {
    REF rFocus = GetSystem()->GetFocusedControl()->GetRef();
    bool bResult = false;
    if (rFocus == m_rButton) {
        float fMouseDelta = (vPos[0] - m_fMousePos) / m_fSlideSize;
        float fStart = m_fSlidePos;
        UpdateSlidePos(fMouseDelta);
        m_fMousePos -= (fStart - m_fSlidePos) * m_fSlideSize;
        bResult = ZCONTROL::OnMouseMove(vPos);
    }
    return bResult;
}

// 0x002114ec: ZSlider::OnKeyPress (96 bytes)
bool ZSlider::OnKeyPress(uint32 lKey) {
    if (lKey == eZW_LEFT) {
        UpdateSlidePos(-m_fStepSize);
        return true;
    }
    if (lKey == eZW_RIGHT) {
        UpdateSlidePos(m_fStepSize);
        return true;
    }
    return ZCONTROL::OnKeyPress(lKey);
}

// 0x0021154c: ZSlider::SetSteps (48 bytes)
void ZSlider::SetSteps(int32 dwSteps) {
    m_dwSteps = dwSteps;
    m_fStepSize = 1.0f / (dwSteps - 1);
}

// 0x0021157c: ZSlider::GetValue (68 bytes)
int32 ZSlider::GetValue() {
    return static_cast<int32>(m_fSlidePos * (m_dwMax - m_dwMin) + m_dwMin + 0.0001220703125f);
}

// 0x002115c0: ZSlider::UpdateSlidePos (92 bytes)
void ZSlider::UpdateSlidePos(float fPos) {
    float fZero = 0.0f;
    if (fPos != fZero) {
        m_fSlidePos = ZMAX(fZero, m_fSlidePos + fPos);
        if (m_fSlidePos > 1.0f) {
            m_fSlidePos = 1.0f;
        }
        Update(true);
    }
}

// 0x0021161c: ZSlider::SetValue (120 bytes)
bool ZSlider::SetValue(int32 dwValue, bool bNotify) {
    if (dwValue < m_dwMin || dwValue > m_dwMax) {
        return false;
    }
    m_fSlidePos = static_cast<float>(dwValue - m_dwMin) / static_cast<float>(m_dwMax - m_dwMin);
    Update(bNotify);
    return true;
}

// 0x00211694: ZSlider::Update (184 bytes)
void ZSlider::Update(bool bNotify) {
    ZGEOM *pButton = RefToPtr(m_rButton);
    if (pButton) {
        float vPos[3];
        int iButtonPos = static_cast<int>(m_fSlidePos * (m_fSlideSize - m_dwButtonWidth));
        pButton->GetPos(vPos);
        float fButtonPos = static_cast<float>(iButtonPos);
        if (vPos[0] != fButtonPos) {
            vPos[0] = fButtonPos;
            pButton->SetPos(vPos);
            if (bNotify) {
                NotifyChange();
            }
        }
    }
}

// 0x0021174c: ZSlider::NotifyChange (136 bytes)
void ZSlider::NotifyChange() {
    GetSystem()->Notify(ZWN_SLIDERCHANGE, GetRef(), GetValue(),
        static_cast<ZWINGROUP *>(RefToPtr(m_rOwner)));
}

// 0x002117d4: ZSlider::SetState (160 bytes)
void ZSlider::SetState(uint32 dwState) {
    ZCONTROL::SetState(dwState);
    for (ZBaseGeom *pChild = m_pGroupFirst; ForGroupsCheck(pChild); pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZCONTROL>(pGeom)) {
            static_cast<ZCONTROL *>(pGeom)->SetState(dwState);
        }
    }
}

// 0x00211874: ZSlider::SetExtraText (284 bytes)
void ZSlider::SetExtraText(const char *szText) {
    if (&m_rtExtraText) {
        RefRun RRun;
        (&m_rtExtraText)->RunInitNxtRef(&RRun);
        REF rText = (&m_rtExtraText)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZCHAROBJ *pText = static_cast<ZCHAROBJ *>(RefToPtr(rText));
            if (pText && IsGeomType<ZCHAROBJ>(pText)) {
                if (szText[0] == '%') {
                    pText->SetText(szText + 1);
                } else {
                    pText->SetTextId("", szText);
                }
            } else {
                (&m_rtExtraText)->RunDelRef(&RRun);
            }
            rText = (&m_rtExtraText)->RunNxtRef(&RRun);
        }
    }
}

// 0x00211990: ZSlider::AddExtraText (48 bytes)
void ZSlider::AddExtraText(ZGEOM *pGeom) {
    m_rtExtraText.Add(pGeom->GetRef());
}

// 0x002119c0: ZSlider::ClearExtraText (24 bytes)
void ZSlider::ClearExtraText() {
    m_rtExtraText.Clear();
}

// 0x002119d8: __static_initialization_and_destruction_0 (340 bytes)

// 0x00211b2c: global constructors keyed to ZSlider::m_Id (28 bytes)

// 0x00211b48: global destructors keyed to ZSlider::m_Id (28 bytes)

// 0x0044d374: ZSlider::GetProperties (12 bytes)
const ZPropertyInfo &ZSlider::GetProperties() const {
    return Info;
}

// 0x0044d380: ZSlider::GetObjectId (12 bytes)
TypeID ZSlider::GetObjectId() const {
    return m_Id;
}

// 0x0044d38c: ZSlider::GetObjectIdAndMask (28 bytes)
void ZSlider::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d3a8: ZSlider::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSlider::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d3b4: ZSlider::SetRange (84 bytes)
void ZSlider::SetRange(int32 dwMin, int32 dwMax) {
    m_dwMax = dwMax;
    m_dwMin = dwMin;
    SetSteps(dwMax - dwMin + 1);
    Update(false);
}

template void ZGeomValidator<ZSlider>::SetTypeIDAndMask(TypeID Id, TypeID Mask);

// 0x0044d41c: ZFactoryProducer<ZSlider>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSlider>::Create(ZGEOMCLASSINFO &);

// 0x0044d464: znew_placement<ZSlider, char const*, ZBaseGeom*> (48 bytes)
template ZSlider *znew_placement<ZSlider, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


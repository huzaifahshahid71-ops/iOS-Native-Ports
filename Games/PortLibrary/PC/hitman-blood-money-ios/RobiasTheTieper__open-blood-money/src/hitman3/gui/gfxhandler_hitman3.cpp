#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/gui/gfxhandler_hitman3.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zpanel.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/shared/v3copy.h"

// Geometry resource and class ids used by CreateTextButton. GEOMRESOURCE_TEXTBUTTON
// is the four-character resource tag 'CBMR'; GEOMCLASS_HM3BUTTON and
// GEOMCLASS_CHAROBJ are the ZHM3Button and ZCHAROBJ class ids.
static const uint32 GEOMRESOURCE_TEXTBUTTON = 'CBMR';
static const uint32 GEOMCLASS_HM3BUTTON = 0x10042f;

TypeID CGfxHandlerHitman3::m_Id = 0;
TypeID CGfxHandlerHitman3::m_Mask = 0;
ZFactoryProducer<CGfxHandlerHitman3> CGfxHandlerHitman3_Producer(0x10041a,
    ZGEOMCLASSINFO("CGfxHandlerHitman3", sizeof(CGfxHandlerHitman3), 0, 0x10041a, 0, "ZWinGfxHandler",
        ZGeomValidator<CGfxHandlerHitman3>::SetTypeIDAndMask, &CGfxHandlerHitman3::m_Id, &CGfxHandlerHitman3::m_Mask));
ZGEOMCLASSINFO &CGfxHandlerHitman3::m_OldClassInfo = CGfxHandlerHitman3_Producer.m_Data;
TypeID ZHM3Button::m_Id = 0;
TypeID ZHM3Button::m_Mask = 0;
ZFactoryProducer<ZHM3Button> ZHM3Button_Producer(0x10042f,
    ZGEOMCLASSINFO("ZHM3Button", sizeof(ZHM3Button), 0, 0x10042f, 0, "ZBUTTON",
        ZGeomValidator<ZHM3Button>::SetTypeIDAndMask, &ZHM3Button::m_Id, &ZHM3Button::m_Mask));
ZGEOMCLASSINFO &ZHM3Button::m_OldClassInfo = ZHM3Button_Producer.m_Data;

// 0x003b7590: CGfxHandlerHitman3::CGfxHandlerHitman3 (52 bytes)
CGfxHandlerHitman3::CGfxHandlerHitman3(const char *szName, ZBaseGeom *pBaseGeom) : ZWinGfxHandler(szName, pBaseGeom) {
    m_rSelectButton = 0;
}

// 0x003b75c4: CGfxHandlerHitman3::~CGfxHandlerHitman3 (36 bytes)
CGfxHandlerHitman3::~CGfxHandlerHitman3() {}

// 0x003b761c: CGfxHandlerHitman3::CopyData (56 bytes)
void CGfxHandlerHitman3::CopyData(const ZGEOM *pSrc) {
    ZWinGfxHandler::CopyData(pSrc);
    m_rSelectionBar = static_cast<const CGfxHandlerHitman3 *>(pSrc)->m_rSelectionBar;
}

// 0x003b7654: CGfxHandlerHitman3::CreateTextButton (316 bytes)
ZBUTTON *CGfxHandlerHitman3::CreateTextButton(ZWINGROUP *pParent, const char *szTextId, uint32 lId, uint32 dwAlignment, uint32 lWidth, uint32 lHeight, int32 lXOffset) {
    ZHM3Button *pButton = static_cast<ZHM3Button *>(pParent->CreateResourceGeom("TextButton", GEOMRESOURCE_TEXTBUTTON, GEOMCLASS_HM3BUTTON, true));
    if (pButton) {
        ZCHAROBJ *pText = CreateText(pButton, szTextId, GEOMCLASS_CHAROBJ);
        pText->SetType(TEXTTYPE_BUTTON_LABEL);
        pText->SetAlignment(dwAlignment);
        pButton->SetDimensions(lWidth, lHeight, lXOffset);
        pButton->SetControlId(lId);
        pButton->DoInit();
        pButton->SetState(CONTROLSTATE_NORMAL);
    }
    return pButton;
}

// 0x003b7790: ZHM3Control::HM3CopyData (20 bytes)
void ZHM3Control::HM3CopyData(const ZHM3Control *pSource) {
    m_lWidth = pSource->m_lWidth;
    m_lHeight = pSource->m_lHeight;
}

// 0x003b77a4: ZHM3Control::GetSelectionFrame (84 bytes)
ZFRAME *ZHM3Control::GetSelectionFrame() const {
    ZCONTROL *p = GetBaseControl();
    CGfxHandlerHitman3 *pGfx = static_cast<CGfxHandlerHitman3 *>(p->GetSystem()->GetGfxHandler());
    ZFRAME *pFrame = static_cast<ZFRAME *>(ZGEOM::RefToPtr(pGfx->GetSelectionBar()));
    return pFrame;
}

// 0x003b77f8: ZHM3Control::GetStateColor (176 bytes)
uint32 ZHM3Control::GetStateColor(uint32 dwState) const {
    ZCONTROL *p = GetBaseControl();
    CGfxHandlerHitman3 *pGfx = static_cast<CGfxHandlerHitman3 *>(p->GetSystem()->GetGfxHandler());
    switch (dwState) {
    case CONTROLSTATE_NORMAL:
        return pGfx->GetNormalColor();
    case CONTROLSTATE_PUSHED:
        return pGfx->GetPushColor();
    case CONTROLSTATE_HOVER:
        return pGfx->GetHoverColor();
    case CONTROLSTATE_FOCUS:
        return pGfx->GetFocusColor();
    case CONTROLSTATE_CHECKED:
        return pGfx->GetCheckColor();
    case CONTROLSTATE_DISABLED:
        return pGfx->GetDisabledColor();
    }
    return 0xffff9988;
}

// 0x003b78a8: ZHM3Control::HM3UpdateStateGraphics (304 bytes)
void ZHM3Control::HM3UpdateStateGraphics(uint32 dwState) {
    ZCONTROL *p = GetBaseControl();
    ZFRAME *pSelectionFrame = GetSelectionFrame();
    if (pSelectionFrame) {
        pSelectionFrame->Hide(true);
    }
    uint32 dwColor = GetStateColor(dwState);
    for (ZBaseGeom *pGeom = p->m_pGroupFirst; pGeom; pGeom = pGeom->Next()) {
        if (IsGeomType<ZCHAROBJ>(pGeom)) {
            ZCHAROBJ *pObj = static_cast<ZCHAROBJ *>(pGeom->m_pExtraGeom);
            pObj->SetColor(dwColor);
        } else {
            p->HideNonStateObject(dwState, pGeom);
        }
    }
}

// 0x003b79d8: ZHM3Control::GetSubObject (164 bytes)
ZWINOBJ *ZHM3Control::GetSubObject() {
    ZCONTROL *p = GetBaseControl();
    for (ZBaseGeom *pGeom = p->m_pGroupFirst; pGeom; pGeom = pGeom->Next()) {
        if (IsWinObj(pGeom)) {
            return static_cast<ZWINOBJ *>(pGeom->m_pExtraGeom);
        }
    }
    return 0;
}

// 0x003b7a7c: ZHM3Control::CalcPosScale (424 bytes)
void ZHM3Control::CalcPosScale(ZCAMERA *pCamera, const float *m0, const float *p0, V3 &vPos, V3 &vScale, M33 &mMat) {
    float fViewport[4];
    mcpy(mMat, m0);
    CopyV3(vPos, p0);
    pCamera->GetViewport(fViewport);
    vPos[0] -= fViewport[2] * static_cast<float>(g_pSysInterface->m_lResolution[0] >> 1);
    vPos[1] -= fViewport[3] * static_cast<float>(g_pSysInterface->m_lResolution[1] >> 1);
    vPos[2] += 6.0f;
    V2 vObjScale = { 1.0f, 1.0f };
    ZWINOBJ *pWinObj = GetSubObject();
    float fScaleY = static_cast<float>(g_pSysInterface->m_lResolution[0]) * fViewport[2] / (static_cast<float>(g_pSysInterface->m_lResolution[1]) * fViewport[3]);
    float fPers = pCamera->Pers / vPos[2];
    // The original copied the sub-object's two-element scale with the engine's
    // three-element vector copy; the third write lands in the padding above the
    // frame slot and is never read.
    CopyV3(vObjScale, pWinObj->m_v2Scale);
    vScale[0] = vObjScale[0] / (static_cast<float>(g_pSysInterface->m_lResolution[0]) * fViewport[2] * fPers);
    vScale[2] = 1.0f;
    vScale[1] = -vObjScale[1] / (fViewport[3] * static_cast<float>(g_pSysInterface->m_lResolution[1]) * fPers * fScaleY);
}

// 0x003b7c24: ZHM3Control::GetHM3MouseColi (564 bytes)
void ZHM3Control::GetHM3MouseColi(SMouseColi *pColi, float *p0, float *m0) {
    V3 vPos;
    V3 p1;
    V3 vScale;
    M33 m1;
    V3 c0;
    V3 c1;

    const float *pBasePos = GetBaseControl()->m_pBaseGeom->m_vPos;
    vadd(p1, p0, pBasePos);
    float fBGScale = GetBaseControl()->GetSystem()->GetBgScale();
    float fWidth = static_cast<float>(m_lWidth) * fBGScale * 0.5f;
    float fHeight = static_cast<float>(m_lHeight) * 0.5f;
    CalcPosScale(pColi->pCamera, m0, p1, vPos, vScale, m1);
    float fLeft = vPos[0] + fWidth + static_cast<float>(m_lXOffset) * fBGScale;
    float fBottom = vPos[1] + fHeight;
    c0[0] = fLeft - fWidth;
    c0[1] = fBottom - fHeight;
    CopyV3(c1, c0);
    c1[0] = fLeft + fWidth;
    c1[1] = fBottom + fHeight * 2.0f;
    if (c0[0] < 0.0f && c1[0] > 0.0f && c0[1] < 0.0f && c1[1] > 0.0f && vPos[2] < pColi->vColi[2]) {
        pColi->rGeom = GetSubObject()->GetRef();
        CopyV3(pColi->vColi, GetBaseControl()->m_pBaseGeom->m_vPos);
    }
}

// 0x003b7e58: ZHM3Control::SetDimensions (208 bytes)
void ZHM3Control::SetDimensions(uint32 lWidth, uint32 lHeight, int32 lXOffset) {
    m_lWidth = lWidth;
    m_lHeight = lHeight;
    m_lXOffset = lXOffset;
    ZFRAME *frm = GetSelectionFrame();
    if (frm) {
        frm->SetSize(m_lWidth, m_lHeight);
        frm->SetPos(static_cast<float>(m_lXOffset) * GetBaseControl()->GetSystem()->GetBgScale(), 2.0f, 0.0f);
        frm->RecalcMaxMin();
    }
}

// 0x003b7f28: ZHM3Button::ZHM3Button (56 bytes)
ZHM3Button::ZHM3Button(const char *Name, ZBaseGeom *pBaseGeom) : ZBUTTON(Name, pBaseGeom) {}

// 0x003b7f60: ZHM3Button::CopyData (124 bytes)
void ZHM3Button::CopyData(const ZGEOM *pSource) {
    ZBUTTON::CopyData(pSource);
    if (IsGeomType<ZHM3Button>(pSource)) {
        HM3CopyData(static_cast<const ZHM3Button *>(pSource));
    }
}

// 0x003b7fdc: ZHM3Button::ClassInit (44 bytes)
void ZHM3Button::ClassInit() {
    ZBUTTON::ClassInit();
    m_dwStates = 0xab;
}

// 0x003b8008: ZHM3Button::ClassInit2 (44 bytes)
void ZHM3Button::ClassInit2() {
    ZBUTTON::ClassInit2();
    m_dwStates = 0xab;
}

// 0x003b8034: ZHM3Button::UpdateStateGraphics (56 bytes)
void ZHM3Button::UpdateStateGraphics(uint32 dwState) {
    if (!(m_dwControlStyle & CONTROLSTYLE_VISIBLE)) {
        return;
    }
    HM3UpdateStateGraphics(dwState);
}

// 0x003b806c: ZHM3Button::GetMouseColi (24 bytes)
void ZHM3Button::GetMouseColi(SMouseColi *pColi, float *p0, float *m0) {
    GetHM3MouseColi(pColi, p0, m0);
}

// 0x003b8084: __static_initialization_and_destruction_0 (608 bytes)

// 0x003b82e4: global constructors keyed to CGfxHandlerHitman3::m_Id (28 bytes)

// 0x003b8300: global destructors keyed to CGfxHandlerHitman3::m_Id (28 bytes)

// 0x0046aae0: ZHM3Button::~ZHM3Button (52 bytes)
ZHM3Button::~ZHM3Button() {}

// 0x0046ab14: ZHM3Button::~ZHM3Button (68 bytes)

// 0x0046ab58: CGfxHandlerHitman3::GetProperties (12 bytes)
const ZPropertyInfo &CGfxHandlerHitman3::GetProperties() const {
    return Info;
}

// 0x0046ab64: CGfxHandlerHitman3::GetObjectId (12 bytes)
TypeID CGfxHandlerHitman3::GetObjectId() const {
    return m_Id;
}

// 0x0046ab70: CGfxHandlerHitman3::GetObjectIdAndMask (28 bytes)
void CGfxHandlerHitman3::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046ab8c: CGfxHandlerHitman3::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *CGfxHandlerHitman3::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046ab98: ZHM3Button::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Button::GetProperties() const {
    return Info;
}

// 0x0046aba4: ZHM3Button::GetBaseControl (8 bytes)
ZCONTROL *ZHM3Button::GetBaseControl() const {
    return const_cast<ZHM3Button *>(this);
}

// 0x0046abac: non-virtual thunk to ZHM3Button::GetBaseControl() const (24 bytes)

// 0x0046abc4: ZHM3Button::GetObjectId (12 bytes)
TypeID ZHM3Button::GetObjectId() const {
    return m_Id;
}

// 0x0046abd0: ZHM3Button::GetObjectIdAndMask (28 bytes)
void ZHM3Button::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046abec: ZHM3Button::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3Button::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046abf8: ZGeomValidator<CGfxHandlerHitman3>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<CGfxHandlerHitman3>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046ac0c: ZGeomValidator<ZHM3Button>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3Button>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046ac20: ZFactoryProducer<CGfxHandlerHitman3>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<CGfxHandlerHitman3>::Create(ZGEOMCLASSINFO &);

// 0x0046ac68: ZFactoryProducer<ZHM3Button>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3Button>::Create(ZGEOMCLASSINFO &);

// 0x0046acb0: znew_placement<CGfxHandlerHitman3, char const*, ZBaseGeom*> (48 bytes)
template CGfxHandlerHitman3 *znew_placement<CGfxHandlerHitman3, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0046ace0: znew_placement<ZHM3Button, char const*, ZBaseGeom*> (48 bytes)
template ZHM3Button *znew_placement<ZHM3Button, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


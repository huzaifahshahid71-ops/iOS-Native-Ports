#include "openblood/zfactoryproducerpure.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zttfont.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zwindowspack.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/ccom.h"
#include "engine/shared/v3copy.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

TypeID ZCHAROBJ::m_Id = 0;
TypeID ZCHAROBJ::m_Mask = 0;
ZFactoryProducer<ZCHAROBJ> ZCHAROBJ_Producer(0x20002d,
    ZGEOMCLASSINFO("ZCHAROBJ", sizeof(ZCHAROBJ), 0, 0x20002d, 0, "ZWINOBJ",
        ZGeomValidator<ZCHAROBJ>::SetTypeIDAndMask, &ZCHAROBJ::m_Id, &ZCHAROBJ::m_Mask));
ZGEOMCLASSINFO &ZCHAROBJ::m_OldClassInfo = ZCHAROBJ_Producer.m_Data;
TypeID ZWINOBJ::m_Id = 0;
TypeID ZWINOBJ::m_Mask = 0;
ZFactoryProducer<ZWINOBJ> ZWINOBJ_Producer(0x20002c,
    ZGEOMCLASSINFO("ZWINOBJ", sizeof(ZWINOBJ), 0, 0x20002c, 0, "ZSTDOBJ",
        ZGeomValidator<ZWINOBJ>::SetTypeIDAndMask, &ZWINOBJ::m_Id, &ZWINOBJ::m_Mask));
ZGEOMCLASSINFO &ZWINOBJ::m_OldClassInfo = ZWINOBJ_Producer.m_Data;
TypeID ZWINGROUP::m_Id = 0;
TypeID ZWINGROUP::m_Mask = 0;
ZFactoryProducer<ZWINGROUP> ZWINGROUP_Producer(0x10002e,
    ZGEOMCLASSINFO("ZWINGROUP", sizeof(ZWINGROUP), 0, 0x10002e, 0, "ZGROUP",
        ZGeomValidator<ZWINGROUP>::SetTypeIDAndMask, &ZWINGROUP::m_Id, &ZWINGROUP::m_Mask));
ZGEOMCLASSINFO &ZWINGROUP::m_OldClassInfo = ZWINGROUP_Producer.m_Data;
TypeID ZFONT::m_Id = 0;
TypeID ZFONT::m_Mask = 0;
ZFactoryProducerPure<ZFONT> ZFONT_Producer(0x20002f,
    ZGEOMCLASSINFO("ZFONT", sizeof(ZFONT), 0, 0x20002f, 0, "ZWINOBJ",
        ZGeomValidator<ZFONT>::SetTypeIDAndMask, &ZFONT::m_Id, &ZFONT::m_Mask));
ZGEOMCLASSINFO &ZFONT::m_OldClassInfo = ZFONT_Producer.m_Data;
TypeID ZWINOBJSPRITEHOLDER::m_Id = 0;
TypeID ZWINOBJSPRITEHOLDER::m_Mask = 0;
ZFactoryProducer<ZWINOBJSPRITEHOLDER> ZWINOBJSPRITEHOLDER_Producer(0x8000049,
    ZGEOMCLASSINFO("ZWINOBJSPRITEHOLDER", sizeof(ZWINOBJSPRITEHOLDER), 0, 0x8000049, 0, "ZLIST",
        ZGeomValidator<ZWINOBJSPRITEHOLDER>::SetTypeIDAndMask, &ZWINOBJSPRITEHOLDER::m_Id, &ZWINOBJSPRITEHOLDER::m_Mask));
ZGEOMCLASSINFO &ZWINOBJSPRITEHOLDER::m_OldClassInfo = ZWINOBJSPRITEHOLDER_Producer.m_Data;

enum {
    DRAWBITS_DEFAULT = PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | PRIMDRAWMODE_CLAMP_V | PRIMDRAWMODE_CLAMP_U | 0x10,
    DRAWBITS_TRANS = PRIMDRAWMODE_TRANSPARENT,
    DRAWBITS_ADD = PRIMDRAWMODE_ADDITIVE,
    DRAWBITS_OPACITY = PRIMDRAWMODE_ALPHA_BLEND
};

enum { WINGROUP_CONTROL_RESET_MINMAX = 0x20000000 };

// 0x00201fd4: ZCHAROBJ::_GetFont (12 bytes)
void ZCHAROBJ::_GetFont(REF &p) {
    ZDebugBreak();
}

// 0x00201fe0: ZCHAROBJ::_SetFont (68 bytes)
void ZCHAROBJ::_SetFont(const REF &p) {
    char szDebugText[128];
    ZFONT *pFont = static_cast<ZFONT *>(RefToPtr(p));
    if (pFont) {
        SetFont(pFont);
    }
}

// 0x00202024: ZCHAROBJ::_GetColor (12 bytes)
void ZCHAROBJ::_GetColor(float (&)[3]) {
    ZDebugBreak();
}

// 0x00202030: ZCHAROBJ::_SetColor (140 bytes)
void ZCHAROBJ::_SetColor(const float (&p)[3]) {
    uint32 lRed = static_cast<int>(p[0] * 65535.99609375f) & 0xff0000;
    uint32 lGreen = static_cast<int>(p[1] * 255.99998474121094f) & 0xff00;
    uint32 lBlue = static_cast<int>(p[2] * 0.9999999403953552f) & 0xff;
    SetColor(lRed | lGreen | lBlue);
}

// 0x002020bc: ZWINOBJ::_GetType (12 bytes)
void ZWINOBJ::_GetType(EType &p) {
    ZDebugBreak();
}

// 0x002020c8: ZWINOBJ::_SetType (20 bytes)
void ZWINOBJ::_SetType(const EType &p) {
    m_dwType = 1 << p;
}

// 0x002020dc: ZWINOBJ::_GetDrawMode (12 bytes)
void ZWINOBJ::_GetDrawMode(EDrawMode &p) {
    p = static_cast<EDrawMode>(m_dwDrawMode);
}

// 0x002020e8: ZWINOBJ::_SetDrawMode (12 bytes)
void ZWINOBJ::_SetDrawMode(const EDrawMode &p) {
    m_dwDrawMode = p;
}

// 0x002020f4: ZWINOBJ::_GetAlignment (12 bytes)
void ZWINOBJ::_GetAlignment(EAlignment &p) {
    ZDebugBreak();
}

// 0x00202100: ZWINOBJ::_SetAlignment (176 bytes)
void ZWINOBJ::_SetAlignment(const EAlignment &p) {
    switch (p) {
    case ALIGNMENT_Top_Left:
        m_dwAlignment = ALIGNFLAG_TOP | ALIGNFLAG_LEFT;
        break;
    case ALIGNMENT_Top_Right:
        m_dwAlignment = ALIGNFLAG_TOP | ALIGNFLAG_RIGHT;
        break;
    case ALIGNMENT_Top_Center:
        m_dwAlignment = ALIGNFLAG_TOP | ALIGNFLAG_CENTER;
        break;
    case ALIGNMENT_Bottom_Left:
        m_dwAlignment = ALIGNFLAG_BOTTOM | ALIGNFLAG_LEFT;
        break;
    case ALIGNMENT_Bottom_Right:
        m_dwAlignment = ALIGNFLAG_BOTTOM | ALIGNFLAG_RIGHT;
        break;
    case ALIGNMENT_Bottom_Center:
        m_dwAlignment = ALIGNFLAG_BOTTOM | ALIGNFLAG_CENTER;
        break;
    case ALIGNMENT_Middle_Left:
        m_dwAlignment = ALIGNFLAG_MIDDLE | ALIGNFLAG_LEFT;
        break;
    case ALIGNMENT_Middle_Right:
        m_dwAlignment = ALIGNFLAG_MIDDLE | ALIGNFLAG_RIGHT;
        break;
    case ALIGNMENT_Middle_Center:
        m_dwAlignment = ALIGNFLAG_MIDDLE | ALIGNFLAG_CENTER;
        break;
    case ALIGNMENT_Left:
        m_dwAlignment = ALIGNFLAG_LEFT;
        break;
    case ALIGNMENT_Right:
        m_dwAlignment = ALIGNFLAG_RIGHT;
        break;
    case ALIGNMENT_Center:
        m_dwAlignment = ALIGNFLAG_CENTER;
        break;
    case ALIGNMENT_Top:
        m_dwAlignment = ALIGNFLAG_TOP;
        break;
    case ALIGNMENT_Bottom:
        m_dwAlignment = ALIGNFLAG_BOTTOM;
        break;
    case ALIGNMENT_Middle:
        m_dwAlignment = ALIGNFLAG_MIDDLE;
        break;
    case ALIGNMENT_None:
        m_dwAlignment = 0;
        break;
    }
}

// The priority is one byte and the constructor initializes every object to
// 16, so a restored value above that layer is clamped back to it.
enum { ZWINOBJ_MAX_PRIORITY = 16 };

// 0x002021b0: ZWINOBJ::PostLoad (28 bytes)
bool ZWINOBJ::PostLoad(ISerializerStream &stream) {
    if (m_iPriority > ZWINOBJ_MAX_PRIORITY)
        m_iPriority = ZWINOBJ_MAX_PRIORITY;
    return true;
}

// 0x002021cc: ZWINGROUP::ZWINGROUP (52 bytes)
ZWINGROUP::ZWINGROUP(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
    m_pSystem = 0;
}

// 0x00202234: ZWINGROUP::CopyData (20 bytes)
void ZWINGROUP::CopyData(const ZGEOM *Source) {
    ZGROUP::CopyData(Source);
}

// 0x00202248: ZWINGROUP::ClassInit (124 bytes)
void ZWINGROUP::ClassInit() {
    ZGROUP::ClassInit();
    M33 mAxisSwap = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    SetMat(mAxisSwap);
}

// 0x002022c4: ZWINGROUP::ClassCommand (92 bytes)
int32 ZWINGROUP::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_WND_MESSAGE) {
        ZWMEVENT *pEvent = static_cast<ZWMEVENT *>(pData);
        pEvent->Return = WndMessage(pEvent);
    } else {
        ZGEOM::ClassCommand(Msg, pData);
    }
    return 0;
}

// 0x00202320: ZWINGROUP::WndMessage (8 bytes)
bool ZWINGROUP::WndMessage(ZWMEVENT *pMsg) {
    return false;
}

// 0x00202328: ZWINGROUP::SetPos (288 bytes)
void ZWINGROUP::SetPos(const float *p0) {
    float vCurrent[3];
    GetPos(vCurrent);
    if (!vIsEqual(p0, vCurrent)) {
        ZGEOM::SetPos(p0);
        const ZBaseGeom *pBase = m_pBaseGeom;
        while (pBase) {
            if (IsWinObj(const_cast<ZBaseGeom *>(pBase))) {
                if (pBase->m_pExtraGeom) {
                    static_cast<ZWINOBJ *>(pBase->m_pExtraGeom)->m_bModified = true;
                }
            }
            RecurGetNext(&pBase);
        }
    }
}

// 0x00202448: ZWINGROUP::GetSystem (188 bytes)
ZWINDOWS *ZWINGROUP::GetSystem() {
    if (m_pSystem) {
        return m_pSystem;
    }
    if (IsGeomType<ZWINDOWS>(this)) {
        m_pSystem = static_cast<ZWINDOWS *>(this);
    } else if (IsGeomType<ZWINGROUP>(m_pBaseGeom->ParentGroup())) {
        m_pSystem = static_cast<ZWINGROUP *>(m_pBaseGeom->ParentGroup())->GetSystem();
    }
    return m_pSystem;
}

// 0x00202504: ZWINGROUP::GetMouseColi (348 bytes)
void ZWINGROUP::GetMouseColi(SMouseColi *pColi, float *p0, float *m0) {
    float vPos[3];
    float mMat[9];
    const float *vBasePos = m_pBaseGeom->m_vPos;
    vadd(vPos, p0, vBasePos);
    vmmul(vPos, m_pBaseGeom->m_mMat);
    mmmul(mMat, m0, m_pBaseGeom->m_mMat);
    for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (!(pChild->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))) {
            ZGEOM *pGeom = pChild->m_pExtraGeom;
            if (pGeom) {
                if (IsGeomType<ZWINGROUP>(pGeom)) {
                    ZWINGROUP *pGroup = static_cast<ZWINGROUP *>(pGeom);
                    if (!(pGroup->m_lGroupCon & GROUP_CONTROL_NO_RECURSION)) {
                        pGroup->GetMouseColi(pColi, vPos, mMat);
                    }
                } else if (IsGeomType<ZWINOBJ>(pGeom)) {
                    static_cast<ZWINOBJ *>(pGeom)->GetMouseColi(pColi, vPos, mMat);
                }
            }
        }
    }
}

// 0x00202660: ZWINGROUP::SetText (148 bytes)
void ZWINGROUP::SetText(const char *pszText) {
    for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZCHAROBJ>(pGeom)) {
            static_cast<ZCHAROBJ *>(pGeom)->SetText(pszText);
        }
    }
}

// 0x002026f4: ZWINGROUP::SetLineSpacing (140 bytes)
void ZWINGROUP::SetLineSpacing(int32 iLineSpace) {
    for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZCHAROBJ>(pGeom)) {
            static_cast<ZCHAROBJ *>(pGeom)->SetLineSpacing(iLineSpace);
        }
    }
}

// 0x00202780: ZWINGROUP::SetAlpha (148 bytes)
void ZWINGROUP::SetAlpha(int32 iAlpha) {
    for (ZBaseGeom *pChild = m_pGroupLast; ForNotGroupsCheck(pChild); pChild = pChild->GetPrev()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetAlpha(iAlpha);
        }
    }
}

// 0x00202814: ZWINOBJ::ZWINOBJ (192 bytes)
ZWINOBJ::ZWINOBJ(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom),
      m_dwFaceColor(0xffffffff),
      m_dwDrawMode(0),
      m_pSprites(0),
      m_iNumSprites(0),
      m_iNumSpriteArrays(0),
      m_pSpriteArrays(0),
      m_dwAlignment(ALIGNFLAG_TOP | ALIGNFLAG_LEFT),
      m_dwType(TYPEMASK_Background),
      m_dwAmount(0xff),
      m_bModified(false),
      m_bStaticSprites(false),
      m_bAnimateAlpha(false),
      m_bScalePS2_512_448(true) {
    m_v2Scale[1] = m_v2Scale[0] = 1.0f;
    m_vAlignmentOffset[0] = 0.0f;
    m_vAlignmentOffset[1] = 0.0f;
    zmath::vset(m_vLastCamPos, 1.0e38f, 1.0e38f, 1.0e38f);
    m_iPriority = 16;
}

// 0x002028d4: ZWINOBJ::ZWINOBJ (192 bytes)

// 0x00202994: ZWINOBJ::~ZWINOBJ (56 bytes)
ZWINOBJ::~ZWINOBJ() { RemoveGeometry(); }

// 0x002029cc: ZWINOBJ::~ZWINOBJ (56 bytes)

// 0x00202a04: ZWINOBJ::~ZWINOBJ (60 bytes)

// 0x00202a40: ZWINOBJ::Hide (80 bytes)
void ZWINOBJ::Hide(bool bHide) {
    g_pEngineData->UnlockMinMax();
    ZGEOM::Hide(bHide);
    g_pEngineData->LockMinMax();
}

// 0x00202a90: ZWINOBJ::CopyData (636 bytes)
void ZWINOBJ::CopyData(const ZGEOM *pSource) {
    ZGEOM::CopyData(pSource);
    if (!IsGeomType<ZWINOBJ>(pSource))
        return;
    RemoveGeometry();
    const ZWINOBJ *pSrc = static_cast<const ZWINOBJ *>(pSource);
    m_dwFaceColor = pSrc->m_dwFaceColor;
    v2copy(m_v2Scale, pSrc->m_v2Scale);
    m_dwType = pSrc->m_dwType;
    m_dwDrawMode = pSrc->m_dwDrawMode;
    m_dwAmount = pSrc->m_dwAmount;
    m_dwAlignment = pSrc->m_dwAlignment;
    v2copy(m_vAlignmentOffset, pSrc->m_vAlignmentOffset);
    m_pSprites = pSrc->m_pSprites;
    if (!pSrc->m_bStaticSprites) {
        if (pSrc->m_pSprites) {
            m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayUV(m_iNumSprites);
            memcpy(m_pSprites, pSrc->m_pSprites, m_iNumSprites * sizeof(SSpriteArrayElementUV));
        }
    }
    m_bStaticSprites = pSrc->m_bStaticSprites;
    if (pSrc->m_pSpriteArrays) {
        m_iNumSpriteArrays = pSrc->m_iNumSpriteArrays;
        m_pPrims = g_pRenderDll->m_pPrimControl->AllocPrimList(m_iNumSpriteArrays);
        m_pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(m_iNumSpriteArrays);
        for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
            int32 iSprite = pSrc->m_pSpriteArrays[i].pSpritesUV - pSrc->m_pSprites;
            m_pSpriteArrays[i].pSpritesUV = &m_pSprites[iSprite];
            m_pSpriteArrays[i].lNumSprites = pSrc->m_pSpriteArrays[i].lNumSprites;
            SPrimSpritesArray *pPrim = static_cast<SPrimSpritesArray *>(
                const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pSrc->m_pPrims[i])));
            m_pPrims[i] = CreateSpriteArray(pPrim->lTextureId, pPrim->lDrawMode, SPRITETYPE_ARRAY_UV);
        }
    }
    vreset(m_vLastCamPos);
    mreset(m_mCache);
    vreset(m_vCache);
    vreset(m_vCacheScale);
}

// 0x00202d0c: ZWINOBJ::LoadInit (36 bytes)
void ZWINOBJ::LoadInit() {
    SetDrawing();
}

// 0x00202d30: ZWINOBJ::ClassInit (132 bytes)
void ZWINOBJ::ClassInit() {
    ZSTDOBJ::ClassInit();
    M33 mAxisSwap = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    SetMat(mAxisSwap);
    LoadInit();
}

// 0x00202db4: ZWINOBJ::LoadSaveGeometry (40 bytes)
void ZWINOBJ::LoadSaveGeometry(ISerializerStream &stream, const bool saving) {
    if (!saving) {
        m_pSprites = 0;
        m_pSpriteArrays = 0;
        m_pPrims = 0;
        m_iNumSprites = 0;
        m_iNumSpriteArrays = 0;
    }
}

// 0x00202ddc: ZWINOBJ::LoadSave (184 bytes)
void ZWINOBJ::LoadSave(ISerializerStream &stream, const bool saving) {
    ZGEOM::LoadSave(stream, saving);
    if (saving) {
        bool b = m_bStaticSprites;
        stream.Exchange("m_bStaticSprites", b);
    } else {
        bool b;
        stream.Exchange("m_bStaticSprites", b);
        m_bStaticSprites = b;
    }
    LoadSaveGeometry(stream, saving);
}

// 0x00202e94: ZWINOBJSPRITEHOLDER::ZWINOBJSPRITEHOLDER (200 bytes)
ZWINOBJSPRITEHOLDER::ZWINOBJSPRITEHOLDER(const char *pName, ZBaseGeom *pBaseGeom)
    : ZLIST(pName, pBaseGeom) {
    ZGEOM *pObject = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rWINOBJSPRITEHOLDER"));
    if (pObject && pObject != this)
        ZDebugBreak();
    g_pEngineData->GetSceneCom()->SetVal("rWINOBJSPRITEHOLDER", GetRef(), CCOM_TYPE_REF);
}

// 0x00202f5c: ZWINOBJSPRITEHOLDER::GetFreeSpriteArraysList (112 bytes)
REFTAB *ZWINOBJSPRITEHOLDER::GetFreeSpriteArraysList() {
    REF rHolder = CComRead(g_pEngineData->GetSceneCom(), "rWINOBJSPRITEHOLDER");
    ZWINOBJSPRITEHOLDER *pHolder = static_cast<ZWINOBJSPRITEHOLDER *>(ZGEOM::RefToPtr(rHolder));
    if (!rHolder) {
        ZDebugBreak();
    }
    return pHolder ? &pHolder->m_rtFreeSpriteArrays : 0;
}

// 0x00202fcc: ZWINOBJ::RemoveGeometry (316 bytes)
void ZWINOBJ::RemoveGeometry() {
    m_bModified = false;
    if (m_pSprites) {
        if (!m_bStaticSprites) {
            g_pRenderDll->m_pPrimControl->FreeSpriteArrayUV(m_pSprites, m_iNumSprites);
            m_pSprites = 0;
            m_iNumSprites = 0;
        }
    }
    if (m_pPrims) {
        if (!m_bStaticSprites) {
            for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
                if (ZWINOBJSPRITEHOLDER::GetFreeSpriteArraysList()) {
                    FreeSpriteArray(m_pPrims[i]);
                }
            }
            g_pRenderDll->m_pPrimControl->FreePrimList(m_pPrims, m_iNumSpriteArrays);
            m_pPrims = 0;
        }
    }
    if (m_pSpriteArrays) {
        if (!m_bStaticSprites) {
            g_pRenderDll->m_pPrimControl->FreeSpriteArrays(m_pSpriteArrays, m_iNumSpriteArrays);
            m_pSpriteArrays = 0;
            m_iNumSpriteArrays = 0;
        }
    }
}

// 0x00203108: ZWINOBJ::SetPrim (100 bytes)
void ZWINOBJ::SetPrim(uint32 iPrim) {
    for (int i = 0; i < m_iNumSpriteArrays; i++) {
        m_pPrims[i] = iPrim;
    }
    m_bModified = true;
    RecalcMaxMin();
}

// 0x0020316c: ZWINOBJ::CreateSpriteArray (300 bytes)
// The prim field writes follow the original's store schedule, which the
// pinned compiler reproduces only from this order.
uint32 ZWINOBJ::CreateSpriteArray(uint32 lTextureId, uint32 lDrawMode, SPRITETYPE lSpriteType) {
    REFTAB *pFreeSpriteArrays = ZWINOBJSPRITEHOLDER::GetFreeSpriteArraysList();
    if (pFreeSpriteArrays) {
        RefRun run;
        pFreeSpriteArrays->RunInitNxtRef(&run);
        REF r = pFreeSpriteArrays->RunNxtRef(&run);
        while (run._RunPtr) {
            SPrimSpritesArray *pPrim = static_cast<SPrimSpritesArray *>(
                const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(r)));
            if (!pPrim->lDrawEntryId) {
                pPrim->lNextPrim = 0;
                pPrim->lType = 2;
                pPrim->lSpriteType = lSpriteType;
                pPrim->lTextureId = lTextureId;
                pPrim->lDrawMode = lDrawMode;
                pPrim->lPackType = 1;
                pPrim->lDrawEntryId = 0;
                pFreeSpriteArrays->RunDelRef(&run);
                return r;
            }
            r = pFreeSpriteArrays->RunNxtRef(&run);
        }
    }
    return g_pRenderDll->m_pPrimControl->CreateSpriteArray(lTextureId, lDrawMode, lSpriteType, 0);
}

// 0x00203298: ZWINOBJ::FreeSpriteArray (56 bytes)
void ZWINOBJ::FreeSpriteArray(uint32 iPrimId) {
    ZWINOBJSPRITEHOLDER::GetFreeSpriteArraysList()->Add(iPrimId);
}

// 0x002032d0: ZWINOBJ::SetColor (208 bytes)
void ZWINOBJ::SetColor(uint32 lColor, bool bUseAlpha) {
    if (bUseAlpha) {
        if (lColor == m_dwFaceColor) {
            return;
        }
        m_dwFaceColor = lColor;
        m_dwAmount = lColor >> 24;
    } else {
        if ((lColor & 0xffffff) == (m_dwFaceColor & 0xffffff)) {
            return;
        }
        m_dwFaceColor = lColor | (static_cast<uint32>(m_dwAmount) << 24);
    }
    if (m_pSprites) {
        for (uint32 i = 0; i < m_iNumSprites; i++) {
            g_pRenderDll->m_pPrimControl->ColorUTOIU(&m_pSprites[i].lColor, &m_dwFaceColor);
        }
    }
}

// 0x002033a0: ZWINOBJ::SetColor (172 bytes)
void ZWINOBJ::SetColor(uint32 lColor) {
    if ((lColor & 0xffffff) != (m_dwFaceColor & 0xffffff)) {
        m_dwFaceColor = lColor | (static_cast<uint32>(m_dwAmount) << 24);
        if (m_pSprites) {
            for (uint32 i = 0; i < m_iNumSprites; i++) {
                g_pRenderDll->m_pPrimControl->ColorUTOIU(&m_pSprites[i].lColor, &m_dwFaceColor);
            }
        }
    }
}

// 0x0020344c: ZWINOBJ::SetAlpha (260 bytes)
void ZWINOBJ::SetAlpha(uint8 lAlpha) {
    if (lAlpha == 255) {
        if (m_dwDrawMode & DRAWBITS_TRANS) {
            SetDrawMode(m_dwDrawMode & ~DRAWBITS_TRANS, -1);
        }
    } else {
        if (!(m_dwDrawMode & DRAWBITS_TRANS)) {
            SetDrawMode(m_dwDrawMode | DRAWBITS_TRANS, -1);
        }
    }
    m_dwAmount = lAlpha;
    m_dwFaceColor = (m_dwFaceColor & 0xffffff) | (static_cast<uint32>(lAlpha) << 24);
    if (m_pSprites) {
        for (uint32 i = 0; i < m_iNumSprites; i++) {
            g_pRenderDll->m_pPrimControl->ColorUTOIU(&m_pSprites[i].lColor, &m_dwFaceColor);
        }
    }
}

// 0x00203550: ZWINOBJ::SetColor (140 bytes)
void ZWINOBJ::SetColor(const float *v3Color) {
    uint32 lRed = static_cast<int>(v3Color[0] * 65535.99609375f) & 0xff0000;
    uint32 lGreen = static_cast<int>(v3Color[1] * 255.99998474121094f) & 0xff00;
    uint32 lBlue = static_cast<int>(v3Color[2] * 0.9999999403953552f) & 0xff;
    SetColor(lRed | lGreen | lBlue);
}

// 0x002035dc: ZWINOBJ::CalcDrawMode (112 bytes)
uint32 ZWINOBJ::CalcDrawMode(int32 dwDrawMode, int32 dwAmount) const {
    char szDebugText[128];
    uint32 dwDrawBits = DRAWBITS_DEFAULT;
    switch (dwDrawMode) {
    case DRAWMODE_NORMAL:
        break;
    case DRAWMODE_ADD:
        dwDrawBits = DRAWBITS_DEFAULT | DRAWBITS_ADD;
        break;
    case DRAWMODE_SUB:
        ZDebugBreak();
        break;
    case DRAWMODE_TRANS:
        dwDrawBits = DRAWBITS_DEFAULT | DRAWBITS_TRANS;
        break;
    case DRAWMODE_MUL:
        ZDebugBreak();
        break;
    case DRAWMODE_OPACITY:
        dwDrawBits = DRAWBITS_DEFAULT | DRAWBITS_OPACITY;
        break;
    case DRAWMODE_HARDOPACITY:
        dwDrawBits = DRAWBITS_DEFAULT | DRAWBITS_OPACITY | DRAWBITS_TRANS;
        break;
    }
    return dwDrawBits;
}

// 0x0020364c: ZWINOBJ::SetDrawing (68 bytes)
void ZWINOBJ::SetDrawing() {
    SetDrawMode(GetDrawMode(), -1);
}

// 0x00203690: ZWINOBJ::GetDrawMode (60 bytes)
uint32 ZWINOBJ::GetDrawMode() const {
    if (m_dwDrawMode > 6) {
        return m_dwDrawMode;
    }
    return CalcDrawMode(m_dwDrawMode, m_dwAmount);
}

// 0x002036cc: ZWINOBJ::SetDrawMode (184 bytes)
void ZWINOBJ::SetDrawMode(uint32 mode, int32 pctval) {
    m_dwDrawMode = mode;
    if (pctval != -1) {
        m_dwDrawMode |= DRAWBITS_TRANS;
    }
    if (m_pSpriteArrays) {
        for (uint32 i = 0; i < m_iNumSpriteArrays; ++i) {
            SPrimSpritesArray *pPrim = static_cast<SPrimSpritesArray *>(
                const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_pPrims[i])));
            if (pPrim) {
                if (pPrim->lDrawMode & 0x10) {
                    m_dwDrawMode |= PRIMDRAWMODE_CLAMP_U | PRIMDRAWMODE_CLAMP_V;
                }
                pPrim->lDrawMode = m_dwDrawMode;
            }
        }
    }
}

// 0x00203784: ZWINOBJ::SetPos (132 bytes)
void ZWINOBJ::SetPos(const float *p0) {
    if (!vIsEqual(p0, m_pBaseGeom->m_vPos)) {
        ZGEOM::SetPos(p0);
        m_bModified = true;
    }
}

// 0x00203808: ZWINOBJ::SetMat (92 bytes)
void ZWINOBJ::SetMat(const float *m0) {
    if (memcmp(m0, m_pBaseGeom->m_mMat, sizeof(m_pBaseGeom->m_mMat)) != 0) {
        ZGEOM::SetMat(m0);
        m_bModified = true;
    }
}

// 0x00203864: ZWINOBJ::SetScale (100 bytes)
void ZWINOBJ::SetScale(float *v2Scale, bool bMakeUnique) {
    if (m_v2Scale[0] != v2Scale[0] || m_v2Scale[1] != v2Scale[1]) {
        v2copy(m_v2Scale, v2Scale);
        m_bModified = true;
        RecalcMaxMin();
    }
}

// 0x002038c8: ZWINOBJ::SetAlignment (76 bytes)
void ZWINOBJ::SetAlignment(uint8 dwAlignment) {
    if (m_dwAlignment != dwAlignment) {
        m_dwAlignment = dwAlignment;
        RecalcMaxMin();
        m_bModified = true;
    }
}

// 0x00203914: ZWINOBJ::CalcCenSize (988 bytes)
void ZWINOBJ::CalcCenSize() {
    ZSTDOBJ::CalcCenSize();
    V3 vCen;
    V3 vSize;
    if (m_pSpriteArrays) {
        V3 Max = { -1.0e38f, -1.0e38f, -1.0e38f };
        V3 Min = { 1.0e38f, 1.0e38f, 1.0e38f };
        for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
            SSpriteArray *pArray = &m_pSpriteArrays[i];
            SSpriteArrayElementUV *pSprite = pArray->pSpritesUV;
            for (uint32 j = 0; j < pArray->lNumSprites; j++, pSprite++) {
                V3 v0;
                V3 vScale;
                v0[2] = 0.0f;
                vScale[0] = pSprite->fScale[0] * 0.5f;
                vScale[1] = pSprite->fScale[1] * 0.5f;
                vScale[2] = 0.0f;
                v2sub(v0, pSprite->p, vScale);
                vmin(Min, v0);
                v2add(v0, pSprite->p, vScale);
                vmax(Max, v0);
            }
        }
        vsub(vSize, Max, Min);
        vadd(vCen, Max, Min);
        vCen[1] = -vCen[1];
        vCen[0] = vCen[0] * m_v2Scale[0] * 0.5f;
        vCen[1] = vCen[1] * m_v2Scale[1] * 0.5f;
        vSize[0] = vSize[0] * m_v2Scale[0] * 0.5f;
        vSize[1] = vSize[1] * m_v2Scale[1] * 0.5f;
    } else {
        GetCen(vCen);
        GetSize(vSize);
        vCen[0] *= m_v2Scale[0];
        vCen[1] *= m_v2Scale[1];
        vSize[0] = 0.0f;
        vSize[1] = 0.0f;
    }
    SetCen(vCen);
    SetSize(vSize);
    SetRadius(vlen(vSize) + 1.0f);
    m_vAlignmentOffset[0] = 0.0f;
    m_vAlignmentOffset[1] = 0.0f;
    if (m_dwAlignment & ALIGNFLAG_HORIZONTAL) {
        float f = -vCen[0];
        if (m_dwAlignment & ALIGNFLAG_LEFT)
            f += m_pBaseGeom->m_vSize[0] + 0.0001220703125f;
        else if (m_dwAlignment & ALIGNFLAG_RIGHT)
            f -= m_pBaseGeom->m_vSize[0] + 0.0001220703125f;
        m_vAlignmentOffset[0] = FFloor(f);
    }
    if (m_dwAlignment & ALIGNFLAG_VERTICAL) {
        float f = -vCen[1];
        if (m_dwAlignment & ALIGNFLAG_TOP)
            f += m_pBaseGeom->m_vSize[1] + 0.0001220703125f;
        if (m_dwAlignment & ALIGNFLAG_BOTTOM)
            f -= m_pBaseGeom->m_vSize[1] + 0.0001220703125f;
        m_vAlignmentOffset[1] = FFloor(f);
    }
    v2add(vCen, m_vAlignmentOffset);
    m_bModified = true;
}

// 0x00203cf0: ZWINGROUP::CalcRealCenSize (788 bytes)
void ZWINGROUP::CalcRealCenSize(float *vCen, float *vSize) const {
    V3 vMin;
    V3 vMax;
    zmath::vset(vMin, 1.0e38f, 1.0e38f, 1.0e38f);
    zmath::vset(vMax, -1.0e38f, -1.0e38f, -1.0e38f);
    for (ZBaseGeom *p = m_pGroupFirst; p; p = p->Next()) {
        if (p->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))
            continue;
        V3 v0;
        V3 v1;
        if (IsGeomType<ZWINGROUP>(p)) {
            V3 c0;
            V3 s0;
            static_cast<ZWINGROUP *>(p->m_pExtraGeom)->CalcRealCenSize(c0, s0);
            vsub(v0, c0, s0);
            vadd(v1, c0, s0);
        } else {
            vsub(v0, p->m_vCen, p->m_vSize);
            vadd(v1, p->m_vCen, p->m_vSize);
            if (IsWinObj(p)) {
                ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(p->m_pExtraGeom);
                v2add(v0, pWinObj->m_vAlignmentOffset);
                v2add(v1, pWinObj->m_vAlignmentOffset);
            }
        }
        vadd(v0, v0, p->m_vPos);
        vadd(v1, v1, p->m_vPos);
        vmin(vMin, v0);
        vmax(vMax, v1);
    }
    vadd(vCen, vMax, vMin);
    vsub(vSize, vMax, vMin);
    vscalar(vCen, 0.5f);
    vscalar(vSize, 0.5f);
}

// 0x00204004: ZWINOBJ::CalcPosScale (632 bytes)
OBM_FN void ZWINOBJ::CalcPosScale(ZCameraSpace *pCameraSpace, const float *m0, const float *p0,
    V3 &vPos, V3 &vScale, M33 &mMat, ZDrawBuffer *pDrawBuffer) {
    float fViewport[4];
    int32 iX;
    int32 iY;
    V3 vAlignmentScaled;
    float fXW;
    float fYW;
    float fScaleY;
    float fPers;

    mcpy(mMat, m0);
    CopyV3(vPos, p0);
    pCameraSpace->GetViewport(fViewport);
    if (pDrawBuffer) {
        iX = pDrawBuffer->GetSizeX();
        iY = pDrawBuffer->GetSizeY();
    } else {
        iX = g_pSysInterface->m_lResolution[0];
        iY = g_pSysInterface->m_lResolution[1];
    }
    fXW = fViewport[2] * static_cast<float>(iX >> 1);
    fYW = fViewport[3] * static_cast<float>(iY >> 1);
    vPos[0] -= fXW;
    vPos[1] -= fYW;
    vPos[2] += 6.0f;
    zmath::vset(vAlignmentScaled, m_vAlignmentOffset[0], m_vAlignmentOffset[1]);
    m_pBaseGeom->ParentGroup()->GetRootVect(vAlignmentScaled);
    v2add(vPos, vAlignmentScaled);
    vPos[0] += 0.05f;
    vPos[1] += 0.05f;
    if (m_v2Scale[0] == 0.0f)
        vPos[0] = 0.0f;
    else
        vPos[0] /= m_v2Scale[0];
    if (m_v2Scale[1] == 0.0f)
        vPos[1] = 0.0f;
    else
        vPos[1] /= m_v2Scale[1];
    fScaleY = static_cast<float>(iX) * (fViewport[2] - fViewport[0]) / (static_cast<float>(iY) * (fViewport[3] - fViewport[1]));
    fPers = pCameraSpace->m_fPers / vPos[2];
    vScale[0] = m_v2Scale[0] / (static_cast<float>(iX) * (fViewport[2] - fViewport[0]) * fPers);
    vScale[1] = -m_v2Scale[1] / ((fViewport[3] - fViewport[1]) * static_cast<float>(iY) * fPers * fScaleY);
    vScale[2] = 1.0f;
}

// 0x0020427c: ZWINOBJ::DrawRaw (176 bytes)
void ZWINOBJ::DrawRaw(ZDrawBuffer *pDrawBuffer, const float *m, const float *p, const float *c, float r) {
    for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
        pDrawBuffer->DrawSpriteArray(m_pPrims[i], &m_pSpriteArrays[i], m, p, m_iPriority, true, 0);
    }
}

// 0x0020432c: ZWINOBJ::Draw (560 bytes)
void ZWINOBJ::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0, uint8 lPriority) {
    if (!m_pSpriteArrays)
        return;
    if (!vIsEqual(m_vLastCamPos, p0))
        m_bModified = true;
    if (m_bModified) {
        M33 m1;
        V3 p1;
        CopyV3(m_vLastCamPos, p0);
        mmtmul(m1, m0, m_pBaseGeom->m_mMat);
        p1[0] = p0[0] - 0.5f;
        p1[1] = p0[1] - 0.5f;
        p1[2] = p0[2];
        CalcPosScale(pCameraSpace, m1, p1, m_vCache, m_vCacheScale, m_mCache, pDrawBuffer);
        vscalar(&m_mCache[6], m_vCacheScale[0]);
        vscalar(&m_mCache[3], -m_vCacheScale[1] * g_pSysInterface->WindowFirst->PixelAspectXY());
        vmmul(m_vCache, m_mCache);
        mmmul(m_mCache, m_pBaseGeom->m_mMat);
        m_bModified = false;
        m_vCache[1] = -m_vCache[1];
    }
    for (uint32 i = 0; i < m_iNumSpriteArrays; i++)
        pDrawBuffer->DrawSpriteArray(m_pPrims[i], &m_pSpriteArrays[i], m_mCache, m_vCache, lPriority, true, 0);
}

// 0x0020455c: ZWINOBJ::Draw (36 bytes)
void ZWINOBJ::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    Draw(pDrawBuffer, pCameraSpace, m0, p0, m_iPriority);
}

// 0x00204580: ZWINOBJ::DrawBufferViewUpdate (136 bytes)
bool ZWINOBJ::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    M33 m0;
    V3 p0;
    GetRootTM(m0, p0);
    pCameraSpace->GetLocalMatPos(m0, p0);
    Draw(pDrawBuffer, pCameraSpace, m0, p0, m_iPriority);
    return false;
}

// 0x00204608: ZWINOBJ::GetMouseColi (432 bytes)
void ZWINOBJ::GetMouseColi(SMouseColi *pColi, float *p0, float *m0) {
    if (GetType() == TYPEMASK_Background)
        return;
    V3 vPos;
    V3 p1;
    V3 vScale;
    M33 m1;
    ZCameraSpace CameraSpace;
    V3 c0;
    V3 c1;

    const float *pBasePos = m_pBaseGeom->m_vPos;
    vadd(p1, p0, pBasePos);
    CameraSpace = pColi->pCamera;
    CalcPosScale(&CameraSpace, m0, p1, vPos, vScale, m1, 0);
    const float *pCen = m_pBaseGeom->m_vCen;
    const float *pSize = m_pBaseGeom->m_vSize;
    vadd(c0, pCen, vPos);
    CopyV3(c1, c0);
    vsub(c0, pSize);
    vadd(c1, pSize);
    if (c0[0] < 0.0f && c1[0] > 0.0f && c0[1] < 0.0f && c1[1] > 0.0f && vPos[2] < pColi->vColi[2]) {
        pColi->rGeom = GetRef();
        CopyV3(pColi->vColi, vPos);
    }
}

// 0x002047b8: ZWINGROUP::RecalcMaxMin (156 bytes)
void ZWINGROUP::RecalcMaxMin() {
    m_pBaseGeom->SetControl(WINGROUP_CONTROL_RESET_MINMAX, 0);
    g_pEngineData->UnlockMinMax();
    m_pBaseGeom->ForceCalcMaxMin();
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    if (pParent && IsGeomType<ZWINGROUP>(pParent)) {
        static_cast<ZWINGROUP *>(pParent)->RecalcMaxMin();
    }
    g_pEngineData->LockMinMax();
}

// 0x00204854: ZWINOBJ::RecalcMaxMin (216 bytes)
void ZWINOBJ::RecalcMaxMin() {
    m_pBaseGeom->SetControl(WINGROUP_CONTROL_RESET_MINMAX, 0);
    m_pBaseGeom->ForceCalcMaxMin();
    float vCen[3];
    GetCen(vCen);
    v2add(vCen, m_vAlignmentOffset);
    SetCen(vCen);
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    if (pParent && IsGeomType<ZWINGROUP>(pParent)) {
        static_cast<ZWINGROUP *>(pParent)->RecalcMaxMin();
    }
    v2sub(vCen, m_vAlignmentOffset);
    SetCen(vCen);
}

// 0x0020492c: ZWINOBJ::GetTexture (88 bytes)
uint32 ZWINOBJ::GetTexture(uint32 iTexIdx) {
    if (!g_pSysInterface->m_bTextures)
        return 0;
    if (!m_pPrims)
        return 0;
    SPrims *pPrim = static_cast<SPrims *>(
        const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_pPrims[iTexIdx])));
    return pPrim->lTextureId;
}

// 0x00204984: ZCHAROBJ::PostClassInit (220 bytes)
void ZCHAROBJ::PostClassInit() {
    ZGEOM::PostClassInit();
    if (m_szTextPtr.GetString()) {
        MYSTR sText = MYSTR(m_szTextPtr.GetString());
        SetText(static_cast<char *>(sText));
    } else if (m_szStringId.GetString()) {
        const char *pText = m_szStringId.GetString();
        if (*pText == '%')
            SetText(pText + 1);
        else
            SetTextId("", pText);
    }
}

// 0x00204a60: ZCHAROBJ::SetFont (8 bytes)
void ZCHAROBJ::SetFont(ZFONT *pFont) {
    m_pFont = pFont;
}

// 0x00204a68: ZCHAROBJ::ZCHAROBJ (84 bytes)

// 0x00204abc: ZCHAROBJ::ZCHAROBJ (84 bytes)
ZCHAROBJ::ZCHAROBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZWINOBJ(Name, pBaseGeom) {
    m_szTextPtr.m_StringObject = 0;
    m_szStringId.m_StringObject = 0;
    m_pFont = 0;
    m_iMonoSpaceSize = -1;
    m_iLineSpacing = 0;
    m_iTabSize = 64;
    m_iSpacingAdd = 0;
}

// 0x00204b10: ZCHAROBJ::~ZCHAROBJ (212 bytes)
// The two ZRTString members are released by the implicit member destructors.
ZCHAROBJ::~ZCHAROBJ() {}

// 0x00204be4: ZCHAROBJ::~ZCHAROBJ (212 bytes)

// 0x00204cb8: ZCHAROBJ::~ZCHAROBJ (216 bytes)

// 0x00204d90: ZCHAROBJ::SetTextId (96 bytes)
bool ZCHAROBJ::SetTextId(const char *szStringTable, const char *szTextId) {
    const char *pszText = szTextId;
    if (szTextId && *szTextId) {
        pszText = g_pEngineData->m_pLocaleResources->GetResourceText(szStringTable, szTextId);
    }
    return SetText(pszText);
}

// 0x00204df0: ZCHAROBJ::IsTexturedChar (44 bytes)
bool ZCHAROBJ::IsTexturedChar(int32 lChar) const {
    return lChar != '\n' && lChar != '\r' && lChar != ' ' && lChar != '\t';
}

// 0x00204e1c: ZCHAROBJ::AlignFaces (92 bytes)
void ZCHAROBJ::AlignFaces(int32 lWidth, int32 lNumChars, SSpriteArrayElementUV *pEnd) {
    if (!(m_dwAlignment & ALIGNFLAG_HORIZONTAL) || (m_dwAlignment & ALIGNFLAG_LEFT))
        return;
    if (m_dwAlignment & ALIGNFLAG_CENTER)
        lWidth >>= 1;
    for (int32 a = -lNumChars; a; a++) {
        SSpriteArrayElementUV *pFace = pEnd + a;
        pFace->p[0] -= static_cast<float>(lWidth);
    }
}

// 0x00204e78: ZCHAROBJ::CreateGeometry (1308 bytes)
bool ZCHAROBJ::CreateGeometry() {
    RemoveGeometry();
    if (!m_pFont)
        return false;
    UTC4CHAR uLastChar = 0;
    int32 iNumCharacters = 0;
    const char *pText = m_szTextPtr.GetString();
    STextureRef pTexRefs[5000];
    STextureRef *pTexRef = pTexRefs;
    UTC4CHAR uchar;
    while ((uchar = GetNextUTC4Char(pText)) != 0) {
        if (IsTexturedChar(uchar))
            iNumCharacters++;
    }
    if (!iNumCharacters)
        return false;
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayUV(iNumCharacters);
    if (!m_pSprites)
        return false;
    m_dwDrawMode = m_pFont->GetDrawMode();
    const SGlyph *pSpaceGlyph = m_pFont->GetCharInfo(' ');
    SSpriteArrayElementUV *pFace = m_pSprites;
    int32 vPen[2] = { 0, 0 };
    int32 lLineLength = 0;
    m_iIconPrim = -1;
    pText = m_szTextPtr.GetString();
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pText)) != 0) {
        switch (uCurrentChar) {
        case '\n':
            AlignFaces(vPen[0], lLineLength, pFace);
            lLineLength = 0;
            uLastChar = 0;
            vPen[1] = static_cast<int32>(vPen[1] + pSpaceGlyph->vAdvance[1] * 1.5f);
            vPen[1] += m_iLineSpacing;
            vPen[0] = 0;
            break;
        case ' ': {
            int32 lAdvance = m_iMonoSpaceSize;
            if (m_iMonoSpaceSize == -1)
                lAdvance = pSpaceGlyph->vAdvance[0];
            vPen[0] += lAdvance;
        }
        case '\r':
            uLastChar = 0;
            break;
        case '\t':
            vPen[0] += m_iTabSize - vPen[0] % m_iTabSize;
            uLastChar = 0;
            break;
        default: {
            lLineLength++;
            if (m_iMonoSpaceSize == -1 && uLastChar)
                vPen[0] -= m_pFont->GetKerning(uLastChar, uCurrentChar);
            uLastChar = uCurrentChar;
            const SGlyph *pGlyph = m_pFont->GetCharInfo(uCurrentChar);
            pTexRef->rTexture = pGlyph->rTexture;
            pTexRef->iSprite = pFace - m_pSprites;
            float fWidth = pGlyph->vSize[0];
            pFace->fScale[0] = fWidth;
            pFace->fScale[1] = pGlyph->vSize[1];
            pFace->p[0] = vPen[0] + pGlyph->vStart[0] + fWidth * 0.5f;
            if (m_iMonoSpaceSize != -1)
                pFace->p[0] += (m_iMonoSpaceSize - pGlyph->vAdvance[0]) * 0.5f;
            pFace->p[1] = -(vPen[1] + pGlyph->vStart[1] + pFace->fScale[1] * 0.5f);
            pFace->p[2] = 0.0f;
            pFace->u[0] = pGlyph->vUV1[0] / 128.0f;
            pFace->v[0] = pGlyph->vUV2[1] / 128.0f;
            pFace->u[1] = pGlyph->vUV2[0] / 128.0f;
            pFace->v[1] = pGlyph->vUV1[1] / 128.0f;
            if (pGlyph->bIcon) {
                uint32 dwWhiteColor = 0xffffffff;
                g_pRenderDll->m_pPrimControl->ColorUTOIU(&pFace->lColor, &dwWhiteColor);
                m_iIconPrim = pGlyph->rTexture;
            } else {
                g_pRenderDll->m_pPrimControl->ColorUTOIU(&pFace->lColor, &m_dwFaceColor);
            }
            pFace++;
            pTexRef++;
            if (m_iMonoSpaceSize == -1)
                vPen[0] += pGlyph->vAdvance[0] + m_iSpacingAdd;
            else
                vPen[0] += m_iMonoSpaceSize;
            break;
        }
        }
    }
    uint32 *pIconTextureToPrim = (m_iIconPrim == -1) ? 0 : &m_iIconPrim;
    AlignFaces(vPen[0], lLineLength, pFace);
    m_iNumSprites = iNumCharacters;
    m_iNumSpriteArrays = CreateWinFaces(pTexRefs, m_pSprites, m_pPrims, m_pSpriteArrays,
        m_iNumSprites, m_dwDrawMode, this, pIconTextureToPrim);
    RecalcMaxMin();
    m_bModified = true;
    return true;
}

// 0x00205394: ZCHAROBJ::GetCharPosition (248 bytes)
int32 ZCHAROBJ::GetCharPosition(int32 lIdx) {
    const char *szChar = m_szTextPtr.GetString();
    int32 i = 0;
    UTC4CHAR uChar;
    UTC4CHAR uLastChar = 0;
    m_pFont->GetCharInfo(' ');
    int32 lWidth = 0;
    while (i++ < lIdx && (uChar = GetNextUTC4Char(szChar))) {
        const SGlyph *ci = m_pFont->GetCharInfo(uChar);
        lWidth += ci->vAdvance[0];
        if (uLastChar)
            lWidth -= m_pFont->GetKerning(uLastChar, uChar);
        uLastChar = (uChar == ' ') ? 0 : uChar;
    }
    return lWidth;
}

// 0x0020548c: ZCHAROBJ::SetText (908 bytes)
bool ZCHAROBJ::SetText(const char *pText) {
    if (!pText)
        return false;
    m_szTextPtr = 0;
    if (!pText || !*pText) {
        RemoveGeometry();
        m_szStringId = 0;
        return true;
    }
    m_szTextPtr = pText;
    m_szStringId = 0;
    return CreateGeometry();
}

// 0x00205818: ZCHAROBJ::SetText (68 bytes)
bool ZCHAROBJ::SetText(const char *pText, uint32 dwLength) {
    char *pEnd = const_cast<char *>(pText) + dwLength;
    char cSaved = *pEnd;
    *pEnd = 0;
    bool bResult = SetText(pText);
    *pEnd = cSaved;
    return bResult;
}

// 0x0020585c: ZCHAROBJ::SetColor (296 bytes)
void ZCHAROBJ::SetColor(uint32 lColor) {
    if ((lColor & 0xffffff) == (m_dwFaceColor & 0xffffff))
        return;
    m_dwFaceColor = lColor | (static_cast<uint32>(m_dwAmount) << 24);
    if (!m_pSprites)
        return;
    for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
        if (m_iIconPrim == m_pPrims[i])
            continue;
        for (uint32 j = 0; j < m_pSpriteArrays[i].lNumSprites; j++) {
            g_pRenderDll->m_pPrimControl->ColorUTOIU(
                &m_pSpriteArrays[i].pSpritesUV[j].lColor, &m_dwFaceColor);
        }
    }
}

// 0x00205984: ZCHAROBJ::SetAlpha (420 bytes)
void ZCHAROBJ::SetAlpha(uint8 lAlpha) {
    if (lAlpha == 255) {
        if (m_dwDrawMode & DRAWBITS_TRANS)
            SetDrawMode(m_dwDrawMode & ~DRAWBITS_TRANS, -1);
    } else {
        if (!(m_dwDrawMode & DRAWBITS_TRANS))
            SetDrawMode(m_dwDrawMode | DRAWBITS_TRANS, -1);
    }
    m_dwAmount = lAlpha;
    m_dwFaceColor = (m_dwFaceColor & 0xffffff) | (static_cast<uint32>(lAlpha) << 24);
    if (m_pSprites) {
        for (uint32 i = 0; i < m_iNumSpriteArrays; i++) {
            uint32 dwFaceColor = m_dwFaceColor;
            if (m_iIconPrim == m_pPrims[i])
                dwFaceColor = (static_cast<uint32>(lAlpha) << 24) | 0xffffff;
            for (uint32 j = 0; j < m_pSpriteArrays[i].lNumSprites; j++)
                g_pRenderDll->m_pPrimControl->ColorUTOIU(
                    &m_pSpriteArrays[i].pSpritesUV[j].lColor, &dwFaceColor);
        }
    }
}

// 0x00205b28: __static_initialization_and_destruction_0 (1340 bytes)

// 0x00206064: __tcf_1 (28 bytes)
// Regenerated from the function-local static in ZStringMemoryManager::Instance(),
// which ZCHAROBJ::SetText instantiates through ZRTString.

// 0x00206080: global constructors keyed to ZCHAROBJ::m_Id (28 bytes)

// 0x0020609c: global destructors keyed to ZCHAROBJ::m_Id (28 bytes)

// 0x0044bfc4: ZWINOBJSPRITEHOLDER::~ZWINOBJSPRITEHOLDER (60 bytes)
ZWINOBJSPRITEHOLDER::~ZWINOBJSPRITEHOLDER() {}

// 0x0044c000: ZWINOBJSPRITEHOLDER::~ZWINOBJSPRITEHOLDER (64 bytes)

// 0x0044c040: ZWINGROUP::GetProperties (12 bytes)
const ZPropertyInfo &ZWINGROUP::GetProperties() const {
    return Info;
}

// 0x0044c04c: ZWINGROUP::GetObjectId (12 bytes)
TypeID ZWINGROUP::GetObjectId() const {
    return m_Id;
}

// 0x0044c058: ZWINGROUP::GetObjectIdAndMask (28 bytes)
void ZWINGROUP::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c074: ZWINGROUP::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINGROUP::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c080: ZWINOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZWINOBJ::GetProperties() const {
    return Info;
}

// 0x0044c08c: ZWINOBJ::GetObjectId (12 bytes)
TypeID ZWINOBJ::GetObjectId() const {
    return m_Id;
}

// 0x0044c098: ZWINOBJ::GetObjectIdAndMask (28 bytes)
void ZWINOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c0b4: ZWINOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c0c0: ZWINOBJ::WantDrawBufferControl (8 bytes)
bool ZWINOBJ::WantDrawBufferControl() { return true; }

// 0x0044c0c8: ZWINOBJ::GetAlignment (8 bytes)
uint8 ZWINOBJ::GetAlignment() const {
    return m_dwAlignment;
}

// 0x0044c0d0: ZWINOBJ::SetPos (48 bytes)
void ZWINOBJ::SetPos(float x, float y, float z) {
    float vPos[3];
    vPos[0] = x;
    vPos[1] = y;
    vPos[2] = z;
    SetPos(vPos);
}

// 0x0044c100: ZWINOBJ::SetType (12 bytes)
void ZWINOBJ::SetType(unsigned char dwType) {
    m_dwType = dwType;
}

// 0x0044c10c: ZWINOBJ::SetPriority (12 bytes)
void ZWINOBJ::SetPriority(unsigned char iPriority) {
    m_iPriority = iPriority;
}

// 0x0044c118: ZWINOBJSPRITEHOLDER::GetProperties (12 bytes)
const ZPropertyInfo &ZWINOBJSPRITEHOLDER::GetProperties() const {
    return Info;
}

// 0x0044c124: ZWINOBJSPRITEHOLDER::GetObjectId (12 bytes)
TypeID ZWINOBJSPRITEHOLDER::GetObjectId() const {
    return m_Id;
}

// 0x0044c130: ZWINOBJSPRITEHOLDER::GetObjectIdAndMask (28 bytes)
void ZWINOBJSPRITEHOLDER::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c14c: ZWINOBJSPRITEHOLDER::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINOBJSPRITEHOLDER::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c158: ZCHAROBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZCHAROBJ::GetProperties() const {
    return Info;
}

// 0x0044c164: ZCHAROBJ::GetObjectId (12 bytes)
TypeID ZCHAROBJ::GetObjectId() const {
    return m_Id;
}

// 0x0044c170: ZCHAROBJ::GetObjectIdAndMask (28 bytes)
void ZCHAROBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c18c: ZCHAROBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCHAROBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c198: ZCHAROBJ::Clear (276 bytes)
void ZCHAROBJ::Clear() {
    m_bModified = true;
    m_szTextPtr = 0;
    RemoveGeometry();
}

// 0x0044c2ac: ZGeomValidator<ZCHAROBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCHAROBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c2c0: ZGeomValidator<ZWINOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c2d4: ZGeomValidator<ZWINGROUP>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINGROUP>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c2e8: ZGeomValidator<ZFONT>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZFONT>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c2fc: ZGeomValidator<ZWINOBJSPRITEHOLDER>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINOBJSPRITEHOLDER>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c310: ZFactoryProducer<ZCHAROBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCHAROBJ>::Create(ZGEOMCLASSINFO &);

// 0x0044c358: ZFactoryProducer<ZWINOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINOBJ>::Create(ZGEOMCLASSINFO &);

// 0x0044c3a0: ZFactoryProducer<ZWINGROUP>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINGROUP>::Create(ZGEOMCLASSINFO &);

// 0x0044c3e8: ZFactoryProducerPure<ZFONT>::Create (8 bytes)
template ZGEOM *ZFactoryProducerPure<ZFONT>::Create(ZGEOMCLASSINFO &);

// 0x0044c3f0: ZFactoryProducer<ZWINOBJSPRITEHOLDER>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINOBJSPRITEHOLDER>::Create(ZGEOMCLASSINFO &);

// 0x0044c438: znew_placement<ZCHAROBJ, char const*, ZBaseGeom*> (48 bytes)
template ZCHAROBJ *znew_placement<ZCHAROBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044c468: znew_placement<ZWINOBJ, char const*, ZBaseGeom*> (48 bytes)
template ZWINOBJ *znew_placement<ZWINOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044c498: znew_placement<ZWINGROUP, char const*, ZBaseGeom*> (48 bytes)
template ZWINGROUP *znew_placement<ZWINGROUP, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044c4c8: znew_placement<ZWINOBJSPRITEHOLDER, char const*, ZBaseGeom*> (48 bytes)
template ZWINOBJSPRITEHOLDER *znew_placement<ZWINOBJSPRITEHOLDER, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


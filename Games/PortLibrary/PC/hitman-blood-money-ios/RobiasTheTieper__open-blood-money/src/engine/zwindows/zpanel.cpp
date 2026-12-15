#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/zwindows/zwindowspack.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"

TypeID ZFRAME::m_Id = 0;
TypeID ZFRAME::m_Mask = 0;
ZFactoryProducer<ZFRAME> ZFRAME_Producer(0x200045,
    ZGEOMCLASSINFO("ZFRAME", sizeof(ZFRAME), 0, 0x200045, 0, "ZWINOBJ",
        ZGeomValidator<ZFRAME>::SetTypeIDAndMask, &ZFRAME::m_Id, &ZFRAME::m_Mask));
ZGEOMCLASSINFO &ZFRAME::m_OldClassInfo = ZFRAME_Producer.m_Data;
TypeID ZCUSTOMFRAME::m_Id = 0;
TypeID ZCUSTOMFRAME::m_Mask = 0;
ZFactoryProducer<ZCUSTOMFRAME> ZCUSTOMFRAME_Producer(0x20004f,
    ZGEOMCLASSINFO("ZCUSTOMFRAME", sizeof(ZCUSTOMFRAME), 0, 0x20004f, 0, "ZFRAME",
        ZGeomValidator<ZCUSTOMFRAME>::SetTypeIDAndMask, &ZCUSTOMFRAME::m_Id, &ZCUSTOMFRAME::m_Mask));
ZGEOMCLASSINFO &ZCUSTOMFRAME::m_OldClassInfo = ZCUSTOMFRAME_Producer.m_Data;
TypeID ZPANEL::m_Id = 0;
TypeID ZPANEL::m_Mask = 0;
ZFactoryProducer<ZPANEL> ZPANEL_Producer(0x100037,
    ZGEOMCLASSINFO("ZPANEL", sizeof(ZPANEL), 0, 0x100037, 0, "ZWINGROUP",
        ZGeomValidator<ZPANEL>::SetTypeIDAndMask, &ZPANEL::m_Id, &ZPANEL::m_Mask));
ZGEOMCLASSINFO &ZPANEL::m_OldClassInfo = ZPANEL_Producer.m_Data;

// 0x0020ba40: ZPANEL::ZPANEL (48 bytes)
ZPANEL::ZPANEL(const char *Name, ZBaseGeom *pBaseGeom) : ZWINGROUP(Name, pBaseGeom) {}

// 0x0020ba70: ZPANEL::CopyData (20 bytes)
void ZPANEL::CopyData(const ZGEOM *Source) {
    ZWINGROUP::CopyData(Source);
}

// 0x0020ba84: ZPANEL::ClassCommand (84 bytes)
int32 ZPANEL::ClassCommand(ZMSG Msg, void *pData) {
    m_pBaseGeom->ParentGroup()->SendCommand(Msg, pData, 0);
    return 0;
}

// 0x0020bad8: ZFRAME::ZFRAME (56 bytes)
ZFRAME::ZFRAME(const char *pName, ZBaseGeom *pBaseGeom) : ZWINOBJ(pName, pBaseGeom) {
    m_lTextSize = 8;
}

// 0x0020bb48: ZFRAME::GetPieces (12 bytes)
void ZFRAME::GetPieces(REFTAB32 &pieces) {
    ZDebugBreak();
}

// 0x0020bb54: ZFRAME::SetPieces (216 bytes)
void ZFRAME::SetPieces(const REFTAB32 &pieces) {
    int i = 0;
    if (&pieces) {
        RefRun run;
        pieces.RunInitNxtRef(&run);
        REF rPiece = pieces.RunNxtRef(&run);
        while (run._RunPtr) {
            m_aPieces[i++] = rPiece;
            rPiece = pieces.RunNxtRef(&run);
        }
    }
    while (i < 9) {
        m_aPieces[i] = m_aPieces[i - 1];
        i++;
    }
}

// 0x0020bc2c: ZFRAME::CopyData (124 bytes)
void ZFRAME::CopyData(const ZGEOM *pSourceGeom) {
    ZWINOBJ::CopyData(pSourceGeom);
    if (IsGeomType<ZFRAME>(pSourceGeom)) {
        const ZFRAME *source = static_cast<const ZFRAME *>(pSourceGeom);
        memcpy(m_aPieces, source->m_aPieces, sizeof(m_aPieces));
        m_lWidth = source->m_lWidth;
        m_lHeight = source->m_lHeight;
    }
}

// 0x0020bca8: ZFRAME::PostClassInit (68 bytes)
void ZFRAME::PostClassInit() {
    ZGEOM::PostClassInit();
    SetDrawing();
    CreateGeometry();
}

// 0x0020bcec: ZFRAME::CreateGeometry (1588 bytes)
void ZFRAME::CreateGeometry() {
    int32 i;
    STextureRef pTexRefs[9];
    float fMaxTextureCoordX;
    int32 iPiece;
    ZWINDOWS *pSystem;
    int32 lWidth;

    RemoveGeometry();
    m_iNumSprites = 9;
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayUV(9);
    SetDrawing();

    uint32 *pPiece = m_aPieces;
    STextureRef *pTexRef = pTexRefs;
    i = 0;
    for (iPiece = 8; iPiece >= 0; iPiece--) {
        ZWINPIC *pPic = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(*pPiece));
        if (IsGeomType<ZWINPIC>(pPic)) {
            pTexRef->rTexture = pPic->GetTexture(0);
        } else {
            pTexRef->rTexture = g_pRenderDll->m_pPrimControl->GetPrimTextureId(
                pPic->PrimHandle(), "*");
        }
        pTexRef->iSprite = i++;
        pTexRef++;
        // The frame keeps the piece texture's width in m_lTextSize and scales
        // the texture coordinate range by the base geometry's screen width.
        m_lTextSize = pPic->GetOriginalSizeX();
        fMaxTextureCoordX = static_cast<float>(pPic->GetOriginalSizeX()) / (pPic->m_pBaseGeom->m_vSize[0] * 4.0f);
        pPiece++;
    }

    pSystem = 0;
    if (m_pBaseGeom->ParentGroup() != 0) {
        if (IsGeomType<ZWINGROUP>(m_pBaseGeom->ParentGroup())) {
            pSystem = static_cast<ZWINGROUP *>(m_pBaseGeom->ParentGroup())->GetSystem();
        }
    }
    if (!pSystem) {
        pSystem = static_cast<ZWINDOWS *>(
            ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rWindows")));
    }

    lWidth = static_cast<int32>(m_lWidth * pSystem->GetBgScale());
    V2 v2FS;
    v2FS[1] = static_cast<float>(m_lHeight);
    v2FS[0] = static_cast<float>(lWidth);
    v2scalar(v2FS, 0.5f);
    const float csx = static_cast<float>(m_lTextSize);
    const float csy = static_cast<float>(m_lTextSize);
    float fXHalf = static_cast<float>(lWidth & 1) * 0.5f;
    float fYHalf = static_cast<float>(m_lHeight & 1) * 0.5f;
    V2 vSizeScale[9] = {
        { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
        { 2.0f, 0.0f }, { 0.0f, 2.0f }, { 2.0f, 0.0f }, { 0.0f, 2.0f },
        { 2.0f, 2.0f }
    };
    V2 vPosScale[9] = {
        { -1.0f, -1.0f }, { -1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, -1.0f },
        { 0.0f, -1.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 0.0f },
        { 0.0f, 0.0f }
    };

    for (i = 0; i < 9; i++) {
        if (vPosScale[i][0] < 0.0f) {
            m_pSprites[i].p[0] = vPosScale[i][0] * v2FS[0] - fXHalf - csx * 0.5f;
        } else if (vPosScale[i][0] > 0.0f) {
            m_pSprites[i].p[0] = vPosScale[i][0] * v2FS[0] - fXHalf + csx * 0.5f;
        } else {
            m_pSprites[i].p[0] = 0.0f;
        }
        if (vPosScale[i][1] < 0.0f) {
            m_pSprites[i].p[1] = vPosScale[i][1] * v2FS[1] - fYHalf - csy * 0.5f;
        } else if (vPosScale[i][1] > 0.0f) {
            m_pSprites[i].p[1] = vPosScale[i][1] * v2FS[1] - fYHalf + csy * 0.5f;
        } else {
            m_pSprites[i].p[1] = 0.0f;
        }
        if (vSizeScale[i][0] != 0.0f) {
            m_pSprites[i].fScale[0] = v2FS[0] * vSizeScale[i][0];
            m_pSprites[i].p[0] -= fXHalf;
        } else {
            m_pSprites[i].fScale[0] = csx;
        }
        if (vSizeScale[i][1] != 0.0f) {
            m_pSprites[i].fScale[1] = v2FS[1] * vSizeScale[i][1];
            m_pSprites[i].p[1] -= fYHalf;
        } else {
            m_pSprites[i].fScale[1] = csy;
        }
        m_pSprites[i].v[0] = 1.0f;
        m_pSprites[i].p[2] = 0.0f;
        m_pSprites[i].u[0] = 0.0f;
        m_pSprites[i].v[1] = 0.0f;
        m_pSprites[i].u[1] = fMaxTextureCoordX;
        g_pRenderDll->m_pPrimControl->ColorUTOIU(&m_pSprites[i].lColor, &m_dwFaceColor);
    }

    m_iNumSpriteArrays = static_cast<unsigned short>(CreateWinFaces(pTexRefs, m_pSprites,
        m_pPrims, m_pSpriteArrays, m_iNumSprites, m_dwDrawMode, this, 0));
    RecalcMaxMin();
    m_bModified = true;
}

// 0x0020c320: ZFRAME::SetSize (68 bytes)
void ZFRAME::SetSize(int32 lx, int32 ly) {
    if (m_lWidth != lx || m_lHeight != ly) {
        m_lWidth = lx;
        m_lHeight = ly;
        CreateGeometry();
    }
}

// 0x0020c364: ZFRAME::SetOuterSize (52 bytes)
void ZFRAME::SetOuterSize(int32 lx, int32 ly) {
    SetSize(lx - m_lTextSize * 2, ly - m_lTextSize * 2);
}

// 0x0020c398: ZCUSTOMFRAME::ZCUSTOMFRAME (48 bytes)
ZCUSTOMFRAME::ZCUSTOMFRAME(const char *Name, ZBaseGeom *pBaseGeom) : ZFRAME(Name, pBaseGeom) {}

// 0x0020c3c8: ZCUSTOMFRAME::CopyData (140 bytes)
void ZCUSTOMFRAME::CopyData(const ZGEOM *pSourceGeom) {
    ZFRAME::CopyData(pSourceGeom);
    if (IsGeomType<ZCUSTOMFRAME>(pSourceGeom)) {
        const ZCUSTOMFRAME *source = static_cast<const ZCUSTOMFRAME *>(pSourceGeom);
        memcpy(m_aWidths, source->m_aWidths, sizeof(m_aWidths));
        memcpy(m_aHeights, source->m_aHeights, sizeof(m_aHeights));
    }
}

// 0x0020c454: ZCUSTOMFRAME::CreateGeometry (1452 bytes)
void ZCUSTOMFRAME::CreateGeometry() {
    int32 i;
    STextureRef pTexRefs[9];
    int32 iPiece;
    ZWINDOWS *pSystem;
    int32 lWidth;
    int32 lHeight;
    int32 j;
    ZTextureBase *pTexture;

    RemoveGeometry();
    m_iNumSprites = 9;
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayUV(9);
    SetDrawing();

    uint32 *pPiece = m_aPieces;
    STextureRef *pTexRef = pTexRefs;
    i = 0;
    for (iPiece = 8; iPiece >= 0; iPiece--) {
        ZWINPIC *pPic = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(*pPiece));
        if (IsGeomType<ZWINPIC>(pPic)) {
            pTexRef->rTexture = pPic->GetTexture(0);
            m_lTextSize = pPic->GetOriginalSizeX();
        } else {
            pTexRef->rTexture = g_pRenderDll->m_pPrimControl->GetPrimTextureId(
                pPic->PrimHandle(), "*");
            m_lTextSize = g_pRenderDll->m_pPrimControl->GetTextureFromPrim(
                                                          pPic->PrimHandle())
                              ->GetSizeX();
        }
        pTexRef->iSprite = i++;
        pTexRef++;
        pPiece++;
    }

    pSystem = 0;
    if (m_pBaseGeom->ParentGroup() != 0) {
        if (IsGeomType<ZWINGROUP>(m_pBaseGeom->ParentGroup())) {
            pSystem = static_cast<ZWINGROUP *>(m_pBaseGeom->ParentGroup())->GetSystem();
        }
    }
    if (!pSystem) {
        pSystem = static_cast<ZWINDOWS *>(
            ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rWindows")));
    }

    lWidth = m_lWidth + m_aWidths[0] + m_aWidths[2];
    lHeight = m_lHeight + m_aHeights[0] + m_aHeights[2];

    float fTextureSize[2];
    float fTop;
    float fU[2];

    // The original resolved the first piece again here and dropped the result;
    // the texture id of that piece already came from the loop above.
    ZGEOM::RefToPtr(m_aPieces[0]);
    pTexture = g_pRenderDll->GetTexture(pTexRefs[0].rTexture);
    fTextureSize[0] = static_cast<float>(pTexture->GetSizeX());
    fTextureSize[1] = static_cast<float>(pTexture->GetSizeY());
    if (fTextureSize[0] == 0.0f)
        fTextureSize[0] = 1.0f;
    if (fTextureSize[1] == 0.0f)
        fTextureSize[1] = 1.0f;

    fTop = static_cast<float>(-m_aHeights[0]);
    fU[1] = fTextureSize[1] - static_cast<float>(m_aHeights[0] + m_aHeights[1] + m_aHeights[2]);
    for (i = 0; i < 3; i++) {
        float fHeight = static_cast<float>(m_aHeights[i]);
        float fOffsetV = 0.0f;
        if (i == 1) {
            fHeight = static_cast<float>(lHeight - m_aHeights[0] - m_aHeights[2]);
            fOffsetV = 1.0f;
        }
        if (fHeight == 0.0f)
            continue;
        float fLeft = static_cast<float>(-m_aWidths[0]);
        fU[0] = 0.0f;
        for (j = 0; j < 3; j++) {
            SSpriteArrayElementUV *pSprite = &m_pSprites[i * 3 + j];
            float fOffsetU = 0.0f;
            float fWidth;
            if (j == 1) {
                fWidth = static_cast<float>(lWidth - m_aWidths[0] - m_aWidths[2]);
                fOffsetU = 1.0f;
            } else {
                fWidth = static_cast<float>(m_aWidths[j]);
            }
            if (fWidth == 0.0f)
                continue;
            pSprite->fScale[0] = fWidth;
            pSprite->p[0] = fLeft + fWidth * 0.5f;
            fLeft += fWidth;
            pSprite->u[0] = fU[0] + fOffsetU;
            pSprite->u[1] = fU[0] + static_cast<float>(m_aWidths[j]) - fOffsetU;
            pSprite->p[1] = fTop + fHeight * 0.5f;
            pSprite->fScale[1] = fHeight;
            pSprite->v[0] = fU[1] + fOffsetV;
            pSprite->v[1] = fU[1] + static_cast<float>(m_aHeights[i]) - fOffsetV;
            pSprite->p[2] = 0.0f;
            fU[0] += static_cast<float>(m_aWidths[j]);
        }
        fTop += fHeight;
        fU[1] += static_cast<float>(m_aHeights[i]);
    }

    for (i = 0; i < 9; i++) {
        m_pSprites[i].u[0] = m_pSprites[i].u[0] / fTextureSize[0];
        m_pSprites[i].u[1] = m_pSprites[i].u[1] / fTextureSize[0];
        m_pSprites[i].v[0] = 1.0f - m_pSprites[i].v[0] / fTextureSize[1];
        m_pSprites[i].v[1] = 1.0f - m_pSprites[i].v[1] / fTextureSize[1];
        g_pRenderDll->m_pPrimControl->ColorUTOIU(&m_pSprites[i].lColor, &m_dwFaceColor);
    }

    m_iNumSpriteArrays = static_cast<unsigned short>(CreateWinFaces(pTexRefs, m_pSprites,
        m_pPrims, m_pSpriteArrays, m_iNumSprites, m_dwDrawMode | PRIMDRAWMODE_NO_ZTEST | PRIMDRAWMODE_CLAMP_U, this, 0));
    RecalcMaxMin();
    m_bModified = true;
}

// 0x0020ca00: ZCUSTOMFRAME::SetOuterSize (64 bytes)
void ZCUSTOMFRAME::SetOuterSize(int32 lx, int32 ly) {
    SetSize(lx - m_aWidths[0] - m_aWidths[2], ly - m_aHeights[0] - m_aHeights[2]);
}

// 0x0020ca40: ZCUSTOMFRAME::GetOuterSize (52 bytes)
void ZCUSTOMFRAME::GetOuterSize(int32 &lx, int32 &ly) const {
    lx = m_lWidth + m_aWidths[0] + m_aWidths[2];
    ly = m_lHeight + m_aHeights[0] + m_aHeights[2];
}

// 0x0020ca74: __static_initialization_and_destruction_0 (852 bytes)

// 0x0020cdc8: global constructors keyed to ZFRAME::m_Id (28 bytes)

// 0x0020cde4: global destructors keyed to ZFRAME::m_Id (28 bytes)

// 0x0044cdf8: ZPANEL::~ZPANEL (36 bytes)
ZPANEL::~ZPANEL() {}

// 0x0044ce1c: ZPANEL::~ZPANEL (52 bytes)

// 0x0044ce50: ZCUSTOMFRAME::~ZCUSTOMFRAME (36 bytes)
ZCUSTOMFRAME::~ZCUSTOMFRAME() {}

// 0x0044ce74: ZCUSTOMFRAME::~ZCUSTOMFRAME (52 bytes)

// 0x0044cea8: ZPANEL::GetProperties (12 bytes)
const ZPropertyInfo &ZPANEL::GetProperties() const {
    return Info;
}

// 0x0044ceb4: ZPANEL::GetObjectId (12 bytes)
TypeID ZPANEL::GetObjectId() const {
    return m_Id;
}

// 0x0044cec0: ZPANEL::GetObjectIdAndMask (28 bytes)
void ZPANEL::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cedc: ZPANEL::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPANEL::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044cf40: ZFRAME::GetProperties (12 bytes)
const ZPropertyInfo &ZFRAME::GetProperties() const {
    return Info;
}

// 0x0044cf4c: ZFRAME::GetObjectId (12 bytes)
TypeID ZFRAME::GetObjectId() const {
    return m_Id;
}

// 0x0044cf58: ZFRAME::GetObjectIdAndMask (28 bytes)
void ZFRAME::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cf74: ZFRAME::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZFRAME::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044cf80: ZCUSTOMFRAME::GetProperties (12 bytes)
const ZPropertyInfo &ZCUSTOMFRAME::GetProperties() const {
    return Info;
}

// 0x0044cf8c: ZCUSTOMFRAME::GetObjectId (12 bytes)
TypeID ZCUSTOMFRAME::GetObjectId() const {
    return m_Id;
}

// 0x0044cf98: ZCUSTOMFRAME::GetObjectIdAndMask (28 bytes)
void ZCUSTOMFRAME::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cfb4: ZCUSTOMFRAME::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCUSTOMFRAME::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZFRAME>::SetTypeIDAndMask(TypeID Id, TypeID Mask);

template void ZGeomValidator<ZCUSTOMFRAME>::SetTypeIDAndMask(TypeID Id, TypeID Mask);

template void ZGeomValidator<ZPANEL>::SetTypeIDAndMask(TypeID Id, TypeID Mask);

// 0x0044cffc: ZFactoryProducer<ZFRAME>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZFRAME>::Create(ZGEOMCLASSINFO &);

// 0x0044d044: ZFactoryProducer<ZCUSTOMFRAME>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCUSTOMFRAME>::Create(ZGEOMCLASSINFO &);

// 0x0044d08c: ZFactoryProducer<ZPANEL>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZPANEL>::Create(ZGEOMCLASSINFO &);

// 0x0044d0d4: znew_placement<ZFRAME, char const*, ZBaseGeom*> (48 bytes)
template ZFRAME *znew_placement<ZFRAME, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044d104: znew_placement<ZCUSTOMFRAME, char const*, ZBaseGeom*> (48 bytes)
template ZCUSTOMFRAME *znew_placement<ZCUSTOMFRAME, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044d134: znew_placement<ZPANEL, char const*, ZBaseGeom*> (48 bytes)
template ZPANEL *znew_placement<ZPANEL, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


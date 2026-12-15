#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zlightoverlay.h"
#include "engine/system/debugbreak.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

TypeID ZLightOverlay::m_Id = 0;
TypeID ZLightOverlay::m_Mask = 0;
ZFactoryProducer<ZLightOverlay> ZLightOverlay_Producer(0x2000cb,
    ZGEOMCLASSINFO("ZLightOverlay", sizeof(ZLightOverlay), 0, 0x2000cb, 0, "ZSTDOBJ",
        ZGeomValidator<ZLightOverlay>::SetTypeIDAndMask, &ZLightOverlay::m_Id, &ZLightOverlay::m_Mask));
ZGEOMCLASSINFO &ZLightOverlay::m_OldClassInfo = ZLightOverlay_Producer.m_Data;

// 0x001c8380: ZLightOverlay::ZLightOverlay (76 bytes)
ZLightOverlay::ZLightOverlay(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    m_FeedBack.m_StringObject = 0;
    m_Flare0.m_StringObject = 0;
    m_Flare1.m_StringObject = 0;
    m_Flare2.m_StringObject = 0;
    m_Flare3.m_StringObject = 0;
    m_Flare4.m_StringObject = 0;
    m_Flare5.m_StringObject = 0;
}

// 0x001c83cc: ZLightOverlay::~ZLightOverlay (616 bytes)
ZLightOverlay::~ZLightOverlay() {
    if (m_pSpriteArray) {
        delete m_pSpriteArray->pSpritesRaw;
        delete m_pSpriteArray;
    }
}

// 0x001c8634: ZLightOverlay::~ZLightOverlay (620 bytes)

// 0x001c88a0: ZLightOverlay::CalcCenSize (112 bytes)
void ZLightOverlay::CalcCenSize() {
    float vSize[3];
    float vCen[3] = { 0, 0, 0 };
    vSize[2] = vSize[1] = vSize[0] = m_fRadius;
    SetSize(vSize);
    SetRadius(m_fRadius);
    SetCen(vCen);
}

// 0x001c8910: ZLightOverlay::CopyData (140 bytes)
void ZLightOverlay::CopyData(const ZGEOM *pSource) {
    ZDebugBreak();
    ZGEOM::CopyData(pSource);
    if ((pSource->GetObjectId() & m_Mask) == m_Id) {
        const ZLightOverlay *pSourceOverlay = static_cast<const ZLightOverlay *>(pSource);
        memcpy(&m_Setup, &pSourceOverlay->m_Setup, sizeof(m_Setup));
        m_fHotSpot = pSourceOverlay->m_fHotSpot;
        m_fFallOff = pSourceOverlay->m_fFallOff;
        m_fRadius = pSourceOverlay->m_fRadius;
    }
}

// 0x001c899c: ZLightOverlay::ClassInit (20 bytes)
void ZLightOverlay::ClassInit() {
    InitSprites();
}

// 0x001c89b0: ZLightOverlay::InitSprites (152 bytes)
void ZLightOverlay::InitSprites() {
    InitFeedBackSprite();
    m_Setup.m_Flares[0].m_fSize = m_fFlare0Size;
    m_Setup.m_Flares[1].m_fSize = m_fFlare1Size;
    m_Setup.m_Flares[2].m_fSize = m_fFlare2Size;
    m_Setup.m_Flares[3].m_fSize = m_fFlare3Size;
    m_Setup.m_Flares[4].m_fSize = m_fFlare4Size;
    m_Setup.m_Flares[5].m_fSize = m_fFlare5Size;
    for (int i = 0; i != 6; i++) {
        m_pSpriteArrayFlares[i] = InitFlare(&m_Setup.m_Flares[i]);
    }
}

// 0x001c8a48: ZLightOverlay::InitFeedBackSprite (184 bytes)
void ZLightOverlay::InitFeedBackSprite() {
    m_pSpriteArray = new SSpriteArray;
    m_pSpriteArray->lNumSprites = 1;
    m_pSpriteArray->pSpritesRaw = new SSpriteArrayElementRaw[1];
    SSpriteArrayElementRaw *pSprite = m_pSpriteArray->pSpritesRaw;
    vsetzero(pSprite->p);
    pSprite->lColor[0] = 0xffffffff;
    pSprite->lColor[1] = 0xffffffff;
    pSprite->lColor[2] = 0xffffffff;
    pSprite->lColor[3] = 0xffffffff;
    pSprite->fScale[0] = m_fRadius + m_fRadius;
    pSprite->fScale[1] = m_fRadius + m_fRadius;
    pSprite->uv[0] = 0.0f;
    pSprite->uv[1] = 0.0f;
    pSprite->uv[2] = 1.0f;
    pSprite->uv[3] = 0.0f;
    pSprite->uv[4] = 1.0f;
    pSprite->uv[5] = 1.0f;
    pSprite->uv[6] = 0.0f;
    pSprite->uv[7] = 1.0f;
}

// 0x001c8b00: ZLightOverlay::InitFlare (120 bytes)
SSpriteArray *ZLightOverlay::InitFlare(ZFlare *pFlare) {
    if (pFlare->m_fSize == 0.0f) {
        return 0;
    }
    SSpriteArray *pSpriteArray = new SSpriteArray;
    pSpriteArray->lNumSprites = 1;
    SSpriteArrayElement *pFlareSprite = new SSpriteArrayElement[1];
    pSpriteArray->pSprites = pFlareSprite;
    memset(pFlareSprite, 0, sizeof(SSpriteArrayElement));
    pFlareSprite->lColor = 0xffffffff;
    return pSpriteArray;
}

// 0x001c8b78: ZLightOverlay::CalcTrans (236 bytes)
uint32 ZLightOverlay::CalcTrans(ZCameraSpace *pCameraSpace, const float *p0) const {
    V3 v0 = { 0.5f, -0.5f, 0.0f };
    V3 p1;
    p1[2] = p0[2];
    pCameraSpace->Proj3D(p1, v0);
    float fShortestSide = ZMIN(p1[1], p1[0]) + m_fRadius;
    float fTrans = v2len(p0) / fShortestSide;
    if (fTrans > m_fFallOff) {
        return 0;
    }
    if (fTrans < m_fHotSpot) {
        return 255;
    }
    fTrans = (fTrans - m_fHotSpot) / (m_fFallOff - m_fHotSpot);
    return uint32((1.0f - fTrans) * 255.0f);
}

// 0x001c8c64: ZLightOverlay::Update (924 bytes)
uint32 ZLightOverlay::Update(ZCameraSpace *pCameraSpace, const float *p0, uint32 lTrans, const float *vProj) {
    V3 p2;
    V3 vStart;
    V3 vEnd;
    V3 v2;
    V3 a0;
    V3 vDir;
    SExtendedImpactInfo Impact;
    SExtendedImpactInfo Impact1;
    float fColiTrans;

    vStart[0] = 0.0f;
    vStart[1] = 0.0f;
    vStart[2] = p0[2];
#if defined(OPENBLOOD_TARGET_PS2)
    p2 = vStart;
#else
    v3copy(p2, vStart);
#endif
    if (pCameraSpace->m_fFar < p2[2]) {
        p2[2] = pCameraSpace->m_fFar;
    }
    pCameraSpace->Proj3D(p2, vProj);
    memset(vStart, 0, sizeof(vStart));
    memset(vEnd, 0, sizeof(vEnd));
    uint32 lNrLinesColi = 0;
    zmath::vset(v2, 0.0f, m_fRadius * 0.1f, 0.0f);
    zmath::vset(a0, 0.0f, 0.0f, 6.2831845f / m_lNrCheckLines);
    vmmul(vStart, pCameraSpace->m_CameraToRoot.m0[0]);
    const float *vCameraPos = pCameraSpace->m_CameraToRoot.p0;
    vadd(vStart, vCameraPos);
    GetRootPoint(vEnd);
    if (m_lNrCheckLines != 0) {
        vsub(vDir, vEnd, vStart);
        Impact.m_HitCache.lIdHi = 0;
        Impact.m_HitCache.lIdLo = 0;
        Impact.m_iColiMaterialDescId = 0;
        Impact.fPercent = 1.0f;
        if (!ZCollisionBase::s_pCollisionBase->CheckLineColi(&Impact, GT_StdObjs, vStart, vDir, true, COLIMASK_Background, false, true)
            && Impact.pBaseGeom != m_pBaseGeom) {
            for (uint32 i = 0; i != m_lNrCheckLines; i++) {
                v3copy(vDir, v2);
                vmmul(vDir, pCameraSpace->m_CameraToRoot.m0[0]);
                vadd(vDir, vEnd);
                vsub(vDir, vStart);
                Impact1.m_HitCache.lIdHi = 0;
                Impact1.m_HitCache.lIdLo = 0;
                Impact1.m_iColiMaterialDescId = 0;
                Impact1.fPercent = 1.0f;
                if (ZCollisionBase::s_pCollisionBase->CheckLineColi(&Impact1, GT_StdObjs, vStart, vDir, true, COLIMASK_All, true, false)) {
                    if (Impact1.pBaseGeom != m_pBaseGeom) {
                        lNrLinesColi++;
                    }
                }
                vrot(v2, a0);
            }
            fColiTrans = static_cast<float>(lNrLinesColi) / static_cast<float>(m_lNrCheckLines);
            lTrans = uint32(static_cast<float>(lTrans) * (1.0f - fColiTrans));
        } else {
            lTrans = 0;
        }
    }
    return (lTrans << 24) | 0xffffff;
}

// 0x001c9000: ZLightOverlay::DrawBufferViewUpdate (504 bytes)
bool ZLightOverlay::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    M33 m0;
    V3 p0;
    float fZPosition = 6.0f;
    V2 v0;
    V2 v1;
    V3 p1;
    M33 m1;
    uint32 lTrans;
    uint32 lColor;
    uint32 a;

    GetRootTM(m0, p0);
    pCameraSpace->TransformInversMatPos(m0, p0);
    if (p0[2] < fZPosition) {
        return false;
    }
    lTrans = CalcTrans(pCameraSpace, p0);
    if (!lTrans) {
        return false;
    }
    pCameraSpace->Proj2D(v0, p0);
    lColor = Update(pCameraSpace, p0, lTrans, v0);
    lTrans = lColor >> 24;
    if (lTrans == 0) {
        return false;
    }
    mreset(m1);
    for (a = 0; a != 6; a++) {
        ZFlare *pFlare = &m_Setup.m_Flares[a];
        if (pFlare->m_fSize == 0.0f) {
            continue;
        }
        if (pFlare->m_lSprite == 0) {
            continue;
        }
        v1[0] = pFlare->m_fSize;
        v1[1] = -pFlare->m_fSize;
        p1[2] = fZPosition;
        pCameraSpace->Proj3D(p1, v1);
        m_pSpriteArrayFlares[a]->pSprites->lColor = lColor;
        m_pSpriteArrayFlares[a]->pSprites->fScale = p1[0];
        v2copy(v1, v0);
        v2scalar(v1, 1.0f - pFlare->m_fDepth);
        pCameraSpace->Proj3D(p1, v1);
        if (pFlare->m_lSprite != 0) {
            pDrawBuffer->DrawSpriteArray(pFlare->m_lSprite, m_pSpriteArrayFlares[a], m1, p1, 9, false, 0);
        }
    }
    return false;
}

// 0x001c91f8: __static_initialization_and_destruction_0 (340 bytes)

// 0x001c934c: global constructors keyed to ZLightOverlay::m_Id (28 bytes)

// 0x001c9368: global destructors keyed to ZLightOverlay::m_Id (28 bytes)

// 0x004458b4: ZLightOverlay::GetProperties (12 bytes)
const ZPropertyInfo &ZLightOverlay::GetProperties() const {
    return Info;
}

// 0x004458c0: ZLightOverlay::GetObjectId (12 bytes)
TypeID ZLightOverlay::GetObjectId() const {
    return m_Id;
}

// 0x004458cc: ZLightOverlay::GetObjectIdAndMask (28 bytes)
void ZLightOverlay::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004458e8: ZLightOverlay::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLightOverlay::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004458f4: ZLightOverlay::WantDrawBufferControl (8 bytes)
bool ZLightOverlay::WantDrawBufferControl() { return true; }

// 0x004458fc: ZGeomValidator<ZLightOverlay>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLightOverlay>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00445910: ZFactoryProducer<ZLightOverlay>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLightOverlay>::Create(ZGEOMCLASSINFO &);

// 0x00445958: znew_placement<ZLightOverlay, char const*, ZBaseGeom*> (48 bytes)
template ZLightOverlay *znew_placement<ZLightOverlay, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


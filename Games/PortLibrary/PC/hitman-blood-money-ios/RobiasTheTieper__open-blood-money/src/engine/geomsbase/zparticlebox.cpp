#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zparticlebox.h"
#include "engine/geomsbase/_ps2/zparticlebox_asmps2.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sync.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/drawing/old/_ps2/spherechecks.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

TypeID ZParticleBox::m_Id = 0;
TypeID ZParticleBox::m_Mask = 0;
ZFactoryProducer<ZParticleBox> ZParticleBox_Producer(0x2000e2,
    ZGEOMCLASSINFO("ZParticleBox", sizeof(ZParticleBox), 0, 0x2000e2, 0, "ZSTDOBJ",
        ZGeomValidator<ZParticleBox>::SetTypeIDAndMask, &ZParticleBox::m_Id, &ZParticleBox::m_Mask));
ZGEOMCLASSINFO &ZParticleBox::m_OldClassInfo = ZParticleBox_Producer.m_Data;
TypeID ZCubeGridParticles::m_Id = 0;
TypeID ZCubeGridParticles::m_Mask = 0;
ZFactoryProducer<ZCubeGridParticles> ZCubeGridParticles_Producer(0x2000e8,
    ZGEOMCLASSINFO("ZCubeGridParticles", sizeof(ZCubeGridParticles), 0, 0x2000e8, 0, "ZCubeGrid",
        ZGeomValidator<ZCubeGridParticles>::SetTypeIDAndMask, &ZCubeGridParticles::m_Id, &ZCubeGridParticles::m_Mask));
ZGEOMCLASSINFO &ZCubeGridParticles::m_OldClassInfo = ZCubeGridParticles_Producer.m_Data;

extern "C" int DIntr();
extern "C" int EIntr();

#include "engine/system/_ps2/ps2registers.h"

// 0x0018980c: ZCubeGridParticles::ZCubeGridParticles (76 bytes)
ZCubeGridParticles::ZCubeGridParticles(const char *Name, ZBaseGeom *pBaseGeom) : ZCubeGrid(Name, pBaseGeom) {
    m_rParticleBox = 0;
    m_pSpriteBoxes = 0;
    m_pActiveBoxes = 0;
    m_lNrActiveBoxes = 0;
    m_lColor = 0xa0a0a0a0;
}

// 0x00189858: ZCubeGridParticles::~ZCubeGridParticles (76 bytes)
ZCubeGridParticles::~ZCubeGridParticles() {
    if (m_pSpriteBoxes)
        delete m_pSpriteBoxes;
    m_pActiveBoxes = 0;
}

// 0x001898a4: ZCubeGridParticles::~ZCubeGridParticles (80 bytes)

// 0x001898f4: ZCubeGridParticles::ClassInit (188 bytes)
void ZCubeGridParticles::ClassInit() {
    ZGEOM *particleBox = RefToPtr(m_rParticleBox);
    if (!particleBox || !IsGeomType<ZParticleBox>(particleBox))
        m_rParticleBox = 0;
    else
        particleBox->Hide(true);
    m_lColor |= m_lColorAlpha << 24;
    if (m_rParticleBox)
        CreateSpriteArraysFromBoxes();
}

// 0x001899b0: ZCubeGridParticles::GetSubBoxFromOffset (140 bytes)
ZCubeGrid::ZSubBox *ZCubeGridParticles::GetSubBoxFromOffset(uint32 lSubBoxIndex, int32 x, int32 y, int32 z) {
    if (!lSubBoxIndex)
        return 0;
    ZSubBox *subBox = &m_pSubBoxes[lSubBoxIndex - 1];
    if (x > 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[1], 0, y, z);
    if (x < 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[0], 0, y, z);
    if (y > 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[3], x, 0, z);
    if (y < 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[2], x, 0, z);
    if (z > 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[5], x, y, 0);
    if (z < 0)
        return GetSubBoxFromOffset(subBox->m_SideSubBoxes[4], x, y, 0);
    return subBox;
}

// 0x00189a3c: ZCubeGridParticles::CalcSubBoxHistoryMask (256 bytes)
uint32 ZCubeGridParticles::CalcSubBoxHistoryMask(ZSubBox *pSubBox) {
    uint32 historyMask = 0x0fffffff;
    for (int x = 0; x != 3; ++x) {
        for (int y = 0; y != 3; ++y) {
            for (int z = 0; z != 3; ++z) {
                ZSubBox *neighbor = GetSubBoxFromOffset(pSubBox->m_lSubBoxNr, x - 1, y - 1, z - 1);
                if (neighbor && neighbor != pSubBox && (neighbor->m_lEnabled & 0x80))
                    historyMask &= ~(1 << (x + y * 3 + z * 9));
            }
        }
    }
    return historyMask;
}

// 0x00189b3c: ZCubeGridParticles::CreateSpriteArraysFromBoxes (1068 bytes)
void ZCubeGridParticles::CreateSpriteArraysFromBoxes() {
    if (m_pSpriteBoxes)
        delete m_pSpriteBoxes;
    RefToPtr(m_rParticleBox);
    m_pSpriteBoxes = new SSpriteBox[m_lNrSubBoxes];
    memset(m_pSpriteBoxes, 0, m_lNrSubBoxes * sizeof(SSpriteBox));
    ZSubBox *pSubBoxes = m_pSubBoxes;
    m_pActiveBoxes = new ZParticleSubBox[m_lNrSubBoxes];
    ZParticleSubBox *pActiveBox = m_pActiveBoxes;
    m_lNrActiveBoxes = 0;
    SSpriteBox *pSpriteBox = m_pSpriteBoxes;
    uint32 a;
    for (a = 0; a != m_lNrSubBoxes; a++) {
        if (pSubBoxes->m_lEnabled & 0x80) {
            pSubBoxes++;
            continue;
        }
        float *pCorners = pSubBoxes->m_vCorners;
        v3copy(pSpriteBox->vCornerTop1, &pCorners[9]);
        vsub(pSpriteBox->vDirectionTop1, pCorners, pSpriteBox->vCornerTop1);
        v3copy(pSpriteBox->vCornerTop0, &pCorners[21]);
        vsub(pSpriteBox->vDirectionTop0, &pCorners[12], pSpriteBox->vCornerTop0);
        v3copy(pSpriteBox->vCornerBot1, &pCorners[6]);
        vsub(pSpriteBox->vDirectionBot1, &pCorners[3], pSpriteBox->vCornerBot1);
        v3copy(pSpriteBox->vCornerBot0, &pCorners[18]);
        vsub(pSpriteBox->vDirectionBot0, &pCorners[15], pSpriteBox->vCornerBot0);
        vadd(pSpriteBox->vCornerBot0, pSpriteBox->vCornerBot0, pSubBoxes->m_vCenter);
        vadd(pSpriteBox->vCornerBot1, pSpriteBox->vCornerBot1, pSubBoxes->m_vCenter);
        vadd(pSpriteBox->vCornerTop0, pSpriteBox->vCornerTop0, pSubBoxes->m_vCenter);
        vadd(pSpriteBox->vCornerTop1, pSpriteBox->vCornerTop1, pSubBoxes->m_vCenter);
        float fRadius2 = 0.0f;
        V3 vCenter;
        uint32 b;
        vreset(vCenter);
        for (b = 0; b != 8; b++) {
            vadd(vCenter, vCenter, pCorners);
            pCorners += 3;
        }
        vscalar(vCenter, 0.125f);
        pCorners = pSubBoxes->m_vCorners;
        for (b = 0; b != 8; b++) {
            vdist(pCorners, vCenter);
            float fCornerDist2 = vlen2(pCorners);
            pCorners += 3;
            fRadius2 = fCornerDist2 > fRadius2 ? fCornerDist2 : fRadius2;
        }
        uint32 lMask = CalcSubBoxHistoryMask(pSubBoxes);
        for (uint32 a = 0; a != 24; a++)
            pActiveBox->m_vCorners[a] = static_cast<int16>(pSubBoxes->m_vCorners[a]);
        v3copy(pActiveBox->m_vCenter, pSubBoxes->m_vCenter);
        pActiveBox->m_fRadius = ZSqrt(fRadius2);
        pSpriteBox->lMask = lMask;
        m_lNrActiveBoxes++;
        pActiveBox++;
        pSpriteBox++;
        pSubBoxes++;
    }
    delete m_pSubBoxes;
    m_pSubBoxes = 0;
}

// 0x00189f68: ZCubeGridParticles::DrawBufferViewUpdate (1016 bytes)
bool ZCubeGridParticles::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (pCameraSpace->IsMirror())
        return false;
    if (!m_rParticleBox)
        return false;

    ZParticleBox *pParticleBox = static_cast<ZParticleBox *>(RefToPtr(m_rParticleBox));
    SSpriteArrayBox *pArrayBox = 0;
    float fNear = 10.0f;
    float fFar = pParticleBox->m_fParticleDepth;
    float fDirectionScale;
    V3 vCenter;
    uint32 lPrim;
    uint32 lNrClipPlanes;
    float CameraClipPlanes[48];
    float *pCurrentClipPlane;
    uint32 a;
    M33 m0;
    V3 p0;
    V3 p1;
    uint32 lNrVisibleBoxes;
    uint32 lBoxCount;

    pParticleBox->Update();
    fDirectionScale = pParticleBox->m_fDirectionScale;
    lPrim = pParticleBox->m_lParticlePrim;
    lNrClipPlanes = pCameraSpace->m_lNrClipPlanes;
    vreset(vCenter);
    memcpy(CameraClipPlanes, pCameraSpace->m_ClipPlanes, lNrClipPlanes * 16);
    pCurrentClipPlane = m_SpriteClipPlanes.ClipPlanes;
    m_SpriteClipPlanes.lNrClipPlanes = lNrClipPlanes;
    mcpy(m0, pCameraSpace->m_CameraToRoot.m0[0]);
    v3copy(p0, pCameraSpace->m_CameraToRoot.p0);
    GetLocalMatPos(m0, p0);
    for (a = 0; a != lNrClipPlanes; a++) {
        float plane[4];
        v4copy(plane, &CameraClipPlanes[a * 4]);
        if (plane[2] > 0.99987793f)
            plane[3] = -fFar;
        if (plane[2] < -0.99987793f)
            plane[3] = fNear;
        vmmul(pCurrentClipPlane, plane, m0);
        vaddscalar(p1, p0, pCurrentClipPlane, -plane[3]);
        pCurrentClipPlane[3] = -ZDot(pCurrentClipPlane, p1);
        pCurrentClipPlane[3] *= vnorm(pCurrentClipPlane);
        pCurrentClipPlane += 4;
#if defined(OPENBLOOD_TARGET_PS2)
        if (a == 1) {
            DIntr();
            while (ReadSpr1Chcr() & DMA_CHCR_STR) {
            }
            WriteSpr1Madr(m_pActiveBoxes);
            WriteSpr1Sadr(0);
            WriteSpr1Qwc(PARTICLE_BOX_TRANSFER_QUADWORDS);
            WriteSpr1Chcr(DMA_CHCR_STR);
            ZSyncMemory();
            EIntr();
        }
#endif
    }
    lNrVisibleBoxes = ZParticleBox_CalcVisi(m_pActiveBoxes, m_SpriteClipPlanes.ClipPlanes, m_lNrActiveBoxes);
    GetRootTM(m0, p0);
    vsub(p0, p0, pCameraSpace->m_CameraToRoot.p0);
    vmtmul(p0, pCameraSpace->m_CameraToRoot.m0[0]);
    mmtmul(m0, pCameraSpace->m_CameraToRoot.m0[0]);
    lBoxCount = 0;
    const uint32 *pVisibleBox = reinterpret_cast<const uint32 *>(SPR_VISIBLE_BOX_INDICES);
    for (a = 0; a != lNrVisibleBoxes; a++) {
        uint32 lBoxIndex = pVisibleBox[a];
        SSpriteBox *pSpriteBox = &m_pSpriteBoxes[lBoxIndex];
        if (pArrayBox && lBoxCount == 32) {
            pArrayBox->lNrBoxes = lBoxCount;
            pDrawBuffer->DrawSpriteArray(lPrim, pArrayBox, m0, p0, 9, true, 0);
            lBoxCount = 0;
        }
        if (!lBoxCount) {
            pArrayBox = pParticleBox->GetUnusedSpriteArrayBox();
            if (!pArrayBox)
                return false;
            pArrayBox->fFar = fFar;
            pArrayBox->fNear = fNear;
            pArrayBox->pSpriteClipPlanes = &m_SpriteClipPlanes;
            pArrayBox->fDirectionScale = fDirectionScale;
            pArrayBox->lColor = m_lColor;
        }
        pArrayBox->pBoxes[lBoxCount] = pSpriteBox;
        lBoxCount++;
    }
    if (!lBoxCount)
        return false;
    pArrayBox->lNrBoxes = lBoxCount;
    pDrawBuffer->DrawSpriteArray(lPrim, pArrayBox, m0, p0, 9, true, 0);
    return false;
}

// 0x0018a360: ZParticleBox::ZParticleBox (152 bytes)
ZParticleBox::ZParticleBox(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    // The original writes each vector through the inline zmath.h component setter,
    // which keeps one base pointer per vector and stores literal zeroes directly.
    float *vSpawnMul = m_vSpawnMul;
    vsetzero(vSpawnMul);
    float *vSpawnAdd = m_vSpawnAdd;
    zmath::vset(vSpawnAdd, 0.0f, -1.0f, 0.0f);
    float *vSize = m_vSize;
    zmath::vset(vSize, 100.0f, 100.0f, 100.0f);
    m_lParticlePrim = 0;
    m_lNrParticles = 0;
    m_pParticles = 0;
    m_pSprites = 0;
    m_lRemUpdateFrameCount = -1;
    m_lRemFrameCount = -1;
    m_lDrawCount = 0;
}

// 0x0018a3f8: ZParticleBox::~ZParticleBox (92 bytes)
ZParticleBox::~ZParticleBox() {
    if (m_pParticles)
        delete m_pParticles;
    if (m_pSprites)
        delete m_pSprites;
}

// 0x0018a454: ZParticleBox::~ZParticleBox (96 bytes)

// 0x0018a4b4: ZParticleBox::CalcCenSize (76 bytes)
void ZParticleBox::CalcCenSize() {
    SetSize(m_vSize);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x0018a500: ZParticleBox::CopyData (56 bytes)
void ZParticleBox::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    Display(true);
}

// 0x0018a538: ZParticleBox::ClassInit (1232 bytes)
void ZParticleBox::ClassInit() {
    V3 vScalar;
    V3 s0;
    s0[0] = 1.0f / m_vSize[0];
    s0[1] = 1.0f / m_vSize[1];
    s0[2] = 1.0f / m_vSize[2];
    __builtin_memcpy(vScalar, s0, sizeof(V3));
    vmul(m_vSpawnMul, vScalar);
    vmul(m_vSpawnAdd, vScalar);
    m_fParticleSize *= 0.5f;
    if (m_fDirectionScale != 0.0f)
        m_pSprites = reinterpret_cast<SSpriteArrayElement *>(new SSpriteArrayElementBoxDirection[m_lNrParticles]);
    else
        m_pSprites = reinterpret_cast<SSpriteArrayElement *>(new SSpriteArrayElementBox[m_lNrParticles]);
    memset(m_SpriteArrayBox, 0, sizeof(m_SpriteArrayBox));
    for (uint32 a = 0; a != 4; a++) {
        m_SpriteArrayBox[a].lNumSprites = m_lNrParticles;
        m_SpriteArrayBox[a].fDirectionScale = m_fDirectionScale;
        m_SpriteArrayBox[a].pSprites = m_pSprites;
        m_SpriteArrayBox[a].lColor = 0xffffffff;
    }
    m_pParticles = new ZParticle[m_lNrParticles];
    ZParticle *pParticle = m_pParticles;
    float fCurrentU = 0.0f;
    float fScale = m_fParticleSize;
    uint32 a;
    if (m_fDirectionScale != 0.0f) {
        SSpriteArrayElementBoxDirection *pSprite = reinterpret_cast<SSpriteArrayElementBoxDirection *>(m_pSprites);
        float fNrParticlesUV[4] = { 0.4f, 0.7f, 0.9f, 1.0f };
        uint32 lCurrentClip = 0;
        int32 lNextChange = fNrParticlesUV[0] * static_cast<int32>(m_lNrParticles);
        for (a = 0; a != m_lNrParticles; a++) {
            if (lNextChange < a) {
                if (lCurrentClip < 3)
                    lCurrentClip++;
                lNextChange = fNrParticlesUV[lCurrentClip] * static_cast<int32>(m_lNrParticles);
                fCurrentU += 0.25f;
                if (fCurrentU > 1.0f)
                    fCurrentU = 1.0f;
            }
            CalcSpawnSpeed(pParticle->m_vSpeed);
            pSprite->fScale = fScale;
            pSprite->fULeft = fCurrentU;
            pSprite->fURight = fCurrentU + 0.25f;
            pSprite->lMask1 = 0;
            pSprite->lMask2 = 0;
            zmath::vset(pSprite->p, ZAbs(GetRandom()), ZAbs(GetRandom()), ZAbs(GetRandom()));
            vsetzero(pSprite->vDirection);
            pParticle->m_lHistory = 0;
            pSprite++;
            pParticle++;
        }
    } else {
        SSpriteArrayElementBox *pSprite = reinterpret_cast<SSpriteArrayElementBox *>(m_pSprites);
        for (a = 0; a != m_lNrParticles; a++) {
            CalcSpawnSpeed(pParticle->m_vSpeed);
            pSprite->fScale = fScale;
            pSprite->fULeft = fCurrentU;
            pSprite->fURight = fCurrentU + 0.25f;
            fCurrentU += 0.25f;
            if (fCurrentU >= 1.0f)
                fCurrentU = 0.0f;
            pSprite->lMask1 = 0;
            pSprite->lMask2 = 0;
            zmath::vset(pSprite->p, ZAbs(GetRandom()), ZAbs(GetRandom()), ZAbs(GetRandom()));
            pParticle->m_lHistory = 0;
            pSprite++;
            pParticle++;
        }
    }
    float Corners[24];
    v3copy(s0, BaseGeom()->m_vSize);
    zmath::vset(&Corners[0], s0[0], s0[1], s0[2]);
    zmath::vset(&Corners[3], s0[0], -s0[1], s0[2]);
    zmath::vset(&Corners[6], -s0[0], -s0[1], s0[2]);
    zmath::vset(&Corners[9], -s0[0], s0[1], s0[2]);
    zmath::vset(&Corners[12], s0[0], s0[1], -s0[2]);
    zmath::vset(&Corners[15], s0[0], -s0[1], -s0[2]);
    zmath::vset(&Corners[18], -s0[0], -s0[1], -s0[2]);
    zmath::vset(&Corners[21], -s0[0], s0[1], -s0[2]);
    m_Box.lMask = 0x7fffffff;
    v3copy(m_Box.vCornerBot0, &Corners[18]);
    vsub(m_Box.vDirectionBot0, &Corners[6], &Corners[18]);
    v3copy(m_Box.vCornerBot1, &Corners[15]);
    vsub(m_Box.vDirectionBot1, &Corners[3], &Corners[15]);
    v3copy(m_Box.vCornerTop0, &Corners[21]);
    vsub(m_Box.vDirectionTop0, &Corners[9], &Corners[21]);
    v3copy(m_Box.vCornerTop1, &Corners[12]);
    vsub(m_Box.vDirectionTop1, &Corners[0], &Corners[12]);
    for (a = 0; a != 100; a++)
        UpdateParticlePositions(1.0f);
}

// 0x0018aa08: ZParticleBox::CalcHistoryMask (200 bytes)
uint32 ZParticleBox::CalcHistoryMask(uint32 lHistory) const {
    int x = 1;
    int y = 1;
    int z = 1;
    uint32 mask = 0;
    for (uint32 step = 0; step != 10; step++) {
        uint32 side = lHistory & 7;
        lHistory >>= 3;
        switch (side) {
        case HISTORY_NEGATIVE_X:
            x--;
            break;
        case HISTORY_POSITIVE_X:
            x++;
            break;
        case HISTORY_POSITIVE_Y:
            y++;
            break;
        case HISTORY_NEGATIVE_Y:
            y--;
            break;
        case HISTORY_POSITIVE_Z:
            z++;
            break;
        case HISTORY_NEGATIVE_Z:
            z--;
            break;
        }
        if (static_cast<uint32>(x) >= 3 || static_cast<uint32>(y) >= 3 || static_cast<uint32>(z) >= 3)
            break;
        mask |= 1u << (z * 9 + y * 3 + x);
    }
    return mask ? mask : 0x7fffffff;
}

// 0x0018aad0: FlipCallBack (48 bytes)
void FlipCallBack(void *pData) {
    static_cast<ZParticleBox *>(pData)->UpdateParticlePositions(g_pSysInterface->DeltaFrameTime * 60.0f);
}

// 0x0018ab00: ZParticleBox::Update (72 bytes)
void ZParticleBox::Update() {
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    if (m_lRemUpdateFrameCount != lFrameCount) {
        m_lRemUpdateFrameCount = lFrameCount;
#if defined(OPENBLOOD_TARGET_PS2)
        static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst)->AddFlipCallBack(FlipCallBack, this);
#else
        AddRenderFlipCallBack(FlipCallBack, this);
#endif
    }
}

// 0x0018ab48: ZParticleBox::GetUnusedSpriteArrayBox (88 bytes)
SSpriteArrayBox *ZParticleBox::GetUnusedSpriteArrayBox() {
    if (m_lRemFrameCount != g_pSysInterface->m_lFrameCount) {
        m_lDrawCount = 0;
        m_lRemFrameCount = g_pSysInterface->m_lFrameCount;
    } else {
        ++m_lDrawCount;
    }
    if (m_lDrawCount >= 4)
        return 0;
    return &m_SpriteArrayBox[m_lDrawCount];
}

// 0x0018aba0: ZParticleBox::UpdateParticlePositions (80 bytes)
void ZParticleBox::UpdateParticlePositions(float fFramesPassed) {
    ZParticle *pParticle = m_pParticles;
    if (m_fDirectionScale != 0.0f) {
        SSpriteArrayElementBoxDirection *pSprite = reinterpret_cast<SSpriteArrayElementBoxDirection *>(m_pSprites);
        ZParticleBox_UpdateParticlePositionsDirScale(pSprite, pParticle, m_lNrParticles, fFramesPassed, m_fDirectionScale);
    } else {
        SSpriteArrayElementBox *pSprite = reinterpret_cast<SSpriteArrayElementBox *>(m_pSprites);
        ZParticleBox_UpdateParticlePositions(pSprite, pParticle, m_lNrParticles, fFramesPassed);
    }
}

// 0x0018abf0: ZParticleBox::CalcSpawnSpeed (164 bytes)
void ZParticleBox::CalcSpawnSpeed(float *vSpeed) {
    float x = GetRandom();
    float y = GetRandom();
    float z = GetRandom();
    vSpeed[0] = x;
    vSpeed[1] = y;
    vSpeed[2] = z;
    vmul(vSpeed, m_vSpawnMul);
    vadd(vSpeed, vSpeed, m_vSpawnAdd);
}

// 0x0018ac94: ZParticleBox::GetRandom (88 bytes)
float ZParticleBox::GetRandom() {
    return g_pSysInterface->Rand(0, 0) * 0.000061038881f - 1.0f;
}

// 0x0018acec: ZParticleBox::DrawUpdate (20 bytes)
void ZParticleBox::DrawUpdate() {
    Update();
}

// 0x0018ad00: ZParticleBox::DrawBufferViewUpdate (312 bytes)
bool ZParticleBox::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (pCameraSpace->IsMirror())
        return false;
    SSpriteArrayBox *pArrayBox = GetUnusedSpriteArrayBox();
    if (!pArrayBox)
        return false;
    if (!m_lParticlePrim)
        return false;
    M33 m0;
    V3 p0;
    GetRootTM(m0, p0);
    const float *cameraPosition = pCameraSpace->m_CameraToRoot.p0;
    vsub(p0, cameraPosition);
    vmtmul(p0, pCameraSpace->m_CameraToRoot.m0[0]);
    mmtmul(m0, pCameraSpace->m_CameraToRoot.m0[0]);
    pArrayBox->fFar = m_fParticleDepth;
    pArrayBox->pBoxes[0] = &m_Box;
    pArrayBox->fNear = 10.0f;
    pArrayBox->lColor = 0xffffffff;
    pArrayBox->lNrBoxes = 1;
    pArrayBox->fDirectionScale = m_fDirectionScale;
    pDrawBuffer->DrawSpriteArray(m_lParticlePrim, pArrayBox, m0, p0, 9, true, 0);
    return false;
}

// 0x0018ae38: __static_initialization_and_destruction_0 (608 bytes)

// 0x0018b098: global constructors keyed to ZParticleBox::m_Id (28 bytes)

// 0x0018b0b4: global destructors keyed to ZParticleBox::m_Id (28 bytes)

// 0x0044118c: ZParticleBox::GetProperties (12 bytes)
const ZPropertyInfo &ZParticleBox::GetProperties() const {
    return Info;
}

// 0x00441198: ZParticleBox::GetObjectId (12 bytes)
TypeID ZParticleBox::GetObjectId() const {
    return m_Id;
}

// 0x004411a4: ZParticleBox::GetObjectIdAndMask (28 bytes)
void ZParticleBox::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004411c0: ZParticleBox::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZParticleBox::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004411cc: ZParticleBox::WantDrawBufferControl (8 bytes)
bool ZParticleBox::WantDrawBufferControl() { return true; }

// 0x004411d4: ZParticleBox::HasDrawUpdate (8 bytes)
bool ZParticleBox::HasDrawUpdate() { return true; }

// 0x004411dc: ZCubeGridParticles::GetProperties (12 bytes)
const ZPropertyInfo &ZCubeGridParticles::GetProperties() const {
    return Info;
}

// 0x004411e8: ZCubeGridParticles::GetObjectId (12 bytes)
TypeID ZCubeGridParticles::GetObjectId() const {
    return m_Id;
}

// 0x004411f4: ZCubeGridParticles::GetObjectIdAndMask (28 bytes)
void ZCubeGridParticles::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441210: ZCubeGridParticles::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCubeGridParticles::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044121c: ZCubeGridParticles::HasDrawUpdate (8 bytes)
bool ZCubeGridParticles::HasDrawUpdate() { return true; }

// 0x00441224: ZCubeGridParticles::WantDrawBufferControl (8 bytes)
bool ZCubeGridParticles::WantDrawBufferControl() { return true; }

// 0x0044122c: ZGeomValidator<ZParticleBox>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZParticleBox>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441240: ZGeomValidator<ZCubeGridParticles>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCubeGridParticles>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441254: ZFactoryProducer<ZParticleBox>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZParticleBox>::Create(ZGEOMCLASSINFO &);

// 0x0044129c: ZFactoryProducer<ZCubeGridParticles>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCubeGridParticles>::Create(ZGEOMCLASSINFO &);

template ZParticleBox *znew_placement<ZParticleBox, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

template ZCubeGridParticles *znew_placement<ZCubeGridParticles, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);


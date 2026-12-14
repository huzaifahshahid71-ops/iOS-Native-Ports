#include "engine/drawing/old/zoldgeometrydecal.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/zstdlib/uvproject.h"
#include "openblood/crt.h"

uint16 g_zoffset = 0;

uint8 g_bias = 10;

// 0x002824d8: ZGeometryDecal::ZGeometryDecal (128 bytes)
ZGeometryDecal::ZGeometryDecal() {
    m_Active.m_lNrEntries = 0;
    m_DecalMarks.Reset();
    m_lNrPrimArrays = 0;
    m_lMaxCreatedPerFrame = 128;
    m_lTotalDrawBaseAlloc = 0;
}

// 0x00282558: ZGeometryDecal::~ZGeometryDecal (112 bytes)
ZGeometryDecal::~ZGeometryDecal() {
    End();
    if (m_lTotalDrawBaseAlloc)
        ZDebugBreak();
}

// 0x002825c8: ZGeometryDecal::~ZGeometryDecal (116 bytes)

// 0x0028263c: ZGeometryDecal::Flush (320 bytes)
void ZGeometryDecal::Flush() {
    uint32 a;
    for (a = 0; a != m_Active.Count(); a++) {
        ZDecalMark *pDecalMark = m_Active[a];
        Destroy(pDecalMark);
        if (pDecalMark->m_lControl & DECALMARK_Removed) {
            m_DecalMarks.Remove(pDecalMark);
            m_Active.RemoveAt(a--);
        } else {
            pDecalMark->m_lControl = (pDecalMark->m_lControl & (DECALMARK_StoreUV | DECALMARK_CallBackChanged)) | DECALMARK_DeferredCreate;
        }
    }
    for (a = 0; a != m_lNrPrimArrays; a++) {
        m_PrimArrays[a].Flush();
    }
    m_lMaxCreatedPerFrame = 128;
    if (m_lTotalDrawBaseAlloc)
        ZDebugBreak();
}

// 0x0028277c: ZGeometryDecal::Init (32 bytes)
void ZGeometryDecal::Init() {
#if !defined(OPENBLOOD_TARGET_PS2)
    ClearBoneDecals();
#endif
    m_Active.m_lNrEntries = 0;
    m_DecalMarks.Reset();
}

// 0x0028279c: ZGeometryDecal::End (172 bytes)
void ZGeometryDecal::End() {
    uint32 index;
    for (index = 0; index != m_Active.m_lNrEntries; ++index)
        Destroy(m_Active.m_Array[index]);
    for (index = 0; index != m_lNrPrimArrays; ++index)
        m_PrimArrays[index].Destroy();
    m_lNrPrimArrays = 0;
    m_DecalMarks.Reset();
    m_Active.m_lNrEntries = 0;
}

// 0x00282848: ZGeometryDecal::Update (612 bytes)
void ZGeometryDecal::Update() {
    if (!m_lNrPrimArrays)
        return;
    int32 lMaxCreatedPerFrame = m_lMaxCreatedPerFrame;
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    for (uint32 a = 0; a != m_Active.Count(); a++) {
        ZDecalMark *pDecalMark = m_Active[a];
        for (uint32 b = 0; b != pDecalMark->m_lNumEntries; b++) {
            ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(pDecalMark->m_Entries[b].m_rBaseGeom);
            if (!pBaseGeom) {
                Destroy(pDecalMark);
                pDecalMark->m_lControl |= DECALMARK_DeferredCreate;
                break;
            }
            if (pBaseGeom->m_lDrawId) {
                ZOldDrawEntryBase *pDrawEntry = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->GetDrawEntry(pBaseGeom->m_lDrawId);
                if (pDrawEntry->m_lFrameStart == lFrameCount) {
                    Destroy(pDecalMark);
                    pDecalMark->m_lControl |= DECALMARK_DeferredCreate;
                    break;
                }
            }
        }
        if (pDecalMark->m_lControl) {
            if (pDecalMark->m_lControl & DECALMARK_Removed) {
                Destroy(pDecalMark);
                m_Active.RemoveAt(a--);
                m_DecalMarks.Remove(pDecalMark);
            } else {
                if (pDecalMark->m_lControl & DECALMARK_DeferredCreate) {
                    pDecalMark->m_lControl &= ~(DECALMARK_Create | DECALMARK_DeferredCreate);
                    Create(pDecalMark);
                } else if (pDecalMark->m_lControl & DECALMARK_Create) {
                    if (!lMaxCreatedPerFrame)
                        continue;
                    lMaxCreatedPerFrame--;
                    pDecalMark->m_lControl &= ~(DECALMARK_Create | DECALMARK_DeferredCreate);
                    Create(pDecalMark);
                }
                if (pDecalMark->m_lControl & DECALMARK_OpacityChanged) {
                    pDecalMark->m_lControl &= ~DECALMARK_OpacityChanged;
                    SetOpacity(pDecalMark);
                }
                if (pDecalMark->m_CallBackDecal) {
                    pDecalMark->m_CallBackDecal(pDecalMark, pDecalMark->m_pCallBackData, pDecalMark->m_lCallBackValue);
                    pDecalMark->m_CallBackDecal = 0;
                    pDecalMark->m_lControl &= ~DECALMARK_CallBackChanged;
                }
            }
        }
    }
    m_lMaxCreatedPerFrame = 1;
}

// 0x00282aac: ZGeometryDecal::Add (456 bytes)
uintptr ZGeometryDecal::Add(const float *vPosition, const float *vDirection, uint32 lArrayIndex, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, bool bStoreUV, float fRotation) {
    ZDecalMark *pDecalMark = m_DecalMarks.Add();
    if (!pDecalMark)
        return 0;
    memset(pDecalMark, 0, sizeof(ZDecalMark));
    vcopy(pDecalMark->m_vPosition, vPosition);
    vcopy(pDecalMark->m_vDirection, vDirection);
    pDecalMark->m_fRotation = fRotation + 90.0f;
    pDecalMark->m_lArrayIndex = lArrayIndex;
    pDecalMark->m_lSourcePrim = lSourcePrim;
    pDecalMark->m_lControl = DECALMARK_Create;
    pDecalMark->m_fRadius[0] = fRadiusX;
    pDecalMark->m_fRadius[1] = fRadiusY;
    pDecalMark->m_fOpacity = 1.0f;
    float *pTextureSize = pDecalMark->m_fExtraTextureSize;
    float textureX = fExtraTextureSize[0];
    float textureY = fExtraTextureSize[1];
    float textureZ = fExtraTextureSize[2];
    float textureW = fExtraTextureSize[3];
    pTextureSize[0] = textureX;
    pTextureSize[1] = textureY;
    pTextureSize[2] = textureZ;
    pTextureSize[3] = textureW;
    if (bStoreUV)
        pDecalMark->m_lControl |= DECALMARK_StoreUV;
    m_Active.Add(pDecalMark);
    return reinterpret_cast<uintptr>(pDecalMark);
}

// 0x00282c74: ZGeometryDecal::Modify (20 bytes)
void ZGeometryDecal::Modify(uintptr lHandle, float fOpacity) {
    ZDecalMark *pDecalMark = reinterpret_cast<ZDecalMark *>(lHandle);
    pDecalMark->m_fOpacity = fOpacity;
    pDecalMark->m_lControl |= DECALMARK_OpacityChanged;
}

// 0x00282c88: ZGeometryDecal::Remove (16 bytes)
void ZGeometryDecal::Remove(uintptr lHandle) {
    ZDecalMark *pDecalMark = reinterpret_cast<ZDecalMark *>(lHandle);
    pDecalMark->m_lControl |= DECALMARK_Removed;
}

// 0x00282c98: ZGeometryDecal::SetCallBack (28 bytes)
void ZGeometryDecal::SetCallBack(uintptr lHandle, DECALCALLBACK CallBackDecal, void *pCallBackData, uint32 lCallBackValue) {
    ZDecalMark *pDecalMark = reinterpret_cast<ZDecalMark *>(lHandle);
    pDecalMark->m_CallBackDecal = CallBackDecal;
    pDecalMark->m_pCallBackData = pCallBackData;
    pDecalMark->m_lCallBackValue = lCallBackValue;
    pDecalMark->m_lControl |= DECALMARK_CallBackChanged;
}

// 0x00282cb4: ZGeometryDecal::Destroy (308 bytes)
void ZGeometryDecal::Destroy(ZDecalMark *pDecalMark) {
    if (g_pEngineData->m_pGeomBuffer) {
        for (uint32 i = 0; i != pDecalMark->m_lNumEntries; i++) {
            ZMarkEntry *pEntry = &pDecalMark->m_Entries[i];
            ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(pEntry->m_rBaseGeom);
            if (pEntry->m_lPrim) {
                if (pBaseGeom)
                    static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->DetachPrim(pBaseGeom, pEntry->m_lPrim);
                GetPrimArray(pDecalMark->m_lArrayIndex)->Free(ZPrimHandle(pEntry->m_lPrim));
            }
        }
    }
    pDecalMark->m_lNumEntries = 0;
    if (pDecalMark->m_pStoredUV) {
        IDraw::Instance().Free(pDecalMark->m_pStoredUV, pDecalMark->m_lStoredUVSize);
        m_lTotalDrawBaseAlloc -= pDecalMark->m_lStoredUVSize;
        pDecalMark->m_pStoredUV = 0;
        pDecalMark->m_lStoredUVSize = 0;
    }
}

// 0x00282de8: ZGeometryDecal::SetOpacity (12 bytes)
void ZGeometryDecal::SetOpacity(ZDecalMark *pDecalMark) {
    char szDebugText[384];
}

// 0x00282df4: AddSingleDecal (1312 bytes)
void AddSingleDecal(ZDecalMark *pDecalMark, const SDecalWorkIn *pIn, SDecalWorkOut *pOut) {
    V3 vFaceNorm;
    V3 vMarkCen;
    V3 v0;
    V3 v1;
    float vFaceMarkVerts[12];
    M33 mMarkCoordSys;
    M33 mrot;
    float pInclusiveVerts[21];
    uint32 lNrVerts;
    ZUVProject UVProjectMark;
    float t[8];
    float TextureCds[14];
    uint32 a;
    uint32 lUseNrTriangles;
    int32 lTooMany;
    float Tri[9];
    float TriTex[6];

    vsub(v0, &pOut->FaceVerts[3], &pOut->FaceVerts[0]);
    vsub(v1, &pOut->FaceVerts[6], &pOut->FaceVerts[0]);
    vcross(vFaceNorm, v1, v0);
    vnorm(vFaceNorm);
    if (ZDot(vFaceNorm, pIn->vShootDir) > -0.2f)
        return;
    ClipLinePlane(vMarkCen, pOut->FaceVerts, vFaceNorm, pIn->vColiPoint, pIn->vColiVect);
    vneg(vFaceNorm);
    if (ZAbs(ZDot(vFaceNorm, pIn->vGlobalUp)) > 0.9f)
        createmat(mMarkCoordSys, vFaceNorm, 0);
    else
        createmat(mMarkCoordSys, vFaceNorm, pIn->vGlobalUp);
    mrotaxis(pDecalMark->m_fRotation, mMarkCoordSys[0], mMarkCoordSys[1], mMarkCoordSys[2], mrot);
    mmmul(mMarkCoordSys, mrot);
    vneg(vFaceNorm);
    vscalar(&mMarkCoordSys[6], pIn->fRadiusX);
    vscalar(&mMarkCoordSys[3], pIn->fRadiusY);
    vsub(vFaceMarkVerts, vMarkCen, &mMarkCoordSys[6]);
    vadd(&vFaceMarkVerts[3], vMarkCen, &mMarkCoordSys[6]);
    v3copy(&vFaceMarkVerts[6], &vFaceMarkVerts[3]);
    v3copy(&vFaceMarkVerts[9], vFaceMarkVerts);
    vsub(vFaceMarkVerts, &mMarkCoordSys[3]);
    vsub(&vFaceMarkVerts[3], &mMarkCoordSys[3]);
    vadd(&vFaceMarkVerts[6], &mMarkCoordSys[3]);
    vadd(&vFaceMarkVerts[9], &mMarkCoordSys[3]);
    lNrVerts = MakeInclusivePolygon(pInclusiveVerts, vFaceMarkVerts, 4, pOut->FaceVerts, 3, vFaceNorm);
    if (lNrVerts < 2)
        return;
    t[0] = pDecalMark->m_fExtraTextureSize[1] + 1.0f;
    t[1] = -pDecalMark->m_fExtraTextureSize[0];
    t[2] = pDecalMark->m_fExtraTextureSize[1] + 1.0f;
    t[3] = pDecalMark->m_fExtraTextureSize[2] + 1.0f;
    t[4] = -pDecalMark->m_fExtraTextureSize[3];
    t[5] = pDecalMark->m_fExtraTextureSize[2] + 1.0f;
    t[6] = -pDecalMark->m_fExtraTextureSize[3];
    t[7] = -pDecalMark->m_fExtraTextureSize[0];
    UVProjectMark.CalcST(&vFaceMarkVerts[3], &vFaceMarkVerts[0], &vFaceMarkVerts[6], vFaceNorm, t);
    for (a = 0; a != lNrVerts; a++)
        UVProjectMark.CalcUV(&TextureCds[a * 2], &pInclusiveVerts[a * 3]);
    lUseNrTriangles = lNrVerts - 2;
    lTooMany = pOut->lNrTrisInMark + lUseNrTriangles - 32;
    if (lTooMany > 0)
        lUseNrTriangles -= lTooMany;
    v3copy(Tri, pInclusiveVerts);
    v2copy(TriTex, TextureCds);
    for (a = 0; a != lUseNrTriangles; a++) {
        v3copy(&Tri[3], &pInclusiveVerts[a * 3 + 3]);
        v3copy(&Tri[6], &pInclusiveVerts[a * 3 + 6]);
        float *pTex = &TriTex[2];
        pTex[0] = TextureCds[a * 2 + 2];
        pTex[1] = TextureCds[a * 2 + 3];
        pTex[2] = TextureCds[a * 2 + 4];
        pTex[3] = TextureCds[a * 2 + 5];
        pOut->pTriangleUVCds[0] = TriTex[0];
        pOut->pTriangleUVCds[1] = TriTex[1];
        pOut->pTriangleUVCds[2] = TriTex[2];
        pOut->pTriangleUVCds[3] = TriTex[3];
        pOut->pTriangleUVCds[4] = TriTex[4];
        pOut->pTriangleUVCds[5] = TriTex[5];
        pOut->pTriangleUVCds += 6;
        v3copy(pOut->pTriangleVertices, Tri);
        v3copy(pOut->pTriangleVertices + 3, &Tri[3]);
        v3copy(pOut->pTriangleVertices + 6, &Tri[6]);
        pOut->pTriangleVertices += 9;
        v3copy(pOut->pTriangleNormals, vFaceNorm);
        v3copy(pOut->pTriangleNormals + 3, vFaceNorm);
        v3copy(pOut->pTriangleNormals + 6, vFaceNorm);
        pOut->pTriangleNormals += 9;
        pOut->lNrTrisInMark++;
        if (pOut->lNrTrisInMark == 32)
            return;
    }
}

// 0x00283314: ZGeometryDecal::Create (2140 bytes)
void ZGeometryDecal::Create(ZDecalMark *pDecalMark) {
    M33 M;
    SDecalWorkIn sSetup;
    float fRadius;
    V3 vS;
    char MemBuffer[8192];
    uint32 lNrStrips;
    ZRawStrip *pRawStrips;
    float TriangleUVCds[1536];
    float TriangleVertices[288];
    float TriangleNormals[288];
    float *pBufferTriangleUVCds;

    mreset(M);
    sSetup.fRadiusX = pDecalMark->m_fRadius[0];
    sSetup.fRadiusY = pDecalMark->m_fRadius[1];
    if (sSetup.fRadiusX < 1.0f)
        sSetup.fRadiusX = 1.0f;
    if (sSetup.fRadiusY < 1.0f)
        sSetup.fRadiusY = 1.0f;
    fRadius = sSetup.fRadiusY;
    if (fRadius < sSetup.fRadiusX)
        fRadius = sSetup.fRadiusX;
    zmath::vset(vS, fRadius, fRadius, fRadius);
    ZCollisionBase::s_pCollisionBase->GetStripsInsideBox(&lNrStrips, MemBuffer, sizeof(MemBuffer), M,
        pDecalMark->m_vPosition, vS, COLIMASK_Background | COLIMASK_Shot, 1, 0, GT_StdObjs);
    pRawStrips = reinterpret_cast<ZRawStrip *>(MemBuffer);
    pBufferTriangleUVCds = TriangleUVCds;
    while (lNrStrips) {
        ZBaseGeom *pBaseGeom = pRawStrips->m_pBaseGeom;
        if (pDecalMark->m_lNumEntries == 8)
            break;
        if (pBaseGeom && g_pRenderDll->m_pPrimControl->HasKeys(pBaseGeom->GetPrimHandle())) {
            lNrStrips--;
            pRawStrips = pRawStrips->Next();
            continue;
        }
        if (!pBaseGeom->m_lDrawId) {
            pDecalMark->m_Entries[pDecalMark->m_lNumEntries].m_rBaseGeom = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
            pDecalMark->m_Entries[pDecalMark->m_lNumEntries].m_lPrim = 0;
            pDecalMark->m_lNumEntries++;
            while (lNrStrips && pBaseGeom == pRawStrips->m_pBaseGeom) {
                lNrStrips--;
                pRawStrips = pRawStrips->Next();
            }
            continue;
        }
        SDecalWorkOut sVertices;
        M33 mRoot;
        V3 vRoot;
        sVertices.lNrTrisInMark = 0;
        vcopy(sSetup.vColiPoint, pDecalMark->m_vPosition);
        vcopy(sSetup.vColiVect, pDecalMark->m_vDirection);
        sVertices.pTriangleUVCds = pBufferTriangleUVCds;
        sVertices.pTriangleVertices = TriangleVertices;
        sVertices.pTriangleNormals = TriangleNormals;
        pBaseGeom->GetLocalPoint(sSetup.vColiPoint);
        pBaseGeom->GetLocalVect(sSetup.vColiVect);
        zmath::vset(sSetup.vGlobalUp, 0.0f, 1.0f, 0.0f);
        pBaseGeom->GetLocalVect(sSetup.vGlobalUp);
        vcopy(sSetup.vShootDir, sSetup.vColiVect);
        vnorm(sSetup.vShootDir);
        pBaseGeom->GetRootTM(mRoot, vRoot);
        while (lNrStrips && pBaseGeom == pRawStrips->m_pBaseGeom) {
            uint32 lSubPrim = ZCollisionBase::s_pCollisionBase->GetPrimFromStripUniqueId(&pRawStrips->m_HitCache);
            const SPrimStrips *pSubPrim = static_cast<const SPrimStrips *>(ResolvePrim(lSubPrim));
            if ((pSubPrim->lType != PRIMTYPE_STRIPS && pSubPrim->lType != PRIMTYPE_STRIPS_DOT3)
                || ((pSubPrim->lColiBits & COLIMASK_Background) && (pSubPrim->lDrawMode & 0x400000))) {
                lNrStrips--;
                pRawStrips = pRawStrips->Next();
                continue;
            }
            bool bIsStrips = pRawStrips->IsStrips();
            uint32 iAdvance = pRawStrips->FloatsPerTriangle();
            uint32 lNumTris = pRawStrips->NumTriangles();
            uint32 lNumVerts = pRawStrips->NumVertices();
            if (!lNumVerts) {
                lNrStrips--;
                pRawStrips = pRawStrips->Next();
                continue;
            }
            float *pStripVerts = pRawStrips->Verts();
            float *p = pStripVerts;
            uint32 c;
            for (c = 0; c != lNumVerts; c++) {
                vmmul(p, M);
                vadd(p, p, pDecalMark->m_vPosition);
                vsub(p, p, vRoot);
                vmtmul(p, mRoot);
                p += 3;
            }
            for (c = 0; c != lNumTris; c++) {
                if (vIsEqual(&pStripVerts[0], &pStripVerts[3]) || vIsEqual(&pStripVerts[0], &pStripVerts[6])) {
                    pStripVerts += iAdvance;
                    continue;
                }
                if (bIsStrips && (c & 1)) {
                    vcopy(&sVertices.FaceVerts[0], &pStripVerts[6]);
                    vcopy(&sVertices.FaceVerts[3], &pStripVerts[3]);
                    vcopy(&sVertices.FaceVerts[6], &pStripVerts[0]);
                } else {
                    vcopy(&sVertices.FaceVerts[0], &pStripVerts[0]);
                    vcopy(&sVertices.FaceVerts[3], &pStripVerts[3]);
                    vcopy(&sVertices.FaceVerts[6], &pStripVerts[6]);
                }
                pStripVerts += iAdvance;
                AddSingleDecal(pDecalMark, &sSetup, &sVertices);
            }
            lNrStrips--;
            pRawStrips = pRawStrips->Next();
            if (sVertices.lNrTrisInMark != 32)
                continue;
            while (lNrStrips && pBaseGeom == pRawStrips->m_pBaseGeom) {
                lNrStrips--;
                pRawStrips = pRawStrips->Next();
            }
            break;
        }
        if (!sVertices.lNrTrisInMark)
            continue;
        if (pDecalMark->m_lNumEntries == 8)
            break;
        ZPrimHandle hPrim = GetPrimArray(pDecalMark->m_lArrayIndex)->New();
        const SPrims *pPrim = hPrim.GetPrim();
        if (!pPrim)
            break;
        if (pPrim->lDrawEntryId)
            ZDebugBreak();
        pDecalMark->m_Entries[pDecalMark->m_lNumEntries].m_rBaseGeom = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
        pDecalMark->m_Entries[pDecalMark->m_lNumEntries].m_lPrim = hPrim.GetHandleValue();
        pDecalMark->m_lNumEntries++;
        SPrimStripsPS2 *pDestStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(hPrim.GetHandleValue())));
        SPrimStripsPS2 *pSourceStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pDecalMark->m_lSourcePrim)));
        pDestStrips->lDiffuseColor = pSourceStrips->lDiffuseColor;
        pDestStrips->lAlphaCutoff = pSourceStrips->lAlphaCutoff;
        pDestStrips->lKeys = pSourceStrips->lKeys;
        pDestStrips->lDrawMode = pSourceStrips->lDrawMode;
        pDestStrips->lTextureId = pSourceStrips->lTextureId;
        pDestStrips->lZOffset = g_zoffset;
        pDestStrips->lBias = g_bias;
        uint32 lNrVertices = sVertices.lNrTrisInMark * 3;
        if (lNrVertices >= 97)
            ZDebugBreak();
        g_pRenderDll->m_pPrimControl->SetActiveNrTriangles(hPrim.GetHandleValue(), sVertices.lNrTrisInMark);
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(hPrim.GetHandleValue(), PRIMDATA_VERTICES, TriangleVertices, lNrVertices);
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(hPrim.GetHandleValue(), PRIMDATA_UVS, pBufferTriangleUVCds, lNrVertices);
        g_pRenderDll->m_pPrimControl->SetPrimExtraData(hPrim.GetHandleValue(), PRIMDATA_NORMALS, TriangleNormals, lNrVertices);
        pBaseGeom->m_lControl = (pBaseGeom->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
        static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->AttachPrim(pBaseGeom, hPrim.GetHandleValue());
        pBufferTriangleUVCds += sVertices.lNrTrisInMark * 6;
    }
    if ((pDecalMark->m_lControl & DECALMARK_StoreUV) && pBufferTriangleUVCds != TriangleUVCds) {
        uint32 lNrUVCds = pBufferTriangleUVCds - TriangleUVCds;
        pDecalMark->m_lStoredUVSize = lNrUVCds * sizeof(float);
        pDecalMark->m_pStoredUV = static_cast<float *>(IDraw::Instance().Alloc(pDecalMark->m_lStoredUVSize, 0, 0));
        memcpy(pDecalMark->m_pStoredUV, TriangleUVCds, pDecalMark->m_lStoredUVSize);
        m_lTotalDrawBaseAlloc += pDecalMark->m_lStoredUVSize;
    }
}

// 0x00283b70: ZGeometryDecal::GetPrimArray (24 bytes)
ZArrayPrimAlloc *ZGeometryDecal::GetPrimArray(uint32 lIndex) {
    return &m_PrimArrays[lIndex];
}

// 0x00283b88: ZGeometryDecal::AddPrimArray (88 bytes)
uint32 ZGeometryDecal::AddPrimArray(uint32 *pPrimArray, uint32 lNrPrims) {
    if (m_lNrPrimArrays == 16) {
        return 0xffffffff;
    }
    m_PrimArrays[m_lNrPrimArrays].Create(pPrimArray, lNrPrims);
    return m_lNrPrimArrays++;
}

// 0x00283be0: ZArrayPrimAlloc::ZArrayPrimAlloc (28 bytes)
ZArrayPrimAlloc::ZArrayPrimAlloc() {
    m_pFreePrimArray = 0;
    m_pFlushPrimArray = 0;
    m_lFlushNrPrims = 0;
    m_lFreeNrPrims = 0;
    m_pWaitPrimArray = 0;
    m_lWaitNrPrims = 0;
}

// 0x00283bfc: ZArrayPrimAlloc::~ZArrayPrimAlloc (8 bytes)
ZArrayPrimAlloc::~ZArrayPrimAlloc() {}

// 0x00283c04: ZArrayPrimAlloc::Create (300 bytes)
void ZArrayPrimAlloc::Create(uint32 *pPrimArray, uint32 lNrPrims) {
    m_pFreePrimArray = new ZPrimHandle[lNrPrims];
    m_pWaitPrimArray = new ZPrimHandle[lNrPrims];
    m_pFlushPrimArray = new ZPrimHandle[lNrPrims];
    for (uint32 i = 0; i != lNrPrims; i++)
        m_pFlushPrimArray[i] = pPrimArray[i];
    m_lFlushNrPrims = lNrPrims;
    Flush();
}

// 0x00283d30: ZArrayPrimAlloc::Flush (164 bytes)
void ZArrayPrimAlloc::Flush() {
    for (uint32 i = 0; i != m_lFlushNrPrims; i++) {
        if (m_pFlushPrimArray[i].GetPrim()->lDrawEntryId)
            ZDebugBreak();
    }
    memcpy(m_pFreePrimArray, m_pFlushPrimArray, m_lFlushNrPrims * sizeof(ZPrimHandle));
    m_lWaitNrPrims = 0;
    m_lFreeNrPrims = m_lFlushNrPrims;
}

// 0x00283dd4: ZArrayPrimAlloc::Destroy (80 bytes)
void ZArrayPrimAlloc::Destroy() {
    operator delete(m_pFlushPrimArray);
    operator delete(m_pFreePrimArray);
    operator delete(m_pWaitPrimArray);
    m_pFlushPrimArray = 0;
    m_pFreePrimArray = 0;
    m_pWaitPrimArray = 0;
    m_lFlushNrPrims = 0;
    m_lFreeNrPrims = 0;
    m_lWaitNrPrims = 0;
}

// 0x00283e24: ZArrayPrimAlloc::Free (116 bytes)
void ZArrayPrimAlloc::Free(const ZPrimHandle &hPrim) {
    if (hPrim.GetPrim()->lDrawEntryId)
        m_pWaitPrimArray[m_lWaitNrPrims++] = hPrim;
    else
        m_pFreePrimArray[m_lFreeNrPrims++] = hPrim;
}

// 0x00283e98: ZArrayPrimAlloc::New (228 bytes)
ZPrimHandle ZArrayPrimAlloc::New() {
    if (!m_lFreeNrPrims) {
        for (uint32 i = 0; i != m_lWaitNrPrims; i++) {
            if (!m_pWaitPrimArray[i].GetPrim()->lDrawEntryId) {
                m_pFreePrimArray[m_lFreeNrPrims++] = m_pWaitPrimArray[i];
                m_pWaitPrimArray[i] = m_pWaitPrimArray[--m_lWaitNrPrims];
                i--;
            }
        }
        if (!m_lFreeNrPrims)
            return ZPrimHandle(0);
    }
    return m_pFreePrimArray[--m_lFreeNrPrims];
}

// 0x00459ac0: znew_placement<ZDecalMark> (8 bytes)
template ZDecalMark *znew_placement<ZDecalMark>(void *pMemory);

// 0x00459ac8: ZFixedArray<ZDecalMark, 128>::Reset (56 bytes)
template void ZFixedArray<ZDecalMark, 128>::Reset();

#if !defined(OPENBLOOD_TARGET_PS2)
template uint16 ZFixedArray<ZDecalMark, 128>::Count() const;
template ZDecalMark *ZFixedArray<ZDecalMark, 128>::Add();
template void ZFixedArray<ZDecalMark, 128>::Remove(ZDecalMark *pObject);
template uint32 ZFixedArray<ZDecalMark, 128>::GetIndex(const ZDecalMark *pObject) const;
template void ZFixedArray<ZDecalMark, 128>::InitializeFreeList();
#endif


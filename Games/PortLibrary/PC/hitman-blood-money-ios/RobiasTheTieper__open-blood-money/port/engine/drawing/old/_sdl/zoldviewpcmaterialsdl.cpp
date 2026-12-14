// The PC Standard material in PC-data mode (pc_shading): a dot3 record that
// carries the PC material terms (SPcMaterialExtension, pcmaterialfx.h) is
// drawn in one pass by port/shaders/pcmaterial.hlsl, which is Standard20.fx's
// "Ambient", "Reflection" and "Illuminate" passes for static and rigid
// meshes (docs/internals/formats/mat.md, "Standard materials";
// docs/development/port/pc-data.md, "Surfaces").
//
// The PC feeds the Ambient pass per-vertex light streams (a light colour, a
// light direction and an ambient colour) that its engine computes on the
// processor. The port computes them from the PS2 engine's lights for the geom
// (LightsStaticVertexSplit: the lit strips' light, split into the environment
// term and one direction for the other lights), once per instance and again
// when its lights or its matrix change, into a vertex buffer of
// SDrawPcMaterialVertexSDL with the decoded tangent frame. Everything that
// depends on the eye is done on the GPU.

#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/pcmaterialsdl.h"
#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/staticprojectionsdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcmaterialfx.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/debug/_sdl/tracesdl.h"

enum {
    PCMAT_PRIM_TYPE_STRIPS = 0,
    PCMAT_PRIM_TYPE_BONE_STRIPS = 1,
    PCMAT_PRIM_TYPE_DOT3 = 6,
    PCMAT_DRAWMODE_HIDDEN = 0x800000,
    PCMAT_DRAWMODE_MIRROR = 0x10000,
    PCMAT_DRAWMODE_UNLIT = 0x8,
    PCMAT_DRAWMODE_LIT = 0x80,
    PCMAT_COLOR_MASK_ALPHA = 0x8,
    PCMAT_CACHE_INITIAL = 256,
    PCMAT_WHITE = 0x80
};

// Vertex uniform rows (SDrawUniformsSDL::Material; pcmaterial.hlsl).
enum EPcMaterialVertexUniform {
    PCMAT_V_OBJECT_TO_ROOT = 0,     // four rows (mload44)
    PCMAT_V_EYE_ROOT = 4,
    PCMAT_V_EYE_OBJECT = 5,
    PCMAT_V_WOBBLE = 6,
    PCMAT_V_WOBBLE2 = 7,
    PCMAT_V_FADE_DIST = 8,
    PCMAT_V_FADE_ANGLE = 9,
    PCMAT_V_TECHNIQUE = 10
};

// Fragment uniform rows (SFragmentUniformsSDL::Material; pcmaterial.hlsl).
enum EPcMaterialUniform {
    PCMAT_U_SPECULAR = 0,
    PCMAT_U_REFLECTION = 1,
    PCMAT_U_ILLUMINATION = 2,
    PCMAT_U_BUMP_SCALE = 3,
    PCMAT_U_PARALLAX = 4,
    PCMAT_U_SWITCHES = 5,
    PCMAT_U_SWITCHES2 = 6,
    PCMAT_U_TERMS = 7,
    PCMAT_U_RIM_LIGHT = 8,
    PCMAT_U_SUB_SURFACE = 9,
    PCMAT_U_TECHNIQUE = 10,
    PCMAT_U_REFRACTION = 11,
    PCMAT_U_FRESNEL = 12,
    PCMAT_U_MIRROR = 13,
    PCMAT_U_ANISO = 14,
    PCMAT_U_SKIN = 15
};

// pcmaterial.hlsl's Technique for the refraction mask pass: alpha 1 only.
static const float PCMAT_TECH_REFRACTION_MASK = 16.0f;

// The PC's parallax coordinate scale, CalcParallaxCoords' 4 / vParallax. The
// PC vertex declaration for these meshes (HitmanBloodMoney.exe 0x007644a8,
// 0x00764368) reads vParallax as SHORT2 TEXCOORD1 at offset 0x24, which in
// every PC vertex buffer holds the debug heap's fill 0xcdcdcdcd: (-12851,
// -12851). The PC therefore offsets by at most a few thousandths of a texture.
static const float PCMAT_PARALLAX_UV_SCALE = 4.0f / -12851.0f;

// v4BonesLights[6].a, the skinned Reflection pass's light (ReflectionMPS_VS20
// multiplies v4ReflectionColor by it).
static const float PCMAT_BONES_REFLECTION_SCALE = 1.0f;

struct SPcMatPrimSDL {
    const SPrims *pPrim;
    bool bReady;
    // The prim's strips were rewritten (cloth, MeshChanged): decode them
    // again at the next draw.
    bool bStale;
    // Counts the decodes; an instance lit from an older one is lit again.
    uint32 lVersion;
    uint32 lLastDrawFrame;
    SPrimDecodeVertex *pVertices;
    SPrimDecodeSubMesh *pSubMeshes;
    uint32 lNrSubMeshes;
    uint32 lNrVertices;
    SDL_GPUBuffer *pIndexBuffer;
    uint32 lIndexBytes;
};

struct SPcMatInstanceSDL {
    const ZPrimInstDrawEntry *pInstance;
    const SPrims *pPrim;
    uint32 lHash;
    uint32 lPrimVersion;
    SDL_GPUBuffer *pVertexBuffer;
    uint32 lVertexBytes;
};

struct SPcMatCubeSDL {
    uint32 lId;
    SDL_GPUTexture *pTexture;
};

static SPcMatPrimSDL *s_pPrims;
static uint32 s_lPrimCapacity;
static uint32 s_lPrimCount;
static SPcMatInstanceSDL *s_pInstances;
static uint32 s_lInstanceCapacity;
static uint32 s_lInstanceCount;
static SPcMatCubeSDL s_aCubes[PCTEXTURE_MAX_ID];
static uint32 s_lNrCubes;
static SDL_GPUTexture *s_pWhiteCube;
static uint32 s_lGeneration;
static uint32 s_lFrameDraws;
static uint32 s_lFrameRebuilds;
static uint32 s_lStatsFrame;

static uint8 PcMaterialShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("pcmaterial");
    return s_lShader;
}

static void ReleaseAll()
{
    SDL_GPUDevice *pDevice = RenderDeviceSDL();
    for (uint32 i = 0; i != s_lPrimCapacity; i++) {
        SPcMatPrimSDL *pPrim = &s_pPrims[i];
        if (!pPrim->pPrim)
            continue;
        SDL_free(pPrim->pVertices);
        SDL_free(pPrim->pSubMeshes);
        if (pPrim->pIndexBuffer && pDevice)
            MeshRetireBuffer(pDevice, pPrim->pIndexBuffer);
    }
    for (uint32 i = 0; i != s_lInstanceCapacity; i++) {
        if (s_pInstances[i].pVertexBuffer && pDevice)
            MeshRetireBuffer(pDevice, s_pInstances[i].pVertexBuffer);
    }
    for (uint32 i = 0; i != s_lNrCubes; i++) {
        if (s_aCubes[i].pTexture && pDevice)
            SDL_ReleaseGPUTexture(pDevice, s_aCubes[i].pTexture);
    }
    if (s_pPrims)
        SDL_memset(s_pPrims, 0, s_lPrimCapacity * sizeof(SPcMatPrimSDL));
    if (s_pInstances)
        SDL_memset(s_pInstances, 0, s_lInstanceCapacity * sizeof(SPcMatInstanceSDL));
    s_lPrimCount = 0;
    s_lInstanceCount = 0;
    s_lNrCubes = 0;
}

void PcMaterialCacheClose()
{
    ReleaseAll();
    if (s_pWhiteCube) {
        SDL_ReleaseGPUTexture(RenderDeviceSDL(), s_pWhiteCube);
        s_pWhiteCube = 0;
    }
    SDL_free(s_pPrims);
    s_pPrims = 0;
    s_lPrimCapacity = 0;
    SDL_free(s_pInstances);
    s_pInstances = 0;
    s_lInstanceCapacity = 0;
}

static void CheckGeneration()
{
    if (s_lGeneration == MeshCacheGeneration())
        return;
    ReleaseAll();
    s_lGeneration = MeshCacheGeneration();
}

// ---------------------------------------------------------------------------
// The extension

// The terms after a dot3 record (0x60 bytes) or a bone strips record (0x90),
// or from 0x48 of a plain strips record (the converter writes those 0x50
// bytes long, so the magic is read inside the record). Only the PC-data
// converter writes them; disc records end at those sizes.
static const SPcMaterialExtension *Extension(const SPrims *pPrim)
{
    if (!pPrim || !PcDataActive())
        return 0;
    uint32 lOffset = 0;
    if (pPrim->lType == PCMAT_PRIM_TYPE_DOT3)
        lOffset = PCMATFX_OFFSET;
    else if (pPrim->lType == PCMAT_PRIM_TYPE_BONE_STRIPS)
        lOffset = PCMATFX_BONE_OFFSET;
    else if (pPrim->lType == PCMAT_PRIM_TYPE_STRIPS)
        lOffset = PCMATFX_STRIPS_OFFSET;
    if (!lOffset)
        return 0;
    const SPcMaterialExtension *pExt = reinterpret_cast<const SPcMaterialExtension *>(reinterpret_cast<const uint8 *>(pPrim) + lOffset);
    return pExt->lMagic == PCMATFX_MAGIC ? pExt : 0;
}

// ---------------------------------------------------------------------------
// Decoded prims: vertices, sub-meshes and a shared 16-bit index buffer

static SPcMatPrimSDL *PrimSlot(const SPrims *pPrim)
{
    return PtrTableSlotSDL(s_pPrims, s_lPrimCapacity, &SPcMatPrimSDL::pPrim, pPrim);
}

// Decodes pOut's prim, again when it is stale: the index buffer is updated in
// place, or replaced when a draw of this frame already reads it
// (MeshUploadData).
static bool DecodePrim(SDrawListSDL *pList, SPcMatPrimSDL *pOut)
{
    const SPrimStripsPS2 *pStrips = reinterpret_cast<const SPrimStripsPS2 *>(pOut->pPrim);
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQueryStrips(pStrips, &Sizes) || !Sizes.lNrVertices || !Sizes.lNrIndices)
        return false;
    SPrimDecodeMesh Decoded;
    bool bDecoded = PrimDecodeStripsAlloc(pStrips, &Sizes, &Decoded);
    if (bDecoded)
        bDecoded = MeshUploadData(pList, SDL_GPU_BUFFERUSAGE_INDEX, Decoded.pIndices, Decoded.Used.lNrIndices * sizeof(uint16), &pOut->pIndexBuffer,
            &pOut->lIndexBytes, pOut->lLastDrawFrame == pList->pGpu->lFrame);
    SDL_free(Decoded.pIndices);
    if (!bDecoded) {
        SDL_free(Decoded.pSubMeshes);
        SDL_free(Decoded.pVertices);
        return false;
    }
    SDL_free(pOut->pVertices);
    SDL_free(pOut->pSubMeshes);
    pOut->pVertices = Decoded.pVertices;
    pOut->pSubMeshes = Decoded.pSubMeshes;
    pOut->lNrSubMeshes = Decoded.Used.lNrSubMeshes;
    pOut->lNrVertices = Decoded.Used.lNrVertices;
    pOut->lVersion++;
    return true;
}

static const SPcMatPrimSDL *PrimForDraw(SDrawListSDL *pList, const SPrims *pPrim)
{
    if (!PtrTableReserveSDL(&s_pPrims, &s_lPrimCapacity, s_lPrimCount, PCMAT_CACHE_INITIAL, &SPcMatPrimSDL::pPrim))
        return 0;
    SPcMatPrimSDL *pSlot = PrimSlot(pPrim);
    if (!pSlot->pPrim) {
        pSlot->pPrim = pPrim;
        s_lPrimCount++;
        pSlot->bReady = DecodePrim(pList, pSlot);
    } else if (pSlot->bStale) {
        // A failed decode keeps the strips the prim had.
        pSlot->bReady = DecodePrim(pList, pSlot) || pSlot->bReady;
    }
    pSlot->bStale = false;
    if (!pSlot->bReady)
        return 0;
    pSlot->lLastDrawFrame = pList->pGpu->lFrame;
    return pSlot;
}

void PcMaterialMeshChanged(const SPrims *pPrim)
{
    if (!pPrim || !s_lPrimCapacity)
        return;
    SPcMatPrimSDL *pSlot = PrimSlot(pPrim);
    if (pSlot->pPrim)
        pSlot->bStale = true;
}

// ---------------------------------------------------------------------------
// Lit instances: the vertex buffer with the per-vertex light streams

static SPcMatInstanceSDL *InstanceSlot(const ZPrimInstDrawEntry *pInstance)
{
    return PtrTableSlotSDL(s_pInstances, s_lInstanceCapacity, &SPcMatInstanceSDL::pInstance, pInstance);
}

// FNV-1a over 8-byte words (the bytes that do not fill a word one at a time):
// the lit instances' key, compared against the last frame's for every PC
// material draw. Hashed a byte at a time it was an eighth of the main thread's
// work in M01.
static uint64 HashWords(uint64 lHash, const void *pData, size_t lSize)
{
    const uint8 *p = static_cast<const uint8 *>(pData);
    for (; lSize >= 8; p += 8, lSize -= 8) {
        uint64 lWord;
        SDL_memcpy(&lWord, p, sizeof(lWord));
        lHash = (lHash ^ lWord) * 1099511628211ull;
    }
    for (; lSize; p++, lSize--)
        lHash = (lHash ^ *p) * 1099511628211ull;
    return lHash;
}

// The light set's key: what lights the instance (the set's header, the lights
// in use and the fields after them); the unused light slots are left out.
static uint32 HashLighting(const SLightSetSDL *pSet, const ZMatrix *pObjectToRoot)
{
    const uint32 lNrLights = pSet->lNrLights < LIGHTS_MAX ? pSet->lNrLights : LIGHTS_MAX;
    uint64 lHash = HashWords(14695981039346656037ull, pSet, offsetof(SLightSetSDL, Lights) + lNrLights * sizeof(SLightSDL));
    lHash = HashWords(lHash, &pSet->lNrLights, sizeof(*pSet) - offsetof(SLightSetSDL, lNrLights));
    lHash = HashWords(lHash, pObjectToRoot, sizeof(*pObjectToRoot));
    return static_cast<uint32>(lHash ^ (lHash >> 32));
}

// Cloth rewrites a prim's positions and normals but not the dot3 record's
// tangents and binormals, which stay those of the pose it was converted in:
// the tangent is made perpendicular to the new normal and the binormal
// rebuilt from both with its old handedness, so the normal map follows the
// cloth.
static void FollowNormal(const float *pNormal, float *pTangent, float *pBinormal)
{
    float Tangent[3];
    const float fAlong = RenderDot3(pTangent, pNormal);
    for (uint32 c = 0; c != 3; c++)
        Tangent[c] = pTangent[c] - pNormal[c] * fAlong;
    if (RenderDot3(Tangent, Tangent) < 1e-8f)
        return;
    RenderNormalize3(Tangent);
    float Cross[3];
    RenderCross3(Cross, pNormal, Tangent);
    const float fHand = RenderDot3(Cross, pBinormal) < 0.0f ? -1.0f : 1.0f;
    for (uint32 c = 0; c != 3; c++) {
        pTangent[c] = Tangent[c];
        pBinormal[c] = Cross[c] * fHand;
    }
}

static bool TraceInstances()
{
    return TraceLevelSDL(TRACE_PCMATERIAL) >= 2;
}

static SDL_GPUBuffer *InstanceBuffer(SDrawListSDL *pList, const ZPrimInstDrawEntry *pInstance, const SPcMatPrimSDL *pPrim,
    const SLightSetSDL *pSet, const ZMatrix *pObjectToRoot, const char *pszGeom, uint32 lFlags)
{
    if (!PtrTableReserveSDL(&s_pInstances, &s_lInstanceCapacity, s_lInstanceCount, PCMAT_CACHE_INITIAL, &SPcMatInstanceSDL::pInstance))
        return 0;
    SPcMatInstanceSDL *pSlot = InstanceSlot(pInstance);
    if (!pSlot->pInstance) {
        pSlot->pInstance = pInstance;
        s_lInstanceCount++;
    }
    const uint32 lHash = HashLighting(pSet, pObjectToRoot);
    if (pSlot->pPrim == pPrim->pPrim && pSlot->lHash == lHash && pSlot->lPrimVersion == pPrim->lVersion && pSlot->pVertexBuffer)
        return pSlot->pVertexBuffer;
    // OPENBLOOD_TRACE_PCMATERIAL=2: each instance as it is first lit.
    if (TraceInstances() && pSlot->pPrim != pPrim->pPrim)
        SDL_Log("pc material: %s at %.0f %.0f %.0f: flags 0x%x (technique in the top byte), %u vertices, %u lights%s", pszGeom ? pszGeom : "?", pObjectToRoot->p0[0],
            pObjectToRoot->p0[1], pObjectToRoot->p0[2], lFlags, pPrim->lNrVertices, pSet->lNrLights, pSet->bEnvironment ? ", environment" : "");
    SStaticLightingSDL Lighting;
    LightsStaticSetup(pSet, pObjectToRoot, &Lighting);
    // As the lit strips (LitMeshLightEnabled): a prim without LIT, or with
    // UNLIT, is drawn at full brightness.
    uint32 lDrawMode = static_cast<const SPrimStripsPS2 *>(static_cast<const void *>(pPrim->pPrim))->lDrawMode;
    bool bUnlit = (!pSet->bEnvironment && !pSet->lNrLights) || !(lDrawMode & PCMAT_DRAWMODE_LIT) || (lDrawMode & PCMAT_DRAWMODE_UNLIT);
    SDrawPcMaterialVertexSDL *pVertices =
        static_cast<SDrawPcMaterialVertexSDL *>(SDL_malloc(pPrim->lNrVertices * sizeof(SDrawPcMaterialVertexSDL)));
    if (!pVertices)
        return pSlot->pVertexBuffer;
    for (uint32 v = 0; v != pPrim->lNrVertices; v++) {
        const SPrimDecodeVertex *pIn = &pPrim->pVertices[v];
        SDrawPcMaterialVertexSDL *pOut = &pVertices[v];
        for (uint32 c = 0; c != 3; c++) {
            pOut->Position[c] = pIn->vPosition[c];
            pOut->Normal[c] = pIn->vNormal[c];
            pOut->Tangent[c] = pIn->vTangent[c];
            pOut->Binormal[c] = pIn->vBiNormal[c];
        }
        pOut->Position[3] = 1.0f;
        RenderNormalize3(pOut->Normal);
        // Decoded again after a change: the cloth moved it.
        if (pPrim->lVersion > 1)
            FollowNormal(pOut->Normal, pOut->Tangent, pOut->Binormal);
        pOut->UV[0] = pIn->vUV[0];
        pOut->UV[1] = pIn->vUV[1];
        SDL_memcpy(pOut->Color, pIn->aColor, 4);
        float Ambient[3];
        float Color[3];
        if (bUnlit) {
            for (uint32 c = 0; c != 3; c++) {
                Ambient[c] = PCMAT_WHITE;
                Color[c] = 0.0f;
                pOut->LightDir[c] = pOut->Normal[c];
            }
        } else {
            LightsStaticVertexSplit(&Lighting, pIn->vPosition, pOut->Normal, Ambient, pOut->LightDir, Color);
        }
        for (uint32 c = 0; c != 3; c++) {
            pOut->Ambient[c] = RenderColorByte(Ambient[c]);
            pOut->LightColor[c] = RenderColorByte(Color[c]);
        }
        pOut->Ambient[3] = 0xff;
        pOut->LightColor[3] = 0xff;
    }
    const uint32 lBytes = pPrim->lNrVertices * sizeof(SDrawPcMaterialVertexSDL);
    // A prim decoded again may have more vertices than the buffer holds.
    if (pSlot->pPrim == pPrim->pPrim && pSlot->pVertexBuffer && lBytes <= pSlot->lVertexBytes) {
        if (MeshQueueUpdate(pList, pSlot->pVertexBuffer, pVertices, lBytes, true)) {
            pSlot->lHash = lHash;
            pSlot->lPrimVersion = pPrim->lVersion;
            s_lFrameRebuilds++;
        }
    } else {
        SDL_GPUBuffer *pBuffer = 0;
        if (MeshQueueUpload(pList, SDL_GPU_BUFFERUSAGE_VERTEX, pVertices, lBytes, &pBuffer)) {
            // An earlier draw this frame may bind the old buffer.
            MeshRetireBuffer(pList->pGpu->pDevice, pSlot->pVertexBuffer);
            pSlot->pVertexBuffer = pBuffer;
            pSlot->lVertexBytes = lBytes;
            pSlot->pPrim = pPrim->pPrim;
            pSlot->lHash = lHash;
            pSlot->lPrimVersion = pPrim->lVersion;
            s_lFrameRebuilds++;
        }
    }
    SDL_free(pVertices);
    return pSlot->pVertexBuffer;
}

// ---------------------------------------------------------------------------
// Cube maps: the six faces the converted TEX lists (SPcTextureBlock::lCubeFaces)

static void UploadCube(SDL_GPUDevice *pDevice, SDL_GPUTexture *pTexture, uint8 *const *ppFaces, const STextureImageSDL *pImages, uint32 lLevels)
{
    uint32 lSize = 0;
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++) {
        for (uint32 l = 0; l != lLevels; l++)
            lSize += pImages[f].LevelWidth[l] * pImages[f].LevelHeight[l] * 4;
    }
    SDL_GPUTransferBufferCreateInfo TransferInfo;
    SDL_zero(TransferInfo);
    TransferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TransferInfo.size = lSize;
    SDL_GPUTransferBuffer *pTransfer = SDL_CreateGPUTransferBuffer(pDevice, &TransferInfo);
    if (!pTransfer)
        return;
    uint8 *pMapped = static_cast<uint8 *>(SDL_MapGPUTransferBuffer(pDevice, pTransfer, false));
    if (!pMapped) {
        SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
        return;
    }
    uint32 lCursor = 0;
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++) {
        for (uint32 l = 0; l != lLevels; l++) {
            uint32 lBytes = pImages[f].LevelWidth[l] * pImages[f].LevelHeight[l] * 4;
            SDL_memcpy(pMapped + lCursor, ppFaces[f] + pImages[f].LevelOffset[l], lBytes);
            lCursor += lBytes;
        }
    }
    SDL_UnmapGPUTransferBuffer(pDevice, pTransfer);
    SDL_GPUCommandBuffer *pCommands = SDL_AcquireGPUCommandBuffer(pDevice);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    lCursor = 0;
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++) {
        for (uint32 l = 0; l != lLevels; l++) {
            GpuUploadTextureLevel(pCopy, pTransfer, lCursor, pTexture, l, f, pImages[f].LevelWidth[l], pImages[f].LevelHeight[l]);
            lCursor += pImages[f].LevelWidth[l] * pImages[f].LevelHeight[l] * 4;
        }
    }
    SDL_EndGPUCopyPass(pCopy);
    SDL_SubmitGPUCommandBuffer(pCommands);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
}

static SDL_GPUTexture *CreateCube(SDL_GPUDevice *pDevice, uint32 lSide, uint32 lLevels)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_CUBE;
    Info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    Info.width = lSide;
    Info.height = lSide;
    Info.layer_count_or_depth = PCTEXTURE_CUBE_FACES;
    Info.num_levels = lLevels;
    return SDL_CreateGPUTexture(pDevice, &Info);
}

static SDL_GPUTexture *WhiteCube(SDL_GPUDevice *pDevice)
{
    if (s_pWhiteCube)
        return s_pWhiteCube;
    s_pWhiteCube = CreateCube(pDevice, 1, 1);
    if (!s_pWhiteCube)
        return 0;
    uint32 aWhite[PCTEXTURE_CUBE_FACES];
    uint8 *apFaces[PCTEXTURE_CUBE_FACES];
    STextureImageSDL aImages[PCTEXTURE_CUBE_FACES];
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++) {
        aWhite[f] = 0xffffffff;
        apFaces[f] = reinterpret_cast<uint8 *>(&aWhite[f]);
        SDL_zero(aImages[f]);
        aImages[f].LevelWidth[0] = 1;
        aImages[f].LevelHeight[0] = 1;
    }
    UploadCube(pDevice, s_pWhiteCube, apFaces, aImages, 1);
    return s_pWhiteCube;
}

static bool CubeFaces(uint32 lCubeId, uint32 *pFaces)
{
    ZTextureSDL *pTexture = static_cast<ZTextureSDL *>(g_pRenderDll->GetTexture(lCubeId));
    if (!pTexture || !pTexture->m_pRecord || !pTexture->m_pRecord->lOffsetTextureData)
        return false;
    const SPcTextureBlock *pBlock =
        PcTextureBlock(pTexture->m_pRecord->lFormat, pTexture->m_pBuffer + pTexture->m_pRecord->lOffsetTextureData, 0);
    if (!pBlock || !(pBlock->lPcFlags & PCTEXTURE_FLAG_CUBE) || !pBlock->lCubeFaces)
        return false;
    // The TEX lists the six images in its own order; the PC uploads image k to
    // the Direct3D face s_aFaceOfImage[k] (FUN_0048c900 with the table at
    // HitmanBloodMoney.exe 0x00762db4: {5, 4, 1, 0, 2, 3}): the first image (the
    // cube's own id) is -Z, then +Z, -X, +X, +Y (the sky of the outdoor cubes)
    // and -Y. SDL's cube layers are Direct3D's face order, as are Vulkan's.
    static const uint32 s_aFaceOfImage[PCTEXTURE_CUBE_FACES] = { 5, 4, 1, 0, 2, 3 };
    const uint8 *pList = reinterpret_cast<const uint8 *>(pBlock) + pBlock->lCubeFaces;
    for (uint32 k = 0; k != PCTEXTURE_CUBE_FACES; k++)
        SDL_memcpy(&pFaces[s_aFaceOfImage[k]], pList + k * 4, 4);
    return true;
}

static SDL_GPUTexture *CubeForDraw(SDL_GPUDevice *pDevice, uint32 lCubeId)
{
    for (uint32 i = 0; i != s_lNrCubes; i++) {
        if (s_aCubes[i].lId == lCubeId)
            return s_aCubes[i].pTexture;
    }
    if (s_lNrCubes == PCTEXTURE_MAX_ID)
        return 0;
    SPcMatCubeSDL *pCube = &s_aCubes[s_lNrCubes++];
    pCube->lId = lCubeId;
    pCube->pTexture = 0;
    uint32 aFaces[PCTEXTURE_CUBE_FACES];
    if (!CubeFaces(lCubeId, aFaces)) {
        SDL_Log("pc material: texture %u is not a cube map", lCubeId);
        return 0;
    }
    uint8 *apPixels[PCTEXTURE_CUBE_FACES];
    STextureImageSDL aImages[PCTEXTURE_CUBE_FACES];
    bool bOk = true;
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++) {
        apPixels[f] = bOk ? TextureDecodeImage(g_pRenderDll->GetTexture(aFaces[f]), &aImages[f]) : 0;
        bOk = bOk && apPixels[f] && aImages[f].lWidth == aImages[f].lHeight && aImages[f].lWidth == aImages[0].lWidth;
    }
    uint32 lLevels = TEXTURE_MAX_MIPS;
    for (uint32 f = 0; bOk && f != PCTEXTURE_CUBE_FACES; f++)
        lLevels = SDL_min(lLevels, aImages[f].lLevels);
    if (bOk && lLevels) {
        pCube->pTexture = CreateCube(pDevice, aImages[0].lWidth, lLevels);
        if (pCube->pTexture)
            UploadCube(pDevice, pCube->pTexture, apPixels, aImages, lLevels);
    } else {
        SDL_Log("pc material: cube map %u: faces missing or of different sizes", lCubeId);
    }
    for (uint32 f = 0; f != PCTEXTURE_CUBE_FACES; f++)
        SDL_free(apPixels[f]);
    return pCube->pTexture;
}

// ---------------------------------------------------------------------------
// Drawing

static SDL_GPUTexture *MapTexture(SDrawListSDL *pList, uint32 lTextureId, uint32 lAddrBits, uint32 *pSampler)
{
    ZTextureBase *pTexture = lTextureId ? g_pRenderDll->GetTexture(lTextureId) : 0;
    bool bLinear = true;
    SDL_GPUTexture *pGpuTexture = pTexture ? TextureForDraw(pList, pTexture, &bLinear) : 0;
    *pSampler = DrawSamplerMode(bLinear, lAddrBits & 3u, (lAddrBits >> 2) & 3u);
    return pGpuTexture;
}

static void SetRow(float *pRow, float x, float y, float z, float w)
{
    pRow[0] = x;
    pRow[1] = y;
    pRow[2] = z;
    pRow[3] = w;
}

// OPENBLOOD_TRACE_PCMATERIAL=1: every 100 frames, the draws and the lit
// buffers rebuilt in the frame before and what the caches hold.
static void TraceFrame(uint32 lFrame)
{
    if (lFrame == s_lStatsFrame)
        return;
    if (TraceLevelSDL(TRACE_PCMATERIAL) && s_lStatsFrame % 100 == 0)
        SDL_Log("pc material: frame %u: %u draws, %u lit buffers rebuilt; %u prims, %u instances, %u cube maps cached", s_lStatsFrame,
            s_lFrameDraws, s_lFrameRebuilds, s_lPrimCount, s_lInstanceCount, s_lNrCubes);
    s_lStatsFrame = lFrame;
    s_lFrameDraws = 0;
    s_lFrameRebuilds = 0;
}

// The extra textures and the fragment rows of a material. Skinned objects
// sample the translucency map in the illumination slot; the other classes
// put their own maps in the illumination and parallax slots (pcmaterial.hlsl
// TechniqueMap and FrameCopy): Glass the refraction mask and the frame copy,
// Mirror the mirror mask and colour maps, Anisotropic the anisoMap.
static bool MaterialTerms(SDrawListSDL *pList, const SPcMaterialExtension *pExt, bool bSkin, SDL_GPUTexture **apExtra, uint32 *alSamplers,
    float (*pM)[4], SDL_GPUTexture *pFrameCopy)
{
    uint32 lTechnique = pExt->lTechnique;
    bool bStandard = lTechnique == PCMATFX_TECH_STANDARD;
    const uint32 lAddr = pExt->lTexAddress;
    apExtra[0] = MapTexture(pList, (pExt->lFlags & PCMATFX_BUMP) ? pExt->lNormalMap : 0, (lAddr >> 4) & 0xf, &alSamplers[0]);
    apExtra[1] = MapTexture(pList, (pExt->lFlags & PCMATFX_SPECULAR) ? pExt->lSpecularMap : 0, (lAddr >> 8) & 0xf, &alSamplers[1]);
    SDL_GPUTexture *pCube = (pExt->lFlags & PCMATFX_REFLECTION) ? CubeForDraw(pList->pGpu->pDevice, pExt->lEnvironmentMap) : 0;
    bool bReflection = pCube != 0;
    apExtra[2] = pCube ? pCube : WhiteCube(pList->pGpu->pDevice);
    alSamplers[2] = DRAW_SAMPLER_LINEAR_CLAMP;
    apExtra[3] = MapTexture(pList, bReflection ? pExt->lReflectionMask : 0, (lAddr >> 12) & 0xf, &alSamplers[3]);
    apExtra[4] = MapTexture(pList, bReflection ? pExt->lReflectionFallOff : 0, 0, &alSamplers[4]);
    alSamplers[4] = DRAW_SAMPLER_LINEAR_CLAMP;
    uint32 lSlot6 = 0, lSlot7 = 0;
    bool bAnisoMap = false;
    switch (lTechnique) {
    case PCMATFX_TECH_STANDARD:
        lSlot6 = bSkin ? ((pExt->lFlags & PCMATFX_SUB_SURFACE) ? pExt->lTranslucencyMap : 0)
                       : ((pExt->lFlags & PCMATFX_ILLUMINATION) ? pExt->lIlluminationMap : 0);
        lSlot7 = (pExt->lFlags & PCMATFX_PARALLAX) && !bSkin ? pExt->lParallaxMap : 0;
        break;
    case PCMATFX_TECH_GLASS:
    case PCMATFX_TECH_GLASS_SURFACE:
        lSlot6 = pExt->lRefraction2DMask;
        break;
    case PCMATFX_TECH_MIRROR:
        lSlot6 = pExt->lMirrorMask;
        lSlot7 = pExt->lMirrorColor;
        break;
    case PCMATFX_TECH_ANISOTROPIC:
        lSlot6 = pExt->lAnisoMap;
        break;
    default:
        break;
    }
    apExtra[5] = MapTexture(pList, lSlot6, (lAddr >> 16) & 0xf, &alSamplers[5]);
    apExtra[6] = MapTexture(pList, lSlot7, (lAddr >> 20) & 0xf, &alSamplers[6]);
    if (lTechnique == PCMATFX_TECH_ANISOTROPIC) {
        bAnisoMap = apExtra[5] != 0;
        alSamplers[5] = DRAW_SAMPLER_LINEAR_CLAMP;
    }
    if ((lTechnique == PCMATFX_TECH_GLASS || lTechnique == PCMATFX_TECH_GLASS_SURFACE) && pFrameCopy) {
        apExtra[6] = pFrameCopy;
        alSamplers[6] = DRAW_SAMPLER_LINEAR_CLAMP;
    }
    apExtra[7] = MapTexture(pList, (pExt->lFlags & PCMATFX_BUMP_DETAIL) ? pExt->lNormalDetailMap : 0, (lAddr >> 24) & 0xf, &alSamplers[7]);
    if (!apExtra[2])
        return false;
    SetRow(pM[PCMAT_U_SPECULAR], pExt->vSpecularColor[0], pExt->vSpecularColor[1], pExt->vSpecularColor[2], pExt->fSpecularPower);
    SetRow(pM[PCMAT_U_REFLECTION], pExt->vReflectionColor[0], pExt->vReflectionColor[1], pExt->vReflectionColor[2], pExt->fReflectionLevel);
    SetRow(pM[PCMAT_U_ILLUMINATION], pExt->vIlluminationColor[0], pExt->vIlluminationColor[1], pExt->vIlluminationColor[2],
        pExt->vIlluminationColor[3]);
    SetRow(pM[PCMAT_U_BUMP_SCALE], pExt->vBumpScale[0], pExt->vBumpScale[1], pExt->vBumpDetailScale[0], pExt->vBumpDetailScale[1]);
    SetRow(pM[PCMAT_U_PARALLAX], pExt->vBumpDetailTile[0], pExt->vBumpDetailTile[1], pExt->fParallaxScale, pExt->fParallaxBias);
    SetRow(pM[PCMAT_U_SWITCHES], (pExt->lFlags & PCMATFX_BUMP) && apExtra[0] ? 1.0f : 0.0f, (pExt->lFlags & PCMATFX_SPECULAR) ? 1.0f : 0.0f,
        bReflection ? 1.0f : 0.0f, (pExt->lFlags & PCMATFX_ILLUMINATION) && !bSkin && bStandard ? 1.0f : 0.0f);
    SetRow(pM[PCMAT_U_SWITCHES2], (pExt->lFlags & PCMATFX_PARALLAX) && apExtra[6] && !bSkin && bStandard ? 1.0f : 0.0f,
        (pExt->lFlags & PCMATFX_BUMP_DETAIL) && apExtra[7] ? 1.0f : 0.0f, (pExt->lFlags & PCMATFX_BLEND) ? 1.0f : 0.0f, pExt->fSpecularLevel);
    float fSkin = 0.0f;
    if (pExt->lFlags & PCMATFX_RIM_LIGHT)
        fSkin += 1.0f;
    if (bSkin && (pExt->lFlags & PCMATFX_SUB_SURFACE) && apExtra[5])
        fSkin += 2.0f;
    SetRow(pM[PCMAT_U_TERMS], PCMAT_PARALLAX_UV_SCALE, pExt->fOpacity, pExt->fRimLightStrength, fSkin);
    SetRow(pM[PCMAT_U_RIM_LIGHT], pExt->vRimLightColor[0], pExt->vRimLightColor[1], pExt->vRimLightColor[2], pExt->fRimLightPower);
    SetRow(pM[PCMAT_U_SUB_SURFACE], pExt->vSubSurfaceColor[0], pExt->vSubSurfaceColor[1], pExt->vSubSurfaceColor[2],
        pExt->fSubSurfaceTransparency);
    SetRow(pM[PCMAT_U_TECHNIQUE], static_cast<float>(lTechnique), static_cast<float>(pExt->lBlend), 1.0f / static_cast<float>(GpuView().lWidth),
        1.0f / static_cast<float>(GpuView().lHeight));
    bool bRefraction = (pExt->lFlags & PCMATFX_REFRACTION2D) && pFrameCopy;
    SetRow(pM[PCMAT_U_REFRACTION], pExt->vRefraction2DColor[0], pExt->vRefraction2DColor[1], pExt->vRefraction2DColor[2],
        pExt->fRefraction2DScale);
    SetRow(pM[PCMAT_U_FRESNEL], pExt->vFresnel[0], pExt->vFresnel[1], pExt->vFresnel[2], bRefraction ? 1.0f : 0.0f);
    SetRow(pM[PCMAT_U_MIRROR], (pExt->lFlags & PCMATFX_MIRROR) ? 1.0f : 0.0f, (pExt->lFlags & PCMATFX_MIRROR_MASK) ? 1.0f : 0.0f,
        pExt->vMirrorBumpScale[0], pExt->vMirrorBumpScale[1]);
    SetRow(pM[PCMAT_U_ANISO], pExt->vAnisoColor[0], pExt->vAnisoColor[1], pExt->vAnisoColor[2], bAnisoMap ? 1.0f : 0.0f);
    SetRow(pM[PCMAT_U_SKIN], PCMAT_BONES_REFLECTION_SCALE, 1.0f, 1.0f, 1.0f);
    return true;
}

// Common.fx's wobble: the material's five terms and the engine time; the
// alpha fade (CalculateAlphaFade); the technique and the texture scroll
// (gm_vScrollPosition: the SCRL speed times the frame time, wrapped as
// ZTextureBase::GetOffsetX wraps the PS2 texture scroll, as the water does).
static void VertexRows(const SPcMaterialExtension *pExt, SDrawUniformsSDL *pVertex)
{
    float fSeconds = static_cast<float>(g_pSysInterface->FrameTime.secs) * (1.0f / 1024.0f);
    float aScroll[2] = { 0.0f, 0.0f };
    if (pExt->lFlags & PCMATFX_SCROLL) {
        for (uint32 c = 0; c != 2; c++) {
            float fScroll = pExt->vScrollSpeed[c] * fSeconds;
            aScroll[c] = fScroll - SDL_floorf(fScroll);
        }
    }
    bool bFade = (pExt->lFlags & PCMATFX_ALPHA_FADE) && (pExt->lFlags & PCMATFX_BLEND);
    SetRow(pVertex->Material[PCMAT_V_FADE_DIST], pExt->vAlphaFadeDist[0], pExt->vAlphaFadeDist[1], pExt->vAlphaFadeDist[2], pExt->vAlphaFadeDist[3]);
    SetRow(pVertex->Material[PCMAT_V_FADE_ANGLE], pExt->vAlphaFadeAngle[0], pExt->vAlphaFadeAngle[1], pExt->vAlphaFadeAngle[2],
        pExt->vAlphaFadeAngle[3]);
    SetRow(pVertex->Material[PCMAT_V_TECHNIQUE], static_cast<float>(pExt->lTechnique), bFade ? 1.0f : 0.0f, aScroll[0], aScroll[1]);
    if (!(pExt->lFlags & PCMATFX_WOBBLE)) {
        SetRow(pVertex->Material[PCMAT_V_WOBBLE], 0.0f, 0.0f, 0.0f, 0.0f);
        SetRow(pVertex->Material[PCMAT_V_WOBBLE2], 0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    float fTime = static_cast<float>(SDL_GetTicks() % 3600000) / 1000.0f;
    SetRow(pVertex->Material[PCMAT_V_WOBBLE], pExt->vWobble[0], pExt->vWobble[1], pExt->vWobble[2], pExt->vWobble[3]);
    SetRow(pVertex->Material[PCMAT_V_WOBBLE2], pExt->vWobble[4], fTime, 0.0f, 0.0f);
}

static uint8 PcSkinShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("pcskin");
    return s_lShader;
}

bool PcSkinMaterialSetup(SDrawListSDL *pList, const SPrims *pMeshRecord, const ZMatrix *pObject, const float *pEyeRoot, SDrawUniformsSDL *pVertex,
    SFragmentUniformsSDL *pFragment, SDrawStateSDL *pState, SDL_GPUTexture **apExtra, uint32 *alSamplers)
{
    const SPcMaterialExtension *pExt = Extension(pMeshRecord);
    // Bump-mapped Standard and SkinCloth, reflecting Standard (sunglasses,
    // chrome) and Glass (spectacles).
    if (!pExt || !PcSkinShader() ||
        !((pExt->lFlags & (PCMATFX_BUMP | PCMATFX_REFLECTION)) || pExt->lTechnique == PCMATFX_TECH_GLASS))
        return false;
    if (pExt->lTechnique != PCMATFX_TECH_STANDARD && pExt->lTechnique != PCMATFX_TECH_GLASS)
        return false;
    CheckGeneration();
    if (!MaterialTerms(pList, pExt, true, apExtra, alSamplers, pFragment->Material, 0))
        return false;
    mload44(pVertex->Material[PCMAT_V_OBJECT_TO_ROOT], pObject);
    SetRow(pVertex->Material[PCMAT_V_EYE_ROOT], pEyeRoot[0], pEyeRoot[1], pEyeRoot[2], 1.0f);
    // The eye in object space: the object's rotation is orthonormal.
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pEyeRoot[c] - pObject->p0[c];
    float Eye[3];
    vmtmul(Eye, Delta, pObject->m0[0]);
    SetRow(pVertex->Material[PCMAT_V_EYE_OBJECT], Eye[0], Eye[1], Eye[2], 1.0f);
    VertexRows(pExt, pVertex);
    // Standard alpha-blended skinned materials (including TECH_GLASS spectacles)
    // use premultiplied One/InvSrcAlpha so additive specular/reflection/rim
    // passes match PC's separate One/One pass without clamping at low alpha.
    if (pState->bBlend && pState->lBlendFactors == DRAW_BLEND_GS && pState->lBlendA == GS_BLEND_SOURCE &&
        pState->lBlendB == GS_BLEND_DEST && pState->lBlendC == GS_BLEND_SOURCE_ALPHA && pState->lBlendD == GS_BLEND_DEST) {
        pState->lBlendFactors = DRAW_BLEND_PREMULTIPLIED;
        pFragment->Material[PCMAT_U_TECHNIQUE][1] = 3.0f;
    }
    pState->lShader = PcSkinShader();
    s_lFrameDraws++;
    return true;
}

const SPcMaterialExtension *PcMaterialExtension(const SPrims *pPrim)
{
    return Extension(pPrim);
}

// The frame copy Glass and GlassSurface refract (mapRefraction2D), made for
// a run of them by DrawPcGlass; 0 outside one.
static SDL_GPUTexture *s_pFrameCopy;

// Draws one PC material entry. lMode 0 draws it; PCMAT_DRAW_REFRACTION_MASK
// writes only alpha 1 where it is (Glass.fx and GlassSurface.fx's
// RefractionMask technique, into the frame copy).
enum {
    PCMAT_DRAW_NORMAL = 0,
    PCMAT_DRAW_REFRACTION_MASK = 1
};

static bool DrawPcMaterialEntry(ZOldViewSDL *pView, const ZSortEntry *pEntry, uint32 lMode)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry || !pPrimInst->m_pGeomViewEntry || !pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry)
        return false;
    const SPrims *pPrimBase = pPrimInstDraw->m_pPrimDrawEntry->m_pPrim;
    const SPcMaterialExtension *pExt = Extension(pPrimBase);
    if (!pExt)
        return false;
    CheckGeneration();
    SDrawListSDL *pList = pView->DrawList();
    TraceFrame(pList->pGpu->lFrame);
    const SPrimStripsPS2 *pPrim = static_cast<const SPrimStripsPS2 *>(static_cast<const void *>(pPrimBase));
    if (pPrim->lDrawMode & PCMAT_DRAWMODE_HIDDEN)
        return true;
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry->DrawEntry();
    const SPcMatPrimSDL *pMesh = PrimForDraw(pList, pPrimBase);
    if (!pMesh || !pGeomDraw) {
        DrawTraceReason("pc material: no mesh or geom");
        return true;
    }
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry);
    ZMatrix *pObjectToRoot = pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix;
    SLightSetSDL Environment;
    SDL_zero(Environment);
    const SLightSetSDL *pSet = LightsForGeom(pGeomDraw);
    if (LightsBoneSet(pGeomDraw, &Environment)) {
        pSet = &Environment;
    } else if (!pSet) {
        LightsEnvironment(pGeomDraw, &Environment);
        pSet = &Environment;
    }
    // OPENBLOOD_HIDE_GEOM=TEXT leaves out the PC material draws of geoms whose
    // name contains TEXT, to see what a surface contributes.
    static const char *s_pszHideGeom = SDL_getenv("OPENBLOOD_HIDE_GEOM");
    if (s_pszHideGeom && pGeomDraw->m_pBaseGeom && pGeomDraw->m_pBaseGeom->Name() && SDL_strstr(pGeomDraw->m_pBaseGeom->Name(), s_pszHideGeom))
        return true;
    SDL_GPUBuffer *pVertexBuffer = InstanceBuffer(pList, pPrimInstDraw, pMesh, pSet, pObjectToRoot,
        pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : 0, pExt->lFlags | (static_cast<uint32>(pExt->lTechnique) << 24));
    if (!pVertexBuffer) {
        DrawTraceReason("pc material: no vertex buffer");
        return true;
    }

    SDrawUniformsSDL Vertex;
    pView->StripsUniforms(pGeomViewEntry, pCamera, pPrim, pPrimInstDraw->TextureDrawEntry(), &Vertex, pPrim->lType == PCMAT_PRIM_TYPE_DOT3);
    // A plane-aligned prim (glows, glow-system discs) faces the camera; the
    // vertex lighting above keeps the object's own rotation (these materials
    // are unlit), the shader's normal, eye and alpha fade take the aligned one.
    ZMatrix Aligned;
    mload44(Vertex.Material[PCMAT_V_OBJECT_TO_ROOT], PlaneAlignedMatrix(pObjectToRoot, pPrim->lDrawMode, pCamera, pGeomViewEntry->IsLocal(), &Aligned));
    SetRow(Vertex.Material[PCMAT_V_EYE_ROOT], pCamera->m_CameraToRoot.p0[0], pCamera->m_CameraToRoot.p0[1], pCamera->m_CameraToRoot.p0[2], 1.0f);
    SetRow(Vertex.Material[PCMAT_V_EYE_OBJECT], 0.0f, 0.0f, 0.0f, 0.0f);

    SGsStateSDL Gs;
    GsCalcMaterialState(&Gs, GsRoomFogColor(), pPrim->lDrawMode & ~PCMAT_DRAWMODE_MIRROR,
        pPrim->lType, pPrim->lTextureId, pPrim->lAlphaCutoff, true);
    SFragmentUniformsSDL Fragment;
    SDrawStateSDL State;
    uint32 lFixAlpha;
    GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
    State.lShader = PcMaterialShader();
    State.lVertexFormat = DRAW_VERTEX_PC_MATERIAL;
    State.lCull = (pExt->lFlags & PCMATFX_TWO_SIDED) ? DRAW_CULL_NONE : DRAW_CULL_BACK;
    if (!(pExt->lFlags & PCMATFX_FOG))
        Fragment.FogColor[3] = 0.0f;
    switch (pExt->lTechnique) {
    case PCMATFX_TECH_GLASS:
    case PCMATFX_TECH_GLASS_SURFACE:
        // Opaque with depth (Glass.fx AmbientHQ_VS20_PS20); the
        // ALPHA_BLEND draw mode only sorts it after the opaque strips.
        State.bBlend = 0;
        State.bDepthWrite = 1;
        break;
    case PCMATFX_TECH_MIRROR:
        // Over the reflected view the PS2 mirror drew at the surface.
        State.bBlend = 1;
        State.lBlendFactors = DRAW_BLEND_PREMULTIPLIED;
        State.bDepthWrite = 1;
        State.lDepthTest = DRAW_DEPTH_GEQUAL;
        break;
    default:
        if (pExt->lBlend != PCMATFX_BLEND_DRAWMODE) {
            State.bBlend = 1;
            State.lBlendFactors = pExt->lBlend;
        }
        break;
    }

    ZTextureDrawEntry *pTextureDrawEntry = pPrimInstDraw->TextureDrawEntry();
    bool bLinear = true;
    SDL_GPUTexture *pDiffuse = pTextureDrawEntry && pTextureDrawEntry->m_pTexture ? TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear) : 0;
    uint32 lDiffuseSampler = DrawSamplerMode(bLinear, pExt->lTexAddress & 3u, (pExt->lTexAddress >> 2) & 3u);
    Fragment.Modulate[0] = pDiffuse ? 1.0f : 0.0f;

    SDL_GPUTexture *apExtra[PCMAT_EXTRA_TEXTURES];
    uint32 alSamplers[PCMAT_EXTRA_TEXTURES];
    if (!MaterialTerms(pList, pExt, false, apExtra, alSamplers, Fragment.Material, s_pFrameCopy))
        return true;
    // Standard alpha-blended PC materials (PCBLEND_TRANS -> GS SrcAlpha/InvSrcAlpha)
    // combine Ambient (SrcAlpha/InvSrcAlpha) with additive Reflection/Illuminate
    // (One/One) in one pass: use One/InvSrcAlpha with Color * Alpha + Added so
    // low-opacity reflective glass (e.g. M03 Glass_M03_01a, opacity 0.02) does not
    // clamp Added/Alpha to 1.0 before blending.
    if (lMode == PCMAT_DRAW_NORMAL && State.bBlend && State.lBlendFactors == DRAW_BLEND_GS && State.lBlendA == GS_BLEND_SOURCE &&
        State.lBlendB == GS_BLEND_DEST && State.lBlendC == GS_BLEND_SOURCE_ALPHA && State.lBlendD == GS_BLEND_DEST) {
        State.lBlendFactors = DRAW_BLEND_PREMULTIPLIED;
        Fragment.Material[PCMAT_U_TECHNIQUE][1] = 3.0f;
    }
    VertexRows(pExt, &Vertex);
    // Mirror.fx without a reflected view behind it (the converter did not
    // make the chain a mirror): the shader writes black for the reflection.
    if (pExt->lTechnique == PCMATFX_TECH_MIRROR)
        Fragment.Material[PCMAT_U_REFRACTION][3] = (pPrim->lDrawMode & PCMAT_DRAWMODE_MIRROR) ? 0.0f : 1.0f;
    if (lMode == PCMAT_DRAW_REFRACTION_MASK) {
        Fragment.Material[PCMAT_U_TECHNIQUE][0] = PCMAT_TECH_REFRACTION_MASK;
        State.bBlend = 0;
        State.bDepthWrite = 0;
        State.lColorMask = PCMAT_COLOR_MASK_ALPHA;
    }

    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    // A geom attached to a character takes its projected static shadows
    // (pc_lighting, staticprojectionsdl.cpp).
    const bool bProjected = !pGeomViewEntry->IsLocal() && StaticProjectionWanted(pGeomDraw, pGeomDraw->Owner());
    float ObjectToRoot[16];
    mload44(ObjectToRoot, pObjectToRoot);
    uint32 aViewport[4];
    pView->CameraViewport(pCamera, aViewport);
    for (uint32 i = 0; i != pMesh->lNrSubMeshes; i++) {
        const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[i];
        if (pSubMesh->lFlags & PRIMDECODE_HIDDEN || !pSubMesh->lNrIndices)
            continue;
        // A full list adds no call, and the textures would go to the last one.
        if (!DrawListAddMesh(pList, &State, pDiffuse, lDiffuseSampler, lUniforms, lFixAlpha, pVertexBuffer, pMesh->pIndexBuffer, true,
                pSubMesh->lFirstIndex, pSubMesh->lNrIndices, pSubMesh->lFirstVertex))
            break;
        // A fake shadow quad under the object is not part of it.
        if (lMode == PCMAT_DRAW_NORMAL && !pGeomViewEntry->IsLocal() && !DrawStateOnlyDarkens(&State))
            HighlightRecordMesh(pList, pGeomDraw->m_pBaseGeom, Vertex.ObjectToClip, pSubMesh->lFirstIndex, pSubMesh->lNrIndices,
                pSubMesh->lFirstVertex, pCamera->m_RootToClip, pVertexBuffer, pMesh->pIndexBuffer, true, pPrimBase);
        DrawListSetExtraTextures(pList, PCMAT_EXTRA_TEXTURES, apExtra, alSamplers);
        if (bProjected) {
            SStaticProjectionMeshSDL Projected;
            SDL_zero(Projected);
            Projected.pObjectToClip = Vertex.ObjectToClip;
            Projected.pObjectToRoot44 = ObjectToRoot;
            Projected.lVertices = STATIC_PROJECTION_PC_MATERIAL;
            Projected.pVertexBuffer = pVertexBuffer;
            Projected.pIndexBuffer = pMesh->pIndexBuffer;
            Projected.lFirstIndex = pSubMesh->lFirstIndex;
            Projected.lCount = pSubMesh->lNrIndices;
            Projected.lFirstVertex = pSubMesh->lFirstVertex;
            StaticProjectionRecordMesh(pList, pGeomDraw, pGeomDraw->Owner(), &Projected, pCamera->m_RootToClip, aViewport, pCamera->m_fFogScale,
                pCamera->m_fFogAdd);
        }
    }
    if (lMode == PCMAT_DRAW_NORMAL)
        s_lFrameDraws++;
    return true;
}

bool ZOldViewSDL::DrawPcMaterial(const ZSortEntry *pEntry)
{
    return DrawPcMaterialEntry(this, pEntry, PCMAT_DRAW_NORMAL);
}

static bool Refracts(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry)
        return false;
    const SPcMaterialExtension *pExt = Extension(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim);
    return pExt && (pExt->lTechnique == PCMATFX_TECH_GLASS || pExt->lTechnique == PCMATFX_TECH_GLASS_SURFACE) &&
        (pExt->lFlags & PCMATFX_REFRACTION2D);
}

// OPENBLOOD_TRACE_PCMATERIAL=3: once per level, every static geom whose chain
// holds a record with the round-3 terms (a technique other than Standard, an
// alpha fade, a scroll or a PC blend), with its position: views for captures.
static void TraceSceneTechniques()
{
    static uint32 s_lTraced = 0xffffffff;
    if (TraceLevelSDL(TRACE_PCMATERIAL) < 3 || s_lTraced == MeshCacheGeneration() || !g_pEngineData || !g_pEngineData->m_pRoot)
        return;
    s_lTraced = MeshCacheGeneration();
    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pBaseGeom; g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (!IsGeomType<ZSTDOBJ>(pBaseGeom))
            continue;
        uint32 lHandle = pBaseGeom->GetPrimHandle();
        for (uint32 lGuard = 0; lHandle && lGuard != 4096; lGuard++) {
            const SPrims *pChain = ResolvePrim(lHandle);
            if (!pChain)
                break;
            const SPcMaterialExtension *pExt = Extension(pChain);
            if (pExt && (pExt->lTechnique != PCMATFX_TECH_STANDARD || pExt->lBlend != PCMATFX_BLEND_DRAWMODE || (pExt->lFlags & (PCMATFX_ALPHA_FADE | PCMATFX_SCROLL)))) {
                float m0[9];
                float p0[3];
                pBaseGeom->GetRootTM(m0, p0);
                SDL_Log("pc material scene: %s at %.0f %.0f %.0f: technique %u, blend %u, flags 0x%x, type %u", pBaseGeom->Name(), p0[0], p0[1],
                    p0[2], pExt->lTechnique, pExt->lBlend, pExt->lFlags, pChain->lType);
            }
            lHandle = pChain->lNextPrim;
        }
    }
}

// A plain strips entry with the PC terms (Glow, Glass, GlassSurface, Mirror,
// Anisotropic and the blends the PS2 lacks). Glass and GlassSurface come in
// runs: the frame is copied once for the run (the PC's mapRefraction2D), the
// run's surfaces write alpha 1 into the copy (the RefractionMask technique),
// and each is drawn over the copy. Returns the entries used, 0 when pEntry
// is not such an entry.
uint32 ZOldViewSDL::DrawPcMaterialStrips(const ZSortEntry *pEntry, uint32 lNrLeft)
{
    if (!PcDataActive())
        return 0;
    TraceSceneTechniques();
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry)
        return 0;
    const SPrims *pPrim = pPrimInstDraw->m_pPrimDrawEntry->m_pPrim;
    if (!pPrim || pPrim->lType != PCMAT_PRIM_TYPE_STRIPS || !Extension(pPrim))
        return 0;
    // OPENBLOOD_PC_MIRROR_OVERLAY=0 leaves the reflected view alone (for
    // comparisons): Mirror.fx's mix is not drawn over it.
    static int32 s_lMirrorOverlay = -1;
    if (s_lMirrorOverlay < 0)
        s_lMirrorOverlay = SDL_getenv("OPENBLOOD_PC_MIRROR_OVERLAY") ? SDL_atoi(SDL_getenv("OPENBLOOD_PC_MIRROR_OVERLAY")) : 1;
    if (!s_lMirrorOverlay && Extension(pPrim)->lTechnique == PCMATFX_TECH_MIRROR)
        return 1;
    if (!Refracts(pEntry))
        return DrawPcMaterial(pEntry) ? 1 : 0;
    uint32 lRun = 1;
    while (lRun != lNrLeft && pEntry[lRun].SubListId() == pEntry->SubListId() && Refracts(&pEntry[lRun]))
        lRun++;
    SDrawListSDL *pList = DrawList();
    WaterCopyFrame(pList, false);
    DrawListAddPass(pList, 0, 0, pList->pGpu->pCopyTarget, false);
    DrawListSetColorMaskOverride(pList, PCMAT_COLOR_MASK_ALPHA);
    // Alpha 0 (the fill's default vertex alpha is 1.0 in GS units).
    DrawListFillRect(pList, 0.0f, 0.0f, static_cast<float>(GPU_TARGET_WIDTH), static_cast<float>(GPU_TARGET_HEIGHT), 0, true, false, 0);
    DrawListSetColorMaskOverride(pList, 0);
    s_pFrameCopy = 0;
    for (uint32 i = 0; i != lRun; i++)
        DrawPcMaterialEntry(this, &pEntry[i], PCMAT_DRAW_REFRACTION_MASK);
    DrawListAddPass(pList, 0, 0, 0, false);
    s_pFrameCopy = pList->pGpu->pCopyTarget;
    for (uint32 i = 0; i != lRun; i++)
        DrawPcMaterialEntry(this, &pEntry[i], PCMAT_DRAW_NORMAL);
    s_pFrameCopy = 0;
    return lRun;
}

#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/shadowdecodesdl.h"
#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/_sdl/postfiltersdl.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcstaticshadow.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/quicksort.h"
#include "engine/debug/_sdl/tracesdl.h"

enum EShadowLayer {
    LAYER_STATIC_SHADOWS = 0x6,
    SHADOW_MATERIAL_BREAK = 0xf
};

enum EShadowType {
    SHADOW_TYPE_TEXTURED = 0x1,
    SHADOW_TYPE_COLORED = 0x2,
    SHADOW_TYPE_FLAGS = 0x3
};

enum {
    SHADOW_MAX_ENTRIES = 768,
    SHADOW_MAX_COLORS = 3,
    SHADOW_NUM_TYPES = 8,
    SHADOW_FADE_GREY = 0x808080,
    SHADOW_GS_ONE = 0x80,
    SHADOW_DRAWMODE_CLAMP_U = 0x4000,
    SHADOW_DRAWMODE_CLAMP_V = 0x8000,
    SHADOW_COLOR_MASK_RGB = 0x7
};

enum EShadowBlend {
    SHADOW_BLEND_REPLACE = 0,
    SHADOW_BLEND_ADD = 1,
    SHADOW_BLEND_SUBTRACT = 2,
    SHADOW_BLEND_LERP = 3
};

struct SShadowEntrySDL {
    const ZSortEntry *pEntry;
    uint8 iType;
    uint8 iB;
    uint8 iG;
    uint8 iR;
};

static SShadowEntrySDL s_aShadowEntries[SHADOW_MAX_ENTRIES * 2];
static SShadowEntrySDL s_aPcShadowEntries[SHADOW_MAX_ENTRIES];
// The side VUStaticShadowDraw keeps: a triangle whose decoded winding agrees
// with the receiving surface's normals is clockwise in clip space, so the
// visible side is the pipeline's back face (drawlistsdl.cpp, cull_mode), and
// shadow.hlsl must discard its front faces. Both the disc's and the PC data's
// shadow meshes are drawn this way; the port first discarded the back faces,
// the visible side, so almost no static shadow showed (pc-data.md "Scenery
// shadows").
static const float SHADOW_CULL_FRONT_FACES = -1.0f;

static uint8 ShadowShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("shadow");
    return s_lShader;
}

static uint8 ShadowMergeShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("shadowmerge");
    return s_lShader;
}

static const SPrimShadowMesh *EntryShadow(const ZSortEntry *pEntry)
{
    ZPrimInstDrawEntry *pPrimInstDraw = pEntry->m_pPrimInstViewEntry ? pEntry->m_pPrimInstViewEntry->DrawEntry() : 0;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry)
        return 0;
    const SPrims *pPrim = pPrimInstDraw->m_pPrimDrawEntry->m_pPrim;
    if (!pPrim || pPrim->lType != SHADOWDECODE_PRIM_TYPE)
        return 0;
    return static_cast<const SPrimShadowMesh *>(static_cast<const void *>(pPrim));
}

static void ShadowBlendState(SDrawStateSDL *pState, uint32 lBlend, uint32 lColorMask, uint8 lShader)
{
    DrawStateOpaque(pState);
    pState->bDepthWrite = 0;
    pState->lColorMask = static_cast<uint8>(lColorMask);
    pState->lShader = lShader;
    pState->bBlend = lBlend != SHADOW_BLEND_REPLACE;
    switch (lBlend) {
    case SHADOW_BLEND_ADD:
        pState->lBlendA = GS_BLEND_DEST;
        pState->lBlendB = GS_BLEND_ZERO;
        pState->lBlendC = GS_BLEND_FIXED;
        pState->lBlendD = GS_BLEND_SOURCE;
        break;
    case SHADOW_BLEND_SUBTRACT:
        pState->lBlendA = GS_BLEND_DEST;
        pState->lBlendB = GS_BLEND_SOURCE;
        pState->lBlendC = GS_BLEND_FIXED;
        pState->lBlendD = GS_BLEND_ZERO;
        break;
    case SHADOW_BLEND_LERP:
        pState->lBlendA = GS_BLEND_SOURCE;
        pState->lBlendB = GS_BLEND_DEST;
        pState->lBlendC = GS_BLEND_SOURCE_ALPHA;
        pState->lBlendD = GS_BLEND_DEST;
        pState->lDepthTest = DRAW_DEPTH_ALWAYS;
        break;
    default:
        break;
    }
}

static void ColorScale(float *pScale, uint32 lColor)
{
    for (uint32 c = 0; c != 3; c++)
        pScale[c] = static_cast<float>((lColor >> (c * 8)) & 0xff) / SHADOW_GS_ONE;
    pScale[3] = 1.0f;
}

void ZOldViewSDL::Init()
{
    ZOldViewBase::Init();
    CCom *pSceneCom = g_pEngineData->GetSceneCom();
    m_bStaticShadowDisableAdd = pSceneCom && static_cast<int32>(CComRead(pSceneCom, "PS2_DisableStaticShadowAdditive")) != 0;
}

int32 ZOldViewSDL::ChooseShadowColors(SShadowEntrySDL *pEntries, int32 iNrShadows, uint32 *pColors, int32 iMaxColors)
{
    float fRsum = 0.0f;
    float fGsum = 0.0f;
    float fBsum = 0.0f;
    int32 iNrColors = 0;
    int32 iNrInSum = 0;
    for (int32 k = 0; k < iNrShadows; k++) {
        if (!(pEntries[k].iType & SHADOW_TYPE_COLORED))
            continue;
        uint32 lColor = pEntries[k].iR | (pEntries[k].iG << 8) | (pEntries[k].iB << 16);
        int32 i = 0;
        while (i < iNrColors && lColor != pColors[i])
            i++;
        if (i == iNrColors) {
            if (iNrColors < iMaxColors - 1) {
                pColors[i] = lColor;
                iNrColors++;
            } else {
                iNrInSum++;
                fRsum += lColor & 0xff;
                fGsum += (lColor >> 8) & 0xff;
                fBsum += (lColor >> 16) & 0xff;
            }
        }
        pEntries[k].iType = static_cast<uint8>((pEntries[k].iType & SHADOW_TYPE_FLAGS) | (i << 2));
    }
    if (iNrInSum > 0) {
        int32 iR = static_cast<int32>(fRsum / iNrInSum);
        int32 iG = static_cast<int32>(fGsum / iNrInSum);
        int32 iB = static_cast<int32>(fBsum / iNrInSum);
        pColors[iMaxColors - 1] = ((iB & 0xff) << 16) | ((iG & 0xff) << 8) | (iR & 0xff);
        iNrColors++;
    }
    return iNrColors;
}

void ZOldViewSDL::DrawShadowsOfType(const SShadowEntrySDL *pEntries, int32 iNrEntries, uint32 lBlend, uint32 lColorMask, bool bLerp)
{
    SDrawListSDL *pList = DrawList();
    for (int32 a = 0; a < iNrEntries; a++) {
        const ZSortEntry *pEntry = pEntries[a].pEntry;
        const SPrimShadowMesh *pShadow = EntryShadow(pEntry);
        ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
        const SMeshSDL *pMesh = pShadow && pCamera ? MeshForDraw(pList, pShadow) : 0;
        if (!pMesh || !pMesh->lNrSubMeshes)
            continue;
        bool bTextured = (pEntries[a].iType & SHADOW_TYPE_TEXTURED) != 0;
        SDL_GPUTexture *pTexture = 0;
        uint32 lSampler = DRAW_SAMPLER_LINEAR_REPEAT;
        ZTextureDrawEntry *pTextureDrawEntry = pEntry->m_pPrimInstViewEntry->DrawEntry()->TextureDrawEntry();
        if (bTextured && pTextureDrawEntry && pTextureDrawEntry->m_pTexture) {
            bool bLinear = true;
            pTexture = TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear);
            lSampler = DrawSampler(bLinear, (pShadow->lDrawMode & SHADOW_DRAWMODE_CLAMP_U) != 0, (pShadow->lDrawMode & SHADOW_DRAWMODE_CLAMP_V) != 0);
        }
        SDrawUniformsSDL Vertex;
        DrawUniformsDefault(&Vertex);
        SDL_memcpy(Vertex.ObjectToClip, pCamera->m_RootToClip, sizeof(Vertex.ObjectToClip));
        Vertex.FogDepth[0] = -pCamera->m_fFogScale;
        Vertex.FogDepth[1] = 1.0f - pCamera->m_fFogAdd;
        ColorScale(Vertex.ColorScale, bLerp ? SHADOW_FADE_GREY : static_cast<uint32>(pShadow->lDiffuseColor));
        SFragmentUniformsSDL Fragment;
        SDL_zero(Fragment);
        Fragment.AlphaTest[0] = SHADOW_CULL_FRONT_FACES;
        Fragment.Modulate[0] = pTexture ? 1.0f : 0.0f;
        SDrawStateSDL State;
        ShadowBlendState(&State, lBlend, lColorMask, ShadowShader());
        uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
        const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[0];
        DrawListAddMesh(pList, &State, pTexture, lSampler, lUniforms, SHADOW_GS_ONE, pMesh->pVertexBuffer, pMesh->pIndexBuffer, true,
            pSubMesh->lFirstIndex, pSubMesh->lNrIndices, pSubMesh->lFirstVertex);
    }
}

// A merge's full-screen quad: the shadow buffer (the temp target) through the
// merge shader, which reads channel lChannel of it, with the vertex colour
// lColor (red in the low byte) and alpha 0xff.
static void MergeQuad(SDrawListSDL *pList, const SDrawStateSDL *pState, uint32 lChannel, uint32 lColor)
{
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    DrawPixelToClip(Vertex.ObjectToClip, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    Fragment.FogColor[lChannel] = 1.0f;
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawVertexSDL *pVertices = DrawListAddVertices(pList, pState, pList->pGpu->pTempTarget, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, 6);
    if (!pVertices)
        return;
    const float Corners[6][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    for (uint32 i = 0; i != 6; i++) {
        pVertices[i].Position[0] = Corners[i][0] * GPU_TARGET_WIDTH;
        pVertices[i].Position[1] = Corners[i][1] * GPU_TARGET_HEIGHT;
        pVertices[i].Position[2] = 0.0f;
        pVertices[i].Position[3] = 1.0f;
        pVertices[i].UV[0] = Corners[i][0];
        pVertices[i].UV[1] = Corners[i][1];
        pVertices[i].Color[0] = static_cast<uint8>(lColor);
        pVertices[i].Color[1] = static_cast<uint8>(lColor >> 8);
        pVertices[i].Color[2] = static_cast<uint8>(lColor >> 16);
        pVertices[i].Color[3] = 0xff;
    }
}

void ZOldViewSDL::MergeShadows(uint32 lColor, uint32 lChannel)
{
    SDrawStateSDL State;
    ShadowBlendState(&State, SHADOW_BLEND_LERP, SHADOW_COLOR_MASK_RGB, ShadowMergeShader());
    MergeQuad(DrawList(), &State, lChannel, lColor);
}

// The PC colour and kind a converted shadow mesh carries (pcstaticshadow.h),
// with pc_lighting; 0 for the disc's meshes, with pc_lighting off and for
// the kinds drawn the PS2's way.
static const SPcStaticShadowExtension *EntryPcShadow(const ZSortEntry *pEntry)
{
    if (!PcDataActive() || !PcLightingActive())
        return 0;
    const SPrimShadowMesh *pShadow = EntryShadow(pEntry);
    if (!pShadow)
        return 0;
    const SPcStaticShadowExtension *pPc =
        reinterpret_cast<const SPcStaticShadowExtension *>(reinterpret_cast<const uint8 *>(pShadow) + PCSTATICSHADOW_OFFSET);
    if (pPc->lMagic != PCSTATICSHADOW_MAGIC || pPc->lKind == PCSTATICSHADOW_OTHER)
        return 0;
    return pPc;
}

// One PC shadow mesh: a subtractive one writes alpha × (1 − colour) into the
// shadow buffer (the temp target) with MAX, an additive one adds
// alpha × colour to the picture (BMOD ADD: SrcAlpha, One), each times the
// projected texture of the textured classes and faded with the fog towards 0
// (FogColor 0 in the effects).
static void DrawPcShadowMesh(SDrawListSDL *pList, const ZSortEntry *pEntry, const SPcStaticShadowExtension *pPc)
{
    const SPrimShadowMesh *pShadow = EntryShadow(pEntry);
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    const SMeshSDL *pMesh = pShadow && pCamera ? MeshForDraw(pList, pShadow) : 0;
    if (!pMesh || !pMesh->lNrSubMeshes)
        return;
    const bool bAdditive = pPc->lKind == PCSTATICSHADOW_ADDITIVE;
    SDL_GPUTexture *pTexture = 0;
    uint32 lSampler = DRAW_SAMPLER_LINEAR_REPEAT;
    ZTextureDrawEntry *pTextureDrawEntry = pEntry->m_pPrimInstViewEntry->DrawEntry()->TextureDrawEntry();
    if (pEntry->Texture() != 0 && pTextureDrawEntry && pTextureDrawEntry->m_pTexture) {
        bool bLinear = true;
        pTexture = TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear);
        lSampler = DrawSampler(bLinear, (pShadow->lDrawMode & SHADOW_DRAWMODE_CLAMP_U) != 0, (pShadow->lDrawMode & SHADOW_DRAWMODE_CLAMP_V) != 0);
    }
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    SDL_memcpy(Vertex.ObjectToClip, pCamera->m_RootToClip, sizeof(Vertex.ObjectToClip));
    Vertex.FogDepth[0] = -pCamera->m_fFogScale;
    Vertex.FogDepth[1] = 1.0f - pCamera->m_fFogAdd;
    // vStaticShadowColor: the D3DCOLOR's red, green and blue over 255.
    for (uint32 c = 0; c != 3; c++) {
        float fColor = static_cast<float>((pPc->lColor >> (16 - 8 * c)) & 0xff) / 255.0f;
        Vertex.ColorScale[c] = bAdditive ? fColor : 1.0f - fColor;
    }
    Vertex.ColorScale[3] = 1.0f;
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    Fragment.AlphaTest[0] = SHADOW_CULL_FRONT_FACES;
    Fragment.Modulate[0] = pTexture ? 1.0f : 0.0f;
    SDrawStateSDL State;
    ShadowBlendState(&State, bAdditive ? SHADOW_BLEND_ADD : SHADOW_BLEND_REPLACE, SHADOW_COLOR_MASK_RGB, ShadowShader());
    if (!bAdditive) {
        State.bBlend = 1;
        State.lBlendFactors = DRAW_BLEND_MAX;
    }
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[0];
    DrawListAddMesh(pList, &State, pTexture, lSampler, lUniforms, SHADOW_GS_ONE, pMesh->pVertexBuffer, pMesh->pIndexBuffer, true, pSubMesh->lFirstIndex,
        pSubMesh->lNrIndices, pSubMesh->lFirstVertex);
}

void ZOldViewSDL::MergePcShadows(uint32 lChannel)
{
    // frame × (1 − buffer) in one channel: (0 − Cd) × As + Cd with As the
    // buffer's byte, which the merge shader returns as alpha (× 255/256).
    SDrawStateSDL State;
    DrawStateOpaque(&State);
    State.bDepthWrite = 0;
    State.lDepthTest = DRAW_DEPTH_ALWAYS;
    State.lColorMask = static_cast<uint8>(1 << lChannel);
    State.lShader = ShadowMergeShader();
    State.bBlend = 1;
    State.lBlendA = GS_BLEND_ZERO;
    State.lBlendB = GS_BLEND_DEST;
    State.lBlendC = GS_BLEND_SOURCE_ALPHA;
    State.lBlendD = GS_BLEND_DEST;
    MergeQuad(DrawList(), &State, lChannel, 0xffffff);
}

// The PC's static shadows (StaticShadow.fx ShadowDrop and
// StaticShadowTextureShadow.fx Ambient in the ShadowSub layer, MAX into the
// shadow buffer, then the picture times one minus the buffer) and its
// additive ones (ShadowAdd, StaticShadowTextureAdditive.fx), for the entries
// that carry the PC colour. Moves the others to the front of pEntries for the
// PS2 path and returns how many are left. In the bloom list the subtractive
// ones are left out, as ZOldViewPS2::DrawStaticShadows leaves out its lerp
// shadows there.
int32 ZOldViewSDL::DrawPcStaticShadows(SShadowEntrySDL *pEntries, int32 iNrShadows)
{
    int32 iNrPc = 0;
    int32 iNrLeft = 0;
    bool bSubtractive = false;
    for (int32 i = 0; i < iNrShadows; i++) {
        const SPcStaticShadowExtension *pPc = EntryPcShadow(pEntries[i].pEntry);
        if (pPc) {
            s_aPcShadowEntries[iNrPc++] = pEntries[i];
            bSubtractive |= pPc->lKind == PCSTATICSHADOW_SUBTRACTIVE;
        } else {
            pEntries[iNrLeft++] = pEntries[i];
        }
    }
    if (!iNrPc)
        return iNrLeft;
    SDrawListSDL *pList = DrawList();
    if (m_pPostFilter && static_cast<const ZPostFilterSDL *>(m_pPostFilter)->IsBloomSortList(m_pCurrentDrawSortList))
        bSubtractive = false;
    if (bSubtractive) {
        int32 Scissor[DRAW_SCISSOR_WORDS];
        SDL_memcpy(Scissor, pList->Scissor, sizeof(Scissor));
        DrawListSetTarget(pList, DRAW_TARGET_TEMP);
        DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
        DrawListFillRect(pList, 0.0f, 0.0f, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, 0, true, false);
        SDL_memcpy(pList->Scissor, Scissor, sizeof(Scissor));
        for (int32 a = 0; a < iNrPc; a++) {
            const SPcStaticShadowExtension *pPc = EntryPcShadow(s_aPcShadowEntries[a].pEntry);
            if (pPc->lKind == PCSTATICSHADOW_SUBTRACTIVE)
                DrawPcShadowMesh(pList, s_aPcShadowEntries[a].pEntry, pPc);
        }
        DrawListSetTarget(pList, DRAW_TARGET_FRAME);
        DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
        for (uint32 c = 0; c != 3; c++)
            MergePcShadows(c);
        // The character shadows of this camera share the PC's shadow buffer
        // with these (shadowmapsdl.cpp): they keep a copy.
        ZCameraViewEntrySDL *pCamera = EntryCamera(s_aPcShadowEntries[0].pEntry);
        if (pCamera)
            ShadowMapKeepStaticShadows(pList, pCamera->m_RootToClip);
        SDL_memcpy(pList->Scissor, Scissor, sizeof(Scissor));
    }
    for (int32 a = 0; a < iNrPc; a++) {
        const SPcStaticShadowExtension *pPc = EntryPcShadow(s_aPcShadowEntries[a].pEntry);
        if (pPc->lKind == PCSTATICSHADOW_ADDITIVE)
            DrawPcShadowMesh(pList, s_aPcShadowEntries[a].pEntry, pPc);
    }
    return iNrLeft;
}

uint32 ZOldViewSDL::DrawStaticShadows(const ZSortEntry *pDrawEntries, uint32 lNrEntries)
{
    SShadowEntrySDL *pEntries = s_aShadowEntries;
    int32 iNrShadows = 0;
    while (static_cast<uint32>(iNrShadows) < lNrEntries && iNrShadows < SHADOW_MAX_ENTRIES && pDrawEntries[iNrShadows].Layer() == LAYER_STATIC_SHADOWS &&
        pDrawEntries[iNrShadows].MaterialType() != SHADOW_MATERIAL_BREAK) {
        const ZSortEntry *pEntry = &pDrawEntries[iNrShadows];
        const SPrimShadowMesh *pShadow = EntryShadow(pEntry);
        pEntries[iNrShadows].pEntry = pEntry;
        pEntries[iNrShadows].iType = pEntry->Texture() != 0 ? SHADOW_TYPE_TEXTURED : 0;
        pEntries[iNrShadows].iR = 0;
        pEntries[iNrShadows].iG = 0;
        pEntries[iNrShadows].iB = 0;
        if (pShadow && pShadow->bIsLerp) {
            pEntries[iNrShadows].iType |= SHADOW_TYPE_COLORED;
            pEntries[iNrShadows].iR = static_cast<uint8>(pShadow->lDiffuseColor);
            pEntries[iNrShadows].iG = static_cast<uint8>(pShadow->lDiffuseColor >> 8);
            pEntries[iNrShadows].iB = static_cast<uint8>(pShadow->lDiffuseColor >> 16);
        }
        iNrShadows++;
    }
    // OPENBLOOD_TRACE_STATIC_SHADOW_MESHES=N logs the static shadow meshes
    // of every Nth frame: the record, its texture, colour and draw mode.
    const int32 lTraceEvery = TraceLevelSDL(TRACE_STATIC_SHADOW_MESHES);
    if (lTraceEvery > 0 && g_pSysInterface && g_pSysInterface->m_lFrameCount % lTraceEvery == 0) {
        SDL_Log("static shadows: frame %u, %d meshes", g_pSysInterface->m_lFrameCount, iNrShadows);
        for (int32 i = 0; i < iNrShadows; i++) {
            const SPrimShadowMesh *pShadow = EntryShadow(pEntries[i].pEntry);
            const SPcStaticShadowExtension *pPc = EntryPcShadow(pEntries[i].pEntry);
            if (pShadow)
                SDL_Log("  %p texture %u lerp %d colour %06x PC colour %08x kind %d mode %08x triangles %u centre (%.0f %.0f %.0f) size (%.0f %.0f %.0f)",
                    static_cast<const void *>(pShadow), static_cast<uint32>(pShadow->lTextureId), pShadow->bIsLerp,
                    static_cast<uint32>(pShadow->lDiffuseColor) & 0xffffff, pPc ? pPc->lColor : 0, pPc ? static_cast<int32>(pPc->lKind) : -1, static_cast<uint32>(pShadow->lDrawMode),
                    pShadow->lNumTriangles, pShadow->vCen[0], pShadow->vCen[1], pShadow->vCen[2], pShadow->vSize[0], pShadow->vSize[1], pShadow->vSize[2]);
        }
    }
    if (!iNrShadows)
        return 1;
    // OPENBLOOD_NO_STATIC_SHADOWS=1 leaves the static shadows out, to measure
    // what they take off.
    static int32 s_lNoShadows = -1;
    if (s_lNoShadows < 0)
        s_lNoShadows = SDL_getenv("OPENBLOOD_NO_STATIC_SHADOWS") ? SDL_atoi(SDL_getenv("OPENBLOOD_NO_STATIC_SHADOWS")) : 0;
    if (s_lNoShadows)
        return static_cast<uint32>(iNrShadows);
    // With pc_lighting the PC data's meshes take the PC's formula; the rest
    // (all of them from the disc) the PS2's.
    const uint32 lConsumed = static_cast<uint32>(iNrShadows);
    iNrShadows = DrawPcStaticShadows(pEntries, iNrShadows);
    if (!iNrShadows)
        return lConsumed;
    uint32 Colors[SHADOW_MAX_COLORS];
    int32 iNrColors = ChooseShadowColors(pEntries, iNrShadows, Colors, SHADOW_MAX_COLORS);
    uint32 ColorOrder[SHADOW_MAX_COLORS];
    for (int32 i = 0; i < iNrColors; i++)
        ColorOrder[i] = i;
    if (iNrColors > 1)
        QuickSort(Colors, ColorOrder, 0, iNrColors - 1);
    int32 TypeCounters[SHADOW_NUM_TYPES];
    SDL_zero(TypeCounters);
    for (int32 i = 0; i < iNrShadows; i++) {
        bool bColored = (pEntries[i].iType & SHADOW_TYPE_COLORED) != 0;
        int32 iHasTexture = pEntries[i].iType & SHADOW_TYPE_TEXTURED;
        int32 iColor = bColored ? pEntries[i].iType >> 2 : SHADOW_MAX_COLORS;
        pEntries[i].iType = static_cast<uint8>(iColor * 2 + iHasTexture);
        TypeCounters[pEntries[i].iType]++;
    }
    SShadowEntrySDL *pFinalEntries = pEntries + iNrShadows;
    int32 Index[SHADOW_NUM_TYPES];
    Index[0] = 0;
    for (int32 k = 1; k < SHADOW_NUM_TYPES; k++)
        Index[k] = Index[k - 1] + TypeCounters[k - 1];
    for (int32 k = 0; k < iNrShadows; k++)
        pFinalEntries[Index[pEntries[k].iType]++] = pEntries[k];
    Index[0] = 0;
    for (int32 k = 1; k < SHADOW_NUM_TYPES; k++)
        Index[k] = Index[k - 1] + TypeCounters[k - 1];
    SDrawListSDL *pList = DrawList();
    int32 Scissor[DRAW_SCISSOR_WORDS];
    SDL_memcpy(Scissor, pList->Scissor, sizeof(Scissor));
    int32 iNrLerps = Index[SHADOW_MAX_COLORS * 2];
    if (iNrLerps > 0) {
        DrawListSetTarget(pList, DRAW_TARGET_TEMP);
        DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
        DrawListFillRect(pList, 0.0f, 0.0f, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, 0, true, false);
        SDL_memcpy(pList->Scissor, Scissor, sizeof(Scissor));
        for (int32 c = 0; c < iNrColors; c++) {
            int32 iCurIndex = ColorOrder[c] * 2;
            DrawShadowsOfType(&pFinalEntries[Index[iCurIndex]], TypeCounters[iCurIndex], m_bStaticShadowDisableAdd ? SHADOW_BLEND_REPLACE : SHADOW_BLEND_ADD,
                1 << c, true);
        }
        for (int32 c = 0; c < iNrColors; c++) {
            int32 iCurIndex = ColorOrder[c] * 2 + 1;
            for (int32 q = 0; q < TypeCounters[iCurIndex]; q++) {
                DrawShadowsOfType(&pFinalEntries[Index[iCurIndex] + q], 1, SHADOW_BLEND_SUBTRACT, 1 << c, true);
                DrawShadowsOfType(&pFinalEntries[Index[iCurIndex] + q], 1, SHADOW_BLEND_ADD, 1 << c, true);
            }
        }
        DrawListSetTarget(pList, DRAW_TARGET_FRAME);
        DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
        for (int32 c = 0; c < iNrColors; c++)
            MergeShadows(Colors[c], c);
        SDL_memcpy(pList->Scissor, Scissor, sizeof(Scissor));
    }
    int32 iAddIndex = SHADOW_MAX_COLORS * 2;
    DrawShadowsOfType(&pFinalEntries[Index[iAddIndex]], TypeCounters[iAddIndex], SHADOW_BLEND_ADD, SHADOW_COLOR_MASK_RGB, false);
    DrawShadowsOfType(&pFinalEntries[Index[iAddIndex + 1]], TypeCounters[iAddIndex + 1], SHADOW_BLEND_ADD, SHADOW_COLOR_MASK_RGB, false);
    return lConsumed;
}

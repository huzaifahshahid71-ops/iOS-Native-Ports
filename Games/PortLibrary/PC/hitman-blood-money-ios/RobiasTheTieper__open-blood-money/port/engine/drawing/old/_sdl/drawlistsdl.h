#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_DRAWLISTSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_DRAWLISTSDL_H

#include "engine/drawing/old/_sdl/gpusdl.h"

enum {
    DRAWLIST_MAX_VERTICES = 262144,
    DRAWLIST_MAX_INDICES = 393216,
    DRAWLIST_MAX_CALLS = 16384,
    DRAWLIST_MAX_UNIFORMS = 8192,
    DRAWLIST_MAX_PIPELINES = 512,
    // Open-addressed index into the pipelines by draw state (a power of two
    // above DRAWLIST_MAX_PIPELINES, so a probe always ends at an empty slot).
    DRAWLIST_PIPELINE_HASH = 2048,
    DRAWLIST_MAX_PASSES = 64,
    DRAWLIST_GROWTH = 8,
    // Programs the draw list creates, by position in port/shaders/shaders.json.
    DRAWLIST_MAX_SHADERS = 32
};

// A scissor is left, top, right, bottom in screen pixels, then 1 when it must not
// be widened to the widescreen picture (DrawListSetScissorExact).
enum {
    DRAW_SCISSOR_WORDS = 5
};

enum EGsBlendInput {
    GS_BLEND_SOURCE = 0,
    GS_BLEND_DEST = 1,
    GS_BLEND_ZERO = 2
};

enum EGsBlendAlpha {
    GS_BLEND_SOURCE_ALPHA = 0,
    GS_BLEND_DEST_ALPHA = 1,
    GS_BLEND_FIXED = 2
};

// Blend factors the GS equation (A - B) * C + D cannot express, for the PC
// materials (pcmaterialfx.h EPcMatFxBlend): set with bBlend, they replace it.
enum EDrawBlendFactorsSDL {
    DRAW_BLEND_GS = 0,
    DRAW_BLEND_PREMULTIPLIED = 1,   // One, InvSrcAlpha
    DRAW_BLEND_INVERSE_COLOR = 2,   // Zero, InvSrcColor
    DRAW_BLEND_MAX = 3,             // max(source, destination): the PC's shadow buffer
    DRAW_BLEND_MODULATE = 4         // Zero, SrcColor: the PC's multiply (ZOldViewSDL::SpriteState)
};

enum EDrawDepthSDL {
    DRAW_DEPTH_NEVER = 0,
    DRAW_DEPTH_ALWAYS = 1,
    DRAW_DEPTH_GEQUAL = 2,
    DRAW_DEPTH_GREATER = 3,
    DRAW_DEPTH_LESS = 4
};

enum EDrawPrimitiveSDL {
    DRAW_TRIANGLES = 0,
    DRAW_LINES = 1
};

// Back faces are those whose decoded winding (primdecodesdl) runs against the
// stored vertex normals, the side the VU programs' ADC culling drops.
enum EDrawCullSDL {
    DRAW_CULL_NONE = 0,
    DRAW_CULL_BACK = 1,
    DRAW_CULL_FRONT = 2
};

enum EDrawStencilSDL {
    DRAW_STENCIL_OFF = 0,
    DRAW_STENCIL_WRITE = 1,
    DRAW_STENCIL_EQUAL = 2,
    DRAW_STENCIL_CLEAR = 3
};

enum {
    DRAW_COLOR_MASK_RGB = 0x7
};

// Textures a call binds after its first one (fragment sampler slots 1 and
// up), for programs that sample more than one texture (the PC water surface,
// the PC material's eight maps).
enum {
    DRAW_MAX_EXTRA_TEXTURES = 8
};

// The vertex layout of a call's pipeline (SDrawStateSDL::lVertexFormat).
enum EDrawVertexFormatSDL {
    DRAW_VERTEX_DEFAULT = 0,        // SDrawVertexSDL
    DRAW_VERTEX_PC_MATERIAL = 1     // SDrawPcMaterialVertexSDL, from DrawListAddMesh buffers only
};

enum EDrawAlphaFailSDL {
    DRAW_ALPHA_FAIL_NONE = 0,
    DRAW_ALPHA_FAIL_FRAME = 1,
    DRAW_ALPHA_FAIL_DEPTH = 2,
    DRAW_ALPHA_FAIL_RGB = 3
};

enum EDrawTargetSDL {
    DRAW_TARGET_FRAME = 0,
    DRAW_TARGET_TEMP = 1
};

// Texture address modes (matching PC D3DTEXTUREADDRESS WRAP/CLAMP/MIRROR).
enum EDrawAddressModeSDL {
    DRAW_ADDR_REPEAT = 0,
    DRAW_ADDR_CLAMP = 1,
    DRAW_ADDR_MIRROR = 2,
    DRAW_ADDR_COUNT = 3
};

// The GS clamps U and V separately (CLAMP_1 WMS and WMT), and PC materials
// also use MIRRORED per axis (TILU/TILV). The first 8 entries keep the PS2
// point/linear repeat/clamp indices; entries 8..17 hold combinations with
// MIRRORED on U and/or V.
enum EDrawSamplerSDL {
    DRAW_SAMPLER_POINT_REPEAT = 0,
    DRAW_SAMPLER_LINEAR_REPEAT = 1,
    DRAW_SAMPLER_POINT_CLAMP = 2,
    DRAW_SAMPLER_LINEAR_CLAMP = 3,
    DRAW_SAMPLER_POINT_CLAMP_U = 4,
    DRAW_SAMPLER_LINEAR_CLAMP_U = 5,
    DRAW_SAMPLER_POINT_CLAMP_V = 6,
    DRAW_SAMPLER_LINEAR_CLAMP_V = 7,
    DRAW_SAMPLER_COUNT = 18
};

struct SDrawVertexSDL {
    float Position[4];
    float UV[2];
    uint8 Color[4];
};

// An SDrawVertexSDL's attributes (position, UV, colour: locations 0 to 2), as
// DrawVertexAttributes fills them; an SDrawPcMaterialVertexSDL starts with them.
enum {
    DRAW_VERTEX_ATTRIBUTES = 3
};

// A surface drawn again over the frame's depth (the highlights, the static
// projections) may lie this fraction of its depth behind the scene's and still
// count as the one drawn: the two draws of a mesh may round differently.
static const float DRAW_DEPTH_TOLERANCE = 0.001f;

// The PC material's vertex (port/shaders/pcmaterial.hlsl): SDrawVertexSDL,
// then the object-space tangent frame and the PC's per-vertex light streams
// (direction, ambient and colour, 0x80 = 1.0).
struct SDrawPcMaterialVertexSDL {
    float Position[4];
    float UV[2];
    uint8 Color[4];
    float Tangent[3];
    float Binormal[3];
    float Normal[3];
    float LightDir[3];
    uint8 Ambient[4];
    uint8 LightColor[4];
};

struct SDrawStateSDL {
    uint8 bBlend;
    uint8 lBlendA;
    uint8 lBlendB;
    uint8 lBlendC;
    uint8 lBlendD;
    uint8 lDepthTest;
    uint8 bDepthWrite;
    uint8 lColorMask;
    uint8 lPrimitive;
    uint8 lShader;
    uint8 lStencil;
    uint8 lAlphaFail;
    uint8 lCull;
    uint8 lVertexFormat;
    uint8 lBlendFactors;            // EDrawBlendFactorsSDL
};

struct SDrawUniformsSDL {
    float ObjectToClip[16];
    float FogDepth[4];
    float ColorScale[4];
    float UVOffset[4];
    float ClipPlane[4];
    // Per program: the PC material's (pcmaterial.hlsl) object-to-root matrix,
    // eyes, wobble terms, alpha fade and technique with the texture scroll;
    // rows 0 and 1 are also general.hlsl's angle-blend fade and the PC
    // water's eye and light (water.hlsl VSWaterPc).
    float Material[11][4];
    // surface.hlsl only: vertex uniform block 1 (block 0 ends before it).
    float ObjectToWorld[16];
};

struct SFragmentUniformsSDL {
    float AlphaTest[4];
    float FogColor[4];
    float Modulate[4];
    // Per-pixel character lighting (general.hlsl PSBonePixel, and the PC
    // skin, pcmaterial.hlsl PSPcSkin). The PC water reuses these rows and the
    // ones before them for its own block (SWaterPcUniformsSDL).
    float BoneDirection[3][4];
    float BoneColor[3][4];
    float BoneAmbient[4];
    // The PC material (pcmaterial.hlsl) only: its colours, levels and switches.
    float Material[16][4];
};

struct SDrawPassSDL {
    void (*pRun)(void *pData, SDL_GPUCommandBuffer *pCommands);
    void *pData;
    SDL_GPUTexture *pColorTarget;
    bool bClearColor;
    // A depth target of the colour target's size (0: the frame's depth), and
    // whether the pass clears it (DrawListAddTargetPass).
    SDL_GPUTexture *pDepthTarget;
    bool bClearDepth;
    // Cancelled (DrawListCancelPasses) while it drew into a target of its
    // owner's: the calls up to the next pass are left out.
    bool bSkipCalls;
};

struct SDrawCallSDL {
    SDrawStateSDL State;
    SDrawPassSDL *pPass;
    SDL_GPUTexture *pTexture;
    uint32 lSampler;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    bool bIndexed;
    bool bIndex16;
    uint32 lFirstVertex;
    uint32 lFirstIndex;
    uint32 lCount;
    uint32 lUniforms;
    uint32 lFixAlpha;
    int32 Scissor[DRAW_SCISSOR_WORDS];
    uint8 lTarget;
    uint8 lNrExtraTextures;
    uint8 aExtraSamplers[DRAW_MAX_EXTRA_TEXTURES];
    SDL_GPUTexture *apExtraTextures[DRAW_MAX_EXTRA_TEXTURES];
};

struct SDrawOverrideSDL {
    float ClipPlane[4];
    float FogColor[3];
    uint8 lStencil;
    bool bFogColor;
    bool bOpaqueDestAlpha;
    bool bFlipCull;
};

struct STextureUploadsSDL;
struct SBufferUploadsSDL;

struct SDrawListSDL {
    SGpuSDL *pGpu;
    STextureUploadsSDL *pTextureUploads;
    SBufferUploadsSDL *pBufferUploads;
    SDrawVertexSDL *pVertices;
    uint32 lNrVertices;
    uint32 *pIndices;
    uint32 lNrIndices;
    SDrawCallSDL *pCalls;
    uint32 lNrCalls;
    SDrawUniformsSDL *pUniforms;
    SFragmentUniformsSDL *pFragmentUniforms;
    uint32 lNrUniforms;
    int32 Scissor[DRAW_SCISSOR_WORDS];
    uint8 lTarget;
    bool bOverflow;
    // Vertex and index capacity: DRAWLIST_MAX_VERTICES and _INDICES, doubled
    // (up to DRAWLIST_GROWTH times) at the next reset after a frame ran out.
    // The PC data's dot3 passes need more than the disc's.
    uint32 lMaxVertices;
    uint32 lMaxIndices;
    bool bVertexOverflow;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    SDL_GPUTransferBuffer *pTransfer;
    SDL_GPUShader *apVertexShaders[DRAWLIST_MAX_SHADERS];
    SDL_GPUShader *apFragmentShaders[DRAWLIST_MAX_SHADERS];
    SDrawStateSDL aPipelineStates[DRAWLIST_MAX_PIPELINES];
    SDL_GPUGraphicsPipeline *apPipelines[DRAWLIST_MAX_PIPELINES];
    uint32 lNrPipelines;
    uint16 aPipelineHash[DRAWLIST_PIPELINE_HASH];   // pipeline index + 1, 0 empty
    SDL_GPUTexture *pWhiteTexture;
    SDL_GPUSampler *apSamplers[DRAW_SAMPLER_COUNT];
    SDrawPassSDL aPasses[DRAWLIST_MAX_PASSES];
    uint32 lNrPasses;
    uint8 lColorMaskOverride;
    SDrawOverrideSDL Override;
    bool bKeepColor;
    // Advances at every DrawListReset: the frame a cache of draw data (the
    // crowd's skinned vertices, zoldviewbonessdl.cpp) belongs to.
    uint32 lGeneration;
};

bool DrawListOpen(SDrawListSDL *pList, SGpuSDL *pGpu);
void DrawListClose(SDrawListSDL *pList);
void DrawListReset(SDrawListSDL *pList);
void DrawListSetScissor(SDrawListSDL *pList, int32 lLeft, int32 lTop, int32 lRight, int32 lBottom);
// The same, but never widened in widescreen: for 2D that must stay inside the
// 4:3 picture (the loading screens, whose elements start off-screen).
void DrawListSetScissorExact(SDrawListSDL *pList, int32 lLeft, int32 lTop, int32 lRight, int32 lBottom);
void DrawListSetTarget(SDrawListSDL *pList, uint32 lTarget);
uint32 DrawListAddUniforms(SDrawListSDL *pList, const SDrawUniformsSDL *pVertex, const SFragmentUniformsSDL *pFragment);
SDrawVertexSDL *DrawListAddVertices(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler,
    uint32 lUniforms, uint32 lFixAlpha, uint32 lNrVertices);
SDrawVertexSDL *DrawListAddIndexed(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler,
    uint32 lUniforms, uint32 lFixAlpha, uint32 lNrVertices, uint32 lNrIndices, uint32 **ppIndices);
// Vertices in the frame's buffer with no call of their own, for a pass that
// draws them later with another program (the projected static shadows'
// normals, zoldviewbonessdl.cpp); *pFirst is the first one's index. 0 when the
// buffer is full.
SDrawVertexSDL *DrawListReserveVertices(SDrawListSDL *pList, uint32 lNrVertices, uint32 *pFirst);
// False when the frame's calls are full (no call was added).
bool DrawListAddMesh(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler, uint32 lUniforms,
    uint32 lFixAlpha, SDL_GPUBuffer *pVertexBuffer, SDL_GPUBuffer *pIndexBuffer, bool bIndex16,
    uint32 lFirstIndex, uint32 lNrIndices, uint32 lBaseVertex);
// Gives the call the last Add made further textures for sampler slots 1 and up
// (a texture of 0 binds the white texture).
void DrawListSetExtraTextures(SDrawListSDL *pList, uint32 lNrTextures, SDL_GPUTexture *const *ppTextures, const uint32 *pSamplers);
void DrawListAddPass(SDrawListSDL *pList, void (*pRun)(void *pData, SDL_GPUCommandBuffer *pCommands), void *pData,
    SDL_GPUTexture *pColorTarget, bool bClearColor);
// Draws the calls that follow into pColorTarget with pDepthTarget as their
// depth (each optionally cleared), until the next pass returns to the frame
// (DrawListAddPass with no target). The PC-data water reflection renders the
// mirrored view into a target of its own this way.
void DrawListAddTargetPass(SDrawListSDL *pList, SDL_GPUTexture *pColorTarget, bool bClearColor, SDL_GPUTexture *pDepthTarget, bool bClearDepth);
// The passes recorded with pData (an object going away mid-frame): their
// callbacks do not run, and the calls of a pass that drew into a target of
// its own are left out, as that target is released with its owner.
void DrawListCancelPasses(SDrawListSDL *pList, void *pData);
// Reorders the calls from lFirst: those before lSplit that write the frame's
// depth (up to the first pass among them, as what follows a pass may read
// what it made) come first, in their order, then the calls from lSplit to the
// end (a pass that reads that depth), then the rest before lSplit. Nothing
// changes when no call follows lSplit.
void DrawListHoistDepthWriters(SDrawListSDL *pList, uint32 lFirst, uint32 lSplit);
void DrawListSetColorMaskOverride(SDrawListSDL *pList, uint8 lColorMask);
void DrawListSetOverride(SDrawListSDL *pList, const SDrawOverrideSDL *pOverride);
void DrawListClearOverride(SDrawListSDL *pList);
void DrawListKeepColor(SDrawListSDL *pList);
// lAlpha is the vertex alpha in GS units (0x80 is 1.0): the refraction masks
// clear the copy's alpha with 0.
void DrawListFillRect(SDrawListSDL *pList, float fLeft, float fTop, float fRight, float fBottom, uint32 lColor, bool bColor, bool bDepth,
    uint8 lAlpha = 0x80);
void DrawListSubmit(SDrawListSDL *pList, SDL_GPUCommandBuffer *pCommands);
void DrawStateOpaque(SDrawStateSDL *pState);
// Whether the state's blend only darkens what is behind, adding no colour of
// its own: the fake shadow quads under props (the PC's SHADOW blend, Zero,
// InvSrcColor), multiplies and subtractive GS blends.
bool DrawStateOnlyDarkens(const SDrawStateSDL *pState);
void DrawVertexAttributes(SDL_GPUVertexAttribute *pAttributes);
uint32 DrawSampler(bool bLinear, bool bClampU, bool bClampV);
uint32 DrawSamplerMode(bool bLinear, uint32 lAddrU, uint32 lAddrV);
void DrawPixelToClip(float *pScreenToClip, float fWidth, float fHeight);
uint8 DrawSurfaceLightShader();
void DrawUniformsDefault(SDrawUniformsSDL *pUniforms);

#endif

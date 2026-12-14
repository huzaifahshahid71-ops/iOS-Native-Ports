// The launcher's character shadows: a soft dark disc on the ground under each
// character, the kind of shadow the PS2 version does not draw. The bone draws
// record where characters stand; the view draws the discs with its post filter,
// after the 3D scene, so the depth buffer keeps them under legs and walls.

#include "engine/drawing/old/_sdl/blobshadowsdl.h"
#include "engine/system/_sdl/settingssdl.h"

enum {
    BLOB_MAX = 256,
    BLOB_SEGMENTS = 16,
    BLOB_VERTICES = BLOB_SEGMENTS * 3,
    // Vertex alpha in GS units (0x80 is 1).
    BLOB_CENTER_ALPHA = 0x48
};

// Camera units: Hitman is about 190 tall.
static const float BLOB_RADIUS = 38.0f;
// Raised off the ground so the disc wins the depth test against it.
static const float BLOB_LIFT = 1.0f;
static const float BLOB_TWO_PI = 6.2831853f;

struct SBlobSDL {
    const void *pCamera;
    float vPosition[3];
};

static SBlobSDL s_aBlobs[BLOB_MAX];
static uint32 s_lNrBlobs;
static uint32 s_lBlobFrame;
static const float *s_pIgnoredBones;

void BlobShadowSetIgnoredBones(const float *pBones)
{
    s_pIgnoredBones = pBones;
}

bool BlobShadowIsIgnoredBones(const float *pBones)
{
    return s_pIgnoredBones != 0 && pBones == s_pIgnoredBones;
}

static void BeginFrame(uint32 lFrame)
{
    if (lFrame != s_lBlobFrame) {
        s_lBlobFrame = lFrame;
        s_lNrBlobs = 0;
    }
}

void BlobShadowRecord(uint32 lFrame, const void *pCamera, const float *pRootPosition)
{
    if (!Settings().bCharacterShadows)
        return;
    BeginFrame(lFrame);
    for (uint32 i = 0; i != s_lNrBlobs; i++) {
        const float *p = s_aBlobs[i].vPosition;
        if (s_aBlobs[i].pCamera == pCamera && p[0] == pRootPosition[0] && p[1] == pRootPosition[1] && p[2] == pRootPosition[2])
            return;
    }
    if (s_lNrBlobs == BLOB_MAX)
        return;
    SBlobSDL *pBlob = &s_aBlobs[s_lNrBlobs++];
    pBlob->pCamera = pCamera;
    SDL_memcpy(pBlob->vPosition, pRootPosition, sizeof(pBlob->vPosition));
}

static void SetVertex(SDrawVertexSDL *pVertex, float fX, float fY, float fZ, uint8 lAlpha)
{
    pVertex->Position[0] = fX;
    pVertex->Position[1] = fY;
    pVertex->Position[2] = fZ;
    pVertex->Position[3] = 1.0f;
    pVertex->UV[0] = 0.0f;
    pVertex->UV[1] = 0.0f;
    pVertex->Color[0] = 0;
    pVertex->Color[1] = 0;
    pVertex->Color[2] = 0;
    pVertex->Color[3] = lAlpha;
}

void BlobShadowDraw(SDrawListSDL *pList, uint32 lFrame, const void *pCamera, const float *pRootToClip, float fFogScale, float fFogAdd)
{
    if (!Settings().bCharacterShadows)
        return;
    BeginFrame(lFrame);
    uint32 lCount = 0;
    for (uint32 i = 0; i != s_lNrBlobs; i++) {
        if (s_aBlobs[i].pCamera == pCamera)
            lCount++;
    }
    if (!lCount)
        return;
    SDrawStateSDL State;
    DrawStateOpaque(&State);
    // Blend towards black by the vertex alpha; the depth test keeps the disc
    // on the visible ground, and it writes no depth.
    State.bBlend = 1;
    State.bDepthWrite = 0;
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    SDL_memcpy(Vertex.ObjectToClip, pRootToClip, sizeof(Vertex.ObjectToClip));
    Vertex.FogDepth[0] = fFogScale;
    Vertex.FogDepth[1] = fFogAdd;
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    const uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawVertexSDL *pVertices = DrawListAddVertices(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, lCount * BLOB_VERTICES);
    if (!pVertices)
        return;
    for (uint32 i = 0; i != s_lNrBlobs; i++) {
        if (s_aBlobs[i].pCamera != pCamera)
            continue;
        const float *p = s_aBlobs[i].vPosition;
        const float fY = p[1] + BLOB_LIFT;
        for (uint32 k = 0; k != BLOB_SEGMENTS; k++) {
            float fA0 = BLOB_TWO_PI * static_cast<float>(k) / BLOB_SEGMENTS;
            float fA1 = BLOB_TWO_PI * static_cast<float>(k + 1) / BLOB_SEGMENTS;
            SetVertex(pVertices++, p[0], fY, p[2], BLOB_CENTER_ALPHA);
            SetVertex(pVertices++, p[0] + SDL_cosf(fA0) * BLOB_RADIUS, fY, p[2] + SDL_sinf(fA0) * BLOB_RADIUS, 0);
            SetVertex(pVertices++, p[0] + SDL_cosf(fA1) * BLOB_RADIUS, fY, p[2] + SDL_sinf(fA1) * BLOB_RADIUS, 0);
        }
    }
}

#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODGLB_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODGLB_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include <SDL3/SDL.h>

struct SPrims;
struct SPrimStripsPS2;
struct SDrawListSDL;

// Binary glTF 2.0 (.glb) model override registry (rigid + skinned + embedded PNG textures)
// and standalone 3D world prop spawner (#1, #9).
void ModModelsClear();
void ModModelsShutdownGpu();
// Releases the prop buffers dropped during the last frame (modglb.cpp); called
// at the start of a frame, once the last one has been submitted.
void ModGlbReleaseDeferred();
// A PNG as a sampled RGBA texture, refused (0) when it is not a PNG of at most
// MOD_GLB_MAX_TEXTURE_SIZE on a side, or the upload fails; the .glb textures
// and the HUD images (obm.hud.load_image) both come through here.
SDL_GPUTexture *ModUploadPngTexture(SDL_GPUDevice *pDevice, const void *pBytes, size_t lSize, int32 *plWidth, int32 *plHeight);
// Straight RGBA pixels (lPitch bytes a row) as a sampled texture, 0 when the
// size is out of range or the upload fails.
SDL_GPUTexture *ModUploadRgbaTexture(SDL_GPUDevice *pDevice, const void *pPixels, int32 lPitch, int32 lWidth, int32 lHeight);
bool ModModelsRegisterPrim(const SPrims *pPrim, const char *pszGlbPath);
bool ModModelsHasOverride(const SPrims *pPrim);
SDL_GPUTexture *ModModelsTextureForPrim(SDL_GPUDevice *pDevice, const SPrims *pPrim);
bool ModModelsTryOverride(SDL_GPUDevice *pDevice, const SPrims *pPrim, const SPrimDecodeSubMesh *pFallbackSub, SPrimDecodeMesh *pOut);
bool ModModelsTryOverrideSkin(SDL_GPUDevice *pDevice, const SPrimStripsPS2 *pPrim, const SPrimDecodeSubMesh *pFallbackSub, SPrimDecodeMesh *pOut);
int32 ModModelsRegisteredCount();
int32 ModModelsOverriddenCount();

// Standalone 3D world prop spawner (renders directly in ZOldViewSDL with depth test + optional AABB collision).
struct SModPropInfo {
    char szId[64];
    char szGlbPath[192];
    float vPos[3];
    float vRotDeg[3];
    float fScale;
    bool bSolid;
    float vBoundsMin[3];
    float vBoundsMax[3];
};

bool ModPropsSpawn(const char *pszId, const char *pszGlbPath, float x, float y, float z,
    float rx, float ry, float rz, float fScale, bool bSolid);
bool ModPropsSetTransform(const char *pszId, float x, float y, float z,
    float rx, float ry, float rz, float fScale, bool bSolid);
bool ModPropsRemove(const char *pszId);
void ModPropsClear();
int32 ModPropsCount();
const SModPropInfo *ModPropsGet(int32 lIndex);
void ModPropsDraw3D(SDrawListSDL *pList, const float *pRootToClip, float fFogScale, float fFogAdd);
bool ModPropsResolveCollision(float *pPos, float fRadius);
bool ModPropsRaycast(const float *pOrigin, const float *pDir, float fMaxDist,
    float *pfOutDist, float *pOutNorm, char *pszOutId, size_t lIdSize);

// Depth-tested (or X-ray) 3D debug/FX geometry & articulated 3D Agent 47/17 avatars (#1, #6, #9).
void ModDraw3DClear();
void ModDraw3DLine(float x1, float y1, float z1, float x2, float y2, float z2, uint32 lRgb, float fAlpha, bool bXray);
void ModDraw3DBox(float cx, float cy, float cz, float hx, float hy, float hz, uint32 lRgb, float fAlpha, bool bXray);
void ModDraw3DSphere(float cx, float cy, float cz, float fRadius, uint32 lRgb, float fAlpha, bool bXray);
void ModDraw3DCone(float ox, float oy, float oz, float dx, float dy, float dz, float fLength, float fHalfAngleDeg, uint32 lRgb, float fAlpha, bool bXray);
void ModDraw3DCircle(float cx, float cy, float cz, float fRadius, uint32 lRgb, float fAlpha, bool bXray);
void ModDraw3DAvatar(float x, float y, float z, float fYawRad, float fStridePhase, uint32 lSuitRgb, uint32 lTieRgb, bool bHoldingGun);

#endif

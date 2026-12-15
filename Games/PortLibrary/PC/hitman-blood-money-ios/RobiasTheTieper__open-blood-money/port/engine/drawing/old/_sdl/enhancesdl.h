#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ENHANCESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ENHANCESDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

// Matches cbuffer EnhanceUniforms in enhance.hlsl; the launcher's
// depth-of-field passes use it too (Target: width, height, 1/width,
// 1/height; Occlusion: near, far, focus distance, focus half range; Blur:
// largest radius in pixels, far span, near span, near scale).
struct SEnhanceUniformsSDL {
    float ClipToCamera[16];
    float CameraToClip[16];
    float Target[4];
    float Occlusion[4];
    float Fog[4];
    float Blur[4];
    float Grade[4];
};

// Optional picture enhancements the launcher turns on (docs/guide/
// enhancements.md). They run where the post filter does, after a view's 3D
// scene and before the 2D drawn over it, each as draw-list passes.

// Screen-space ambient occlusion over the view's area (logical left, top,
// right, bottom), before the post filter. pCameraToClip is the camera's
// transform into the target's clip space (row vectors), fFogScale and
// fFogAdd its fog as the scene shaders apply it.
void EnhanceBeforePostFilter(SDrawListSDL *pList, const float *pCameraToClip, float fFogScale, float fFogAdd, const uint32 *pViewport);

// Anti-aliasing over the view's area, after the post filter.
void EnhanceAfterPostFilter(SDrawListSDL *pList, const uint32 *pViewport);

// The brightness setting over the whole finished picture, HUD included, on
// the frame's command buffer before it is presented.
void EnhanceFinishFrame(SGpuSDL *pGpu);

void EnhanceClose(SDL_GPUDevice *pDevice);

#endif

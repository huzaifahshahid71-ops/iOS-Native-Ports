#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_HIGHLIGHTSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_HIGHLIGHTSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

class ZBaseGeom;

// Instinct mode's and the interaction hints' highlights of characters and
// objects (the mods choose them through obm.fx; shaders/highlight.hlsl draws
// them).

enum {
    HIGHLIGHT_MAX = 128,
    // Distinct fill and outline pairs of HighlightAddOverlay in one frame.
    HIGHLIGHT_PALETTE_MAX = 8
};

// The characters to highlight this frame: cleared by HighlightClear, set
// before the scene is drawn. lColor is 0xRRGGBB; bThroughWalls shows the
// parts a wall hides as a silhouette; bOutlineOnly draws only a thin, faint
// outline with no glow (bystanders); bFill tints the visible parts with the
// colour over their own shading, inside a solid outline (Reprisal's Instinct
// target).
void HighlightClear();
void HighlightAdd(const ZBaseGeom *pGeom, uint32 lColor, bool bThroughWalls, bool bOutlineOnly, bool bFill = false);
// Reprisal's highlight: the visible parts covered by pFill (RGBA, 0 to 1,
// blended over the picture) inside an outline in pOutline, two pixels wide
// at 1080p. Nothing shows through walls. lSubobjects, when not 0, keeps only
// those mesh sub-objects of the geom's own prim (bit n for sub-object n, the
// n-th prim of its chain) and none of its children's, as Reprisal's overrides
// file lists them. False when the frame already holds HIGHLIGHT_PALETTE_MAX
// other colour pairs or HIGHLIGHT_MAX highlights.
bool HighlightAddOverlay(const ZBaseGeom *pGeom, const float *pFill, const float *pOutline, uint32 lSubobjects = 0);
// 0 to 1, a slow pulse of the outline.
void HighlightSetPulse(float fPulse);
// The character whose nearest surfaces hide the highlights behind him (47).
void HighlightSetOccluder(const ZBaseGeom *pGeom);
// Instinct's darkening of the rest of the main view (0 to 1), and how much
// more the corners darken.
void HighlightSetDim(float fDim, float fVignette);
// Instinct's colour saturation of the scene (1 untouched, 0 grey). The post
// filter applies it; the highlights, drawn after it, keep their colours.
void HighlightSetSaturation(float fSaturation);
float HighlightSaturation();
// How strongly filled highlights show, tint and outline (0 to 1).
void HighlightSetFill(float fFill);

// From the bone drawing: one character mesh just drawn, as for the shadows
// (ShadowMapRecordMesh). pOwner is the character's base geom (the owner's,
// for attached geoms); only highlighted characters are kept. pObjectToClip is
// the transform the mesh was drawn with (its depth bias included), so the
// highlight's depth matches the scene's; pRootToClip names the camera.
// pPrim is the prim drawn, for highlights of some sub-objects only.
void HighlightRecordMesh(SDrawListSDL *pList, const ZBaseGeom *pOwner, const float *pObjectToClip, uint32 lFirstIndex, uint32 lCount,
    uint32 lFirstVertex, const float *pRootToClip, SDL_GPUBuffer *pVertexBuffer = 0, SDL_GPUBuffer *pIndexBuffer = 0, bool bPcMaterial = false,
    const void *pPrim = 0);
void HighlightSuspendRecording(bool bSuspend);

// From the view's post-filter point: draws the highlights for the camera the
// meshes were recorded with, and remembers the frame's first camera for
// HighlightProject.
void HighlightFlush(SDrawListSDL *pList, const float *pRootToClip, const uint32 *pViewport);

// The last frame's main camera: a root position to the colour target's
// normalised coordinates (0 to 1, y down) and its depth. False behind the
// camera or before the first frame.
bool HighlightProject(const float *pRootPosition, float *pfU, float *pfV, float *pfDistance);
// The same camera's viewing direction and screen-right direction in root
// space (not normalised).
bool HighlightCameraAxes(float *pForward, float *pRight);

void HighlightClose(SDL_GPUDevice *pDevice);

#endif

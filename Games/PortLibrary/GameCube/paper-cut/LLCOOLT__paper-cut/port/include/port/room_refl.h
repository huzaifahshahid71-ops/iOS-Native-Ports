/* The remake rooms' reflection stage (port/settings/features/room_refl.cpp): the specular image-based light and the
 * screen-space reflection's resolve, per pixel, from a reflectance target the room's surfaces are drawn into
 * (remake_3d_refl.inc). Written from general, public methods only:
 *  - the split-sum approximation of a GGX specular lobe under an environment cube (Karis, "Real Shading in Unreal
 *    Engine 4", 2013): the cube prefiltered by roughness in its mips, read along the lobe's dominant direction
 *    (Lagarde and de Rousiers, "Moving Frostbite to PBR", 2014), times the lobe's directional albedo (Karis's
 *    analytic fit, "Physically Based Shading on Mobile", 2014) and a multiple-scattering factor (Fdez-Aguera, "A
 *    Multiple-Scattering Microfacet Model for Real-Time Image-based Lighting", 2019);
 *  - a screen-space reflection (a linear march through the scene's depth, a short bisection on the hit; McGuire and
 *    Mara, "Efficient GPU Screen-Space Ray Tracing", 2014) blended over the cube's by its weight.
 * The pass writes the reflection's light (linear, exposed, as the HDR frame holds it) into a float target the room
 * light (port/include/port/room_light.h) adds to its HDR frame before the fog. Aurora only. */
#ifndef PORT_ROOM_REFL_H
#define PORT_ROOM_REFL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortRoomRefl {
    int on;                /* 1: drawn this frame */
    /* view space (the camera's) to the cube's axes (the remake room's): rows of a 3x3, unit */
    float viewToRoom[9];
    /* the cubes' light: the specular (dielectric) and metal multipliers (colour x exposure), and the cubes' turns
     * (degrees: about X by -V, then about Y by H, z flipped), the dielectric's and the metal's */
    float specMul[3], metalMul[3];
    float rotH, rotV, rotHMetal, rotVMetal;
    float exposure;        /* the HDR frame's exposure: the cubes' scene light to the frame's */
    float gain;            /* the draws' headroom: their drawn colour's light back to the frame's */
    float albedo[3];       /* the drawn colour (display) to the albedo, a channel (as the lamps') */
    /* the screen-space reflection (as PortRoomLight's ssr* fields); 0: the cube's reflection alone */
    int ssr;
    float ssrNormalY, ssrNormalYAbs, ssrRayZ;
    float ssrLength, ssrThick, ssrFade; /* view units; the fade a share of the length */
    float ssrDirect;                    /* the direct mirror gain (<= 0: none) */
    float ssrRange;
    float ssrStrength[3];               /* begin, end, distance (view units) */
    int ssrModel;
    float ssrModelStrength[3];
    float ssrModelAlpha;
    int ssrEdgeFill;                    /* a miss: 1 the cube's reflection (weight 0), 0 black (weight 1, colour 0) */
    float upView[3];                    /* the world's up in view space (unit): the trace's surface test */
    /* the trace's blur: its radius's base min and max (by roughness), its growth per remake unit of hit distance,
     * the kernel's size max (a percent of the trace target's width), the sample count (the tap step) */
    float blur[5];
    float roomScale;                    /* remake units to view units */
    /* the rays (remake units): the short and long lengths (floors), the side length (walls), the short and long
     * thicknesses; per pixel the length goes from the side's to the floor's with the normal's up component, over
     * N.V (at least 0.05) */
    float ray[5];
    /* the specular rows (Q16): the tint by type (specularGroupIntensity0..3) and the grey share of types 0 and 1
     * (specularGroupToGray0, 1) */
    float specGroup[4], specGray[2];
    /* the deferred path's trace (the remake's /ssr/new keys, as the set gives them; lengths in remake units) */
    float ssrBufDiv, ssrBufDivY;          /* the traced size's divisors (Y 0: the first) */
    float ssrLengthFade[2];               /* lengthFade_short, _long */
    float ssrLinearRatio;                 /* colorIntensity_linearRatio */
    float ssrSideFace;                    /* sideFaceBrightness */
    float ssrStrideNear, ssrStride[2];    /* strideNearLength; strideShort, strideLong (traced px) */
    float ssrStartStep, ssrStepLimit;     /* startStep, stepLoopLimit */
    float ssrHideShortStep;               /* traced px; 0: 100 */
    float ssrScreenFade;                  /* screenFadeRange (uv height) */
    int ssrScreenEndCorrect;              /* rays leaving the screen shortened to its border */
    float ssrClearAlpha;                  /* clearColorAlpha (the edge fill off) */
    int ssrBlurEx;                        /* the vertical blur one-sided */
} PortRoomRefl;

/* the reflectance target: drawn after this (GX, the 3D camera's projection; an offscreen target of the scene's
 * size), each surface its F0 (red), roughness (green) and metal flag (blue), alpha 1, depth tested among
 * themselves; 0 when it can't. Between portRoomLightSceneBegin and portRoomLightCompose, outside the other targets */
int portRoomReflBegin(void);
/* closes it, keeping its colour and depth for this frame's pass; 1 when kept */
int portRoomReflEnd(void);
/* the cube `which` (0 the specular, 1 the metal) as `name`: `size` x `size` faces (+X -X +Y -Y +Z -Z), `mips`
 * levels, texels packed R11G11B10 (the float format's own bits: red low), face by face, each face's levels from the
 * largest. NULL texels: the cube dropped. Kept until another name is given */
void portRoomReflCube(int which, const char* name, int size, int mips, const uint32_t* texels);
/* the cube `which` held now ("" none) */
const char* portRoomReflCubeName(int which);
/* this frame's values (on 0: nothing drawn); called before portRoomLightCompose */
void portRoomReflSet(const PortRoomRefl* r);

#ifdef __cplusplus
}
#endif

#endif

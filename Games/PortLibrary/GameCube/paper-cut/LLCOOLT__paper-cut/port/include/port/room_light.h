/* Room lighting pass (port/settings/features/room_light.cpp): our own screen-space light over a 3D room, used by the
 * remake rooms (remake_3d_api/room_light.inc feeds it the room's sun, colours and shadow casters). Written from
 * general, public methods only:
 *  - a sun shadow map (one orthographic depth map from the light, Williams 1978), compared with percentage-closer
 *    filtering over a rotated Poisson disc (Reeves et al. 1987; "Real-Time Rendering", 4th ed., ch. 7), with a
 *    normal-offset and a constant bias against acne;
 *  - the light given back over the drawn colour, Lambert's: colour x (A + S N.L v) per channel, A and S chosen so a
 *    surface's average stays as drawn, v the sun's visibility (1 - darkness x the share the map blocks);
 *  - a sun highlight (Blinn-Phong, normalised: (n + 8) / (8 pi) (N.H)^n, "Real-Time Rendering" ch. 9) on surfaces
 *    whose draws mark a gloss level, with Schlick's Fresnel;
 *  - a thin pale edge around paper cut-outs, found as the border of the pixels their draws marked (an edge-detect
 *    over a mask, as any outline post effect: "Real-Time Rendering" ch. 15);
 *  - a glow around emissive surfaces: a Gaussian-weighted gather of the marked pixels' colour around each pixel (a
 *    one-pass bloom over an emissive mask; "Real-Time Rendering" ch. 12, LearnOpenGL "Bloom").
 * Aurora only: the pass is a custom draw (aurora/gfx.hpp) over snapshots of the scene's colour, depth and normals.
 * Every constant here is ours, tuned by eye. */
#ifndef PORT_ROOM_LIGHT_H
#define PORT_ROOM_LIGHT_H

#ifdef __cplusplus
extern "C" {
#endif

/* the contact shadows (ovals under the paper characters' feet) one frame can hold */
#define PORT_ROOM_BLOBS 16
#define PORT_ROOM_PERA 8 /* the paper characters' own shadow maps a frame */
#define PORT_ROOM_FOG_GROUPS 4 /* the mesh fog's card targets a frame */
#define PORT_ROOM_LAMPS 32     /* the lamps one frame's pass lights per pixel */

typedef struct PortRoomLight {
    /* view space (the camera's, as the draws use it) to the shadow map: rows of a row-major 4x4 giving x, y in
     * -1..1 (y up) and the depth the map's draws wrote (z, already in the depth buffer's own convention) */
    float toShadow[16];
    int shadow;        /* a shadow map was drawn this frame (portRoomLightShadowEnd returned 1) */
    int taps;          /* the filter's taps a pixel (4, 8, 12 or 16) */
    float texel;       /* one shadow texel in view-space units (the normal offset's step) */
    float depthBias;   /* in the map's depth units */
    /* the shadow's fade with the distance to its occluder along the light (the set's depthDiffDarkness): a blocked
     * tap lit by sat((dist - start) / (end - start)); x: start, y: end (view units), z: the map's depth range (view
     * units), w: 1 on */
    float shadowFade[4];
    float softness;    /* the filter's radius in texels */
    float darkness;    /* 0..1: how much of the sun a shadow takes */
    float sunView[3];  /* toward the sun, in view space (unit) */
    float amb[3];      /* A: the light kept whatever the sun (a channel) */
    float sun[3];      /* S: the sun's part, times N.L and its visibility (a channel) */
    float spec;        /* the highlight's strength (0: none) */
    float specColour[3];
    float rim;         /* the paper edge's strength (0: none) */
    float rimWidth;    /* its width in target pixels */
    float rimColour[3];
    float mapScale;    /* the map's share of the 3D view's rectangle, from its top-left (1 all of it) */
    float glow;        /* the glow around emissive parts' strength (0: none) */
    float glowRadius;  /* its reach in target pixels */
    float upView[3];    /* the world's up in view space (unit) */
    float hemi;         /* the hemisphere ambient's strength (0: flat ambient) */
    int blobs;          /* contact shadows this frame (0..PORT_ROOM_BLOBS) */
    float blob[PORT_ROOM_BLOBS][4]; /* each: the feet in view space, the oval's radius */
    float blobDark;     /* how much of the light one takes at its middle (ambient and sun alike) */
    float gain;         /* the light's headroom given back to the lit (not paper) pixels: x this (<= 1: none) */
    /* the room's screen fog, over every pixel with depth (the sky has none), after the light: an amount from the
     * distance to the fog's eye, s = clamp((d - start) / (end - start)), s^e (e < 0: 1 - (1 - s)^-e), and one from
     * the height along the fog's axis, t^e; the larger of the two; then the fog's colour added x the amount, or laid
     * over by it (fogAdd 0) */
    int fog;            /* 1: drawn */
    int fogAdd;         /* 1: added (the scene + colour x amount), 0: laid over (a blend toward the colour) */
    float fogRgb[3];    /* the colour as the frame shows it */
    float fogDist[4];   /* start, end, exponent (view units), on (1/0) */
    float fogHeight[4]; /* start, end, exponent (view units), on (1/0) */
    float fogUp[4];     /* the fog axis's up in view space; w: added to the height (the eye's own, for world heights) */
    float fogEye[3];    /* the fog's eye in view space (the view's own: 0) */
    float fogClip;      /* the height part only where the point's place along the fog axis, from the eye's, is at
                         * least this (view units; the room's far clip less the eye's own place on the axis) */
    /* the room's depth of field (distances from the eye, view units): the blur's share 1 nearer than nearStart, 0
     * from nearEnd to farStart, 1 again at farEnd; taps a blurSize x a quarter pixel apart (a half texel of the
     * target), a tap nearer than the middle weighed by its own share. On the HDR frame two 4-tap gather passes over
     * the light, before the bloom and the tone curve; on the 8-bit frame the two sets in one pass over the drawn
     * colour. onlyFar: no near blur, only past a box of half-size farStart x 1.4142 about the eye */
    int dof;            /* 1: drawn */
    float dofNear[2];   /* nearStart, nearEnd */
    float dofFar[2];    /* farStart, farEnd */
    float dofBlur;      /* blurSize */
    int dofOnlyFar;
    int dofEye;         /* 1: its distances (and the far-only box) from fogEye, the fog's eye; 0: from the view's */
    /* the sharpen before the HUD: 3 x the middle - 0.5 x each of its four neighbours; with limit < 1 each neighbour
     * first kept within the middle +- limit. On the HDR frame after the tone curve (on its 0..1 light), before the
     * display encode; on the 8-bit frame over the drawn colour */
    int sharpen;        /* 1: drawn */
    float sharpenLimit; /* the round colour limit (>= 1: no clamp) */
    /* the HDR frame: the light written to a float16 target as linear, exposed light (the draws' colour taken back
     * from the display encode, the headroom's gain on it), the room's bloom on it, then the GT tone curve and the
     * display encode into the frame. Only with the headroom (gain > 1) and where the device builds float targets;
     * else (or hdr 0) the 8-bit frame as before */
    int hdr;             /* 1: wanted */
    float tone[7];       /* the GT curve: max brightness P, contrast a, linear start m, linear length l, toe
                          * c, pedestal b, the exponent on its input */
    int bloom;           /* 1: the room's bloom on the HDR frame (a hard luminance cut, four sizes blurred, MAX up) */
    float bloomCut;      /* its threshold on the exposed light's luminance */
    float bloomPower;    /* the bright part's and each size's combine factor */
    float bloomBlend;    /* the blend factor it is added at */
    /* the per-mesh bloom mask: where a custom-bloom shape drew (portRoomLightCustomBloomAlpha) the bright pass takes
     * the custom threshold and the power x the custom power instead (a select, not a blend) */
    int bloomMask;          /* 1: on */
    float bloomCustomCut;   /* the custom threshold */
    float bloomCustomPower; /* the custom power (x bloomPower) */
    /* the bloom chain's sizes: the first one blurred (0: 1/2 with the set's highQualityOpt, else 1: 1/4); each size
     * down a 3x3 box of bilinear fetches a source pixel apart (smoothFilterOn) instead of one; the bright pass
     * drawn straight into the first size, cut on the bilinear mean under it (enableFastMode) */
    int bloomFirst;
    int bloomSoft;
    int bloomFast;
    /* the vignette, on the tone curve's 0..1 light (after the curve, before the sharpen and the display encode):
     * radius, softness, the height's scale (1 with ellipse on, else 9/16), the type (0 smoothstep, else the natural
     * falloff); falloff; vignette 0: none */
    int vignette;
    float vignetteP[5];
    float vignetteDither;   /* the type-0 vignette's dither: (h - 0.5) x this on its distance (Q24) */
    float fogLinear[3];     /* the screen fog's colour as linear, exposed light (the HDR frame lays the fog there) */
    /* the sun's realtime shadow on the diffuse IBL: the share of the ambient light that is the diffuse IBL, darkened
     * where the sun is blocked by q = max(0, (k - 1) + (2 - k)(0.5 n.l + 0.5))^exponent (n.l unclamped; k 0: by
     * max(0, n.l), 1: by the half-Lambert wrap, 2: everywhere) */
    float iblShare;
    float iblShadowK;
    float iblShadowPow;
    float toOcclusion;  /* the shadows' share into the occlusion (recvShadow/sunToOcc / 100): the sun's
                           and the paper characters' w, 1 - N.L x (1 - p) x this, the darker over all the light */
    /* the screen-space occlusion (the set's /ssao/): radius, the cosine threshold, power; on the paper characters
     * only (ssaoMode 1, every room but one), everywhere (2) or none (0); ssaoUnits the view units a remake unit is */
    float ssao[3];
    int ssaoMode;
    float ssaoUnits;
    float aoAlbedoMix;  /* that occlusion as aoT = mix(w, 1, albedo x this) per channel (the set's aoAlbedoMix: a bright
                           albedo resists it; 0 none) */
    float peraLight[3]; /* the paper characters' light (toward it), view space */
    float exposure;      /* the frame's exposure (the bloom is exposed again by the tone curve's step, as the game) */
    /* the mesh fog: the room's fog cards, one target for each pair of card values (portRoomLightFogBegin), each
     * laid over the lit frame on its own after the screen fog (in linear light on the HDR frame), each pixel's alpha
     * clamp((the scene's view depth - the card's) x the card's alpha / meshFog[g][0])^meshFog[g][1], its colour the
     * card's x its alpha */
    int meshFogOn;          /* the card targets drawn this frame (0..PORT_ROOM_FOG_GROUPS) */
    float meshFog[PORT_ROOM_FOG_GROUPS][2]; /* each target's soft contact distance (view units) and exponent */
    /* caustics (a sea room's): the sun's colour in the direct sun term replaced, below the sea, by a moving pattern
     * from the point's room position (rotated so the caustics' light runs straight down), x the sun's colour x the
     * intensity x 0.5 x sat(10^(-depth / tenthDist)), depth = dot(the light's way, P) + lightDist; above the sea no
     * direct sun; nearer the eye than 10 room units the plain sun */
    int caustics;            /* 1: drawn */
    float causticsRoom[12];  /* rows: the room position (remake room units) = this x the view position */
    float causticsQ[12];     /* rows: the rotated position q = this x the view position */
    float causticsDir[3];    /* the caustics' light's way (unit, room axes) */
    float causticsSeaY, causticsIntensity, causticsTime; /* time: the clock (seconds) x the time scale */
    float causticsLightDist, causticsTenthDist, causticsLodMaxDist;
    /* lamps: the room's lamps per pixel, over the lit (not paper) pixels. Each: its fall-off a windowed inverse square,
     * att = max(0, 1 / (1 + (d / inner)^2) - S) / (1 - S), S = 1 / (1 + (outer / inner)^2) (1 at the lamp, 0 at the
     * outer radius); a spot's cone ((c - cos outer half) / (cos inner half - cos outer half))^2, c = the cone axis . L;
     * the diffuse a wrap of N.L, max(0, mix(N.L, nlc + (1 - nlc) / (1 + d / inner)^2, wrap)); a highlight on glossy
     * pixels (a GGX-style lobe with a constant F0). The diffuse x the albedo, taken as the drawn colour x lampAlbedo
     * (the drawn colour over the light the draws took) */
    int lamps;          /* this frame (0..PORT_ROOM_LAMPS) */
    float lamp[PORT_ROOM_LAMPS][16]; /* each: view-space place, 1 / inner radius; colour x brightness, the near cut
                                      * (0 none); the cone's axis toward the lamp (view space), cos of the outer half
                                      * angle (-2 a point); cos of the inner half angle, outer radius, wrap weight,
                                      * specular scale */
    float lampAlbedo[3]; /* the drawn colour to the albedo, a channel */
    float lampShine;      /* the highlights' strength (0 none) */
    /* the sun shadow's normal offset: the point looked up in the map moved out along its normal by
     * shadowNormalDist x clamp(1 - N.L) (none on faces turned to the sun, all of it edge-on and away), x
     * shadowPaperScale on the paper characters; shadowNormal 0: the older offset (a texel, more where the light
     * grazes) */
    int shadowNormal;
    float shadowNormalDist;  /* view units */
    float shadowPaperScale;
    /* the paper characters' pixels: their sun shadow's normal offset x this (0: as every pixel's; the reversed
     * offset's -0.5 goes half as far, into the surface) */
    float paperOffset;
    /* the contact shadows' fades with the distance from the feet (view units): the darkness from blobFade[0] (all)
     * to blobFade[1] (none), the edge from hard at blobFade[2] to soft at blobFade[3]; all 0: the old soft oval */
    float blobFade[4];
    /* the screen-space reflection, over the lit (not paper) pixels: on surfaces whose up component (toward its
     * absolute value by ssrNormalYAbs) is at least ssrNormalY, the reflected ray of the eye's way, if its depth way
     * (away from the eye) is at least ssrRayZ, marched through the scene's depth up to ssrLength (a linear march, a
     * jittered start, a short bisection on the hit; a hit within ssrThick behind the surface). The traced colour S x
     * ssrRange x its strength along the ray (begin to end over the distance: a hit on a paper character takes the
     * model reflection's when ssrModel, x its base alpha), weighed by w = the hit x a fade over the ray's last
     * ssrFade x one toward the screen's edge (its outer tenth) x one on the depth way. The split-sum reflectance E,
     * M of a dielectric (F0 0.04; Karis's analytic fit of its lookup) at the gloss level's roughness: added
     * E M w S, or with a direct mirror gain d > 0, w ((1 - d) E M S + d S). A miss adds nothing (the surface keeps
     * its own light: the image-based reflection is not drawn here) */
    int ssr;
    float ssrNormalY, ssrNormalYAbs, ssrRayZ;
    float ssrLength, ssrThick, ssrFade; /* view units; the fade a share of the length */
    float ssrDirect;                    /* <= 0: none */
    float ssrRange;
    float ssrStrength[3];               /* begin, end, distance (view units) */
    int ssrModel;
    float ssrModelStrength[3];          /* begin, end, distance (view units) */
    float ssrModelAlpha;
    /* the baked light boost, over the lit (not paper) pixels where this frame's boost target
     * (portRoomLightBakeBegin) holds the surface the scene shows: its red b = max(0, G + B - 1) of the baked map,
     * B = 1 + b min(I, 1) + max(0, I - 1) (b min(I, 1))^2 multiplying the sun's part and the diffuse IBL's part of
     * the light (hlIblShare of the ambient), in linear light before the bloom, the exposure and the tone curve (the
     * 8-bit frame: the light lifted by the display step of the same gain) */
    int hlBoost;        /* 1: wanted (the target is taken only when drawn this frame) */
    float hlLift;       /* I (0: none) */
    float hlIblShare;   /* the diffuse IBL's share of the ambient */
    /* a remake room's chain (chain): the boost target's green holds each baked-shadow surface's Vb = min(G + B, 1),
     * which the draws already put on the sun and the diffuse IBL; the realtime shadow then takes
     * mix(min(Vb, Vrt), Vb x Vrt, bakeMulRatio) of them, the remake's, not Vb x Vrt */
    int bakeVis;        /* 1: drawn this frame */
    float bakeMulRatio; /* the set's dynMulBakeRatio (0..1) */
    /* the sun shadow's own share: each shadowed part of the pass's light (the sun x N.L, the diffuse IBL's part of
     * the ambient) is darkened at most by the share of the pixel's light it really is, sunLight x N.L (or ambLight)
     * over sunLight x N.L + ambLight + the lamps' diffuse there, against the share the pass's own split gives it;
     * a glowing pixel's light (its emission) takes no sun shadow. 0: the shadow takes the pass's whole sun term */
    int sunShare;       /* 1: on */
    float sunLight[3];  /* the set's sun, HDR (the lamps' units) */
    /* a remake room: the pass relights nothing (the draws hold each term once) and only takes the realtime shadow's
     * share of the pixel's light away, the sun's (x Vrt) and the diffuse IBL's (x 1 + q (Vrt - 1)), never the probes' */
    int chain;
    float ambLight[3];  /* the room's mean ambient light, HDR */
    /* the paper characters' own shadows (a remake room: each caster's map along the paper light, its own tile of the
     * map snapshot portRoomLightPeraBegin/End drew): lit = lerp(1 - darkness, 1, the map's test), lightened with the
     * distance behind the caster from peraP[2] (all) to peraP[3] (none), view units */
    int pera;                          /* the maps this frame (0..PORT_ROOM_PERA) */
    float peraTo[PORT_ROOM_PERA][16];  /* rows: each map's (x, y, depth, 1) = this x view (x, y -1..1, depth 0..1) */
    float peraTile[PORT_ROOM_PERA][4]; /* each map's place in the view's rectangle: left, top, width, height (0..1) */
    float peraDepth[PORT_ROOM_PERA];   /* each map's depth range (view units) */
    float peraP[4];                    /* x: darkness (0..1); y: depth bias; z, w: the darkness fade's start, end */
    float peraB[4];                    /* x: the blur's radius (texels); y, z: the blur fade's start, end */
    /* --- the remake look's post chain (room_post.cpp), in the remake room's own units --- */
    int postOk;            /* 1: postToRoom and postEye hold this frame */
    float postToRoom[12];  /* rows: the remake room's point (remake units) = this x (the view point, 1) */
    float postEye[3];      /* the remake camera's eye in the room */
    float postScale;       /* the view units a remake unit is */
    int postFogBits;       /* the screen fog's program: 1 the distance part, 2 the height part; 0 none */
    float postFogBlend;    /* /expfog/blend: 0 added, else laid over */
    float postFog[7][4];   /* its rows 0..6 (remake_post_math.h fogRows) */
    float postDof[4];      /* the depth of field's row 0 (remake_post_math.h dofRows) */
    float postDofBlur;     /* its blurSize */
    int bloomOn;       /* /bloom/bloomWanted: 0 drops the normal bright pass */
    int bloomBinarize;     /* /bloom/isMaskBinarization: the no-bloom mask taken as 0 / 1 */
    float brightness;      /* the pre-HUD brightness strength s (1: none) */
} PortRoomLight;

/* the baked light boost's target: drawn after this (GX, as the mesh fog's cards, a target of the scene's size) with
 * the boosting shapes' b in red, depth tested among themselves; 0 when it can't. Between portRoomLightSceneBegin
 * and portRoomLightCompose, outside the shadow map and the card targets */
int portRoomLightBakeBegin(void);
/* closes it, keeping its colour and depth for this frame's pass; 1 when kept */
int portRoomLightBakeEnd(void);

/* the mesh fog's cards: drawn after this (GX, the 3D camera's projection; viewport and scissor are set to the 3D
 * view's) into the frame's next offscreen card target of the scene's size (up to PORT_ROOM_FOG_GROUPS a frame, one
 * per pair of card values), depth tested among themselves; 0 when it can't. Between portRoomLightSceneBegin and
 * portRoomLightCompose, outside the shadow map */
int portRoomLightFogBegin(void);
/* closes it, keeping its colour and depth for this frame's pass; 1 when kept */
int portRoomLightFogEnd(void);
/* the mark of a shape in the per-mesh bloom mask (its bone carries the custom-bloom word) */
unsigned char portRoomLightCustomBloomAlpha(void);
/* the room's bloom was drawn on the HDR frame lately (bloom_aurora.c leaves the remake room's own out) */
int portRoomLightHdrBloomed(void);
/* the room's vignette was drawn by the HDR frame's tone step lately (bloom_aurora.c leaves its own out) */
int portRoomLightHdrVignetted(void);
/* (diagnosis) the HDR frame's state: why the last compose took the 8-bit frame ("drawn" when it didn't), and its
 * draws so far */
const char* portRoomLightHdrState(void);
/* the glow mark of an emissive surface by its strength (the material's emission): 4 levels, 1 the weakest */
unsigned char portRoomLightGlowLevelAlpha(int level);

/* the scene drawn so far kept (colour, depth, normals) for this frame's pass: call first; 0 when it can't */
int portRoomLightSceneBegin(void);
/* the shadow map: drawn into the scene's own depth buffer after this (the casters with GX, colour writes off, an
 * orthographic projection, the depth cleared to far first, in the 3D view's rectangle or its top-left part); the
 * pass puts the scene's depth back. 0 when it can't */
int portRoomLightShadowBegin(void);
/* closes it, keeping its depth for this frame's pass; 1 when a map was kept */
int portRoomLightShadowEnd(void);
/* the paper characters' maps (PortRoomLight.pera): drawn as the sun's, each caster in its tile, after this */
int portRoomLightPeraBegin(void);
int portRoomLightPeraEnd(void);
/* the pass over the scene kept by portRoomLightSceneBegin (the 3D camera's projection and viewport current); 0
 * when not drawn */
int portRoomLightCompose(const PortRoomLight* in);
/* the scene's depth convention, as the pass reads it: 1 reversed (near 1) */
int portRoomLightReversedZ(void);
/* the pass can draw on this device (custom draws, depth snapshots, its pipeline not refused) */
int portRoomLightAvailable(void);

/* the gloss levels a draw can mark (GXSetDstAlpha with these small values, near the 3D cameras' cleared alpha of 0
 * that some of their blends read; 0 none). The pass reads the scene's alpha and writes 0 back where it found a mark */
#define PORT_ROOM_GLOSS_LEVELS 4
unsigned char portRoomLightGlossAlpha(int level); /* level 1..4 */
/* the mark of a paper part that has no paper edge of its own: the pass draws a thin pale edge around its shape */
unsigned char portRoomLightPaperAlpha(void);
/* the mark of a glowing (emissive) surface: the pass gathers a soft glow around it (level 1 of
 * portRoomLightGlowLevelAlpha) */
unsigned char portRoomLightGlowAlpha(void);
/* the mark of a tracing-paper leaf (blended over the scene, lit by its own layer lights): the pass leaves it as drawn */
unsigned char portRoomLightLeafAlpha(void);

#ifdef __cplusplus
}
#endif

#endif

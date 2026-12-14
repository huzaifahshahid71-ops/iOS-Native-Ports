#ifndef PORT_REMASTER_H
#define PORT_REMASTER_H

/* Remaster (Settings > Graphics > Remaster; docs/PAPER_LOOKS.md): optional upgrades to the picture, every one off
 * by default, and with them off nothing drawn changes (the shadow passes' sizes, the draws and the GX state are
 * the game's own). Draw-only: nothing the game reads changes, so play, replays and online are the same.
 *
 *   remaster_shadows  0 off, 1 on: the game's shadow textures (the projected character shadows and the maps'
 *                     projected and depth shadows, shadowdrv.c) drawn at the largest square the frame holds
 *                     (448 of the game's pixels, against its 64 to 400), and the projected ones' edges softened
 *                     (percentage-closer filtering: the copied mask filtered by a disc of taps and copied back)
 *   remaster_ssao     0 off, 1 subtle, 2 strong: screen-space ambient occlusion, a soft ink-coloured shade where
 *                     things meet, tuned to the paper look (short range, no shade on the open floor)
 *   remaster_dof      0 off, 1 in scenes and photo mode, 2 photo mode only: depth of field from the scene's
 *                     depth; never in play (Mario under the player's control)
 *   remaster_grading  0 off, 1 subtle, 2 strong: colour grading per area from the room's own palette (its lamps'
 *                     colours, its ambient light and its fog), eased from room to room
 *   remaster_rim      0 off, 1 on: a thin light along the edges of the paper characters and what stands in
 *                     front of the scenery, from the room's main lamp, in its colour
 * The Remaster row sets them all (with Anisotropic filtering and Texture detail) to one preset; phones and
 * tablets get a cheaper one; with Safe graphics the group is hidden and off for the run.
 *
 * The screen-space ones are one full-screen pass (port/settings/features/remaster.cpp) over the 3D scene, under
 * the HUD, after ray-traced lighting and before bloom, where those are drawn (camdrv.c's camDraw, interp_aurora.c's
 * in-between frames and interp_replay_aurora.c's replayed frames). In split screen it is drawn once over both
 * views, each pixel's taps kept to its own view; with stereoscopic 3D only the grading is drawn. */

#ifdef __cplusplus
extern "C" {
#endif

/* The Remaster row (settings merge 6): Off, Remaster, Remaster with soft light (Soft shadows and bounce light,
 * rt_lighting, on as well), Custom (each part's row shown under it, the soft light's among them). */
int portRemasterCustomShown(void);
/* rt_lighting.cpp: Soft shadows and bounce light can draw here (a desktop that hasn't refused it this run) */
int portRtLightingAvailable(void);

/* camdrv.c, interp_aurora.c, interp_replay_aurora.c: over the 3D scene, under the HUD (remaster_aurora.c) */
void portRemasterApply(void);

/* shadowdrv.c: a shadow texture's side (the game's size) as drawn now; and, after its copy, the projected
 * shadow's mask softened in place (dest: the copy's, side its side in the frame, copySide the texture's) */
unsigned short portRemasterShadowSize(unsigned short size);
void portRemasterShadowSoften(void* dest, unsigned short side, unsigned short copySide);

/* picture_aurora.c: photo mode's depth of field is drawn by Remaster's (from the scene's depth) */
int portRemasterPhotoDof(void);

/* dispdrv.c: a pass over the 3D scene reads its depth (the last Remaster pass shaded by depth: ambient occlusion,
 * rim light, depth of field, a remake room's look; or ray-traced lighting is on). Then the game's solid pictures
 * drawn as see-through planes (the level-up's blocks, the icons held up) write their depth too, or the pass shades
 * them by what stands behind them (remaster_aurora.c) */
int portScenePostReadsDepth(void);

/* remaster.cpp: the full-screen pass (the GPU's side), and whether this device can draw it */
typedef struct PortRemasterParams {
    float ao;           /* strength, 0 none */
    float aoRadius;     /* the game's units */
    float rim;          /* strength, 0 none */
    float rimColor[3];  /* 0-1 */
    float light2d[2];   /* toward the main lamp on the screen (x right, y down), unit, or 0 */
    float dof;          /* the largest blur's radius, in the game's 480 lines, 0 none */
    float focusDepth;   /* the view's distance in focus (the game's units), or 0: the depth at focus[] */
    float focus[2];     /* 0-1 of the picture from its top left: where to read the depth in focus */
    float grade;        /* 0 none .. 1 */
    float shadowTint[3]; /* the grading's tint for the dark parts and the bright ones (luminance 1) */
    float lightTint[3];
    float saturation;   /* 1 the game's */
    float contrast;     /* 0 the game's */
    int split;          /* 0 one picture, 1 split side by side, 2 top and bottom */
    /* samples per pixel (the remake look's tier, port/remake_tiers.h), 0 each: the full 10 rays, 20 blur taps and
     * 8 rim taps */
    int aoSamples, dofTaps, rimTaps;
} PortRemasterParams;
int portRemasterAvailable(void);
/* 0 once the device is found to have no depth snapshots (only the grading is drawn: no depth of field) */
int portRemasterHasDepth(void);
void portRemasterDraw(const PortRemasterParams* params);

#ifdef __cplusplus
}
#endif

#endif

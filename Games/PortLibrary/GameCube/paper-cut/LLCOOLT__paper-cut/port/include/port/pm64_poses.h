#ifndef PORT_PM64_POSES_H
#define PORT_PM64_POSES_H

/* The PM64 partners' per-part poses: the tables the game draws them from (pm64_models_pc.c), made on the device
 * when a Paper Mario ROM is linked (port/src/common/pm64_poses_pc.cpp) from our poses files
 * (port/assets/luigi/pm64_<name>_poses.json: our numbers only, built in) and the player's ROM: every time and
 * drawing of the ROM's sprite animations the files refer to ("e3": the row's 4th change of the sprite, "c1": the
 * raster component 1 shows then) is read from the ROM's own sprites there, never from the repository. The same
 * steps as tools/port/pm64_poses.py (byte for byte its tables), kept in the user folder (<user>/pm64/poses_<p>.bin,
 * remade when the files, the maker or the ROM's sprites change). */

#include "port/anim_recipe.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the per-part poses: a recipe baked on top of the motions', one animation a sprite row ("PF06" field row 6,
 * "PB12" battle row 12), and the rows' table */
typedef struct {
    unsigned char battle, row;
    const char* anim;
    short frames;
    unsigned char loop, exact, sprite; /* (exact: the partner's own mark; sprite: a sprite in play, the list or
                                          not exact and not approved) */
    int firstEvent, nEvents;
    int firstExtra, nExtras;
    int firstPart, nParts;
    unsigned char tint[4]; /* the row's colour on the model (alpha 0: none) */
    int firstRule, nRules;
} Pm64PoseRow;
typedef struct {
    short f;
    const char* what;
} Pm64PoseEvent;
/* a row's step keys besides the joints': a texture slot's frame (value added to the model's own texture bind), a
 * group shown (value 1) or hidden (0) (POSE_SHOW; target: its visibility index), a tint (value 0xRRGGBB; -1 none) */
enum { POSE_TEX, POSE_SHOW, POSE_HIDE, POSE_TINT };
/* a recolour rule on the model's own textures (the poses' "recolor" and "texture_edits"; a row's rules in order,
 * the first a texel matches is applied, none: it stays): the texels of shape `shape` (-1 every shape) that are
 * inside rect (when & 1: box x y w h, texture pixels from the top left), inside / outside the ellipse (2 / 4: ell
 * cx cy rx ry), of luma lumaMin..lumaMax (8; 0.299 r + 0.587 g + 0.114 b) and near one of near[] within tol (16)
 * become: act 0 rgb, 6 times rgb (shading kept), 1 clear, 2 the texture's own most common colour, 3 grey by the curve gray[] (luma in, grey
 * out, piecewise linear, clamped), 4 the colour of the nearest of the sprite's palette palFrom (-1: component
 * comp's raster's own) in palette palTo (-2: the component's this frame); with RULE_TICKS (32) only while the row's
 * frame is in f0..f1-1 (Kooper's shell-only frames of EnterShell: the card's belly cleared there and not where he
 * stands; the row's first 32 rules can be so limited) */
enum { RULE_RECT = 1, RULE_IN_ELLIPSE = 2, RULE_OUT_ELLIPSE = 4, RULE_LUMA = 8, RULE_NEAR = 16, RULE_TICKS = 32 };
enum { ACT_RGB, ACT_CLEAR, ACT_BASE, ACT_GRAY, ACT_PALETTE, ACT_WARP, ACT_TIMES };
typedef struct {
    short shape;
    unsigned char when, act;
    float box[4], ell[4];
    short lumaMin, lumaMax;
    unsigned char nNear, tol;
    unsigned char nearC[4][3];
    unsigned char rgb[3];
    unsigned char nGray;
    unsigned char gray[8][2];
    signed char comp;
    short palFrom, palTo;
    unsigned char pre; /* a texture_edits rule: the first pass (the edited texels then go through the row's) */
    short f0, f1;      /* (RULE_TICKS) */
    /* ACT_WARP (5): before the other rules, every texel takes the texel at the same turn round box[0..1] and reach
     * mapped by the nWarp knots warp[5 k..]: target degrees, source degrees, reach factor, core radius, shift
     * (sorted by target, wrapping; source angle the short way, the rest linear between knots; two knots at one target
     * a jump; inside the core the reach kept, past it core + shift + the distance beyond the core times the factor;
     * off the texture clear): the art's own texels moved, nothing painted (pm64_poses.py _warp_texels; the tables
     * give it only where used) */
    unsigned char nWarp;
    const float* warp;
} Pm64PoseRule;
typedef struct {
    short f;
    unsigned char kind;
    short target;
    int value;
} Pm64PoseExtra;
/* the sprite's own pixels on the model (the poses' "sprite_parts"; step keys, a track each, keys in f order): from
 * frame f, the sprite's raster (raster >= 0; -1: what sprite component `component` shows this frame), palette (-1
 * its own; -2 the component's this frame), the rect of it (w 0: all), only the pixels of the palette indices in
 * mask (0: all) and those of `edge` touching a mask pixel and none of `notNear`; drawn either
 *   shape >= 0: as that plane's texture, over its own texture area uv[4] (u0 v0 u1 v1), or
 *   shape -1: as a quad of its own in the model's space, the rect's top left at at[], px[] model units a pixel,
 *     at depth z, turned rz degrees about its middle
 * flags: 1 mirrored across, 2 nothing drawn from this key (the plane's own texture again), 4 smooth (a quad only:
 * its pixels at the model's resolution, portPm64RasterTextureSmooth, filtered; then also whole, a rect of the raster
 * whose every pixel is kept, and tone, up to 8 palette indices drawn in a colour of the model's own) */
enum { PART_FLIP = 1, PART_OFF = 2, PART_SMOOTH = 4 };
typedef struct {
    short f, track, shape, raster;
    signed char component;
    unsigned char flags;
    short palette;
    unsigned short mask, edge, notNear;
    short rect[4];
    float uv[4];
    float at[2], px[2], z, rz;
    short joint;      /* a quad following this joint (its turn, squash, place): -1 the model's own space */
    float rest[3][4]; /* (then: the model space to the joint's at the row's rest, for the corners) */
    unsigned char followMode; /* 0 all of the joint's move, 1 its place only, 2 its place and size (no turn: a
                                 drawing that carries its own lean) */
    short whole[4];               /* (smooth: x y w h, w 0 none; the tables give it only where used) */
    unsigned char tone[8][4];     /* (smooth: index, r, g, b; index 0 ends) */
} Pm64PosePart;
typedef struct {
    const PortRecipe* recipe; /* NULL: no poses yet */
    const Pm64PoseRow* rows;
    int nRows;
    const Pm64PoseEvent* events;
    const Pm64PoseExtra* extras;
    const Pm64PosePart* parts;
    const Pm64PoseRule* rules;
} Pm64Poses;
/* the rig's numbers the tables need (pm64_<name>_rig.inc, tools/port/pm64_poses.py write: the disc's model) */
typedef struct {
    const char* name; /* (without its '|') */
    short shape, vis, slot; /* slot -1: no texture of its own */
    unsigned char hasUv;
    float uv[4];
} Pm64RigJoint;
typedef struct {
    const char* joint; /* the joint a quad follows ("root": the rig's top) at the rest of `from`'s frame */
    const char* from;
    double frame;
    int group;
    float rest[3][4];
} Pm64RigRest;
typedef struct {
    const char* const* tops;
    int nTops;
    const Pm64RigJoint* joints;
    int nJoints;
    const Pm64RigRest* rests;
    int nRests;
} Pm64Rig;

/* Partner p's (PM64_PARTNER_GOOMBARIO 1 .. PM64_PARTNER_BOW 8) tables, made (or read back from the user folder)
 * with the linked ROM; NULL with none, or if they can't be made (why logged: its rows then stay sprites). Kept
 * until portPm64PosesForget (an unlink). */
const Pm64Poses* portPm64PosesMake(int pm64Partner);
void portPm64PosesForget(void);
/* 1 if partner p's tables were made from (or read back as made from) the linked ROM's sprites */
int portPm64PosesFromRom(int pm64Partner);

#ifdef __cplusplus
}
#endif

#endif

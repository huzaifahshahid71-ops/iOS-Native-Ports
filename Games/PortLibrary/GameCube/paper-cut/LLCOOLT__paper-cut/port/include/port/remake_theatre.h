// Remake theatre extras and audience: the C++ half (port/settings/hd/remake_3d_theatre.inc, read by remake_3d_stage.inc in
// remake_3d.cpp) and the game's C callers (eff_fall.c, battle_audience.c, battle_seq_end.c); no game types cross.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* how portRemake3dTheatreDraw draws a model */
enum {
    REMAKE_THEATRE_PAPER = 1,  /* a character: unlit paper, soft edges blended (the audience) */
    REMAKE_THEATRE_LIT = 2,    /* an object: the stage's light on it (props, plates) */
    REMAKE_THEATRE_MIRROR = 4, /* mirrored left to right (a GameCube sprite drawn flipped) */
    REMAKE_THEATRE_HOLD = 8,   /* a clip that doesn't loop holds its last frame (else it wraps) */
};

/* the theatre extras are on: Remake models chosen and not held off by the live toggle, and a remake folder */
int portRemake3dTheatreOn(void);
/* the remake model under the folder ("mobj/battle/Mobj_StgDeviceBucketA_btl", "character/pera/<code>",
 * without ".bfres.zst") at matrix (its place in the world, GameCube units) times scale, posed by its animation
 * anim at frame (game frames since the pose began; nullptr or a name it hasn't: its C1, else its front wait, else
 * its first), in view (the camera's), tinted (rgba, nullptr white). 1 drawn (skip the GameCube's draw), 0 not
 * (theatre extras off, no such model: the GameCube's draws). view nullptr: only says whether it would draw. */
int portRemake3dTheatreDraw(const char* model, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                            float scale, const unsigned char* tint, int flags);
/* the next portRemake3dTheatreDraw only: its materials with the bake blend option drawn at that mix of their two
 * baked maps (param_0f: 0 the first, 1 the second), shown on an unlit draw too (the level-up plates' bake fade) */
void portRemake3dTheatreNextBake(float mix);
/* a remake room or battle stage is drawn (the remake rooms on) */
int portRemake3dRoomActive(void);
/* the model's height at rest, remake units (0: no such model) */
float portRemake3dTheatreHeight(const char* model);
/* the model has an animation by that name */
int portRemake3dTheatreHasAnim(const char* model, const char* anim);

/* the battle stage's theatre pieces (remake_3d_stage.inc): the piece standing for GameCube stage object gc
 * ("nozzle_l") plays the remake clip `clip` at `frame` (game frames into it; the caller sets it each frame); clip
 * NULL: back to its rest (C1) */
void portRemake3dStagePieceClip(const char* gc, const char* clip, float frame);
/* once a game frame in a battle (BattleStageMain): the clips the stage started itself (seat pop-ups) age */
void portRemake3dStageStep(void);
/* the level-up's steps (portRemakeSubParamsLevelUp's phases: 1 its curtain comes down, 2 the blocks come up, 3 it is
 * over): the stage's back curtain closes and opens, the select lamps show */
void portRemake3dStageLevelUp(int phase);
/* 1 while the remake's battle stage is drawn with its own level-up curtain (curtain_b): the level-up's 3D side
 * curtains draw nothing then (fadedrv.c); 0 (the GameCube's stage, as with the remake rooms off): they are drawn */
int portRemake3dStageLvupCurtain(void);
/* an audience member came in at x, z (its GameCube place): the remake seat nearest it pops up (its pop-up clip) */
void portRemake3dStageSeatPop(float x, float z);

#ifdef __cplusplus
}
#endif

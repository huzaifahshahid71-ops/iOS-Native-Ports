#ifndef PORT_REMAKE_FX_H
#define PORT_REMAKE_FX_H

/* Remake effects (Experimental, with Remake models): a GameCube
 * effect the table port/src/common/remake_3d_fx.inc names is also started as the Switch remake's particle set
 * (effect/particle/<FILE>.ptcl.zst in the player's extracted folder), run on the CPU and drawn through GX
 * (port/settings/hd/remake_fx.cpp). When every row it picks draws, the GameCube effect keeps running for its timing
 * and game logic but its draws are dropped.
 *
 * Tests: $TTYD_REMAKE_FX=0 turns it off; $TTYD_REMAKE_FX_GUESS=1 adds the table's guessed rows; $TTYD_REMAKE_FX_BOTH=1
 * keeps the GameCube effect drawn too; $TTYD_REMAKE_FX_HIDE_PARTIAL=1 drops it even when the set's stripes aren't
 * drawn yet (normally both draw then); $TTYD_REMAKE_FX_SCALE (9.9) the size of one remake unit in GameCube units;
 * $TTYD_REMAKE_FX_MODEL_SCALE (1) the effect models' size over that; $TTYD_REMAKE_FX_RATE (0.5) remake frames per
 * GameCube frame; $TTYD_REMAKE_FX_FADE (15) remake frames a set fades over when its GameCube effect ends first (0:
 * its particles finish); $TTYD_REMAKE_FX_FOLLOW=0 leaves sets where they started when their effect moves;
 * $TTYD_REMAKE_FX_LOG=1 says what starts; $TTYD_REMAKE_FX_STATUS_MISS=1 draws a landing status's _Miss set in place
 * of its Condition set (to see the miss sets without waiting for a failed roll); $TTYD_REMAKE_FX_CHILDREN=1 gives
 * effects made by a remake-drawn effect (its dust, its smoke) their own rows' sets (normally they are part of the
 * parent's look: no sets, draws dropped); $TTYD_REMAKE_FX_HOOKS2=0 leaves the entry functions hooked by the claim
 * sweep (the stopwatch, Fire Drive's sparks, Shooting Star, the snowfall, the flash, the whirlwind, Mario's balloon)
 * to the GameCube; $TTYD_REMAKE_FX_NUDGE (15) GameCube units each set is drawn nearer the camera, its screen place
 * kept (0: in the plane of the unit it was spawned on). */

/* portRemakeFxEntry, portRemakeFxEntryRet and PORT_REMAKE_FX, the entry functions' line: include/driver/effdrv.h
 * includes only that header, so a change here rebuilds just the files that include this one */
#include "port/remake_fx_entry.h"

#ifdef __cplusplus
extern "C" {
#endif

/* the number the effect shows (the damage star's damage, the recovery heart's amount): the remake model's digits */
void portRemakeFxSetNumber(void* effect, int number);
/* the effect's position now: its remake sets follow (an effect placed off-screen, then moved: the starstone) */
void portRemakeFxSetPos(void* effect, float x, float y, float z);
/* the effect's nth remake set (its table rows' order) stands at x, y, z for good, apart from the effect's place
 * (the stage's dry ice: one set at each side nozzle) */
void portRemakeFxSetPlace(void* effect, int nth, float x, float y, float z);
/* the effect's position and pose this frame, for a remake model standing in for the GameCube's own (the table's
 * REMAKE_FX_PROP rows: the Crystal Star): yaw in degrees, alpha 0..255; showModel 0 hands the draw back to the
 * GameCube (the star split in halves); inWorld 0: the effect draws in another camera, so its sets don't */
void portRemakeFxSetPose(void* effect, float x, float y, float z, float yawDeg, int alpha, int showModel, int inWorld);
/* the animation a PROP row's model plays now, picked by its effect's state (eff_fall's props: "C1" falling,
 * "C1_Hit_C2" landed then `then` "C2", "C2_Delete" going); a new name starts from its first frame; pin 1 keeps the
 * model where it is (the landing animation bounces and rolls it from there). After portRemakeFxSetPose */
void portRemakeFxSetPropAnim(void* effect, const char* anim, const char* then, int pin);
/* a REMAKE_FX_BACKDROP row's effect this frame: the camera it draws in (the item-get backdrop's work->camera) and
 * its alpha 0..255; the GameCube draws drop */
void portRemakeFxSetBackdrop(void* effect, int camId, int alpha);
/* the status (StatusEffectType) whose landing the next N64 stamp shows; -1 none */
extern int gPortRemakeFxStatus;
/* a status (StatusEffectType) failed to land on a unit centred at x, y, z: its Condition _Miss set (the table's
 * REMAKE_FX_STATUS miss column), one-shot */
void portRemakeFxStatusMiss(int status, float x, float y, float z);
/* an event command, CALL(portEvtRemakeFxWarp, ON, X, Y, Z): the teleporter's beam (the table's "@warp" row,
 * CMN_FLD_Warp) starts at X, Y, Z when ON is 1 and ends when it is 0. The GameCube beam is the room's own animation
 * (aji_07, tik_00: anm_wa-p) and the remake's rooms have none: this set stands in for it */
struct EventEntry;
int portEvtRemakeFxWarp(struct EventEntry* event, int isFirstCall);
/* the EffectEntry is gone (effDelete, effAutoRelease, or reused by effEntry): its remake sets stop emitting */
void portRemakeFxRelease(void* effect);
/* effMain, once a frame after the effects ran: the remake sets step and are queued for drawing */
void portRemakeFxFrame(void);
/* effMain: 1 while an effect whose draws are dropped runs (dispEntry ignores its requests) */
extern int gPortRemakeFxNoDisp;
int portRemakeFxHidden(const void* effect);
/* 1 around an entry call whose effect stays the GameCube's (no remake sets, its own draws kept): Play as Bowser's
 * fire breath with $TTYD_REMAKE_FX_PLAYAS_BREATH=0 (fire_breath_pc.c) */
extern int gPortRemakeFxKeepGc;
/* set before an entry call: the table row is looked up by this type instead of the entry's own (the first entry
 * only; reset to -1 by it). Play as Bowser's breath: every hammer rank's flame by his own type 7 row */
extern int gPortRemakeFxTypeAs;
/* the effect's particle sets turned as a whole (remake_fx.h portRemakeFxTurn): mirrored in z when mirrorZ, then
 * yawDeg about y, as a GameCube effect turns its own draws; a later call replaces the turn */
void portRemakeFxSetTurn(void* effect, float yawDeg, int mirrorZ);
/* fx writer, aimed effects ($TTYD_REMAKE_FX_TURN=0 leaves every set as authored). The GameCube effect draws its
 * local space turned by yaw (about y), then pitch (x), then roll (z), as PSMTXRotRad turns, mirrored first along
 * the axes flagged, and blows along gcAxis in that space (1 +x, -1 -x, 2 +y, -2 -y, 3 +z, -3 -z). Its sets stand
 * the same way, each set's own authored axis (remake_fx.cpp kSetAxis) brought onto gcAxis first. Call at entry,
 * and every frame for an effect that re-aims; absolute */
void portRemakeFxSetOrient(void* effect, float yawDeg, float pitchDeg, float rollDeg, int mirrorX, int mirrorY,
                           int mirrorZ, int gcAxis);
/* the same for an effect aimed along a world direction (from its start to its target): each set's authored axis
 * points along (dx, dy, dz), level (no roll); toward -x it is mirrored in x rather than turned half round, so its
 * camera side stays toward the camera */
void portRemakeFxSetAim(void* effect, float dx, float dy, float dz);
/* the GameCube effect's draws dropped with no remake set of its own: part of a look another effect's set already
 * has (the breath's companion layer under the remake flame) */
void portRemakeFxHideGc(void* effect);

#ifdef __cplusplus
}
#endif

/* the number an effect shows; its position each frame (effects that move) */
#define PORT_REMAKE_FX_NUMBER(effect, number) portRemakeFxSetNumber((effect), (number))
#define PORT_REMAKE_FX_POS(effect, x, y, z) portRemakeFxSetPos((effect), (x), (y), (z))
#define PORT_REMAKE_FX_POSE(effect, x, y, z, yaw, alpha, showModel, inWorld)     portRemakeFxSetPose((effect), (x), (y), (z), (yaw), (alpha), (showModel), (inWorld))
#define PORT_REMAKE_FX_PROP_ANIM(effect, anim, then, pin) portRemakeFxSetPropAnim((effect), (anim), (then), (pin))
#define PORT_REMAKE_FX_BACKDROP(effect, camId, alpha) portRemakeFxSetBackdrop((effect), (camId), (alpha))
/* battle_damage, around the burst when a status lands (the N64 stamp): that status (-1 after), so the stamp's
 * remake set is the status's Condition set (the table's REMAKE_FX_STATUS rows) */
#define PORT_REMAKE_FX_STATUS(status) (gPortRemakeFxStatus = (status))
/* battle_damage, when a status fails its chance roll: the status's Condition _Miss set (the GameCube shows nothing) */
#define PORT_REMAKE_FX_STATUS_MISS(status, x, y, z) portRemakeFxStatusMiss((status), (x), (y), (z))
/* an aimed effect's turn (fx writer): its local space's yaw, pitch, roll and mirrors as it draws them and its
 * forward axis (portRemakeFxSetOrient); or the world direction it is aimed along (portRemakeFxSetAim) */
#define PORT_REMAKE_FX_ORIENT(effect, yaw, pitch, roll, mx, my, mz, axis) \
    portRemakeFxSetOrient((effect), (yaw), (pitch), (roll), (mx), (my), (mz), (axis))
#define PORT_REMAKE_FX_AIM(effect, dx, dy, dz) portRemakeFxSetAim((effect), (dx), (dy), (dz))

#endif

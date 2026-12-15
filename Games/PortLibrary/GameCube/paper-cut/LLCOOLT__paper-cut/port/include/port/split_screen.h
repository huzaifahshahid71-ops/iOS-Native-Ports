#ifndef PORT_SPLIT_SCREEN_H
#define PORT_SPLIT_SCREEN_H

/* Split screen (Multiplayer > Split screen, setting "split_screen", off by default; docs/PLAYERS.md).
 *
 * Co-op on one computer: while the players stay together the picture is one, as Fit everyone has it. When
 * they wander too far apart for one picture, it splits in two: side by side on a picture wider than 4:3,
 * top and bottom otherwise. Player 1's view follows Mario, the other view the characters players 2 to 4
 * walk; each is the field camera moved to its player, so the room's own camera angle stays. The split
 * eases in (the second view slides from the shared picture to its player, a line fades in between) and
 * merges back the same way when they come close again, or at a scene, a battle (one shared view, as
 * always) or a room change. While the setting is on, players 2 to 4 are not held at the picture's edge
 * (their view goes with them): only a long way from Mario walks them back. Off online (each player has
 * their own screen there).
 *
 * The game's side (port/src/common/coop_camera_pc.c, every build): when to split, eased, from the game's
 * state alone (the same in a replay and on the headless build); and what each view shows. The picture's
 * side (port/src/aurora/split_aurora.c): the game's frame draws player 1's view into its half; the second
 * view is the same frame drawn again into the other half, as a redraw that changes nothing
 * (interp_aurora.c's pure redraw), without the render-to-texture cameras (their pictures are the first
 * view's) or ray-traced lighting; bloom runs once over both. Frame interpolation by replay records both
 * views (the second's draws tagged apart) and replays them together. */

#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- the game's side (coop_camera_pc.c) --- */

/* the setting is on and split screen can be used here (not online) */
int portSplitScreenSetting(void);
/* how far split the picture is this game frame: 0 one picture .. 1 split (eased) */
float portSplitScreenAmount(void);
/* the picture is split this frame (amount above 0, the setting, and the picture can show it) */
int portSplitScreenActive(void);
/* side by side (1) or top and bottom (0), chosen as the split begins */
int portSplitScreenVertical(void);
/* view (0 player 1's, 1 the others') is drawn in the left or bottom half (-1) or the right or top (+1) */
int portSplitScreenSide(int view);
/* What view shows, from the 3D camera as the game has it: viewShift moved off the camera, in the camera's
 * own axes (a point's view-space position minus it), and imageShift, how far the picture is moved across
 * (side by side) or up (top and bottom) on the screen, the frame being -1 to 1 (a half's middle at +-0.5;
 * eased in). 0 when not split (both zero). */
int portSplitScreenShift(int view, float viewShift[3], float* imageShift);
/* How far view's target is from Mario's, in the world (the second view: toward the players 2 to 4 it follows,
 * eased in); 0 for player 1's view or when not split. */
int portSplitScreenViewOffset(int view, float off[3]);
/* Culling (mapdrv.c, npcdrv.c, mobjdrv.c): the second view sees a point (world), inside limit (the
 * game's clip-space limit, widened as WIDE_X), depth as the map's test (nearOnly: -1 < z < 0) or the
 * map objects' (|z| <= 1); a map object's box in view space (viewModel: the 3D camera's view times the
 * object's world matrix). 0 when not split: the game's own culling only. */
int portSplitScreenSees(const Vec* world, float limit, int nearOnly);
int portSplitScreenSeesBox(float (*viewModel)[4], const Vec* boxMin, const Vec* boxMax);
/* Where a point (world) is in view's half of the picture: screen as getScreenPoint's (the 2D camera's
 * units, the picture's middle at 0, y up), mirror mode's flip included; 0 when it is outside that half. */
int portSplitScreenPoint(int view, const Vec* world, Vec* screen);

/* --- the picture's side (split_aurora.c; the headless build never splits) --- */

/* the picture can be split now: no stereoscopic 3D, free camera, photo mode or map editor */
int portSplitScreenDrawAllowed(void);
/* the frame being drawn is split (from portSplitScreenFrameBegin to the next) */
int portSplitScreenShown(void);
/* camdrv.c's camDraw and interp_aurora.c's in-between frames: around the camera loop */
void portSplitScreenFrameBegin(void);
void portSplitScreenFrameEnd(void);
/* in the camera loop after portStereoCamera: the camera put in its view's half (scissor) and moved for it
 * (view and projection, put back by portSplitScreenRestore) */
void portSplitScreenCamera(int cameraId);
void portSplitScreenRestore(void);
/* in the camera loop just before the 2D camera: the second view drawn (the 3D cameras again, into the
 * other half) */
void portSplitScreenSecondView(void);
/* the line between the views: after the passes over the whole picture (bloom, Remaster), before the HUD */
void portSplitScreenDivider(void);
/* the second view is being drawn (interp_replay_aurora.c: its draws tagged apart, not a second draw for the
 * draw-once check) */
int portSplitScreenSecondDrawing(void);

#ifdef __cplusplus
}
#endif

#endif

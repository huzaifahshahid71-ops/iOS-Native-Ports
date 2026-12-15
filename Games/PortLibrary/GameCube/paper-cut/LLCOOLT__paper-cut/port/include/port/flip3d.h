#ifndef PORT_FLIP3D_H
#define PORT_FLIP3D_H

/* Flip to 3D (0.6.0, Experimental; port/src/common/pixl_flip3d_pc.c): with Tippi out in the field, holding the
 * partner button (the game's X: keys, controller, the mouse's partner click, the touch X; no on-screen button) swings the field camera 90 degrees round Mario
 * in about 0.3 s, Super Paper Mario's flip: the room seen from its side, down its old depth. The game's own camera
 * turns (camdrv.c's field camera, portFlip3dCamera), so everything that follows the camera's yaw follows it: the
 * stick walks along the new screen axes, and Mario, the Play as pick, the partner and the followers turn their
 * paper to face it (their draw subtracts the camera's yaw). NPCs and enemies keep facing as they were and read
 * edge-on, as in Super Paper Mario. A novelty: no secrets, no HP drain.
 *
 * Flips back by itself, at once, on a room change, a battle, a scene or a talk (Mario's keys off), a menu, the
 * setting off or Tippi gone. Every field room flips: the void round the set filled with the room's sky, what stands
 * between the eye and Mario faded, a smaller turn only where those can't save a room (pixl_flip3d_rooms.inc). Refused,
 * with the buzzer and the reason: in multiplayer (local or online) or a replay (one camera), with a scene or a menu
 * holding the controls, or without Tippi out.
 * Setting: flip_3d (on by default; Your games, under Pixls). */

#ifdef __cplusplus
extern "C" {
#endif

struct CameraEntry;

/* the setting on, and Tippi out in the field with Mario */
int portFlip3dReady(void);
/* flipped (or flipping): 1 */
int portFlip3dFlipped(void);
/* flip or flip back (Tippi's hold, a tap while flipped, the button); refused with the buzzer where it can't */
void portFlip3dToggle(const char* why);
/* each game frame (pixl_core_pc.c's pixlFrame): the turn, the flip back by itself, the button */
void portFlip3dFrame(void);
/* the field camera's eye and target, turned round Mario (camdrv.c, before its yaw is taken) */
void portFlip3dCamera(struct CameraEntry* camera);
/* the room may flip: every field room (1) */
int portFlip3dRoomOk(const char* map);
/* mapdrv.c, per map object drawn: its alpha while flipped (255 as itself; less: it stands between the eye and Mario,
   faded as the game's camera fades a wall) */
int portFlip3dMapAlpha(const void* obj);
/* bgdrv.c's bgMain, the field: the room's sky behind the flipped set (bgDrawn: its backdrop picture is drawn) */
void portFlip3dBackdrop(int bgDrawn);
/* mapdrv.c, where the room's own fog is off: the soft fog into the sky over the flipped set's far edges (1: set) */
int portFlip3dFog(void);
/* a mouse's left button or a finger down at (x, y) window points: always 0 now (no on-screen Flip button) */
int portFlip3dPointerDown(float x, float y);
/* 1 while npcdrv.c updates or draws an NPC's pose (set round its animPoseMain and animPoseDrawMtx) */
extern int portFlip3dNpcPose;
/* the flip's turn of the camera's yaw, degrees, for the pose being drawn: an NPC's (portFlip3dNpcPose), 0 for
   anyone else; animdrv.c takes it off the camera angle a paper pose turns to, so NPCs keep their 2D facing */
float portFlip3dPoseYaw(void);
/* mapdrv.c's mapSetMaterialLight: a light's world point (or direction) turned round Mario by the flip's turn now */
struct Vec;
void portFlip3dTurnPoint(void* p); /* a Vec* */
void portFlip3dTurnDir(void* d); /* a Vec* */
/* Super Paper Mario's flip, from the linked disc (pixl_flip3d_spm_pc.c): its box round Mario (a/OFF_rot's card
   turning on its black, the picture on its faces) and its ring (effdata.dat's "3D_switch" B), its sounds and timing.
   Start: 1 if it runs (into: to 3D); the camera's turn waits for portFlip3dSpmFrame's 1 (the card edge-on, 30 game
   frames on). Nothing readable on the disc: 0, and the flip turns at once as before. */
int portFlip3dSpmStart(int into);
int portFlip3dSpmFrame(void);
int portFlip3dSpmBusy(void);
void portFlip3dSpmStop(const char* why);

#ifdef __cplusplus
}
#endif

#endif

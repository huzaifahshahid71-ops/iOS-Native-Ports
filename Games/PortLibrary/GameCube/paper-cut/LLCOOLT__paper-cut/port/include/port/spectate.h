#ifndef PORT_SPECTATE_H
#define PORT_SPECTATE_H

/* The spectator camera (port/src/common/spectate_pc.c; the overlay port/settings/features/spectate.cpp; the
 * statesync side port/src/common/statesync_spectate_pc.inc): a watcher in an online room (portStateSyncWatcher)
 * picks whom it watches. Its choices are the room's players (not other watchers), the host first, then a free
 * camera. Following a player, the watcher's game goes where they are (their room, warped along as it follows
 * the host) and its hidden Mario stands where their character is, so the game's own camera frames them, inside
 * that room's own camera limits. The free camera stays in the room the watcher is in: the stick pans it over
 * the room (never past the room's bounding box), the C-stick turns it round and moves it in and out; a mouse
 * drag or a finger's on the picture pans it too, the wheel zooms. Draw only: nothing the game plays changes.
 *
 * Every control: the controller's (and the keyboard's) L and R step through the choices; a click or a tap on a
 * name in the strip at the top of the picture picks it; the second screen (port/include/port/companion.h) lists
 * them too. It's this watcher's own view: nothing of it crosses to the other games. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_SPECTATE_CHOICES 5 /* up to four players and the free camera */
#define PORT_SPECTATE_NAME 48

/* a watcher in the field now, nothing of the game's in the way (no menu): the choices are shown */
int portSpectateOn(void);
/* the choices now (players by number, the free camera last), and the one picked */
int portSpectateCount(void);
int portSpectateCurrent(void);
/* choice i: its player (1-4), 0 the free camera; its name as shown (UTF-8: the player's own name, else
   "Player N", or "Free camera", translated) */
int portSpectateChoice(int i, char* name, int cap);
/* pick choice i (any thread: the second screen's presenter; taken at the next game frame) */
void portSpectatePick(int i);
/* the next or previous choice */
void portSpectateStep(int dir);
/* the player followed now (1-4; 1 the host, the default), 0 the free camera */
int portSpectateFollowed(void);

/* DEMOPadRead, before online's own: L and R step, the free camera's sticks (taken off the game's input while
   it's on) */
struct PADStatus;
void portSpectatePad(struct PADStatus* pads);
/* the free camera by mouse and touch (fractions of the picture the pointer moved; wheel notches) */
void portSpectateDrag(float dx, float dy);
void portSpectateZoom(float notches);
/* statesync's watchFrame, each game frame while following a player: their character's place (world), where
   their name is drawn in gold over them so the one followed is plain (none with the free camera, or with no one
   else to choose) */
void portSpectateMark(int player, const float pos[3]);
/* view_pc.c, as the frame is drawn: the free camera's eye and target from the game's (1), or 0 (the game's) */
int portSpectateCamera(const float gameEye[3], const float gameAt[3], float eye[3], float at[3]);

/* Aurora (spectate.cpp, for port/touch/touch_overlay.cpp): a finger down at x, y (window pixels) on a name in the
   strip picks it: 1 (the touch is the strip's) */
int portSpectateTouchAt(float x, float y);

/* statesync_spectate_pc.inc: player p can be watched (playing in this session, not a watcher, heard from) */
int portStateSyncSpectatable(int player);

#ifdef __cplusplus
}
#endif

#endif
